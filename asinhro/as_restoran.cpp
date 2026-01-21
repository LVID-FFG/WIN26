#include <iostream>
#include <thread>
#include <vector>
#include <queue>
#include <random>
#include <chrono>
#include <mutex>
#include <atomic>
#include <memory>
#include <optional>
#include <future>
#include <condition_variable>
#include <algorithm>

using namespace std;
using namespace std::chrono;

mutex cout_mtx;

struct Guest {
    size_t id;
    size_t size;
    
    Guest(size_t id, size_t size) : id(id), size(size) {}
};

struct Table {
    size_t id;
    size_t size;
    atomic<bool> occupied{false};
    atomic<int> guest_id{-1};
    
    Table(size_t id, size_t size) : id(id), size(size) {}
    
    Table(Table&& other) noexcept 
        : id(other.id), 
          size(other.size),
          occupied(other.occupied.load()),
          guest_id(other.guest_id.load()) {}
    
    Table& operator=(Table&& other) noexcept {
        if (this != &other) {
            id = other.id;
            size = other.size;
            occupied.store(other.occupied.load());
            guest_id.store(other.guest_id.load());
        }
        return *this;
    }
    
    Table(const Table&) = delete;
    Table& operator=(const Table&) = delete;
    
    bool tryOccupy(size_t guestId) {
        bool expected = false;
        if (occupied.compare_exchange_strong(expected, true)) {
            guest_id = guestId;
            return true;
        }
        return false;
    }
    
    void free() {
        occupied = false;
        guest_id = -1;
    }
};

// Один заказ
struct Order {
    int guestId;
    int tableId;
    promise<void> orderReady;  // Promise для оповещения о готовности
};

struct Kitchen {
    queue<Order> orders;
    atomic<bool> is_run{true};
    condition_variable cv;
    mutex mtx;
    thread kitchenThread;
    
    Kitchen() {
        kitchenThread = thread(&Kitchen::cookProcess, this);
    }
    
    ~Kitchen() {
        stop();
        if (kitchenThread.joinable()) kitchenThread.join();
    }
    
    // Официант отправляет заказ
    future<void> placeOrder(int guestId, int tableId) {
        Order order;
        order.guestId = guestId;
        order.tableId = tableId;
        
        future<void> orderFuture = order.orderReady.get_future();
        
        {
            lock_guard<mutex> lock(mtx);
            orders.push(move(order));
        }
        
        cv.notify_one();
        return orderFuture;
    }
    
    // Процесс приготовления (работает в одном потоке!)
    void cookProcess() {
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<int> cook_time(1000, 5000);  // 1-5 секунд
        
        while (is_run) {
            Order order;
            
            {
                unique_lock<mutex> lock(mtx);
                cv.wait(lock, [this]() { return !orders.empty() || !is_run; });
                
                if (!is_run && orders.empty()) break;
                
                if (!orders.empty()) {
                    order = move(orders.front());
                    orders.pop();
                }
            }
            
            if (order.guestId != -1) {
                // Готовим заказ
                int cooking_time = cook_time(gen);
                this_thread::sleep_for(milliseconds(cooking_time));
                
                {
                    lock_guard<mutex> lock(cout_mtx);
                    cout << "Заказ для клиента № " << order.guestId 
                         << " (стол № " << order.tableId << ") готов! "
                         << "(готовился " << cooking_time << "мс)" << endl;
                }
                
                // Оповещаем о готовности
                order.orderReady.set_value();
            }
        }
    }
    
    void stop() {
        is_run = false;
        cv.notify_one();
    }
};

struct Waiter {
    size_t id;
    atomic<bool> busy{false};
    
    Waiter(size_t id) : id(id) {}
    
    // Обслуживает стол
    void serveTable(Table& table, int guestId, Kitchen& kitchen) {
        busy = true;
        
        {
            lock_guard<mutex> lock(cout_mtx);
            cout << "Официант " << id << " принял заказ у стола " 
                 << table.id << " от гостя " << guestId << endl;
        }
        
        // Отправляем заказ на кухню и ждем
        future<void> orderFuture = kitchen.placeOrder(guestId, table.id);
        orderFuture.get();  // Ждем пока кухня приготовит
        
        // Доставляем заказ
        this_thread::sleep_for(milliseconds(500));
        {
            lock_guard<mutex> lock(cout_mtx);
            cout << "Официант " << id << " доставил заказ гостю " << guestId << endl;
        }
        
        // Клиент ест
        this_thread::sleep_for(milliseconds(2000));
        
        // Освобождаем стол
        table.free();
        {
            lock_guard<mutex> lock(cout_mtx);
            cout << "Гость " << guestId << " освободил стол " << table.id << endl;
        }
        
        busy = false;
    }
};

struct Hostess {
    vector<Table>& tables;
    vector<unique_ptr<Waiter>>& waiters;
    queue<Guest>& guests;
    Kitchen& kitchen;
    
    mutex queue_mtx;
    atomic<bool> is_run{true};
    
    vector<thread> waiterThreads;  // Потоки для официантов
    
    Hostess(vector<Table>& tables, vector<unique_ptr<Waiter>>& waiters, 
            queue<Guest>& guests, Kitchen& kitchen) 
        : tables(tables), waiters(waiters), guests(guests), kitchen(kitchen) {}
    
    ~Hostess() {
        stop();
        for (auto& t : waiterThreads) {
            if (t.joinable()) t.join();
        }
    }
    
    void hostCycle() {
        while (is_run) {
            this_thread::sleep_for(milliseconds(100));
            
            optional<Guest> guest_opt;
            {
                lock_guard<mutex> lock(queue_mtx);
                if (!guests.empty()) {
                    guest_opt = move(guests.front());
                    guests.pop();
                }
            }
            
            if (guest_opt.has_value()) {
                seatGuest(move(*guest_opt));
            }
        }
    }
    
    void seatGuest(Guest&& guest) {
        // Ищем подходящий свободный стол
        for (auto& table : tables) {
            if (table.size >= guest.size && table.tryOccupy(guest.id)) {
                {
                    lock_guard<mutex> lock(cout_mtx);
                    cout << "Гость " << guest.id << " (группа " << guest.size 
                         << ") занял стол " << table.id 
                         << " (вместимость " << table.size << ")" << endl;
                }
                
                // Назначаем официанта (в отдельном потоке)
                assignWaiterAsync(table, guest.id);
                return;
            }
        }
        
        {
            lock_guard<mutex> lock(cout_mtx);
            cout << "Нет подходящих столов для гостя " << guest.id 
                 << " (группа " << guest.size << ")" << endl;
        }
    }
    
    void assignWaiterAsync(Table& table, int guestId) {
        // Создаем поток для официанта
        waiterThreads.emplace_back([this, &table, guestId]() {
            bool served = false;
            
            // Ищем свободного официанта
            while (is_run && !served) {
                for (auto& waiter : waiters) {
                    bool expected = false;
                    if (waiter->busy.compare_exchange_strong(expected, true)) {
                        // Нашли свободного официанта
                        waiter->serveTable(table, guestId, kitchen);
                        served = true;
                        break;
                    }
                }
                
                if (!served) {
                    this_thread::sleep_for(milliseconds(200));
                }
            }
            
            if (!served && !is_run) {
                {
                    lock_guard<mutex> lock(cout_mtx);
                    cout << "Гостя " << guestId << " за столом " << table.id 
                         << " выгнали из ресторана!" << endl;
                }
                table.free();
            }
        });
    }
    
    void stop() {
        is_run = false;
    }
};

struct Restaurant {
    vector<Table> tables;
    vector<unique_ptr<Waiter>> waiters;
    unique_ptr<Hostess> hostess;
    queue<Guest> guests;
    Kitchen kitchen;
    
    thread hostessThread;
    thread guestsThread;
    
    atomic<bool> is_run{true};
    atomic<size_t> guest_next_id{0};
    
    mutex queue_mtx;
    
    Restaurant(size_t table_2, size_t table_4, size_t table_8, size_t waiters_num) {
        size_t table_id = 0;
        size_t waiter_id = 0;
        
        for (size_t i = 0; i < table_2; i++) {
            tables.push_back(Table(table_id++, 2));
        }
        for (size_t i = 0; i < table_4; i++) {
            tables.push_back(Table(table_id++, 4));
        }
        for (size_t i = 0; i < table_8; i++) {
            tables.push_back(Table(table_id++, 8));
        }
        
        for (size_t i = 0; i < waiters_num; i++) {
            waiters.push_back(make_unique<Waiter>(waiter_id++));
        }
        
        hostess = make_unique<Hostess>(tables, waiters, guests, kitchen);
        hostessThread = thread(&Hostess::hostCycle, hostess.get());
        guestsThread = thread(&Restaurant::generateGuest, this);
    }
    
    ~Restaurant() {
        stop();
        
        if (hostessThread.joinable()) hostessThread.join();
        if (guestsThread.joinable()) guestsThread.join();
    }
    
    void stop() {
        is_run = false;
        kitchen.stop();
        if (hostess) hostess->stop();
        
        this_thread::sleep_for(milliseconds(500));
    }
    
    void generateGuest() {
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<int> rand_time(1000, 3000);  // Гости приходят реже
        
        while (is_run) {
            this_thread::sleep_for(milliseconds(rand_time(gen)));
            
            if (!is_run) break;
            
            size_t guest_id = guest_next_id++;
            uniform_int_distribution<int> rand_size(1, 8);
            size_t group_size = rand_size(gen);
            
            {
                lock_guard<mutex> lock(queue_mtx);
                guests.emplace(guest_id, group_size);
            }
            
            {
                lock_guard<mutex> lock(cout_mtx);
                cout << "Гость " << guest_id << " прибыл (группа из " 
                     << group_size << " человек)" << endl;
            }
        }
    }
    
    void printStatus() {
        lock_guard<mutex> lock(cout_mtx);
        cout << "\n=== Статус ресторана ===" << endl;
        cout << "Ожидающих гостей: " << guests.size() << endl;
        
        cout << "Столы:" << endl;
        for (const auto& table : tables) {
            cout << "  Стол " << table.id << " (мест: " << table.size 
                 << "): " << (table.occupied ? "Занят" : "Свободен") 
                 << (table.guest_id != -1 ? " гостем " + to_string(table.guest_id) : "") 
                 << endl;
        }
        
        cout << "Официанты:" << endl;
        for (const auto& waiter : waiters) {
            cout << "  Официант " << waiter->id << ": " 
                 << (waiter->busy ? "Занят" : "Свободен") << endl;
        }
        
        cout << "Очередь на кухне: " << kitchen.orders.size() << " заказов" << endl;
        
        cout << "=== Конец статуса ===\n" << endl;
    }
};

int main() {
    cout << "=== Запуск симуляции ресторана ===" << endl;
    
    try {
        Restaurant restaurant(2, 3, 1, 3);
        
        for (int i = 0; i < 30; i++) {
            this_thread::sleep_for(chrono::seconds(2));  // Увеличил интервал
            
            if (i % 3 == 0) {  // Чаще выводим статус
                restaurant.printStatus();
            }
        }
        
        cout << "\n=== Симуляция ресторана завершена ===" << endl;
    } catch (const exception& e) {
        cerr << "Исключение: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}
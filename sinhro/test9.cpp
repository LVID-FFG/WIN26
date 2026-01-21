#include <iostream>
#include <thread>
#include <vector>
#include <queue>
#include <random>
#include <chrono>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <string>
#include <memory>
#include <algorithm>

using namespace std;

// =================== Структуры данных ===================

struct Guest {
    int id;
    int groupSize;
    
    Guest(int id, int groupSize) : id(id), groupSize(groupSize) {}
};

struct Table {
    int id;
    int capacity;
    atomic<bool> occupied{false};
    atomic<int> guestId{-1};
    
    Table(int id, int capacity) : id(id), capacity(capacity) {}
    
    Table(const Table& other) 
        : id(other.id), 
          capacity(other.capacity),
          occupied(other.occupied.load()),
          guestId(other.guestId.load()) {}
    
    Table& operator=(const Table& other) {
        if (this != &other) {
            id = other.id;
            capacity = other.capacity;
            occupied.store(other.occupied.load());
            guestId.store(other.guestId.load());
        }
        return *this;
    }
};

// =================== Кухня ===================

class Kitchen {
private:
    queue<pair<int, int>> orders;
    queue<pair<int, int>> readyOrders;
    mutex ordersMtx;
    mutex readyMtx;
    condition_variable ordersCv;
    condition_variable readyCv;
    atomic<bool> running{true};
    
public:
    Kitchen() = default;
    Kitchen(const Kitchen&) = delete;
    Kitchen& operator=(const Kitchen&) = delete;
    
    void addOrder(int guestId, int tableId) {
        {
            lock_guard<mutex> lock(ordersMtx);
            orders.push({guestId, tableId});
        }
        ordersCv.notify_one();
    }
    
    pair<int, int> waitForOrder(int tableId, int guestId) {
        unique_lock<mutex> lock(readyMtx);
        // Ждем пока наше блюдо будет готово
        readyCv.wait(lock, [this, tableId, guestId]() {
            lock_guard<mutex> lock2(ordersMtx);
            // Проверяем, есть ли готовое блюдо для этого стола и гостя
            if (readyOrders.empty()) return false;
            auto order = readyOrders.front();
            return order.first == guestId && order.second == tableId;
        });
        
        auto order = readyOrders.front();
        readyOrders.pop();
        return order;
    }
    
    void processOrders() {
        while (running) {
            pair<int, int> order;
            
            {
                unique_lock<mutex> lock(ordersMtx);
                ordersCv.wait(lock, [this]() { return !orders.empty() || !running; });
                
                if (!running && orders.empty()) break;
                
                if (!orders.empty()) {
                    order = orders.front();
                    orders.pop();
                }
                else {
                    continue;
                }
            }
            
            // Готовим блюдо
            int cookTime = 200 + (rand() % 600);
            this_thread::sleep_for(chrono::milliseconds(cookTime));
            
            // Добавляем в очередь готовых блюд
            {
                lock_guard<mutex> lock(readyMtx);
                readyOrders.push(order);
            }
            readyCv.notify_all();
        }
    }
    
    void stop() {
        running = false;
        ordersCv.notify_all();
        readyCv.notify_all();
    }
};

// =================== Официант ===================

class Waiter {
private:
    int id;
    atomic<bool> busy{false};
    atomic<int> currentTable{-1};
    
public:
    Waiter(int id) : id(id) {}
    
    Waiter(const Waiter&) = delete;
    Waiter& operator=(const Waiter&) = delete;
    
    bool serveTable(int tableId, int guestId, Kitchen& kitchen, vector<Table>& tables) {
        bool expected = false;
        if (!busy.compare_exchange_strong(expected, true)) {
            return false;
        }
        
        currentTable = tableId;
        
        // Принятие заказа
        this_thread::sleep_for(chrono::milliseconds(100));
        
        // Отправляем заказ на кухню
        kitchen.addOrder(guestId, tableId);
        
        // Ждем приготовления блюда на кухне
        kitchen.waitForOrder(tableId, guestId);
        
        // Доставляем блюдо
        this_thread::sleep_for(chrono::milliseconds(50));
        
        // Гость ест
        this_thread::sleep_for(chrono::milliseconds(1500));
        
        // Освобождаем стол
        for (auto& table : tables) {
            if (table.id == tableId) {
                table.occupied = false;
                table.guestId = -1;
                break;
            }
        }
        
        // Освобождаем официанта
        busy = false;
        currentTable = -1;
        
        return true;
    }
    
    bool isBusy() const { return busy; }
    int getId() const { return id; }
    int getCurrentTable() const { return currentTable; }
};

// =================== Хостес ===================

class Host {
private:
    vector<Table>& tables;
    vector<unique_ptr<Waiter>>& waiters;
    queue<Guest>& guestQueue;
    Kitchen& kitchen;
    mutex queueMtx;
    atomic<bool> running{true};
    
public:
    Host(vector<Table>& tables,
         vector<unique_ptr<Waiter>>& waiters,
         queue<Guest>& guestQueue,
         Kitchen& kitchen)
        : tables(tables), waiters(waiters), 
          guestQueue(guestQueue), kitchen(kitchen) {}
    
    void run() {
        while (running) {
            this_thread::sleep_for(chrono::milliseconds(50));
            
            // Обрабатываем очередь гостей
            Guest guest(-1, 0);
            bool hasGuest = false;
            
            {
                lock_guard<mutex> lock(queueMtx);
                if (!guestQueue.empty()) {
                    guest = guestQueue.front();
                    guestQueue.pop();
                    hasGuest = true;
                }
            }
            
            if (hasGuest) {
                seatGuest(guest);
            }
        }
    }
    
private:
    void seatGuest(const Guest& guest) {
        // Пытаемся посадить за стол
        for (auto& table : tables) {
            bool expected = false;
            if (table.capacity >= guest.groupSize && 
                table.occupied.compare_exchange_strong(expected, true)) {
                table.guestId = guest.id;
                
                // Назначаем официанта
                assignWaiterAndServe(table.id, guest.id);
                return;
            }
        }
        
        // Если нет свободных столов подходящего размера
        // Гость просто уходит
    }
    
    void assignWaiterAndServe(int tableId, int guestId) {
        thread([this, tableId, guestId]() {
            bool served = false;
            while (!served && running) {
                for (auto& waiter : waiters) {
                    if (!waiter->isBusy()) {
                        waiter->serveTable(tableId, guestId, kitchen, tables);
                        served = true;
                        break;
                    }
                }
                
                if (!served) {
                    this_thread::sleep_for(chrono::milliseconds(100));
                }
            }
        }).detach();
    }
    
public:
    void stop() {
        running = false;
    }
};

// =================== Ресторан ===================

class Restaurant {
private:
    vector<Table> tables;
    vector<unique_ptr<Waiter>> waiters;
    queue<Guest> guestQueue;
    
    Kitchen kitchen;
    unique_ptr<Host> host;
    
    thread kitchenThread;
    thread hostThread;
    thread guestThread;
    
    atomic<bool> running{true};
    atomic<int> nextGuestId{0};
    
    mutex queueMtx;
    mutex outputMtx;
    
public:
    Restaurant(int table2, int table4, int table8, int waiterCount) {
        // Создаем столы
        int tableId = 0;
        for (int i = 0; i < table2; i++) {
            tables.emplace_back(tableId++, 2);
        }
        for (int i = 0; i < table4; i++) {
            tables.emplace_back(tableId++, 4);
        }
        for (int i = 0; i < table8; i++) {
            tables.emplace_back(tableId++, 8);
        }
        
        // Создаем официантов
        for (int i = 0; i < waiterCount; i++) {
            waiters.push_back(make_unique<Waiter>(i));
        }
        
        // Создаем хостес
        host = make_unique<Host>(tables, waiters, guestQueue, kitchen);
        
        // Запускаем потоки
        kitchenThread = thread(&Kitchen::processOrders, &kitchen);
        hostThread = thread(&Host::run, host.get());
        guestThread = thread(&Restaurant::generateGuests, this);
    }
    
    ~Restaurant() {
        stop();
        
        if (kitchenThread.joinable()) kitchenThread.join();
        if (hostThread.joinable()) hostThread.join();
        if (guestThread.joinable()) guestThread.join();
    }
    
    Restaurant(const Restaurant&) = delete;
    Restaurant& operator=(const Restaurant&) = delete;
    
    void stop() {
        running = false;
        kitchen.stop();
        if (host) host->stop();
        
        // Даем время всем потокам завершиться
        this_thread::sleep_for(chrono::milliseconds(100));
    }
    
private:
    void generateGuests() {
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> groupDist(1, 8);
        uniform_int_distribution<> timeDist(500, 1500);
        
        while (running) {
            this_thread::sleep_for(chrono::milliseconds(timeDist(gen)));
            
            if (!running) break;
            
            int guestId = nextGuestId++;
            int groupSize = groupDist(gen);
            
            {
                lock_guard<mutex> lock(queueMtx);
                guestQueue.emplace(guestId, groupSize);
            }
        }
    }
    
public:
    void printStatus() {
        lock_guard<mutex> lock(outputMtx);
        
        cout << "\n=== Статус ресторана ===" << endl;
        cout << "Ожидающих гостей: " << guestQueue.size() << endl;
        
        cout << "Столы:" << endl;
        for (const auto& table : tables) {
            cout << "  Стол " << table.id << " (мест: " << table.capacity 
                      << "): " << (table.occupied ? "Занят" : "Свободен") 
                      << (table.guestId != -1 ? " гостем " + to_string(table.guestId) : "") 
                      << endl;
        }
        
        cout << "Официанты:" << endl;
        for (const auto& waiter : waiters) {
            cout << "  Официант " << waiter->getId() << ": " 
                      << (waiter->isBusy() ? "Занят" : "Свободен") << endl;
        }
        
        cout << "=== Конец статуса ===\n" << endl;
    }
};

// =================== Main ===================

int main() {
    cout << "=== Запуск симуляции ресторана ===" << endl;
    
    srand(static_cast<unsigned>(time(nullptr)));
    
    try {
        // Создаем ресторан
        Restaurant restaurant(2, 3, 1, 3);
        
        // Даем симуляции поработать
        for (int i = 0; i < 30; i++) {
            this_thread::sleep_for(chrono::seconds(1));
            
            // Показываем статус каждые 5 секунд
            if (i % 5 == 0) {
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
#include <iostream>
#include <thread>
#include <vector>
#include <queue>
#include <random>
#include <chrono>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <memory>
#include <optional>

using namespace std;
using namespace std::chrono;

mutex cout_mtx;

struct Guest{
    size_t id;
    size_t size;
    
    Guest(size_t id, size_t size) : id(id), size(size){}
    
    Guest(const Guest&) = delete;
    Guest& operator=(const Guest&) = delete;
    
    Guest(Guest&& other) : id(other.id), size(other.size) {}
    
    Guest& operator=(Guest&& other) {
        if (this != &other) {
            id = other.id;
            size = other.size;
        }
        return *this;
    }

    void waiting(){
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<int> rand(500, 3000);
        this_thread::sleep_for(milliseconds(rand(gen)));
        cout_mtx.lock();
        cout << "Гость " << id << " готов совершить заказ" << endl;
        cout_mtx.unlock();
    }
};

struct Table{
    size_t id;
    size_t size;
    atomic<bool> occupated{false};
    atomic<int> guest_id{-1};
    
    Table(size_t id, size_t size) : id(id), size(size){}
    
    Table(const Table& other) 
        : id(other.id), size(other.size),
          occupated(other.occupated.load()),
          guest_id(other.guest_id.load()) {}
    
    Table& operator=(const Table& other) {
        if (this != &other) {
            id = other.id;
            size = other.size;
            occupated.store(other.occupated.load());
            guest_id.store(other.guest_id.load());
        }
        return *this;
    }

    bool tryOccupy(size_t guestId){
        bool expected = false;
        if (occupated.compare_exchange_strong(expected, true)){
            guest_id = guestId;
            return true;
        }
        return false;
    }
    
    void free(){
        occupated = false;
        guest_id = -1;
    }
};

struct Order {
    int guestId;
    int tableId;
    
    Order(int gId, int tId) : guestId(gId), tableId(tId) {}
};

struct Kitchen{
    queue<Order> orders;
    queue<Order> orders_ready;
    atomic<bool> is_run{true};
    condition_variable cv_cook;
    condition_variable cv_ready_order;
    mutex cook_mtx;
    mutex ready_mtx;

    void addOrder(int guestId, int tableId){
        {
            lock_guard<mutex> lock(cook_mtx);
            orders.push(Order(guestId, tableId));
        }
        cv_cook.notify_one();
    }

    bool waitOrder(int guestId, int tableId){
        unique_lock<mutex> lock(ready_mtx);
        cv_ready_order.wait(lock, [this, guestId, tableId](){
            if (orders_ready.empty()) return false;
            auto order = orders_ready.front();
            return order.guestId == guestId && order.tableId == tableId;
        });
        
        if (!orders_ready.empty()) {
            orders_ready.pop();
        }
        return true;
    }

    void cook(){
        while(is_run){
            Order order(0, 0);
            {
                unique_lock<mutex> lock(cook_mtx);
                cv_cook.wait(lock, [this](){return !orders.empty() || !is_run;});
                
                if (!is_run && orders.empty()) break;
                
                if (!orders.empty()){
                    order = orders.front();
                    orders.pop();
                }
                else {
                    continue;
                }
            }
            
            random_device rd;
            mt19937 gen(rd());
            uniform_int_distribution<int> rand(100, 1000);
            this_thread::sleep_for(milliseconds(rand(gen)));
            
            cout_mtx.lock();
            cout << "Заказ для клиента № " << order.guestId << " стол № " << order.tableId << " готов!" << endl;
            cout_mtx.unlock();
            
            {
                lock_guard<mutex> lock(ready_mtx);
                orders_ready.push(order);
            }
            cv_ready_order.notify_all();
        }
    }

    void stop(){
        is_run = false;
        cv_cook.notify_all();
        cv_ready_order.notify_all();
    }
};

struct Waiter{
    size_t id;
    atomic<bool> busy{false};
    atomic<int> table_id{-1};

    Waiter(size_t id) : id(id){}
    
    Waiter(const Waiter&) = delete;
    Waiter& operator=(const Waiter&) = delete;
    
    bool serveTable(Table& table, int guestId, Kitchen& kitchen){
        bool expected = false;
        if (!busy.compare_exchange_strong(expected, true)){
            return false;
        }
        
        table_id = table.id;
        
        cout_mtx.lock();
        cout << "Официант " << id << " принял заказ у стола " << table.id << " от гостя " << guestId << endl;
        cout_mtx.unlock();
        
        kitchen.addOrder(guestId, table.id);
        
        kitchen.waitOrder(guestId, table.id);
        
        this_thread::sleep_for(milliseconds(100));
        
        cout_mtx.lock();
        cout << "Официант " << id << " доставил заказ гостю " << guestId << endl;
        cout_mtx.unlock();
        
        this_thread::sleep_for(milliseconds(1500));
        
        table.free();
        
        cout_mtx.lock();
        cout << "Гость " << guestId << " освободил стол " << table.id << endl;
        cout_mtx.unlock();
        
        busy = false;
        table_id = -1;
        return true;
    }
};

struct Hostes{
    vector<Table>& tables;
    vector<unique_ptr<Waiter>>& waiters;
    queue<Guest>& guests;
    Kitchen& kitchen;

    mutex queue_mtx;
    atomic<bool> is_run{true};

    Hostes(vector<Table>& tables, vector<unique_ptr<Waiter>>& waiters, queue<Guest>& guests, Kitchen& kitchen) 
        : tables(tables), waiters(waiters), guests(guests), kitchen(kitchen) {}
    
    Hostes(const Hostes&) = delete;
    Hostes& operator=(const Hostes&) = delete;

    void hostCicle(){
        while(is_run){
            this_thread::sleep_for(milliseconds(100));
            
            optional<Guest> guest_opt;
            {
                lock_guard<mutex> lock(queue_mtx);
                if(!guests.empty()){
                    guest_opt = move(guests.front());
                    guests.pop();
                }
            }

            if (guest_opt.has_value()){
                seatGuest(move(*guest_opt));
            }
        }
    }

    void seatGuest(Guest&& guest){
        // Ищем подходящий стол
        for (auto& table : tables){
            if (table.size >= guest.size){
                if (table.tryOccupy(guest.id)) {
                    cout_mtx.lock();
                    cout << "Гость " << guest.id << " (группа " << guest.size << ") занял стол " << table.id 
                         << " (вместимость " << table.size << ")" << endl;
                    cout_mtx.unlock();
                    
                    // Запускаем ожидание заказа в отдельном потоке
                    thread([this, &table, guest_id = guest.id](){
                        this_thread::sleep_for(milliseconds(500));
                        assignWaiter(table, guest_id);
                    }).detach();
                    
                    return;
                }
            }
        }
        
        cout_mtx.lock();
        cout << "Нет подходящих столов для гостя " << guest.id << " (группа " << guest.size << ")" << endl;
        cout_mtx.unlock();
    }

    void assignWaiter(Table& table, int guestId){
        thread([this, &table, guestId](){
            bool is_served = false;
            
            while (is_run && !is_served){
                for(auto& waiter : waiters){
                    if (!waiter->busy){
                        is_served = waiter->serveTable(table, guestId, kitchen);
                        if (is_served) break;
                    }
                }
                
                if (!is_served) {
                    this_thread::sleep_for(milliseconds(200));
                }
            }
            
            if (!is_run) {
                cout_mtx.lock();
                cout << "гостя " << guestId << " за столом " << table.id  << " вышвырнули как помойную крысу!"<< endl;
                cout_mtx.unlock();
                table.free(); // Освобождаем стол если не нашли официанта
            }
        }).detach();
    }
    void stop(){
        is_run = false;
    }
};

struct Restoran{
    vector<Table> tables;
    vector<unique_ptr<Waiter>> waiters;
    unique_ptr<Hostes> host;
    queue<Guest> guests;
    Kitchen kitchen;

    thread kitchenThread;
    thread hostThread;
    thread guestsThread;

    atomic<bool> is_run{true};
    atomic<size_t> guest_next_id{0};

    mutex queue_mtx;

    Restoran(size_t table_2, size_t table_4, size_t table_8, size_t waiters_num){
        size_t table_id = 0;
        size_t waiter_id = 0;
        for (size_t i = 0; i < table_2; i++) tables.emplace_back(table_id++, 2);
        for (size_t i = 0; i < table_4; i++) tables.emplace_back(table_id++, 4);
        for (size_t i = 0; i < table_8; i++) tables.emplace_back(table_id++, 8);
        for (size_t i = 0; i < waiters_num; i++) waiters.push_back(make_unique<Waiter>(waiter_id++));
        host = make_unique<Hostes>(tables, waiters, guests, kitchen);
        
        kitchenThread = thread(&Kitchen::cook, &kitchen);
        hostThread = thread(&Hostes::hostCicle, host.get());
        guestsThread = thread(&Restoran::generateGuest, this);
    }

    ~Restoran(){
        stop();
        
        if(kitchenThread.joinable()) kitchenThread.join();
        if(hostThread.joinable()) hostThread.join();
        if(guestsThread.joinable()) guestsThread.join();
    }
    
    Restoran(const Restoran&) = delete;
    Restoran& operator=(const Restoran&) = delete;
    
    void stop(){
        is_run = false;
        kitchen.stop();
        if (host) host->stop();
        
        this_thread::sleep_for(milliseconds(200));
    }

    void generateGuest(){
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<int> rand_time(500, 2000);
        uniform_int_distribution<int> rand_size(1, 8);
        
        while (is_run){
            this_thread::sleep_for(milliseconds(rand_time(gen)));
            
            if (!is_run) break;
            
            size_t guest_id = guest_next_id++;
            size_t group_size = rand_size(gen);
            Guest new_guest(guest_id, group_size);

            {
                lock_guard<mutex> lock(queue_mtx);
                guests.push(move(new_guest));
            }
            
            cout_mtx.lock();
            cout << "Гость " << guest_id << " прибыл (группа из " << group_size << " человек)" << endl;
            cout_mtx.unlock();
        }
    }

    void printStatus(){
        lock_guard<mutex> lock(cout_mtx);
        cout << "\n=== Статус ресторана ===" << endl;
        cout << "Ожидающих гостей: " << guests.size() << endl;
        
        cout << "Столы:" << endl;
        for (const auto& table : tables) {
            cout << "  Стол " << table.id << " (мест: " << table.size 
                      << "): " << (table.occupated ? "Занят" : "Свободен") 
                      << (table.guest_id != -1 ? " гостем " + to_string(table.guest_id) : "") 
                      << endl;
        }
        
        cout << "Официанты:" << endl;
        for (const auto& waiter : waiters) {
            cout << "  Официант " << waiter->id << ": " 
                      << (waiter->busy ? "Занят" : "Свободен") 
                      << (waiter->table_id != -1 ? " обслуживает стол " + to_string(waiter->table_id) : "")
                      << endl;
        }
        
        cout << "=== Конец статуса ===\n" << endl;
    }
};

int main(){
    cout << "=== Запуск симуляции ресторана ===" << endl;
    
    srand(static_cast<unsigned>(time(nullptr)));
    
    try {
        Restoran restaurant(2, 3, 1, 3);
        
        for (int i = 0; i < 30; i++) {
            this_thread::sleep_for(chrono::seconds(1));
            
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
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
#include <unordered_map>
#include <set>

using namespace std;
using namespace std::chrono;

mutex cout_mtx;

struct Guest{
    size_t id;
    size_t size;
    
    Guest(size_t id = 0, size_t size = 0) : id(id), size(size){}
    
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
        lock_guard<mutex> lock(cout_mtx);
        cout << "Гость " << id << " готов совершить заказ" << endl;
    }
};

struct Table{
    size_t id;
    size_t size;
    atomic<bool> occupated{false};
    atomic<int> guest_id{-1};
    atomic<int> assigned_waiter_id{-1};
    
    Table(size_t id, size_t size) : id(id), size(size){}
    
    Table(const Table& other) 
        : id(other.id), size(other.size),
          occupated(other.occupated.load()),
          guest_id(other.guest_id.load()),
          assigned_waiter_id(other.assigned_waiter_id.load()) {}
    
    Table& operator=(const Table& other) {
        if (this != &other) {
            id = other.id;
            size = other.size;
            occupated.store(other.occupated.load());
            guest_id.store(other.guest_id.load());
            assigned_waiter_id.store(other.assigned_waiter_id.load());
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
        assigned_waiter_id = -1;
    }
};

struct Order {
    int guestId;
    int tableId;
    atomic<bool> is_ready{false};
    atomic<bool> is_delivered{false};
    atomic<int> waiter_id{-1};
    
    Order(int gId, int tId) : guestId(gId), tableId(tId) {}
};

struct Kitchen{
    unordered_map<int, shared_ptr<Order>> active_orders;
    mutex orders_mtx;
    condition_variable cv_cook;
    atomic<bool> is_run{true};
    
    void addOrder(int guestId, int tableId, shared_ptr<Order> order){
        {
            lock_guard<mutex> lock(orders_mtx);
            active_orders[tableId] = order;
        }
        cv_cook.notify_one();
    }
    
    shared_ptr<Order> getOrderForTable(int tableId) {
        lock_guard<mutex> lock(orders_mtx);
        auto it = active_orders.find(tableId);
        if (it != active_orders.end()) {
            return it->second;
        }
        return nullptr;
    }
    
    vector<shared_ptr<Order>> getReadyOrdersForTables(const set<int>& table_ids) {
        vector<shared_ptr<Order>> ready_orders;
        lock_guard<mutex> lock(orders_mtx);
        
        for (int tableId : table_ids) {
            auto it = active_orders.find(tableId);
            if (it != active_orders.end()) {
                auto& order = it->second;
                if (order->is_ready && !order->is_delivered) {
                    ready_orders.push_back(order);
                }
            }
        }
        return ready_orders;
    }
    
    bool markOrderDelivered(int tableId) {
        lock_guard<mutex> lock(orders_mtx);
        auto it = active_orders.find(tableId);
        if (it != active_orders.end() && it->second->is_ready) {
            it->second->is_delivered = true;
            active_orders.erase(it);
            return true;
        }
        return false;
    }

    void cook(){
        while(is_run){
            shared_ptr<Order> order_to_cook = nullptr;
            
            {
                unique_lock<mutex> lock(orders_mtx);
                cv_cook.wait(lock, [this](){
                    if (!is_run) return true;
                    
                    for (auto& [_, order] : active_orders) {
                        if (!order->is_ready) {
                            return true;
                        }
                    }
                    return false;
                });
                
                if (!is_run) break;
                
                for (auto& [_, order] : active_orders) {
                    if (!order->is_ready) {
                        order_to_cook = order;
                        break;
                    }
                }
            }
            
            if (order_to_cook) {
                random_device rd;
                mt19937 gen(rd());
                uniform_int_distribution<int> rand(1000, 3000);
                this_thread::sleep_for(milliseconds(rand(gen)));
                
                order_to_cook->is_ready = true;
                
                lock_guard<mutex> lock(cout_mtx);
                cout << "[Кухня] Заказ для стола № " << order_to_cook->tableId 
                     << " (гость " << order_to_cook->guestId << ") готов!" << endl;
            }
        }
    }

    void stop(){
        is_run = false;
        cv_cook.notify_all();
    }
};

struct Restoran;  // предварительное объявление

struct Waiter{
    size_t id;
    atomic<bool> busy{false};
    atomic<int> current_table_id{-1};
    
    // Официант запоминает, какие столы он обслуживает
    set<int> assigned_tables;
    mutex tables_mtx;
    
    queue<shared_ptr<Order>> pending_orders;
    mutex orders_mtx;
    condition_variable cv_new_order;
    atomic<bool> is_run{true};
    
    Restoran* restaurant;  // ссылка на ресторан для доступа к столам

    Waiter(size_t id, Restoran* rest) : id(id), restaurant(rest){}
    
    Waiter(const Waiter&) = delete;
    Waiter& operator=(const Waiter&) = delete;
    
    ~Waiter() {
        stop();
    }
    
    void stop() {
        is_run = false;
        cv_new_order.notify_all();
    }
    
    bool takeOrder(int guestId, int tableId, Kitchen& kitchen);
    void deliverOrder(shared_ptr<Order> order);
    void workCycle(Kitchen& kitchen);
    
    // Для статуса
    set<int> getAssignedTables() {
        lock_guard<mutex> lock(tables_mtx);
        return assigned_tables;
    }
};

struct Hostes{
    vector<Table>& tables;
    vector<unique_ptr<Waiter>>& waiters;
    queue<Guest>& guests;
    Kitchen& kitchen;

    mutex queue_mtx;
    atomic<bool> is_run{true};

    Hostes(vector<Table>& tables, vector<unique_ptr<Waiter>>& waiters, 
           queue<Guest>& guests, Kitchen& kitchen) 
        : tables(tables), waiters(waiters), guests(guests), kitchen(kitchen) {}
    
    Hostes(const Hostes&) = delete;
    Hostes& operator=(const Hostes&) = delete;

    void hostCycle(){
        while(is_run){
            this_thread::sleep_for(milliseconds(100));
            
            Guest guest;
            bool found = false;
            
            {
                lock_guard<mutex> lock(queue_mtx);
                if(!guests.empty()){
                    guest = move(guests.front());
                    guests.pop();
                    found = true;
                }
            }

            if (found){
                seatGuest(move(guest));
            }
        }
    }

    void seatGuest(Guest&& guest){
        for (auto& table : tables){
            if (table.size >= guest.size){
                if (table.tryOccupy(guest.id)) {
                    {
                        lock_guard<mutex> lock(cout_mtx);
                        cout << "[Хостес] Гость " << guest.id << " (группа " << guest.size 
                             << ") занял стол " << table.id 
                             << " (вместимость " << table.size << ")" << endl;
                    }
                    
                    assignWaiter(table, guest.id);
                    return;
                }
            }
        }
        
        lock_guard<mutex> lock(cout_mtx);
        cout << "[Хостес] Нет подходящих столов для гостя " << guest.id 
             << " (группа " << guest.size << ")" << endl;
    }

    void assignWaiter(Table& table, int guestId){
        thread([this, &table, guestId](){
            bool is_served = false;
            
            while (is_run && !is_served){
                for(auto& waiter : waiters){
                    if (!waiter->busy){
                        is_served = waiter->takeOrder(guestId, table.id, kitchen);
                        if (is_served) {
                            table.assigned_waiter_id = waiter->id;
                            return;
                        }
                    }
                }
                
                if (!is_served) {
                    this_thread::sleep_for(milliseconds(500));
                }
            }
            
            if (!is_served) {
                lock_guard<mutex> lock(cout_mtx);
                cout << "[Хостес] Гость " << guestId << " так и не дождался официанта и ушёл!" << endl;
                table.free();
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
    vector<thread> waiterThreads;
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
        
        for (size_t i = 0; i < waiters_num; i++) {
            waiters.push_back(make_unique<Waiter>(waiter_id++, this));
        }
        
        host = make_unique<Hostes>(tables, waiters, guests, kitchen);
        
        kitchenThread = thread(&Kitchen::cook, &kitchen);
        hostThread = thread(&Hostes::hostCycle, host.get());
        
        for (auto& waiter : waiters) {
            waiterThreads.emplace_back(&Waiter::workCycle, waiter.get(), ref(kitchen));
        }
        
        guestsThread = thread(&Restoran::generateGuest, this);
    }

    ~Restoran(){
        stop();
        
        if(kitchenThread.joinable()) kitchenThread.join();
        if(hostThread.joinable()) hostThread.join();
        if(guestsThread.joinable()) guestsThread.join();
        
        for (auto& thread : waiterThreads) {
            if (thread.joinable()) thread.join();
        }
    }
    
    Restoran(const Restoran&) = delete;
    Restoran& operator=(const Restoran&) = delete;
    
    void stop(){
        is_run = false;
        kitchen.stop();
        if (host) host->stop();
        
        for (auto& waiter : waiters) {
            waiter->stop();
        }
        
        this_thread::sleep_for(milliseconds(500));
    }

    void generateGuest(){
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<int> rand_time(800, 2500);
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
            
            lock_guard<mutex> lock(cout_mtx);
            cout << "[Ресторан] Гость " << guest_id << " прибыл (группа из " 
                 << group_size << " человек)" << endl;
        }
    }

    Table* findTableById(int tableId) {
        for (auto& table : tables) {
            if (table.id == tableId) {
                return &table;
            }
        }
        return nullptr;
    }

    void printStatus(){
        lock_guard<mutex> lock(cout_mtx);
        cout << "\n=== Статус ресторана ===" << endl;
        cout << "Ожидающих гостей: " << guests.size() << endl;
        
        cout << "\nСтолы:" << endl;
        for (const auto& table : tables) {
            cout << "  Стол " << table.id << " (мест: " << table.size 
                 << "): " << (table.occupated ? "Занят" : "Свободен") 
                 << (table.guest_id != -1 ? " гостем " + to_string(table.guest_id) : "") 
                 << (table.assigned_waiter_id != -1 ? " (официант " + to_string(table.assigned_waiter_id) + ")" : "")
                 << endl;
        }
        
        cout << "\nОфицианты:" << endl;
        for (const auto& waiter : waiters) {
            auto tables_set = waiter->getAssignedTables();
            cout << "  Официант " << waiter->id << ": " 
                 << (waiter->busy ? "Занят" : "Свободен") 
                 << (waiter->current_table_id != -1 ? " у стола " + to_string(waiter->current_table_id) : "")
                 << (!tables_set.empty() ? " (столы: " : "");
            
            bool first = true;
            for (int table_id : tables_set) {
                if (!first) cout << ", ";
                cout << table_id;
                first = false;
            }
            if (!tables_set.empty()) cout << ")";
            cout << endl;
        }
        
        cout << "\n=== Конец статуса ===\n" << endl;
    }
};

// Реализации методов Waiter, которые требуют Restoran
bool Waiter::takeOrder(int guestId, int tableId, Kitchen& kitchen){
    bool expected = false;
    if (!busy.compare_exchange_strong(expected, true)){
        return false;
    }
    
    current_table_id = tableId;
    
    auto order = make_shared<Order>(guestId, tableId);
    order->waiter_id = this->id;
    
    {
        lock_guard<mutex> lock(cout_mtx);
        cout << "[Официант " << id << "] Принял заказ у стола " << tableId 
             << " от гостя " << guestId << endl;
    }
    
    // Добавляем стол в список обслуживаемых
    {
        lock_guard<mutex> lock(tables_mtx);
        assigned_tables.insert(tableId);
    }
    
    kitchen.addOrder(guestId, tableId, order);
    
    {
        lock_guard<mutex> lock(orders_mtx);
        pending_orders.push(order);
    }
    cv_new_order.notify_one();
    
    busy = false;
    current_table_id = -1;
    return true;
}

void Waiter::deliverOrder(shared_ptr<Order> order){
    busy = true;
    current_table_id = order->tableId;
    
    this_thread::sleep_for(milliseconds(500));
    
    {
        lock_guard<mutex> lock(cout_mtx);
        cout << "[Официант " << id << "] Доставил заказ гостю " << order->guestId 
             << " (стол " << order->tableId << ")" << endl;
    }
    
    this_thread::sleep_for(milliseconds(1500));
    
    {
        lock_guard<mutex> lock(cout_mtx);
        cout << "[Официант " << id << "] Гость " << order->guestId 
             << " освободил стол " << order->tableId << endl;
    }
    
    // ОСВОБОЖДАЕМ СТОЛ через ресторан
    if (restaurant) {
        Table* table = restaurant->findTableById(order->tableId);
        if (table) {
            table->free();
        }
    }
    
    // Убираем стол из списка обслуживаемых
    {
        lock_guard<mutex> lock(tables_mtx);
        assigned_tables.erase(order->tableId);
    }
    
    busy = false;
    current_table_id = -1;
}

void Waiter::workCycle(Kitchen& kitchen){
    while(is_run){
        // 1. Проверяем свои принятые заказы
        shared_ptr<Order> order_to_deliver = nullptr;
        
        {
            lock_guard<mutex> lock(orders_mtx);
            if (!pending_orders.empty()) {
                auto& order = pending_orders.front();
                if (order->is_ready && !order->is_delivered) {
                    order_to_deliver = order;
                    pending_orders.pop();
                }
            }
        }
        
        if (order_to_deliver) {
            if (kitchen.markOrderDelivered(order_to_deliver->tableId)) {
                deliverOrder(order_to_deliver);
            }
            continue;
        }
        
        // 2. Проверяем готовность заказов для СВОИХ столов
        set<int> my_tables;
        {
            lock_guard<mutex> lock(tables_mtx);
            my_tables = assigned_tables;
        }
        
        if (!my_tables.empty() && !busy) {
            auto ready_orders = kitchen.getReadyOrdersForTables(my_tables);
            if (!ready_orders.empty()) {
                auto order = ready_orders.front();
                // Проверяем, что заказ назначен нам или никому
                if (order->waiter_id == -1 || order->waiter_id == this->id) {
                    if (kitchen.markOrderDelivered(order->tableId)) {
                        deliverOrder(order);
                        continue;
                    }
                }
            }
        }
        
        this_thread::sleep_for(milliseconds(100));
    }
}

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
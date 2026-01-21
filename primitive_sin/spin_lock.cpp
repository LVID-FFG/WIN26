#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>
#include <vector>

using namespace std;

// Самодельный спинлок на atomic_flag
class SpinLock {
    atomic_flag flag = ATOMIC_FLAG_INIT;
    
public:
    void lock() {
        while (flag.test_and_set(memory_order_acquire)) {
            // Ждём в активном цикле
        }
    }
    
    void unlock() {
        flag.clear(memory_order_release);
    }
};

void demo_spinlock() {
    cout << "\n=== SpinLock Demo ===" << endl;
    
    SpinLock spinlock;
    int counter = 0;
    
    auto worker = [&](int id) {
        for (int i = 0; i < 5; i++) {
            spinlock.lock();
            cout << "Поток " << id << " получил спинлок" << endl;
            
            int old = counter;
            this_thread::sleep_for(chrono::milliseconds(50));
            counter = old + 1;
            
            cout << "Поток " << id << " освобождает спинлок, counter = " 
                 << counter << endl;
            spinlock.unlock();
            
            this_thread::sleep_for(chrono::milliseconds(10));
        }
    };
    
    vector<thread> threads;
    for (int i = 0; i < 3; i++) {
        threads.emplace_back(worker, i);
    }
    
    for (auto& t : threads) t.join();
    cout << "Итоговый counter = " << counter << endl;
}
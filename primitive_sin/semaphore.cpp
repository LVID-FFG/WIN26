#include <iostream>
#include <thread>
#include <semaphore>
#include <chrono>
#include <vector>

using namespace std;

// Семафор ограничивает одновременный доступ к ресурсу
int main() {
    cout << "=== Semaphore Demo ===" << endl;
    
    counting_semaphore<10> sem(3); // Максимум 3 потока одновременно
    
    auto worker = [&](int id) {
        cout << "Поток " << id << " ждёт семафор..." << endl;
        sem.acquire();
        
        cout << "Поток " << id << " вошёл в критическую секцию" << endl;
        this_thread::sleep_for(chrono::milliseconds(500));
        
        cout << "Поток " << id << " освобождает семафор" << endl;
        sem.release();
    };
    
    vector<thread> threads;
    for (int i = 0; i < 6; i++) {
        threads.emplace_back(worker, i);
    }
    
    for (auto& t : threads) t.join();
}
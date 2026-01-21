#include <iostream>
#include <thread>
#include <barrier>
#include <chrono>
#include <vector>

using namespace std;

// Барьер заставляет потоки ждать друг друга
int main() {
    cout << "\n=== Barrier Demo ===" << endl;
    
    int thread_count = 4;
    barrier bar(thread_count, []() {
        cout << "Все потоки достигли барьера!" << endl;
    });
    
    auto worker = [&](int id) {
        cout << "Поток " << id << " начал работу" << endl;
        this_thread::sleep_for(chrono::milliseconds(100 * id));
        
        cout << "Поток " << id << " подошёл к барьеру" << endl;
        bar.arrive_and_wait();  // Ждём все потоки
        
        cout << "Поток " << id << " продолжает после барьера" << endl;
        this_thread::sleep_for(chrono::milliseconds(200));
        
        bar.arrive_and_wait();  // Второй барьер
        cout << "Поток " << id << " завершил работу" << endl;
    };
    
    vector<thread> threads;
    for (int i = 0; i < thread_count; i++) {
        threads.emplace_back(worker, i);
    }
    
    for (auto& t : threads) t.join();
}
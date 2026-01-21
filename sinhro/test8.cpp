#include <iostream>
#include <thread>
#include <vector>
#include <atomic>
#include <chrono>
#include <mutex>

class TaskManager {
private:
    std::vector<bool> tasks;
    std::atomic<int> currentIndex;  // атомарный индекс для потокобезопасности
    std::mutex coutMutex;           // для безопасного вывода
    
public:
    TaskManager(int taskCount) : tasks(taskCount, true), currentIndex(0) {}
    
    void processTask(int threadId) {
        while(true) {
            // Атомарно получаем и увеличиваем индекс
            int taskIndex = currentIndex.fetch_add(1);
            
            // Если задачи закончились - выходим
            if(taskIndex >= tasks.size()) {
                break;
            }
            
            // "Берем" задачу
            {
                std::lock_guard<std::mutex> lock(coutMutex);
                std::cout << "Thread " << threadId << " processing task " << taskIndex << std::endl;
            }
            
            // Меняем значение на false
            tasks[taskIndex] = false;
            
            // Симуляция работы
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            
            {
                std::lock_guard<std::mutex> lock(coutMutex);
                std::cout << "Thread " << threadId << " finished task " << taskIndex << std::endl;
            }
        }
    }
};

int main() {
    const int NUM_THREADS = 2;
    const int NUM_TASKS = 10;
    
    TaskManager manager(NUM_TASKS);
    std::vector<std::thread> threads;
    
    // Создаем и запускаем потоки
    for(int i = 0; i < NUM_THREADS; ++i) {
        threads.emplace_back([&manager, i]() {
            manager.processTask(i);
        });
    }
    
    // Ждем завершения всех потоков
    for(auto& t : threads) {
        t.join();
    }
    
    std::cout << "All tasks completed!" << std::endl;
    return 0;
}
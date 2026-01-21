#include <iostream>
#include <thread>
#include <future>
#include <chrono>

using namespace std;

int main() {
    // Создаем promise и связанный с ним future
    promise<int> prom;
    future<int> fut = prom.get_future();
    
    // Запускаем поток, который установит значение
    thread t([&prom]() {
        this_thread::sleep_for(chrono::seconds(2));
        prom.set_value(42);  // Устанавливаем значение
    });
    
    // В основном потоке ждем результат
    cout << "Ждем результат...\n";
    int result = fut.get();  // Блокируется до получения значения
    cout << "Получили: " << result << endl;
    
    t.join();
}
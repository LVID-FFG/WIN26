#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <chrono>
#include <random>
#include <atomic>

using namespace std;
using namespace chrono;

mutex mtx;
mutex orderMtx;

int totalRevenue = 0;
atomic<int> processedOrders(0);

struct Order {
    int id;
    int amount;
    bool processed;
    
    Order(int i, int a) : id(i), amount(a), processed(false) {}
};

int main() {
    // Создаем 20 заказов
    vector<Order> orders;
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> amountDist(100, 5000);
    
    cout << "=== ИНТЕРНЕТ-МАГАЗИН ===\n";
    cout << "Создано заказов:\n";
    int totalAmount = 0;
    
    for (int i = 1; i <= 20; i++) {
        int amount = amountDist(gen);
        orders.emplace_back(i, amount);
        totalAmount += amount;
        cout << "Заказ #" << i << ": " << amount << " руб.\n";
    }
    
    cout << "\nОжидаемая выручка: " << totalAmount << " руб.\n";
    cout << "Всего заказов: " << orders.size() << "\n\n";
    
    auto start = high_resolution_clock::now();
    
    // Создаем 3 кассира с лямбда-функциями
    vector<thread> cashiers;
    int numCashiers = 3;
    
    for (int cashierId = 1; cashierId <= numCashiers; cashierId++) {
        cashiers.emplace_back([cashierId, &orders]() {
            random_device rd;
            mt19937 gen(rd());
            uniform_int_distribution<int> processTime(50, 200);
            
            while (true) {
                Order* orderToProcess = nullptr;
                int orderIndex = -1;
                
                // Ищем необработанный заказ
                {
                    lock_guard<mutex> lock(orderMtx);
                    for (size_t i = 0; i < orders.size(); i++) {
                        if (!orders[i].processed) {
                            orderToProcess = &orders[i];
                            orderIndex = i;
                            orders[i].processed = true;
                            break;
                        }
                    }
                }
                
                if (!orderToProcess) break;
                
                // Имитация обработки
                this_thread::sleep_for(milliseconds(processTime(gen)));
                
                // Обновляем статистику
                {
                    lock_guard<mutex> lock(mtx);
                    totalRevenue += orderToProcess->amount;
                    processedOrders++;
                    
                    cout << "Кассир " << cashierId 
                         << " обработал заказ #" << orderToProcess->id
                         << " на сумму " << orderToProcess->amount << " руб.\n";
                    cout << "Текущая выручка: " << totalRevenue 
                         << ", обработано заказов: " << processedOrders << "\n\n";
                }
            }
        });
    }
    
    // Ждем завершения всех потоков
    for (auto& cashier : cashiers) {
        cashier.join();
    }
    
    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(stop - start);
    
    cout << "\n=== РЕЗУЛЬТАТЫ ===\n";
    cout << "Общая выручка: " << totalRevenue << " руб.\n";
    cout << "Обработано заказов: " << processedOrders << "\n";
    cout << "Общее время работы: " << duration.count() << " мс\n";
    cout << "Ожидаемая выручка была: " << totalAmount << " руб.\n";
    
    // Проверяем корректность
    int unprocessed = 0;
    int actualTotal = 0;
    for (const auto& order : orders) {
        if (!order.processed) unprocessed++;
        actualTotal += order.amount;
    }
    cout << "Необработанных заказов: " << unprocessed << "\n";
    cout << "Сумма всех заказов: " << actualTotal << " руб.\n";
    
    if (totalRevenue == actualTotal && processedOrders == 20 && unprocessed == 0) {
        cout << "\n✓ Все заказы корректно обработаны!\n";
    } else {
        cout << "\n✗ Обнаружена ошибка в обработке!\n";
    }
    
    return 0;
}
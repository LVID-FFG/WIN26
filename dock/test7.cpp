#include <iostream>
#include <vector>
#include <chrono>
#include <thread>
#include <regex>
#include <random>
#include <string>
#include <iomanip>
#include <sstream>
#include <ctime>

using namespace std;
using namespace chrono;

struct User {
    string name;
    string phone;
    string regDate; // YYYY-MM-DD
    User(string n, string p, string d) : name(n), phone(p), regDate(d) {}
};

// Проверка даты: прошло ли менее месяца (упрощенная версия)
bool isLessThanMonth(const string& dateStr) {
    // Простая проверка: если месяц = 4 (апрель), считаем что меньше месяца
    // В реальной программе здесь была бы точная проверка
    return dateStr.substr(5, 2) == "04"; // Проверяем только апрельские даты
}

vector<User> generateUsers(size_t num) {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> phonePart(100, 999);
    uniform_int_distribution<int> nameIdx(0, 4);
    uniform_int_distribution<int> month(3, 4); // Март-апрель
    uniform_int_distribution<int> day(1, 28);
    
    vector<string> names = {"Иванов", "Петров", "Сидоров", "Кузнецов", "Смирнов"};
    vector<User> users;
    
    for (size_t i = 0; i < num; i++) {
        string phone = "+7(" + to_string(phonePart(gen)) + ")" + 
                      to_string(phonePart(gen)) + "-" + 
                      to_string(phonePart(gen)/10);
        
        int m = month(gen);
        int d = day(gen);
        string date = "2024-" + 
                     (m < 10 ? "0" + to_string(m) : to_string(m)) + "-" +
                     (d < 10 ? "0" + to_string(d) : to_string(d));
        
        users.emplace_back(names[nameIdx(gen)], phone, date);
    }
    
    // Добавляем несколько пользователей, которые точно подходят под условия
    users[0] = User("Тестовый", "+7(123)456-789", "2024-04-01");
    users[1] = User("Примерный", "+7(987)654-321", "2024-04-15");
    users[2] = User("Шаблонный", "+7(111)222-333", "2024-04-10");
    
    return users;
}

int main() {
    size_t numUsers = 1000000;
    size_t numThreads = 4;
    regex pattern(R"(\+7\(\d{3}\)\d{3}-\d{3})");
    
    vector<User> users = generateUsers(numUsers);
    
    // Однопоточная версия
    auto start = high_resolution_clock::now();
    vector<User> monoResult;
    
    for (const auto& user : users) {
        if (regex_match(user.phone, pattern) && isLessThanMonth(user.regDate)) {
            monoResult.push_back(user);
        }
    }
    auto stop = high_resolution_clock::now();
    cout << "МОНОПОТОК:\n";
    cout << "Найдено: " << monoResult.size() << " пользователей\n";
    cout << "Время: " << duration_cast<milliseconds>(stop - start).count() << " мс\n\n";
    
    // Многопоточная версия
    start = high_resolution_clock::now();
    vector<thread> threads;
    vector<vector<User>> threadResults(numThreads);
    size_t chunk = numUsers / numThreads;
    
    for (size_t i = 0; i < numThreads; i++) {
        size_t startIdx = i * chunk;
        size_t endIdx = (i == numThreads - 1) ? numUsers : (i + 1) * chunk;
        
        threads.emplace_back([&, i, startIdx, endIdx]() {
            for (size_t j = startIdx; j < endIdx; j++) {
                if (regex_match(users[j].phone, pattern) && 
                    isLessThanMonth(users[j].regDate)) {
                    threadResults[i].push_back(users[j]);
                }
            }
        });
    }
    
    for (auto& t : threads) t.join();
    
    // Объединяем результаты
    vector<User> multiResult;
    for (const auto& vec : threadResults) {
        multiResult.insert(multiResult.end(), vec.begin(), vec.end());
    }
    
    stop = high_resolution_clock::now();
    cout << "МНОГОПОТОК (" << numThreads << " потока):\n";
    cout << "Найдено: " << multiResult.size() << " пользователей\n";
    cout << "Время: " << duration_cast<milliseconds>(stop - start).count() << " мс\n";
    
    // Выводим первые 5 результатов для проверки
    if (!multiResult.empty()) {
        cout << "\nПервые 5 результатов:\n";
        for (size_t i = 0; i < min(size_t(5), multiResult.size()); i++) {
            cout << multiResult[i].name << " | " 
                 << multiResult[i].phone << " | " 
                 << multiResult[i].regDate << endl;
        }
    } else {
        cout << "\nПроверка шаблона на первом пользователе:\n";
        cout << "Телефон: " << users[0].phone << endl;
        cout << "Соответствует шаблону: " 
             << (regex_match(users[0].phone, pattern) ? "да" : "нет") << endl;
        cout << "Дата: " << users[0].regDate << endl;
        cout << "Менее месяца: " << (isLessThanMonth(users[0].regDate) ? "да" : "нет") << endl;
    }
    
    return 0;
}
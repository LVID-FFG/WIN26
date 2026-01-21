#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Простой логер
class Logger {
    static vector<string> logs;
    
public:
    static void log(const string& message) {
        logs.push_back(message);
    }
    
    static void printAll() {
        cout << "\n=== ЛОГ ПРОГРАММЫ ===" << endl;
        for (const auto& msg : logs) {
            cout << msg << endl;
        }
    }
};

vector<string> Logger::logs;

// Базовый класс
class Transport {
public:
    string name;
    Transport(string n = "Транспорт") : name(n) {
        Logger::log("Создан объект Transport: " + name);
    }
    
    virtual ~Transport() {
        Logger::log("Удален объект Transport: " + name);
    }
    
    virtual void show() {
        cout << "Транспорт: " << name << endl;
    }
};

// Класс-потомок
class Car : public Transport {
    int speed;
public:
    Car(string n = "Машина", int s = 0) : Transport(n), speed(s) {
        Logger::log("Создан объект Car: " + name + ", скорость: " + to_string(speed));
    }
    
    ~Car() {
        Logger::log("Удален объект Car: " + name);
    }
    
    void show() override {
        cout << "Автомобиль: " << name << ", скорость: " << speed << endl;
    }
    
    operator int() const {
        Logger::log("Приведение Car к int (скорость): " + to_string(speed));
        return speed;
    }
};

// Класс Гонка
class Race {
    Car* cars;
    int count;
    int capacity;
    
public:
    Race() : cars(nullptr), count(0), capacity(0) {
        Logger::log("Создан объект Race");
    }
    
    ~Race() {
        delete[] cars;
        Logger::log("Удален объект Race");
    }
    
    void put(Car car) {
        Logger::log("Race.put() вызван для автомобиля: " + string(car.Transport::name));
        
        if (count == capacity) {
            int oldCapacity = capacity;
            capacity = capacity == 0 ? 2 : capacity * 2;
            Car* temp = new Car[capacity];
            for (int i = 0; i < count; i++) temp[i] = cars[i];
            delete[] cars;
            cars = temp;
            Logger::log("Увеличился capacity Race: " + to_string(oldCapacity) + " -> " + to_string(capacity));
        }
        cars[count++] = car;
    }
    
    void put(string name, int speed) {
        Logger::log("Race.put() перегруженный: " + name + ", " + to_string(speed));
        put(Car(name, speed));
    }
    
    Car get(int index) {
        Logger::log("Race.get() вызван для индекса: " + to_string(index));
        if (index < 0 || index >= count) return Car();
        return cars[index];
    }
    
    int size() {
        Logger::log("Race.size() вызван, результат: " + to_string(count));
        return count;
    }
};

// Перегрузка функции для демонстрации
void printInfo(Car car) {
    Logger::log("printInfo(Car) вызван");
    car.show();
}

void printInfo(int speed) {
    Logger::log("printInfo(int) вызван, скорость: " + to_string(speed));
    cout << "Скорость: " << speed << " км/ч" << endl;
}

int main() {
    Logger::log("=== Начало программы ===");
    
    Race race;
    
    // Добавление автомобилей
    race.put("Ferrari", 300);
    race.put("Porsche", 280);
    race.put("Lada", 120);
    
    // Демонстрация методов
    cout << "Всего автомобилей: " << race.size() << endl;
    
    // Получение и вывод
    for (int i = 0; i < race.size(); i++) {
        Car car = race.get(i);
        car.show();
        
        // Приведение типа Car к int
        int speed = (int)car;
        printInfo(speed);
    }
    
    // Перегрузка функции
    Car testCar("Test", 200);
    printInfo(testCar);
    printInfo(250);
    
    // Вывод всех логов
    Logger::printAll();
    
    Logger::log("=== Конец программы ===");
    return 0;
}
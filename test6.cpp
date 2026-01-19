#include <iostream>
#include <string>
#include <vector>

// Простой логер
class Logger {
    static std::vector<std::string> logs;
    
public:
    static void log(const std::string& message) {
        logs.push_back(message);
    }
    
    static void printAll() {
        std::cout << "\n=== ЛОГ ПРОГРАММЫ ===" << std::endl;
        for (const auto& msg : logs) {
            std::cout << msg << std::endl;
        }
    }
};

std::vector<std::string> Logger::logs;

// Базовый класс
class Transport {
public:
    std::string name;
    Transport(std::string n = "Транспорт") : name(n) {
        Logger::log("Создан объект Transport: " + name);
    }
    
    virtual ~Transport() {
        Logger::log("Удален объект Transport: " + name);
    }
    
    virtual void show() {
        std::cout << "Транспорт: " << name << std::endl;
    }
};

// Класс-потомок
class Car : public Transport {
    int speed;
public:
    Car(std::string n = "Машина", int s = 0) : Transport(n), speed(s) {
        Logger::log("Создан объект Car: " + name + ", скорость: " + std::to_string(speed));
    }
    
    ~Car() {
        Logger::log("Удален объект Car: " + name);
    }
    
    void show() override {
        std::cout << "Автомобиль: " << name << ", скорость: " << speed << std::endl;
    }
    
    operator int() const {
        Logger::log("Приведение Car к int (скорость): " + std::to_string(speed));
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
        Logger::log("Race.put() вызван для автомобиля: " + std::string(car.Transport::name));
        
        if (count == capacity) {
            int oldCapacity = capacity;
            capacity = capacity == 0 ? 2 : capacity * 2;
            Car* temp = new Car[capacity];
            for (int i = 0; i < count; i++) temp[i] = cars[i];
            delete[] cars;
            cars = temp;
            Logger::log("Увеличился capacity Race: " + std::to_string(oldCapacity) + " -> " + std::to_string(capacity));
        }
        cars[count++] = car;
    }
    
    void put(std::string name, int speed) {
        Logger::log("Race.put() перегруженный: " + name + ", " + std::to_string(speed));
        put(Car(name, speed));
    }
    
    Car get(int index) {
        Logger::log("Race.get() вызван для индекса: " + std::to_string(index));
        if (index < 0 || index >= count) return Car();
        return cars[index];
    }
    
    int size() {
        Logger::log("Race.size() вызван, результат: " + std::to_string(count));
        return count;
    }
};

// Перегрузка функции для демонстрации
void printInfo(Car car) {
    Logger::log("printInfo(Car) вызван");
    car.show();
}

void printInfo(int speed) {
    Logger::log("printInfo(int) вызван, скорость: " + std::to_string(speed));
    std::cout << "Скорость: " << speed << " км/ч" << std::endl;
}

int main() {
    Logger::log("=== Начало программы ===");
    
    Race race;
    
    // Добавление автомобилей
    race.put("Ferrari", 300);
    race.put("Porsche", 280);
    race.put("Lada", 120);
    
    // Демонстрация методов
    std::cout << "Всего автомобилей: " << race.size() << std::endl;
    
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
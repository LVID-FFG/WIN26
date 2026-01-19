#include <iostream>
#include <string>

// Сложные подсистемы
class Subsystem1 {
public:
    std::string operation1() const {
        return "Подсистема 1: Готов!\n";
    }
    std::string operationN() const {
        return "Подсистема 1: Вперед!\n";
    }
};

class Subsystem2 {
public:
    std::string operation1() const {
        return "Подсистема 2: Запуск!\n";
    }
    std::string operationZ() const {
        return "Подсистема 2: Стоп!\n";
    }
};

// Фасад
class Facade {
protected:
    Subsystem1* subsystem1;
    Subsystem2* subsystem2;
public:
    Facade() : subsystem1(new Subsystem1()), subsystem2(new Subsystem2()) {}
    ~Facade() {
        delete subsystem1;
        delete subsystem2;
    }
    
    std::string operation() const {
        std::string result = "Фасад инициализирует подсистемы:\n";
        result += subsystem1->operation1();
        result += subsystem2->operation1();
        result += "Фасад выполняет действия:\n";
        result += subsystem1->operationN();
        result += subsystem2->operationZ();
        return result;
    }
};

int main() {
    Facade* facade = new Facade();
    std::cout << facade->operation();
    delete facade;
    return 0;
}
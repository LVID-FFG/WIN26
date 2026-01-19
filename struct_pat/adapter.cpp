#include <iostream>
#include <string>
#include <algorithm>
// Целевой интерфейс (тот, что ожидает клиент)
class Target {
public:
    virtual ~Target() = default;
    virtual std::string request() const {
        return "Target: standart oil!";
    }
};

// Адаптируемый класс (старый интерфейс)
class Adaptee {
public:
    std::string specificRequest() const {
        return "!lio tradnats";
    }
};

// Адаптер (преобразует Adaptee в Target)
class Adapter : public Target {
private:
    Adaptee* adaptee;
public:
    Adapter(Adaptee* a) : adaptee(a) {}
    std::string request() const override {
        std::string text = adaptee->specificRequest();
        std::reverse(text.begin(), text.end()); // Адаптация
        return "Adapter: " + text;
    }
};

int main() {
    Target* target = new Target();
    std::cout << target->request() << "\n";
    
    Adaptee* adaptee = new Adaptee();
    Target* adapter = new Adapter(adaptee);
    std::cout << adapter->request() << "\n";
    
    delete target;
    delete adaptee;
    delete adapter;
    return 0;
}
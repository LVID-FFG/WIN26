#include <iostream>
#include <string>

// Базовый компонент
class Component {
public:
    virtual ~Component() = default;
    virtual std::string operation() const = 0;
};

// Конкретный компонент
class ConcreteComponent : public Component {
public:
    std::string operation() const override {
        return "ConcreteComponent";
    }
};

// Базовый декоратор
class Decorator : public Component {
protected:
    Component* component;
public:
    Decorator(Component* c) : component(c) {}
    std::string operation() const override {
        return component->operation();
    }
};

// Конкретные декораторы
class ConcreteDecoratorA : public Decorator {
public:
    ConcreteDecoratorA(Component* c) : Decorator(c) {}
    std::string operation() const override {
        return "DecoratorA(" + Decorator::operation() + ")";
    }
};

class ConcreteDecoratorB : public Decorator {
public:
    ConcreteDecoratorB(Component* c) : Decorator(c) {}
    std::string operation() const override {
        return "DecoratorB(" + Decorator::operation() + ")";
    }
};

int main() {
    Component* simple = new ConcreteComponent();
    std::cout << "Простой: " << simple->operation() << "\n";
    
    Component* decorator1 = new ConcreteDecoratorA(simple);
    Component* decorator2 = new ConcreteDecoratorB(decorator1);
    std::cout << "Декорированный: " << decorator2->operation() << "\n";
    
    delete simple;
    delete decorator1;
    delete decorator2;
    return 0;
}
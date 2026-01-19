#include <iostream>
#include <string>

// Реализация (мост)
class Implementation {
public:
    virtual ~Implementation() = default;
    virtual std::string operationImpl() const = 0;
};

class ConcreteImplementationA : public Implementation {
public:
    std::string operationImpl() const override {
        return "ConcreteImplementationA";
    }
};

class ConcreteImplementationB : public Implementation {
public:
    std::string operationImpl() const override {
        return "ConcreteImplementationB";
    }
};

// Абстракция
class Abstraction {
protected:
    Implementation* implementation;
public:
    Abstraction(Implementation* impl) : implementation(impl) {}
    virtual ~Abstraction() = default;
    virtual std::string operation() const {
        return "Абстракция: " + implementation->operationImpl();
    }
};

// Расширенная абстракция
class ExtendedAbstraction : public Abstraction {
public:
    ExtendedAbstraction(Implementation* impl) : Abstraction(impl) {}
    std::string operation() const override {
        return "Расширенная абстракция: " + implementation->operationImpl();
    }
};

int main() {
    Implementation* implA = new ConcreteImplementationA();
    Abstraction* abstraction1 = new Abstraction(implA);
    std::cout << abstraction1->operation() << "\n";
    
    Implementation* implB = new ConcreteImplementationB();
    Abstraction* abstraction2 = new ExtendedAbstraction(implB);
    std::cout << abstraction2->operation() << "\n";
    
    delete implA;
    delete implB;
    delete abstraction1;
    delete abstraction2;
    return 0;
}
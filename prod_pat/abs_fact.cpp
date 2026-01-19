#include <iostream>

// Абстрактные продукты
class AbstractProductA {
public:
    virtual void useA() = 0;
    virtual ~AbstractProductA() {}
};

class AbstractProductB {
public:
    virtual void useB() = 0;
    virtual ~AbstractProductB() {}
};

// Конкретные продукты
class ProductA1 : public AbstractProductA {
public:
    void useA() override { std::cout << "Product A1 used\n"; }
};

class ProductB1 : public AbstractProductB {
public:
    void useB() override { std::cout << "Product B1 used\n"; }
};

class ProductA2 : public AbstractProductA {
public:
    void useA() override { std::cout << "Product A2 used\n"; }
};

class ProductB2 : public AbstractProductB {
public:
    void useB() override { std::cout << "Product B2 used\n"; }
};

// Абстрактная фабрика
class AbstractFactory {
public:
    virtual AbstractProductA* createProductA() = 0;
    virtual AbstractProductB* createProductB() = 0;
    virtual ~AbstractFactory() {}
};

// Конкретные фабрики
class ConcreteFactory1 : public AbstractFactory {
public:
    AbstractProductA* createProductA() override { return new ProductA1(); }
    AbstractProductB* createProductB() override { return new ProductB1(); }
};

class ConcreteFactory2 : public AbstractFactory {
public:
    AbstractProductA* createProductA() override { return new ProductA2(); }
    AbstractProductB* createProductB() override { return new ProductB2(); }
};

int main() {
    AbstractFactory* factory = new ConcreteFactory2();
    AbstractProductA* productA = factory->createProductA();
    AbstractProductB* productB = factory->createProductB();
    
    productA->useA();
    productB->useB();
    
    delete productA;
    delete productB;
    delete factory;
    return 0;
}
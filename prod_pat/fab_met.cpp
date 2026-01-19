#include <iostream>

// Продукты
class Product {
public:
    virtual void use() = 0;
    virtual ~Product() {}
};

class ConcreteProductA : public Product {
public:
    void use() override { std::cout << "Product A used\n"; }
};

class ConcreteProductB : public Product {
public:
    void use() override { std::cout << "Product B used\n"; }
};

// Создатель
class Creator {
public:
    virtual Product* createProduct() = 0;
    virtual ~Creator() {}
};

class ConcreteCreatorA : public Creator {
public:
    Product* createProduct() override { return new ConcreteProductA(); }
};

class ConcreteCreatorB : public Creator {
public:
    Product* createProduct() override { return new ConcreteProductB(); }
};

int main() {
    Creator* creator = new ConcreteCreatorA();
    Product* product = creator->createProduct();
    product->use();
    
    delete product;
    delete creator;
    return 0;
}
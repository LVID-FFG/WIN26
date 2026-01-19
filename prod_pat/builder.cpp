#include <iostream>
#include <string>

// Продукт
class Pizza {
public:
    std::string dough, sauce, topping;
    void show() const {
        std::cout << "Pizza with " << dough << " dough, "<< sauce << " sauce, " << topping << " topping\n";
    }
};

// Строитель
class PizzaBuilder {
protected:
    Pizza* pizza;
public:
    PizzaBuilder() : pizza(new Pizza()) {}
    virtual ~PizzaBuilder() {}
    
    virtual void buildDough() = 0;
    virtual void buildSauce() = 0;
    virtual void buildTopping() = 0;
    
    Pizza* getPizza() { 
        Pizza* result = pizza;
        pizza = new Pizza(); // готовимся к следующей пицце
        return result;
    }
};

// Конкретные строители
class MargheritaBuilder : public PizzaBuilder {
public:
    void buildDough() override { pizza->dough = "thin"; }
    void buildSauce() override { pizza->sauce = "tomato"; }
    void buildTopping() override { pizza->topping = "mozzarella"; }
};

class PepperoniBuilder : public PizzaBuilder {
public:
    void buildDough() override { pizza->dough = "thick"; }
    void buildSauce() override { pizza->sauce = "tomato"; }
    void buildTopping() override { pizza->topping = "pepperoni"; }
};

// Директор
class Cook {
public:
    Pizza* makePizza(PizzaBuilder& builder) {
        builder.buildDough();
        builder.buildSauce();
        builder.buildTopping();
        return builder.getPizza();
    }
};

int main() {
    Cook cook;
    MargheritaBuilder margheritaBuilder;
    PepperoniBuilder pepperoniBuilder;
    
    Pizza* margherita = cook.makePizza(margheritaBuilder);
    Pizza* pepperoni = cook.makePizza(pepperoniBuilder);
    
    margherita->show();
    pepperoni->show();
    
    delete margherita;
    delete pepperoni;
    return 0;
}
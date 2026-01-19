#include <iostream>
#include <string>

// 1. Базовый интерфейс компонента
class Coffee {
public:
    virtual ~Coffee() = default;
    virtual std::string getDescription() const = 0;
    virtual double getCost() const = 0;
};

// 2. Конкретный компонент
class SimpleCoffee : public Coffee {
public:
    std::string getDescription() const override {
        return "Простой кофе";
    }
    
    double getCost() const override {
        return 100.0;  // базовая цена
    }
};

// 3. Базовый декоратор (обёртка)
class CoffeeDecorator : public Coffee {
protected:
    Coffee* coffee;  // Ссылка на оборачиваемый объект
public:
    CoffeeDecorator(Coffee* c) : coffee(c) {}
    
    std::string getDescription() const override {
        return coffee->getDescription();  // делегируем
    }
    
    double getCost() const override {
        return coffee->getCost();  // делегируем
    }
    
    virtual ~CoffeeDecorator() {
        delete coffee;  // Удаляем обёрнутый объект
    }
};

// 4. Конкретные декораторы (добавляют функциональность)
class MilkDecorator : public CoffeeDecorator {
public:
    MilkDecorator(Coffee* c) : CoffeeDecorator(c) {}
    
    std::string getDescription() const override {
        return coffee->getDescription() + ", молоко";  // добавляем к описанию
    }
    
    double getCost() const override {
        return coffee->getCost() + 30.0;  // добавляем к стоимости
    }
};

class SugarDecorator : public CoffeeDecorator {
public:
    SugarDecorator(Coffee* c) : CoffeeDecorator(c) {}
    
    std::string getDescription() const override {
        return coffee->getDescription() + ", сахар";
    }
    
    double getCost() const override {
        return coffee->getCost() + 10.0;
    }
};

class WhippedCreamDecorator : public CoffeeDecorator {
public:
    WhippedCreamDecorator(Coffee* c) : CoffeeDecorator(c) {}
    
    std::string getDescription() const override {
        return coffee->getDescription() + ", взбитые сливки";
    }
    
    double getCost() const override {
        return coffee->getCost() + 50.0;
    }
};

class ChocolateDecorator : public CoffeeDecorator {
public:
    ChocolateDecorator(Coffee* c) : CoffeeDecorator(c) {}
    
    std::string getDescription() const override {
        return coffee->getDescription() + ", шоколад";
    }
    
    double getCost() const override {
        return coffee->getCost() + 40.0;
    }
};

// 5. Использование
void printCoffee(const Coffee* coffee) {
    std::cout << "Напиток: " << coffee->getDescription() 
              << "\nЦена: " << coffee->getCost() << " руб.\n\n";
}

int main() {
    std::cout << "=== Примеры различных комбинаций ===\n\n";
    
    // 1. Простой кофе
    std::cout << "1. Простой кофе:\n";
    Coffee* coffee1 = new SimpleCoffee();
    printCoffee(coffee1);
    delete coffee1;
    
    // 2. Кофе с молоком и сахаром
    std::cout << "2. Кофе с молоком и сахаром:\n";
    Coffee* coffee2 = new SugarDecorator(
                        new MilkDecorator(
                            new SimpleCoffee()));
    printCoffee(coffee2);
    delete coffee2;  // Удалит всю цепочку декораторов!
    
    // 3. Кофе со всеми добавками
    std::cout << "3. Кофе 'Мега-Делюкс':\n";
    Coffee* coffee3 = new ChocolateDecorator(
                        new WhippedCreamDecorator(
                            new SugarDecorator(
                                new MilkDecorator(
                                    new SimpleCoffee()))));
    printCoffee(coffee3);
    delete coffee3;
    
    // 4. Кофе только со сливками
    std::cout << "4. Кофе со взбитыми сливками:\n";
    Coffee* coffee4 = new WhippedCreamDecorator(
                        new SimpleCoffee());
    printCoffee(coffee4);
    delete coffee4;
    
    return 0;
}
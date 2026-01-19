#include <iostream>
#include <string>

// Прототип
class Prototype {
public:
    virtual Prototype* clone() const = 0;
    virtual void print() const = 0;
    virtual ~Prototype() {}
};

// Конкретный прототип
class ConcretePrototypeА : public Prototype {
private:
    std::string data;
public:
    ConcretePrototypeА(std::string d) : data(d) {}
    
    Prototype* clone() const override {
        return new ConcretePrototypeА(*this);
    }
    
    void print() const override {
        std::cout << "Prototype data: " << data << "\n";
    }
    
    void setData(std::string d) { data = d; }
};

class ConcretePrototypeB : public Prototype {
private:
    std::string data;
    int near;
public:
    ConcretePrototypeB(std::string d) : data(d), near(404) {}
    
    Prototype* clone() const override {
        return new ConcretePrototypeB(*this);
    }
    
    void print() const override {
        std::cout << "Prototype data: " << data << " " << near << "\n";
    }
    
    void setData(std::string d) { data = d; }
};

int main() {
    ConcretePrototypeА original1("Original Data");
    ConcretePrototypeB original2("Original Data");
    Prototype* clone1 = original1.clone();
    Prototype* clone2 = original2.clone();
    
    clone1->print();
    clone2->print();
    
    // Можно изменить клон независимо
    static_cast<ConcretePrototypeА*>(clone1)->setData("Modified Data");
    clone1->print(); // Изменился
    clone2->print(); // Остался прежним
    
    delete clone1;
    delete clone2;
    return 0;
}
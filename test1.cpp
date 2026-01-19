#include <iostream>
#include <string>

using namespace std;

class Base {
public:
    void normal() { cout << "Base normal" << endl; }      // Раннее связывание
    virtual void virt() { cout << "Base virtual" << endl; } // Позднее связывание
};

class Derived : public Base {
public:
    void normal() { cout << "Derived normal" << endl; }   // Скрытие (не вирт.)
    void virt() override { cout << "Derived virtual" << endl; }
};

int main() {
    Derived d;
    Base* b = &d;
    
    b->normal();  // "Base normal"   ← РАННЕЕ: тип указателя Base
    b->virt();    // "Derived virtual" ← ПОЗДНЕЕ: реальный тип Derived
}
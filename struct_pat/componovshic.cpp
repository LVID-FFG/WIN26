#include <iostream>
#include <vector>
#include <string>

// Компонент
class Component {
protected:
    std::string name;
public:
    Component(const std::string& n) : name(n) {}
    virtual ~Component() = default;
    virtual void add(Component* c) {}
    virtual void remove(Component* c) {}
    virtual void display(int depth = 0) const = 0;
};

// Лист (конечный элемент)
class Leaf : public Component {
public:
    Leaf(const std::string& n) : Component(n) {}
    void display(int depth = 0) const override {
        std::cout << std::string(depth, '-') << name << "\n";
    }
};

// Композит (группа)
class Composite : public Component {
private:
    std::vector<Component*> children;
public:
    Composite(const std::string& n) : Component(n) {}
    
    void add(Component* c) override {
        children.push_back(c);
    }
    
    void display(int depth = 0) const override {
        std::cout << std::string(depth, '-') << name << "\n";
        for (Component* child : children) {
            child->display(depth + 2);
        }
    }
};

int main() {
    Component* leaf1 = new Leaf("Лист 1");
    Component* leaf2 = new Leaf("Лист 2");
    Component* leaf3 = new Leaf("Лист 3");
    
    Composite* composite1 = new Composite("Группа 1");
    composite1->add(leaf1);
    composite1->add(leaf2);
    
    Composite* composite2 = new Composite("Группа 2");
    composite2->add(leaf3);
    
    Composite* root = new Composite("Корень");
    root->add(composite1);
    root->add(composite2);
    
    root->display();
    
    delete leaf1;
    delete leaf2;
    delete leaf3;
    delete composite1;
    delete composite2;
    delete root;
    return 0;
}
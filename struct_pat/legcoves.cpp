#include <iostream>
#include <string>
#include <unordered_map>

// Легковес (разделяемый)
class Flyweight {
private:
    std::string sharedState;
public:
    Flyweight(const std::string& state) : sharedState(state) {}
    void operation(const std::string& uniqueState) const {
        std::cout << "Flyweight: Общее(" << sharedState << ") + Уникальное(" << uniqueState << ")\n";
    }
};

// Фабрика легковесов
class FlyweightFactory {
private:
    std::unordered_map<std::string, Flyweight*> flyweights;
public:
    Flyweight* getFlyweight(const std::string& key) {
        if (flyweights.find(key) == flyweights.end()) {
            flyweights[key] = new Flyweight(key);
            std::cout << "Создан новый легковес: " << key << "\n";
        }
        return flyweights[key];
    }
    
    ~FlyweightFactory() {
        for (auto& pair : flyweights) {
            delete pair.second;
        }
    }
};

int main() {
    FlyweightFactory factory;
    
    Flyweight* f1 = factory.getFlyweight("A");
    f1->operation("Состояние 1");
    
    Flyweight* f2 = factory.getFlyweight("A");
    f2->operation("Состояние 2");
    
    Flyweight* f3 = factory.getFlyweight("B");
    f3->operation("Состояние 3");
    
    std::cout << "Всего легковесов: 2 (A и B), хотя использовали 3 раза\n";
    return 0;
}
#include <iostream>
#include <string>

class Singleton {
private:
    static Singleton* instance;
    std::string data;
    
    // Приватный конструктор
    Singleton(std::string d) : data(d) {}
    
public:
    // Удаляем копирование
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
    
    static Singleton* getInstance(std::string d = "Default Data") {
        if (!instance) {
            instance = new Singleton(d);
        }
        return instance;
    }
    
    void printData() const {
        std::cout << "Singleton data: " << data << "\n";
    }
    
    void setData(std::string d) {
        data = d;
    }
};

// Инициализация статического члена
Singleton* Singleton::instance = nullptr;

int main() {
    Singleton* s1 = Singleton::getInstance("First Call");
    s1->printData();
    
    Singleton* s2 = Singleton::getInstance("Second Call");
    s2->printData(); // Выведет "First Call" - второй вызов игнорируется

    // Проверка, что это один и тот же объект
    s1->setData("Modified Data");
    s2->printData(); // Выведет "Modified Data"
    
    // Не забыть очистить память (в реальных программах лучше использовать умные указатели)
    // delete s1; // Обычно не удаляем, живет до конца программы
    
    return 0;
}
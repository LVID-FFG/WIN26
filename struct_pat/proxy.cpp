#include <iostream>
#include <string>

// Интерфейс
class Subject {
public:
    virtual ~Subject() = default;
    virtual void request() const = 0;
};

// Реальный объект
class RealSubject : public Subject {
public:
    void request() const override {
        std::cout << "RealSubject: Обработка запроса\n";
    }
};

// Заместитель
class Proxy : public Subject {
private:
    RealSubject* realSubject;
    bool checkAccess() const {
        std::cout << "Proxy: Проверка доступа\n";
        return true;
    }
    void logAccess() const {
        std::cout << "Proxy: Логирование запроса\n";
    }
public:
    Proxy() : realSubject(new RealSubject()) {}
    ~Proxy() { delete realSubject; }
    
    void request() const override {
        if (checkAccess()) {
            realSubject->request();
            logAccess();
        }
    }
};

int main() {
    std::cout << "Клиент: Выполнение через реальный объект\n";
    RealSubject* real = new RealSubject();
    real->request();
    
    std::cout << "\nКлиент: Выполнение через заместителя\n";
    Proxy* proxy = new Proxy();
    proxy->request();
    
    delete real;
    delete proxy;
    return 0;
}
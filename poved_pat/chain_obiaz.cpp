#include <iostream>
#include <string>

// Базовый обработчик
class Handler {
protected:
    Handler* next;
public:
    Handler() : next(nullptr) {}
    virtual ~Handler() = default;
    
    void setNext(Handler* h) { next = h; }
    
    virtual void handle(const std::string& request) {
        if (next) {
            next->handle(request);
        }
    }
};

// Конкретные обработчики
class AuthenticationHandler : public Handler {
public:
    void handle(const std::string& request) override {
        std::cout << "AuthenticationHandler: проверяем аутентификацию...\n";
        if (request.find("auth=ok") != std::string::npos) {
            std::cout << "Аутентификация успешна\n";
            Handler::handle(request);
        } else {
            std::cout << "Ошибка аутентификации!\n";
        }
    }
};

class AuthorizationHandler : public Handler {
public:
    void handle(const std::string& request) override {
        std::cout << "AuthorizationHandler: проверяем права...\n";
        if (request.find("role=admin") != std::string::npos) {
            std::cout << "Доступ разрешен\n";
            Handler::handle(request);
        } else {
            std::cout << "Недостаточно прав!\n";
        }
    }
};

class ValidationHandler : public Handler {
public:
    void handle(const std::string& request) override {
        std::cout << "ValidationHandler: проверяем данные...\n";
        if (request.find("valid=true") != std::string::npos) {
            std::cout << "Данные валидны\n";
            Handler::handle(request);
        } else {
            std::cout << "Невалидные данные!\n";
        }
    }
};

class ProcessingHandler : public Handler {
public:
    void handle(const std::string& request) override {
        std::cout << "ProcessingHandler: обрабатываем запрос: " 
                  << request << "\n";
        std::cout << "Запрос успешно обработан!\n";
    }
};

int main() {
    // Создаем цепочку
    AuthenticationHandler auth;
    AuthorizationHandler authz;
    ValidationHandler validation;
    ProcessingHandler processing;
    
    auth.setNext(&authz);
    authz.setNext(&validation);
    validation.setNext(&processing);
    
    std::cout << "=== Тест 1: Успешный запрос ===\n";
    auth.handle("user=john auth=ok role=admin valid=true action=delete");
    
    std::cout << "\n=== Тест 2: Недостаточно прав ===\n";
    auth.handle("user=bob auth=ok role=user valid=true action=delete");
    
    std::cout << "\n=== Тест 3: Нет аутентификации ===\n";
    auth.handle("user=anon action=view");
    
    return 0;
}
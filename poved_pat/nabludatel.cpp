#include <iostream>
#include <string>
#include <vector>
#include <memory>

// Наблюдатель
class Observer {
public:
    virtual ~Observer() = default;
    virtual void update(const std::string& message) = 0;
};

// Конкретные наблюдатели
class EmailSubscriber : public Observer {
private:
    std::string email;
public:
    EmailSubscriber(const std::string& e) : email(e) {}
    
    void update(const std::string& message) override {
        std::cout << "Email для " << email << ": " << message << "\n";
    }
};

class SMSSubscriber : public Observer {
private:
    std::string phone;
public:
    SMSSubscriber(const std::string& p) : phone(p) {}
    
    void update(const std::string& message) override {
        std::cout << "SMS на " << phone << ": " << message << "\n";
    }
};

class PushSubscriber : public Observer {
public:
    void update(const std::string& message) override {
        std::cout << "Push уведомление: " << message << "\n";
    }
};

// Субъект (издатель)
class NewsPublisher {
private:
    std::vector<Observer*> observers;
    std::string latestNews;
public:
    void attach(Observer* observer) {
        observers.push_back(observer);
        std::cout << "Добавлен новый подписчик\n";
    }
    
    void detach(Observer* observer) {
        // Упрощенно
        std::cout << "Подписчик удален\n";
    }
    
    void setNews(const std::string& news) {
        latestNews = news;
        notify();
    }
    
    void notify() {
        std::cout << "\n=== Рассылка новости ===\n";
        for (Observer* observer : observers) {
            observer->update(latestNews);
        }
    }
};

int main() {
    NewsPublisher publisher;
    
    // Создаем подписчиков
    EmailSubscriber alice("alice@example.com");
    SMSSubscriber bob("+7-999-123-45-67");
    PushSubscriber charlie;
    
    // Подписываем
    publisher.attach(&alice);
    publisher.attach(&bob);
    
    std::cout << "\n=== Выпуск новости 1 ===\n";
    publisher.setNews("Вышла новая версия программы!");
    
    std::cout << "\n=== Добавляем нового подписчика ===\n";
    publisher.attach(&charlie);
    
    std::cout << "\n=== Выпуск новости 2 ===\n";
    publisher.setNews("Завтра обновление сервера с 3:00 до 5:00");
    
    return 0;
}
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Посредник
class ChatRoomMediator {
public:
    virtual ~ChatRoomMediator() = default;
    virtual void sendMessage(const string& message, const class User* user) = 0;
    virtual void addUser(class User* user) = 0;
};

// Конкретный посредник
class ChatRoom : public ChatRoomMediator {
private:
    vector<class User*> users;
    string name;
public:
    ChatRoom(const string& n) : name(n) {}
    
    void addUser(User* user) override;
    void sendMessage(const string& message, const User* sender) override;
    
    const string& getName() const { return name; }
};

// Коллега
class User {
protected:
    ChatRoomMediator* mediator;
    string name;
public:
    User(const string& n, ChatRoomMediator* med = nullptr) 
        : name(n), mediator(med) {}
    
    virtual ~User() = default;
    
    void setMediator(ChatRoomMediator* med) {
        mediator = med;
    }
    
    void send(const string& message) {
        cout << name << " отправляет: " << message << "\n";
        if (mediator) {
            mediator->sendMessage(message, this);
        }
    }
    
    virtual void receive(const string& message, const User* sender) {
        cout << name << " получил от " << sender->getName() 
                  << ": " << message << "\n";
    }
    
    const string& getName() const { return name; }
};

// Конкретные коллеги
class RegularUser : public User {
public:
    RegularUser(const string& n, ChatRoomMediator* med = nullptr) 
        : User(n, med) {}
};

class AdminUser : public User {
public:
    AdminUser(const string& n, ChatRoomMediator* med = nullptr) 
        : User(n, med) {}
    
    void receive(const string& message, const User* sender) override {
        cout << "[АДМИН] " << name << " получил от " << sender->getName() << ": " << message << "\n";
    }
};

// Реализации методов ChatRoom
void ChatRoom::addUser(User* user) {
    users.push_back(user);
    user->setMediator(this);
    cout << user->getName() << " присоединился к чату '" 
              << name << "'\n";
}

void ChatRoom::sendMessage(const string& message, const User* sender) {
    cout << "\n[Чат '" << name << "'] Рассылка сообщения от " 
              << sender->getName() << "...\n";
    
    for (User* user : users) {
        if (user != sender) {  // Не отправляем отправителю
            user->receive(message, sender);
        }
    }
}

int main() {
    // Создаем чат-комнату (посредник)
    ChatRoom generalChat("Общий чат");
    ChatRoom adminChat("Админский чат");
    
    // Создаем пользователей
    User alice("Алиса");
    User bob("Боб");
    AdminUser admin("Админ");
    User charlie("Чарли");
    
    // Добавляем пользователей в чаты
    generalChat.addUser(&alice);
    generalChat.addUser(&bob);
    generalChat.addUser(&charlie);
    
    adminChat.addUser(&admin);
    adminChat.addUser(&alice);  // Алиса тоже в админском чате
    
    cout << "\n=== Общение в общем чате ===\n";
    alice.send("Привет всем!");
    bob.send("Привет, Алиса!");
    charlie.send("Как дела?");
    
    cout << "\n=== Общение в админском чате ===\n";
    admin.send("Технические работы в 3:00");
    alice.send("Понял, спасибо!");
    
    cout << "\n=== Без посредника (прямое общение) ===\n";
    // Без посредника пользователям пришлось бы знать друг о друге
    User david("Давид");
    User eva("Ева");
    
    // Прямая связь (плохо - сильная связанность)
    david.send("Привет, Ева!");  // Не дойдет - нет посредника
    
    return 0;
}
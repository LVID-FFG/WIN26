#include <iostream>
#include <string>
#include <vector>

// Получатель (Receiver)
class Light {
public:
    void turnOn() {
        std::cout << "Свет включен\n";
    }
    
    void turnOff() {
        std::cout << "Свет выключен\n";
    }
    
    void dim(int level) {
        std::cout << "Яркость установлена на " << level << "%\n";
    }
};

// Базовый интерфейс команды
class Command {
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
};

// Конкретные команды
class TurnOnCommand : public Command {
private:
    Light* light;
public:
    TurnOnCommand(Light* l) : light(l) {}
    
    void execute() override {
        light->turnOn();
    }
    
    void undo() override {
        light->turnOff();
    }
};

class TurnOffCommand : public Command {
private:
    Light* light;
public:
    TurnOffCommand(Light* l) : light(l) {}
    
    void execute() override {
        light->turnOff();
    }
    
    void undo() override {
        light->turnOn();
    }
};

class DimCommand : public Command {
private:
    Light* light;
    int level;
    int previousLevel = 100;
public:
    DimCommand(Light* l, int lev) : light(l), level(lev) {}
    
    void execute() override {
        previousLevel = 50; // для примера
        light->dim(level);
    }
    
    void undo() override {
        light->dim(previousLevel);
    }
};

// Инициатор (Invoker) - пульт
class RemoteControl {
private:
    Command* command;
    Command* lastCommand;
public:
    void setCommand(Command* cmd) {
        command = cmd;
    }
    
    void pressButton() {
        if (command) {
            command->execute();
            lastCommand = command;
        }
    }
    
    void pressUndo() {
        if (lastCommand) {
            lastCommand->undo();
        }
    }
};

// Макрокоманда
class MacroCommand : public Command {
private:
    std::vector<Command*> commands;
public:
    void addCommand(Command* cmd) {
        commands.push_back(cmd);
    }
    
    void execute() override {
        std::cout << "Выполняю макрокоманду:\n";
        for (Command* cmd : commands) {
            cmd->execute();
        }
    }
    
    void undo() override {
        std::cout << "Отменяю макрокоманду:\n";
        for (auto it = commands.rbegin(); it != commands.rend(); ++it) {
            (*it)->undo();
        }
    }
};

int main() {
    Light livingRoomLight;
    
    // Создаем команды
    TurnOnCommand turnOn(&livingRoomLight);
    TurnOffCommand turnOff(&livingRoomLight);
    DimCommand dim50(&livingRoomLight, 50);
    
    // Пульт
    RemoteControl remote;
    
    std::cout << "=== Тест отдельных команд ===\n";
    remote.setCommand(&turnOn);
    remote.pressButton();
    
    remote.setCommand(&dim50);
    remote.pressButton();
    
    std::cout << "\n=== Тест отмены ===\n";
    remote.pressUndo();
    remote.pressUndo();
    
    std::cout << "\n=== Тест макрокоманды ===\n";
    MacroCommand partyMode;
    partyMode.addCommand(&turnOn);
    partyMode.addCommand(&dim50);
    
    remote.setCommand(&partyMode);
    remote.pressButton();
    
    std::cout << "\nОтменяем макрокоманду:\n";
    remote.pressUndo();
    
    return 0;
}
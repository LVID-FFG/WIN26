#include <iostream>
#include <string>

// === РЕАЛИЗАЦИЯ (Implementation) ===
// Это "мост" - интерфейс того, КАК выполняется работа
class Device {
public:
    virtual ~Device() = default;
    virtual void enable() = 0;      // включить устройство
    virtual void disable() = 0;     // выключить устройство
    virtual bool isEnabled() = 0;   // включено ли
    virtual void setVolume(int percent) = 0;  // установить громкость
};

// Конкретные реализации устройств
class TV : public Device {
private:
    bool enabled = false;
    int volume = 50;
    std::string name;
public:
    TV(const std::string& n) : name(n) {}
    
    void enable() override {
        enabled = true;
        std::cout << name << " TV: включен\n";
    }
    
    void disable() override {
        enabled = false;
        std::cout << name << " TV: выключен\n";
    }
    
    bool isEnabled() override {
        return enabled;
    }
    
    void setVolume(int percent) override {
        volume = percent;
        std::cout << name << " TV: громкость " << volume << "%\n";
    }
};

class Radio : public Device {
private:
    bool enabled = false;
    int volume = 30;
public:
    void enable() override {
        enabled = true;
        std::cout << "Радио: включено\n";
    }
    
    void disable() override {
        enabled = false;
        std::cout << "Радио: выключено\n";
    }
    
    bool isEnabled() override {
        return enabled;
    }
    
    void setVolume(int percent) override {
        volume = percent;
        std::cout << "Радио: громкость " << volume << "%\n";
    }
};

// === АБСТРАКЦИЯ (Abstraction) ===
// Это интерфейс ЧТО мы хотим делать с устройством
class RemoteControl {
protected:
    Device* device;  // Ссылка на реализацию (МОСТ!)
public:
    RemoteControl(Device* d) : device(d) {}
    virtual ~RemoteControl() = default;
    
    // Базовые операции
    void togglePower() {
        if (device->isEnabled()) {
            device->disable();
        } else {
            device->enable();
        }
    }
    
    void volumeDown() {
        device->setVolume(10);  // упрощенно
    }
    
    void volumeUp() {
        device->setVolume(100);  // упрощенно
    }
};

// === РАСШИРЕННЫЕ АБСТРАКЦИИ ===
// Можем расширять абстракцию независимо от реализации
class AdvancedRemote : public RemoteControl {
public:
    AdvancedRemote(Device* d) : RemoteControl(d) {}
    
    void mute() {
        device->setVolume(0);
        std::cout << "Режим без звука\n";
    }
};

// === ЕЩЕ ОДНА АБСТРАКЦИЯ ===
class TouchRemote : public RemoteControl {
public:
    TouchRemote(Device* d) : RemoteControl(d) {}
    
    void swipeUp() {
        std::cout << "Свайп вверх: ";
        volumeUp();
    }
    
    void swipeDown() {
        std::cout << "Свайп вниз: ";
        volumeDown();
    }
};

// === ИСПОЛЬЗОВАНИЕ ===
int main() {
    std::cout << "=== Тест с телевизором ===\n";
    Device* tv = new TV("Samsung");
    RemoteControl* remote = new RemoteControl(tv);
    remote->togglePower();  // Включаем
    remote->volumeUp();     // Громче
    
    std::cout << "\n=== Продвинутый пульт для радио ===\n";
    Device* radio = new Radio();
    AdvancedRemote* advancedRemote = new AdvancedRemote(radio);
    advancedRemote->togglePower();  // Включаем
    advancedRemote->mute();         // Без звука
    
    std::cout << "\n=== Сенсорный пульт для другого TV ===\n";
    Device* anotherTV = new TV("LG");
    TouchRemote* touchRemote = new TouchRemote(anotherTV);
    touchRemote->togglePower();  // Включаем
    touchRemote->swipeUp();      // Громче свайпом
    
    // Очистка
    delete tv;
    delete radio;
    delete anotherTV;
    delete remote;
    delete advancedRemote;
    delete touchRemote;
    
    return 0;
}
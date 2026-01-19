#include <iostream>
#include <string>
#include <memory>
#include <vector>

// Снимок (хранит состояние)
class Memento {
private:
    std::string state;
public:
    Memento(const std::string& s) : state(s) {}
    std::string getState() const { return state; }
};

// Создатель (объект, состояние которого сохраняем)
class Editor {
private:
    std::string text;
    int cursorX, cursorY;
public:
    Editor() : text(""), cursorX(0), cursorY(0) {}
    
    void type(const std::string& words) {
        text += words;
        cursorX += words.length();
        std::cout << "Текст: " << text << "\n";
    }
    
    std::unique_ptr<Memento> save() {
        std::string state = text + "|" + 
                           std::to_string(cursorX) + "," + 
                           std::to_string(cursorY);
        return std::make_unique<Memento>(state);
    }
    
    void restore(const Memento* memento) {
        std::string state = memento->getState();
        size_t pos = state.find('|');
        text = state.substr(0, pos);
        
        std::string cursorStr = state.substr(pos + 1);
        pos = cursorStr.find(',');
        cursorX = std::stoi(cursorStr.substr(0, pos));
        cursorY = std::stoi(cursorStr.substr(pos + 1));
        
        std::cout << "Восстановлен текст: " << text << "\n";
    }
    
    void print() const {
        std::cout << "Текст: \"" << text 
                  << "\", курсор: (" << cursorX << "," << cursorY << ")\n";
    }
};

// Опекун (управляет снимками)
class History {
private:
    std::vector<std::unique_ptr<Memento>> mementos;
public:
    void addMemento(std::unique_ptr<Memento> memento) {
        mementos.push_back(std::move(memento));
        std::cout << "Сохранено состояние #" << mementos.size() << "\n";
    }
    
    std::unique_ptr<Memento> getMemento(int index) {
        if (index >= 0 && index < mementos.size()) {
            return std::make_unique<Memento>(mementos[index]->getState());
        }
        return nullptr;
    }
    
    void undo(Editor& editor) {
        if (mementos.size() > 1) {
            mementos.pop_back();  // Удаляем текущее
            editor.restore(mementos.back().get());
        }
    }
};

int main() {
    Editor editor;
    History history;
    
    std::cout << "=== Редактируем текст ===\n";
    
    editor.type("Привет, ");
    history.addMemento(editor.save());
    
    editor.type("мир! ");
    history.addMemento(editor.save());
    
    editor.type("Как дела?");
    history.addMemento(editor.save());
    
    std::cout << "\n=== Отменяем изменения ===\n";
    history.undo(editor);
    history.undo(editor);
    
    std::cout << "\n=== Восстанавливаем из конкретного снимка ===\n";
    // Можно восстановить любое сохраненное состояние
    auto memento = history.getMemento(1);
    if (memento) {
        editor.restore(memento.get());
    }
    
    return 0;
}
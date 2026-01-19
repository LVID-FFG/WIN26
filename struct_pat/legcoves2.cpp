#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>

#include <iostream>
#include <string>
#include <vector>
#include <memory>

// БЕЗ Легковеса - каждый символ хранит ВСЕ свои данные
class BadCharacter {
private:
    char value;
    std::string font;    // 16+ байт
    int size;           // 4 байта
    int color;          // 4 байта
    bool bold;          // 1 байт
    bool italic;        // 1 байт
    // Итого: ~26+ байт на символ
    
public:
    BadCharacter(char v, std::string f, int s, int c, bool b, bool i)
        : value(v), font(f), size(s), color(c), bold(b), italic(i) {}
    
    void draw(int position) {
        /*std::cout << "Символ '" << value << "' в позиции " << position 
                  << " [" << font << ", " << size << "pt, color: #" 
                  << std::hex << color << std::dec 
                  << (bold ? ", bold" : "") 
                  << (italic ? ", italic" : "") << "]\n";*/
    }
};

// Документ из 1000 символов
void withoutFlyweight() {
    std::cout << "=== БЕЗ ЛЕГКОВЕСА ===\n";
    std::cout << "Создаем документ (1000 символов)...\n";
    
    std::vector<std::unique_ptr<BadCharacter>> document;
    
    // Предположим, у нас в документе только символы 'a', 'b', 'c'
    // но каждый хранит ВСЕ свои атрибуты
    for (int i = 0; i < 1000; i++) {
        char c = 'a' + (i % 3);  // чередуем a, b, c
        
        // Каждый символ создается с полным набором атрибутов
        document.push_back(std::make_unique<BadCharacter>(
            c, "Arial", 12, 0x000000, false, false));
    }
    
    std::cout << "Память: ~" << 1000 * 26 << " байт\n";
    std::cout << "Реально больше из-за std::string и выравнивания!\n\n";
}

// === 1. ЛЕГКОВЕС (разделяемые данные) ===
class CharacterFlyweight {
private:
    char value;
    std::string font;
    int size;
    int color;
    bool bold;
    bool italic;
    // Разделяемые данные (интринсиковые)
    
public:
    CharacterFlyweight(char v, std::string f, int s, int c, bool b, bool i)
        : value(v), font(f), size(s), color(c), bold(b), italic(i) {}
    
    void draw(int position, int x, int y) {
        // Используем только разделяемые данные
        /*std::cout << "['" << value << "' at " << position 
                  << " (" << x << "," << y << ")] ";*/
    }
    
    // Геттеры для отладки
    char getValue() const { return value; }
    std::string getFont() const { return font; }
};

// === 2. КОНТЕКСТ (уникальные данные) ===
class CharacterContext {
private:
    int x, y;  // Позиция на экране (уникально для каждого символа)
    
public:
    CharacterContext(int xPos, int yPos) : x(xPos), y(yPos) {}
    
    int getX() const { return x; }
    int getY() const { return y; }
};

// === 3. КЛИЕНТ (символ в документе) ===
class Character {
private:
    CharacterFlyweight* flyweight;  // Разделяемая часть
    CharacterContext context;       // Уникальная часть
    int position;                   // Позиция в тексте
    
public:
    Character(CharacterFlyweight* fw, int pos, int x, int y)
        : flyweight(fw), context(x, y), position(pos) {}
    
    void draw() {
        flyweight->draw(position, context.getX(), context.getY());
    }
    
    CharacterFlyweight* getFlyweight() const { return flyweight; }
};

// === 4. ФАБРИКА ЛЕГКОВЕСОВ ===
class FlyweightFactory {
private:
    std::unordered_map<std::string, CharacterFlyweight*> flyweights;
    
    // Ключ для хранения в map
    std::string getKey(char value, const std::string& font, 
                       int size, int color, bool bold, bool italic) {
        return std::string(1, value) + "_" + font + "_" + 
               std::to_string(size) + "_" + 
               std::to_string(color) + "_" +
               (bold ? "B" : "N") + "_" +
               (italic ? "I" : "N");
    }
    
public:
    CharacterFlyweight* getFlyweight(char value, const std::string& font,
                                     int size, int color, bool bold, bool italic) {
        std::string key = getKey(value, font, size, color, bold, italic);
        
        if (flyweights.find(key) == flyweights.end()) {
            //std::cout << "Создаем новый легковес для ключа: " << key << "\n";
            flyweights[key] = new CharacterFlyweight(value, font, size, color, bold, italic);
        } else {
            //std::cout << "Используем существующий легковес для: " << key << "\n";
        }
        
        return flyweights[key];
    }
    
    ~FlyweightFactory() {
        for (auto& pair : flyweights) {
            delete pair.second;
        }
    }
    
    int getFlyweightCount() const {
        return flyweights.size();
    }
};

// === 5. ДОКУМЕНТ ===
class Document {
private:
    std::vector<Character*> characters;
    FlyweightFactory& factory;
    
public:
    Document(FlyweightFactory& f) : factory(f) {}
    
    void addCharacter(char value, const std::string& font, int size, 
                      int color, bool bold, bool italic, int pos, int x, int y) {
        CharacterFlyweight* fw = factory.getFlyweight(value, font, size, color, bold, italic);
        characters.push_back(new Character(fw, pos, x, y));
    }
    
    void render() {
        std::cout << "\n=== РЕНДЕРИНГ ДОКУМЕНТА ===\n";
        for (auto* ch : characters) {
            ch->draw();
        }
        std::cout << "\n";
    }
    
    ~Document() {
        for (auto* ch : characters) {
            delete ch;
        }
    }
    
    int getCharacterCount() const {
        return characters.size();
    }
};

// === ТЕСТИРОВАНИЕ ===
void withFlyweight() {
    std::cout << "\n=== С ЛЕГКОВЕСОМ ===\n";
    
    FlyweightFactory factory;
    Document doc(factory);
    
    std::cout << "Создаем документ из 1000 символов...\n";
    
    // Добавляем символы в документ
    // В реальном документе много повторяющихся символов с одинаковым форматированием
    for (int i = 0; i < 1000; i++) {
        char c = 'a' + (i % 3);  // чередуем a, b, c
        
        // Все символы 'a' имеют один стиль
        std::string font = (c == 'a') ? "Arial" : 
                          (c == 'b') ? "Times New Roman" : "Courier New";
        int size = (c == 'a') ? 12 : 14;
        
        doc.addCharacter(c, font, size, 0x000000, false, false, i, i*10, 20);
    }
    
    // Добавим еще несколько символов с разным форматированием
    doc.addCharacter('a', "Arial", 12, 0x000000, true, false, 1000, 0, 40);  // Bold
    doc.addCharacter('a', "Arial", 12, 0xFF0000, false, false, 1001, 10, 40); // Красный
    doc.addCharacter('a', "Arial", 16, 0x000000, false, false, 1002, 20, 40); // Крупнее
    
    doc.render();
    
    std::cout << "\n=== СТАТИСТИКА ===\n";
    std::cout << "Всего символов в документе: " << doc.getCharacterCount() << "\n";
    std::cout << "Уникальных легковесов создано: " << factory.getFlyweightCount() << "\n";
    
    // Расчет экономии памяти
    int withoutFW = 1003 * 26;  // ~26 байт на символ
    int withFW = factory.getFlyweightCount() * 26 +  // легковесы
                 doc.getCharacterCount() * 12;       // контексты (x,y,position,указатель)
    
    std::cout << "Память без паттерна: ~" << withoutFW << " байт\n";
    std::cout << "Память с паттерном: ~" << withFW << " байт\n";
    std::cout << "Экономия: " << (withoutFW - withFW) << " байт (" 
              << ((withoutFW - withFW) * 100 / withoutFW) << "%)\n";
}

int main() {
    // Сначала покажем проблему
    withoutFlyweight();
    
    // Потом решение
    withFlyweight();
    
    return 0;
}
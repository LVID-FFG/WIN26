#include <iostream>
#include <string>

using namespace std;

bool matchesPattern(const string& pattern, const string& str) {
    int i = 0; // индекс в строке
    int j = 0; // индекс в паттерне
    
    while (i < str.length() && j < pattern.length()) {
        if (pattern[j] == '*') {
            // * означает ровно один любой символ
            if (i < str.length()) {
                i++; // пропускаем один символ в строке
                j++; // переходим к следующему символу в паттерне
            } else {
                return false; // не хватило символов для *
            }
        }
        else if (pattern[j] == '%') {
            // % означает любое количество любых символов (включая 0)
            // Проверяем, что за % в паттерне
            if (j + 1 == pattern.length()) {
                // % в конце паттерна - значит все что угодно подходит
                return true;
            }
            
            // Ищем следующий символ после % в оставшейся строке
            char nextInPattern = pattern[j + 1];
            bool found = false;
            
            // Пропускаем символы пока не найдем следующий символ из паттерна
            while (i < str.length()) {
                if (str[i] == nextInPattern) {
                    found = true;
                    break;
                }
                i++;
            }
            
            if (!found) {
                return false; // не нашли следующий символ из паттерна
            }
            
            j++; // переходим с % на следующий символ
            // i уже на нужной позиции
        }
        else {
            // Обычный символ - должен точно совпадать
            if (str[i] != pattern[j]) {
                return false;
            }
            i++;
            j++;
        }
    }
    
    // Проверяем, что обработали все
    // Если в паттерне остался только %, это ок (ноль символов)
    if (j < pattern.length() && pattern[j] == '%' && j + 1 == pattern.length()) {
        return true;
    }
    
    return (i == str.length() && j == pattern.length());
}

int main() {
    // Тестовые примеры
    string pattern = "a*i%";
    
    cout << "Паттерн: " << pattern << endl << endl;
    
    string testCases[] = {"alice", "allise", "aice", "ai", "aixyz", "alice123", "al", "a"};
    
    for (const string& test : testCases) {
        cout << "Строка \"" << test << "\": ";
        if (matchesPattern(pattern, test)) {
            cout << "соответствует";
        } else {
            cout << "НЕ соответствует";
        }
        cout << endl;
    }
    
    // Дополнительные примеры
    cout << "\n--- Дополнительные примеры ---\n";
    
    // Пример 1: * в середине
    pattern = "h*llo";
    cout << "\nПаттерн: " << pattern << endl;
    cout << "hello: " << (matchesPattern(pattern, "hello") ? "да" : "нет") << endl;
    cout << "hallo: " << (matchesPattern(pattern, "hallo") ? "да" : "нет") << endl;
    cout << "hillo: " << (matchesPattern(pattern, "hillo") ? "да" : "нет") << endl;
    cout << "hllo: " << (matchesPattern(pattern, "hllo") ? "да" : "нет") << endl; // нет символа для *
    
    // Пример 2: % в середине
    pattern = "a%c";
    cout << "\nПаттерн: " << pattern << endl;
    cout << "ac: " << (matchesPattern(pattern, "ac") ? "да" : "нет") << endl;      // % как 0 символов
    cout << "abc: " << (matchesPattern(pattern, "abc") ? "да" : "нет") << endl;    // % как 1 символ
    cout << "abbc: " << (matchesPattern(pattern, "abbc") ? "да" : "нет") << endl;  // % как 2 символа
    cout << "axc: " << (matchesPattern(pattern, "axc") ? "да" : "нет") << endl;    // % как 1 символ
    
    // Пример 3: несколько специальных символов
    pattern = "*a%b*c%";
    cout << "\nПаттерн: " << pattern << endl;
    cout << "xaybzc: " << (matchesPattern(pattern, "xaybzc") ? "да" : "нет") << endl;
    cout << "aabbcc: " << (matchesPattern(pattern, "aabbcc") ? "да" : "нет") << endl;
    
    return 0;
}
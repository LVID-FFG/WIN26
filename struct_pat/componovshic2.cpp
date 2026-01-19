#include <iostream>
#include <string>
#include <vector>

// Базовый компонент - интерфейс для ВСЕХ элементов
class FileSystemComponent {
public:
    virtual ~FileSystemComponent() = default;
    virtual void show(int indent = 0) const = 0;
    virtual void add(FileSystemComponent*) {}  // Для листов ничего не делает
    virtual void remove(FileSystemComponent*) {} // Для листов ничего не делает
};

// Лист (конечный элемент) - например, файл
class File : public FileSystemComponent {
private:
    std::string name;
    int size;
public:
    File(const std::string& n, int s) : name(n), size(s) {}
    
    void show(int indent = 0) const override {
        std::cout << std::string(indent, ' ') << "📄 " << name 
                  << " (" << size << " KB)\n";
    }
};

// Композит (ветка) - например, папка
class Folder : public FileSystemComponent {
private:
    std::string name;
    std::vector<FileSystemComponent*> children;
public:
    Folder(const std::string& n) : name(n) {}
    
    void add(FileSystemComponent* component) override {
        children.push_back(component);
    }
    
    void show(int indent = 0) const override {
        std::cout << std::string(indent, ' ') << "📁 " << name << "\n";
        for (auto* child : children) {
            child->show(indent + 2);  // Рекурсивно показываем детей
        }
    }
};

int main() {
    // Создаем файлы
    FileSystemComponent* file1 = new File("document.txt", 100);
    FileSystemComponent* file2 = new File("image.jpg", 500);
    FileSystemComponent* file3 = new File("readme.txt", 50);
    
    // Создаем папки
    FileSystemComponent* folder1 = new Folder("Documents");
    FileSystemComponent* folder2 = new Folder("Pictures");
    FileSystemComponent* root = new Folder("Home");
    
    // Добавляем файлы в папки
    folder1->add(file1);     // Добавляем файл в папку
    folder1->add(file3);     // Добавляем другой файл
    folder2->add(file2);     // Добавляем файл в другую папку
    
    // Добавляем папки в корень (папку в папку!)
    root->add(folder1);
    root->add(folder2);
    
    // Ключевой момент: клиент работает одинаково с любым компонентом!
    std::cout << "=== Показываем отдельный файл ===\n";
    file1->show();  // Работает!
    
    std::cout << "\n=== Показываем папку ===\n";
    folder1->show();  // Тот же метод!
    
    std::cout << "\n=== Показываем всю структуру ===\n";
    root->show();  // И снова тот же метод!
    
    // Очистка
    delete file1;
    delete file2;
    delete file3;
    delete folder1;
    delete folder2;
    delete root;
    
    return 0;
}
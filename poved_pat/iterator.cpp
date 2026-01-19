#include <iostream>
#include <vector>
#include <string>

// Итератор
template<typename T>
class Iterator {
public:
    virtual ~Iterator() = default;
    virtual T next() = 0;
    virtual bool hasNext() const = 0;
};

// Коллекция
template<typename T>
class Collection {
public:
    virtual ~Collection() = default;
    virtual Iterator<T>* createIterator() = 0;
    virtual void add(const T& item) = 0;
};

// Конкретная коллекция
template<typename T>
class ConcreteCollection : public Collection<T> {
private:
    std::vector<T> items;
public:
    Iterator<T>* createIterator() override;
    
    void add(const T& item) override {
        items.push_back(item);
    }
    
    T get(int index) const {
        return items[index];
    }
    
    int size() const {
        return items.size();
    }
};

// Конкретный итератор
template<typename T>
class ConcreteIterator : public Iterator<T> {
private:
    const ConcreteCollection<T>* collection;
    int position;
public:
    ConcreteIterator(const ConcreteCollection<T>* coll) 
        : collection(coll), position(0) {}
    
    T next() override {
        return collection->get(position++);
    }
    
    bool hasNext() const override {
        return position < collection->size();
    }
};

template<typename T>
Iterator<T>* ConcreteCollection<T>::createIterator() {
    return new ConcreteIterator<T>(this);
}

int main() {
    // Создаем коллекцию
    ConcreteCollection<std::string> books;
    books.add("Война и мир");
    books.add("Преступление и наказание");
    books.add("Мастер и Маргарита");
    books.add("1984");
    
    // Используем итератор
    Iterator<std::string>* it = books.createIterator();
    
    std::cout << "Список книг:\n";
    while (it->hasNext()) {
        std::cout << "- " << it->next() << "\n";
    }
    
    delete it;
    
    // Пример с числами
    std::cout << "\nСписок чисел:\n";
    ConcreteCollection<int> numbers;
    numbers.add(10);
    numbers.add(20);
    numbers.add(30);
    
    Iterator<int>* numIt = numbers.createIterator();
    while (numIt->hasNext()) {
        std::cout << numIt->next() << " ";
    }
    std::cout << "\n";
    
    delete numIt;
    
    return 0;
}
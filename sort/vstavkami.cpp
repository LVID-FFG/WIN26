#include <iostream>
#include <vector>

void insertionSort(std::vector<int>& arr) {
    int n = arr.size();
    
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        
        std::cout << "Проход " << i << ": вставляем " << key << "\n";
        
        // Сдвигаем элементы, которые больше key, вправо
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            std::cout << "  Сдвигаем " << arr[j] << " на позицию " << j + 1 << "\n";
            j--;
        }
        
        // Вставляем key на правильное место
        arr[j + 1] = key;
        std::cout << "  Вставляем " << key << " на позицию " << j + 1 << "\n";
        
        std::cout << "Массив: ";
        for (int num : arr) std::cout << num << " ";
        std::cout << "\n";
    }
}

int main() {
    std::vector<int> arr = {12, 11, 13, 5, 6};
    
    std::cout << "=== Сортировка вставками ===\n";
    std::cout << "Исходный массив: ";
    for (int num : arr) std::cout << num << " ";
    std::cout << "\n\n";
    
    insertionSort(arr);
    
    std::cout << "\nОтсортированный массив: ";
    for (int num : arr) std::cout << num << " ";
    std::cout << "\n";
    
    return 0;
}
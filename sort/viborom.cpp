#include <iostream>
#include <vector>

void selectionSort(std::vector<int>& arr) {
    int n = arr.size();
    
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        std::cout << "Проход " << i + 1 << ": ";
        
        // Находим минимальный элемент в неотсортированной части
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }
        
        // Меняем местами с первым элементом неотсортированной части
        if (minIdx != i) {
            std::cout << "Меняем " << arr[i] << " и " << arr[minIdx] << "\n";
            std::swap(arr[i], arr[minIdx]);
        } else {
            std::cout << "Минимальный уже на месте\n";
        }
        
        std::cout << "Массив: ";
        for (int num : arr) std::cout << num << " ";
        std::cout << "\n";
    }
}

int main() {
    std::vector<int> arr = {64, 25, 12, 22, 11};
    
    std::cout << "=== Сортировка выбором ===\n";
    std::cout << "Исходный массив: ";
    for (int num : arr) std::cout << num << " ";
    std::cout << "\n\n";
    
    selectionSort(arr);
    
    std::cout << "\nОтсортированный массив: ";
    for (int num : arr) std::cout << num << " ";
    std::cout << "\n";
    
    return 0;
}
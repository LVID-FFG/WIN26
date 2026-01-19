#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <thread>
#include <mutex>
#include <algorithm>

using namespace std;
using namespace chrono;

struct ExamResult {
    int semester;
    string discipline;
    int mark; // 2-5
};

struct Student {
    string fio;
    string group;
    vector<ExamResult> exams;
};

double calculateGroupSemesterAverage(const vector<Student>& students, const string& targetGroup, int targetSemester, int start, int end) {
    double sum = 0;
    int count = 0;
    
    for (int i = start; i < end; i++) {
        if (students[i].group == targetGroup) {
            for (const auto& exam : students[i].exams) {
                if (exam.semester == targetSemester) {
                    sum += exam.mark;
                    count++;
                }
            }
        }
    }
    return count > 0 ? sum / count : 0;
}

vector<Student> generateTestData(int size) {
    vector<Student> students(size);
    vector<string> groups = {"Г-101", "Г-102", "И-101"};
    vector<string> names = {"Иванов", "Петров", "Сидоров", "Кузнецов"};
    vector<string> disciplines = {"Математика", "Физика", "Информатика"};
    
    for (int i = 0; i < size; i++) {
        students[i].fio = names[i % names.size()] + " А.А.";
        students[i].group = groups[i % groups.size()];
        
        for (int sem = 1; sem <= 4; sem++) {
            for (const auto& disc : disciplines) {
                students[i].exams.push_back({sem, disc, rand() % 4 + 2});
            }
        }
    }
    return students;
}

int main() {
    srand(time(0));
    
    // Данные из условия
    int dataSize = 1000000;           // размер массива данных
    int threadCount = 4;            // количество потоков
    string targetGroup = "Г-101";   // группа Г
    int targetSemester = 2;         // семестр С
    
    auto students = generateTestData(dataSize);
    
    // Однопоточная обработка
    auto start = high_resolution_clock::now();
    double singleResult = calculateGroupSemesterAverage(students, targetGroup, targetSemester, 0, dataSize);
    auto end = high_resolution_clock::now();
    auto singleTime = duration_cast<milliseconds>(end - start);
    
    // Многопоточная обработка
    start = high_resolution_clock::now();
    vector<thread> threads;
    vector<double> partialResults(threadCount, 0);
    int chunkSize = dataSize / threadCount;
    
    for (int i = 0; i < threadCount; i++) {
        int startIdx = i * chunkSize;
        int endIdx = (i == threadCount - 1) ? dataSize : startIdx + chunkSize;
        
        threads.emplace_back([&, i, startIdx, endIdx]() {
            partialResults[i] = calculateGroupSemesterAverage(students, targetGroup, targetSemester, startIdx, endIdx);
        });
    }
    
    for (auto& t : threads) t.join();
    
    // Объединение результатов
    double multiResult = 0;
    int validCount = 0;
    for (double res : partialResults) {
        if (res > 0) {
            multiResult += res;
            validCount++;
        }
    }
    multiResult = validCount > 0 ? multiResult / validCount : 0;
    
    end = high_resolution_clock::now();
    auto multiTime = duration_cast<milliseconds>(end - start);
    
    // Вывод результатов
    cout << "Однопоточный результат: " << singleResult 
         << ", время: " << singleTime.count() << " мс" << endl;
    cout << "Многопоточный результат: " << multiResult 
         << ", время: " << multiTime.count() << " мс" << endl;
    cout << "Ускорение: " << (double)singleTime.count() / multiTime.count() << "x" << endl;
    
    return 0;
}
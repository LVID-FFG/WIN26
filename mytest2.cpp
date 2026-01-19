#include <iostream>
#include <vector>
#include <chrono>
#include <thread>
#include <mutex>
#include <algorithm>
#include <random>

using namespace std;
using namespace chrono;

struct Examresult{
    size_t semestr_num;
    string discipline;
    int mark; 
    Examresult(size_t semestr_num, string discipline, int mark) : semestr_num(semestr_num), discipline(discipline), mark(mark){}
};

struct Student{
    string name;
    string group;
    vector<Examresult> result_exs;
    Student(string name, string group, vector<Examresult> result_exs) : name(name), group(group), result_exs(result_exs){}
};

double calculate(const Student* stud, size_t semestr){
    double result = 0;
    size_t num = 0;
    for(Examresult result_exs : stud->result_exs){
        if (result_exs.semestr_num == semestr){
            result += result_exs.mark;
            num++;
        }
    }
    return result/num;
}

vector<Student> generateStud(size_t num){
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> mark_rand(2, 5);
    uniform_int_distribution<int> name_rand(0, 4);
    uniform_int_distribution<int> lastname_rand(0, 9);
    uniform_int_distribution<int> group_rand(0, 4);
    vector<string> name = {"Alice", "Bob", "Karl", "Ben", "Tony"};
    vector<string> lastname = {"Alison", "Bobson", "Karlson", "Benson", "Tonson", "Wotson", "Haus", "Yo", "Xi", "Jugashvily"};
    vector<string> group = {"АБс-424", "АБс-421", "АБ-425", "АБс-422" , "АБс-426", "АБс-427"};
    vector<string> disc = {"Math", "Rus", "Eng", "Geom"};
    vector<int> semestr = {1, 2, 3, 4, 5, 6, 7, 8};
    vector<Student> result;
    for(size_t i = 0; i < num; i++){
        vector<Examresult> exam_res;
        for (size_t j = 0; j < 8; j++){
            exam_res.push_back(Examresult(j, "Math", mark_rand(gen)));
        }
        for (size_t j = 0; j < 8; j++){
            exam_res.push_back(Examresult(j, "Rus", mark_rand(gen)));
        }
        for (size_t j = 0; j < 8; j++){
            exam_res.push_back(Examresult(j, "Eng", mark_rand(gen)));
        }
        for (size_t j = 0; j < 8; j++){
            exam_res.push_back(Examresult(j, "Geom", mark_rand(gen)));
        }

        result.push_back(Student(name[name_rand(gen)] + lastname[lastname_rand(gen)], group[group_rand(gen)], exam_res));
    }
    return result;
}

int main(){
    size_t num = 1000000;
    string group = "АБс-424";
    size_t semestr = 3;
    size_t thread_num = 4;
    vector<Student> studs = generateStud(num);
    //один поток
    auto start = high_resolution_clock::now();
    double monores = 0;
    double mononum = 0;
    for (size_t i = 0; i < num; i++){
        if (studs[i].group != group) continue;
        monores += calculate(&studs[i], semestr);
        mononum++;
    }
    monores /= mononum;
    auto stop = high_resolution_clock::now();
    cout << "MONO" << endl;
    cout << "res = "<< monores << " time = " << duration_cast<milliseconds>(stop - start).count() << " ms"<< endl; 
    //многопоток
    start = high_resolution_clock::now();
    vector<thread> threads;
    vector<double> thread_res(thread_num);
    size_t chunk = num/thread_num;
    for (size_t i = 0; i < thread_num; i++){
        size_t start_data = i*chunk;
        size_t end_data = (i+1)*chunk;
        threads.emplace_back([&, i, start_data, end_data](){
            double monores = 0;
            double mononum = 0;
            for (size_t i = start_data; i < end_data; i++){
                if (studs[i].group != group) continue;
                monores += calculate(&studs[i], semestr);
                mononum++;
            }
            monores /= mononum;
            thread_res[i] = monores;
        });
    }
    for (auto& t : threads) t.join();
    double multires = 0;
    for (double res : thread_res) multires += res;
    multires /= thread_res.size();
    stop = high_resolution_clock::now();
    cout << "MULTI" << endl;
    cout << "res = "<< multires << " time = " << duration_cast<milliseconds>(stop - start).count() << " ms"<< endl; 
}
#include <iostream>
#include <thread>
#include <vector>
#include <queue>
#include <random>
#include <chrono>
#include <mutex>
#include <condition_variable>
#include <atomic>

using namespace std;
using namespace std::chrono;

mutex cout_mtx;

struct Bulding{
    int id;
    Bulding(int id) : id(id){}
};

struct Worker{
    int id;
    atomic<bool> working{false};

    Worker(int id) : id(id){}

    void doWork(int buid_id){
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<int> rand(1000, 3000);
        this_thread::sleep_for(milliseconds(rand(gen)));
        {
            cout_mtx.lock();
            cout << "строитель " << id << " отработал домик № " << buid_id << endl;
            cout_mtx.unlock();
        }
        working = false;
        return;
    }
};

struct Host{
    vector<unique_ptr<Worker>>& workers;
    queue<Bulding>& bulding;

    mutex queue_mtx;

    condition_variable cv_build;
    condition_variable cv_wait;
    atomic<bool> run{true};

    Host(vector<unique_ptr<Worker>>& workers, queue<Bulding>& bulding) : workers(workers), bulding(bulding){}
    ~Host(){
        run = false;
    }
    void hostCicle(){
        while(run){
            if (!bulding.empty()) {
                lock_guard<mutex> lock(queue_mtx);
                Bulding& build = bulding.front();
                bulding.pop();
                findBuilder(build);
            }else{
                this_thread::sleep_for(milliseconds(1000));
            }
        }
    }

    void findBuilder(Bulding& build){
        thread([&](){
            while(run){
                for(auto& worker : workers){
                    bool usl = false;
                    if((worker -> working).compare_exchange_strong(usl, true)){
                        {
                            cout_mtx.lock();
                            cout << "рабу " << worker -> id << " назначен домик " << build.id << endl;
                            cout_mtx.unlock();
                        }
                        worker -> doWork(build.id);
                        return;
                    }
                }
            }
        }).detach();
    }
};

struct Company{
    unique_ptr<Host> host;
    vector<unique_ptr<Worker>> workers;
    queue<Bulding> bulding;
    atomic<bool> run{true};

    mutex queue_mtx;

    thread host_thread;
    thread generate_buildings;

    Company(size_t work_num){
        for(int i = 0; i < work_num; i++) workers.emplace_back(make_unique<Worker>(i));
        host = make_unique<Host>(workers, bulding);
        host_thread = thread(&Host::hostCicle, host.get());
        generate_buildings = thread(&Company::generate_work, this);
    }
    ~Company(){
        if(host_thread.joinable()) host_thread.join();
        if(generate_buildings.joinable()) generate_buildings.join();
    }

    void generate_work(){
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<int> rand(500, 2000);
        int next_id = 0;
        while(run){
            this_thread::sleep_for(milliseconds(rand(gen)));
            {
                lock_guard<mutex> lock(queue_mtx);
                Bulding new_bulding(next_id++);
                bulding.push(new_bulding);
                {
                    lock_guard<mutex> lock(cout_mtx);
                    cout << "Появился домик " << next_id - 1 << endl;
                }
            }
        }
    }

};


int main(){
    Company(3);
}
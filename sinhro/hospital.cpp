#include <iostream>
#include <thread>
#include <chrono>
#include <mutex>
#include <random>
#include <queue>
#include <atomic>
#include <memory>
#include <algorithm>
#include <condition_variable>

using namespace std;
using namespace std::chrono;

mutex cout_mtx;

enum Symptom{
    Cold,
    Fracture,
    Toothache
};

struct Patient{
    int id;
    Symptom symptom;
    Patient(int id) : id(id){
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<int> rand(0, 2);
        int symptom_id = rand(gen);
        if (symptom_id == 0) symptom = Symptom::Cold;
        if (symptom_id == 1) symptom = Symptom::Fracture;
        if (symptom_id == 2) symptom = Symptom::Toothache;
    } 
};

struct Doctor{
    Symptom type;
    queue<shared_ptr<Patient>> patients;
    atomic<size_t> queue_size;
    int id;
    mutex queue_mtx;
    Doctor(int id, Symptom type) : id(id), type(type){}

    string get_type(){
        if(type == Symptom::Cold) return "Потологоанатом";
        if(type == Symptom::Fracture) return "Хирург";
        if(type == Symptom::Toothache) return "Зубной врач";
    }
    void addPatient(shared_ptr<Patient>& patient){
        lock_guard<mutex> lock(queue_mtx);
        patients.push(patient);
        queue_size++;
        {
            lock_guard<mutex> lock(cout_mtx);
            cout << "Пациент " << patient -> id << " назначен доктору " << get_type() << " id = " <<  id << endl;
        }
    }

    void work(){
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<int> rand(2000, 5000);
        while(true){
            lock_guard<mutex> lock(queue_mtx);
            if(!patients.empty()){
                this_thread::sleep_for(milliseconds(rand(gen)));
                {
                    lock_guard<mutex> lock(cout_mtx);
                    cout << "Пациент " << patients.front() -> id << " вылечен" << endl;
                }
                patients.pop();
            }
        }
    }
};

struct Host{
    vector<shared_ptr<Doctor>>& cold_doctor;
    vector<shared_ptr<Doctor>>& fracture_doctor;
    vector<shared_ptr<Doctor>>& toothache_doctor;
    queue<shared_ptr<Patient>>& patients;
    mutex queue_mtx;
    
    Host(vector<shared_ptr<Doctor>>& cold_doctor, vector<shared_ptr<Doctor>>& fracture_doctor, 
        vector<shared_ptr<Doctor>>& toothache_doctor, queue<shared_ptr<Patient>>& patients) : cold_doctor(cold_doctor), fracture_doctor(fracture_doctor)
                                                                                            ,toothache_doctor(toothache_doctor), patients(patients){}
    
    void distribution(){
        Symptom type;
        while(true){
            if(!patients.empty()){
                shared_ptr<Patient> patient = patients.front();
                lock_guard<mutex> lock(queue_mtx);
                type = patient -> symptom;

                if(type == Symptom::Cold){
                    auto doc = min_element(cold_doctor.begin(), cold_doctor.end(), [](auto& a, auto& b){
                        size_t near1 = (a -> queue_size).load();
                        size_t near2 = (b -> queue_size).load();
                        return near1 <= near2;
                    });
                    (*doc) -> addPatient(patient);
                }else if(type == Symptom::Fracture){
                    auto doc = min_element(fracture_doctor.begin(), fracture_doctor.end(), [](auto& a, auto& b){
                        size_t near1 = (a -> queue_size).load();
                        size_t near2 = (b -> queue_size).load();
                        return near1 <= near2;
                    });
                    (*doc) -> addPatient(patient);
                }else{
                    auto doc = min_element(toothache_doctor.begin(), toothache_doctor.end(), [](auto& a, auto& b){
                        size_t near1 = (a -> queue_size).load();
                        size_t near2 = (b -> queue_size).load();
                        return near1 <= near2;
                    });
                    (*doc) -> addPatient(patient);
                }
                patients.pop();
            }
        }
    }
};

struct Hospital{
    vector<shared_ptr<Doctor>> cold_doctor;
    vector<shared_ptr<Doctor>> fracture_doctor;
    vector<shared_ptr<Doctor>> toothache_doctor;
    queue<shared_ptr<Patient>> patients;
    shared_ptr<Host> host;
    mutex queue_mtx;

    thread host_thread;
    thread generat_thread;
    vector<thread> doctors;

    Hospital(size_t cold, size_t frac, size_t tooth){
        for(int i = 0; i < cold; i++) {
            cold_doctor.emplace_back(make_unique<Doctor>(i, Symptom::Cold));
            doctors.emplace_back(&Doctor::work, cold_doctor[i].get());
        }
        for(int i = 0; i < frac; i++) {
            fracture_doctor.emplace_back(make_unique<Doctor>(i, Symptom::Fracture));
            doctors.emplace_back(&Doctor::work, fracture_doctor[i].get());
        }
        for(int i = 0; i < tooth; i++) {
            toothache_doctor.emplace_back(make_unique<Doctor>(i, Symptom::Toothache));
            doctors.emplace_back(&Doctor::work, toothache_doctor[i].get());
        }
        host = make_unique<Host>(cold_doctor, fracture_doctor, toothache_doctor, patients);
        host_thread = thread(&Host::distribution, host.get());
        generat_thread = thread(&Hospital::generate_patients, this);

    }
    ~Hospital(){
        if(host_thread.joinable()) host_thread.join();
        if(generat_thread.joinable()) generat_thread.join();
        for(auto& t : doctors) if(t.joinable()) t.join();
    }
    void generate_patients(){
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<int> rand(200, 2000);
        int id = 0;
        while(true){
            this_thread::sleep_for(milliseconds(rand(gen)));
            lock_guard<mutex> lock(queue_mtx);
            {
                lock_guard<mutex> lock(cout_mtx);
                cout << "Пациент " << id << " припёрся в больницу" << endl;
            }
            patients.push(make_unique<Patient>(id));
            id++;
        }
    }
};

int main(){
    cout << "Begin" << endl;
    Hospital(2, 1, 1);
}
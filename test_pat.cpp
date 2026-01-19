#include <iostream>

using namespace std;

struct Product{
    string step1;
    string step2;
    string step3;
    void any(){
        cout << "step 1 = " << step1 << " step 2 = " << step2 << " step 3 = " << step3 << endl;
    };
};

struct Builder{
    Product* product;
    Builder() : product(new Product){};
    virtual void set_step1() = 0;
    virtual void set_step2() = 0;
    virtual void set_step3() = 0;
    Product* get(){
        Product* res = product;
        product = new Product;
        return res;
        
    }
};

struct BuilderA : public Builder{
    void set_step1() override {product -> step1 = "A";}
    void set_step2() override {product -> step2 = "A";}
    void set_step3() override {product -> step3 = "A";}
};

struct BuilderB : public Builder{
    void set_step1() override {product -> step1 = "B";}
    void set_step2() override {product -> step2 = "B";}
    void set_step3() override {product -> step3 = "B";}
};

struct Manager{
    Product* get(Builder& buid) {
        buid.set_step1();
        buid.set_step2();
        buid.set_step3();
        return buid.get();
    }
};

int main(){
    Manager man;
    BuilderA bA;
    BuilderB bB;
    Product* prod1  = man.get(bA);
    Product* prod2  = man.get(bB);
    prod1 -> any();
    prod2 -> any();
}
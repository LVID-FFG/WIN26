#include <iostream>

using namespace std;

struct Node{
    int data;
    Node* next;
    Node() : data(0), next(nullptr){}
    Node(int data, Node* next) : data(data), next(next){}
};

struct Steck{
    Node* head;
    Steck() : head(nullptr){}
    Steck(Node* node) : head(node){}

    void push(int data){
        Node* new_node = new Node(data, head);
        head = new_node;
    }

    Node* pop(){
        Node* res = head;
        head = head -> next;
        return res;
    }
};


int main(){
    Steck S;
    S.push(1);
    S.push(2);
    S.push(3);
    cout << S.pop()-> data << endl;
    cout << S.pop()-> data << endl;
    cout << S.pop()-> data << endl;
}
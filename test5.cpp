#include <iostream>

using namespace std;

struct Node{
    int data;
    Node* parent;
    Node* left;
    Node* right;
    Node() : data(0), parent(nullptr), left(nullptr), right(nullptr){}
    Node(int data) : data(data), parent(nullptr), left(nullptr), right(nullptr){}
};

struct Tree{
    Node* head;
    Tree() : head(nullptr){}
    Tree(Node* node) : head(node){}

    void push(int data){
        Node* new_node = new Node(data);
        if (head == nullptr) {
            head = new_node;
            cout << "Успех добавления" << endl;
            return;
        }
        Node* current = head;
        while(1){
            if(new_node -> data < current -> data){
                if(current -> left == nullptr) {
                    current -> left = new_node;
                    new_node -> parent = current;
                    cout << "Успех добавления" << endl;
                    return;
                }else{
                    current = current -> left;
                }
            }else{
                if(current -> right == nullptr) {
                    current -> right = new_node;
                    new_node -> parent = current;
                    cout << "Успех добавления" << endl;
                    return;
                }else{
                    current = current -> right;
                }
            }
        }
    }

    void pop(int data){
        Node* current = head;
        while(current != nullptr){
            if (data == current -> data){
                if (current -> left == nullptr && current -> right == nullptr){
                    if (current -> parent != nullptr){
                        if (current -> parent -> left == current) current -> parent -> left = nullptr;
                        else current -> parent -> right = nullptr;
                    }

                    cout << "Успех удаления" << endl;
                    if (current == head) head = nullptr;
                    delete current;
                    return;
                }

                if (current -> left == nullptr){
                    if (current -> parent != nullptr){
                        if (current -> parent -> left == current) current -> parent -> left = current -> right;
                        else current -> parent -> right = current -> right;
                    }
                    current -> right -> parent = current -> parent;
                    if (current == head) head = current -> right;
                    delete current;
                    cout << "Успех удаления" << endl;
                    return;
                }

                if (current -> right == nullptr){
                    if (current -> parent != nullptr){
                        if (current -> parent -> left == current) current -> parent -> left = current -> left;
                        else current -> parent -> right = current -> left;
                    }
                    current -> left -> parent = current -> parent;
                    if (current == head) head = current -> left;
                    delete current;
                    cout << "Успех удаления" << endl;
                    return;
                }

                Node* transplant_node = current -> right;
                while (transplant_node -> left != nullptr) transplant_node = transplant_node -> left;
                transplant_node -> parent -> left = nullptr;
                transplant_node -> parent = current -> parent;
                transplant_node -> left = current -> left;
                transplant_node -> right = current -> right;
                if (current == head) head = transplant_node;
                delete current;
                cout << "Успех удаления" << endl;
                return;
            }

            if(data < current -> data){
                if(current -> left == nullptr) {
                    cout << "Значение для удаления не найдено" << endl;
                    return;
                }else{
                    current = current -> left;
                }
            }else{
                if(current -> right == nullptr) {
                    cout << "Значение для удаления не найдено" << endl;
                    return;
                }else{
                    current = current -> right;
                }
            }
        }
    }

    void printTree(Node* current){
        if (head == current )cout << current -> data<< " ";
        if (current -> left != nullptr) cout << current -> left -> data << " ";
        if (current -> right != nullptr) cout << current -> right -> data << " ";
        if (current -> left != nullptr) printTree(current -> left);
        if (current -> right != nullptr) printTree(current -> right);
    }
};


int main(){
    Tree S;
    S.push(3);
    S.push(2);
    S.push(5);
    S.push(1);
    S.push(6);
    S.push(7);
    S.push(4);
    S.printTree(S.head);
    S.pop(1);
    S.pop(2);
    S.pop(3);
}
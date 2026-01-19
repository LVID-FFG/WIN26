#include <iostream>

using namespace std;

// Структура узла дерева
struct Node {
    int data;
    Node* parent;
    Node* left;
    Node* right;
    Node() : data(0), parent(nullptr), left(nullptr), right(nullptr) {}
    Node(int data) : data(data), parent(nullptr), left(nullptr), right(nullptr) {}
};

// Структура узла очереди
struct QueueNode {
    Node* treeNode;  // хранит указатель на узел дерева
    QueueNode* next;
    QueueNode(Node* node) : treeNode(node), next(nullptr) {}
};

// Структура очереди
struct Queue {
    QueueNode* front;
    QueueNode* rear;
    
    Queue() : front(nullptr), rear(nullptr) {}
    
    // Добавление в конец очереди
    void enqueue(Node* node) {
        QueueNode* new_node = new QueueNode(node);
        if (rear == nullptr) {
            front = rear = new_node;
        } else {
            rear->next = new_node;
            rear = new_node;
        }
    }
    
    // Удаление из начала очереди
    Node* dequeue() {
        if (front == nullptr) return nullptr;
        
        QueueNode* temp = front;
        Node* result = temp->treeNode;
        front = front->next;
        
        if (front == nullptr) {
            rear = nullptr;
        }
        
        delete temp;
        return result;
    }
    
    // Проверка на пустоту
    bool isEmpty() {
        return front == nullptr;
    }
};

// Структура дерева
struct Tree {
    Node* head;
    Tree() : head(nullptr) {}
    Tree(Node* node) : head(node) {}

    void push(int data) {
        Node* new_node = new Node(data);
        if (head == nullptr) {
            head = new_node;
            cout << "Успех добавления" << endl;
            return;
        }
        Node* current = head;
        while(1) {
            if(new_node->data < current->data) {
                if(current->left == nullptr) {
                    current->left = new_node;
                    new_node->parent = current;
                    cout << "Успех добавления" << endl;
                    return;
                } else {
                    current = current->left;
                }
            } else {
                if(current->right == nullptr) {
                    current->right = new_node;
                    new_node->parent = current;
                    cout << "Успех добавления" << endl;
                    return;
                } else {
                    current = current->right;
                }
            }
        }
    }

    void pop(int data) {
        Node* current = head;
        while(current != nullptr) {
            if (data == current->data) {
                if (current->left == nullptr && current->right == nullptr) {
                    if (current->parent != nullptr) {
                        if (current->parent->left == current) 
                            current->parent->left = nullptr;
                        else 
                            current->parent->right = nullptr;
                    }
                    cout << "Успех удаления" << endl;
                    if (current == head) head = nullptr;
                    delete current;
                    return;
                }

                if (current->left == nullptr) {
                    if (current->parent != nullptr) {
                        if (current->parent->left == current) 
                            current->parent->left = current->right;
                        else 
                            current->parent->right = current->right;
                    }
                    current->right->parent = current->parent;
                    if (current == head) head = current->right;
                    delete current;
                    cout << "Успех удаления" << endl;
                    return;
                }

                if (current->right == nullptr) {
                    if (current->parent != nullptr) {
                        if (current->parent->left == current) 
                            current->parent->left = current->left;
                        else 
                            current->parent->right = current->left;
                    }
                    current->left->parent = current->parent;
                    if (current == head) head = current->left;
                    delete current;
                    cout << "Успех удаления" << endl;
                    return;
                }

                Node* transplant_node = current->right;
                while (transplant_node->left != nullptr) 
                    transplant_node = transplant_node->left;
                transplant_node->parent->left = nullptr;
                transplant_node->parent = current->parent;
                transplant_node->left = current->left;
                transplant_node->right = current->right;
                if (current == head) head = transplant_node;
                delete current;
                cout << "Успех удаления" << endl;
                return;
            }

            if(data < current->data) {
                if(current->left == nullptr) {
                    cout << "Значение для удаления не найдено" << endl;
                    return;
                } else {
                    current = current->left;
                }
            } else {
                if(current->right == nullptr) {
                    cout << "Значение для удаления не найдено" << endl;
                    return;
                } else {
                    current = current->right;
                }
            }
        }
    }

    // Обход дерева по слоям (в ширину)
    void printTreeByLevels() {
        if (head == nullptr) {
            cout << "Дерево пустое!" << endl;
            return;
        }
        
        Queue q;
        q.enqueue(head);
        
        cout << "Обход дерева по слоям: ";
        while (!q.isEmpty()) {
            Node* current = q.dequeue();
            cout << current->data << " ";
            
            // Добавляем левого потомка в очередь
            if (current->left != nullptr) {
                q.enqueue(current->left);
            }
            
            // Добавляем правого потомка в очередь
            if (current->right != nullptr) {
                q.enqueue(current->right);
            }
        }
        cout << endl;
    }

};

int main() {
    Tree S;
    S.push(3);
    S.push(2);
    S.push(5);
    S.push(1);
    S.push(6);
    S.push(7);
    S.push(4);
    
    S.printTreeByLevels();
    
    S.pop(1);
    S.printTreeByLevels();
    
    S.pop(2);
    S.printTreeByLevels();
    
    S.pop(3);
    S.printTreeByLevels();
    
    return 0;
}
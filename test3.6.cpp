#include <iostream>
#include <string>

using namespace std;

// Структура для стека чисел (int)
struct IntNode {
    int data;
    IntNode* next;
    IntNode(int v) : data(v), next(nullptr) {}
};

struct IntStack {
    IntNode* top;
    IntStack() : top(nullptr) {}
    
    void push(int v) {
        IntNode* n = new IntNode(v);
        n->next = top;
        top = n;
    }
    
    int pop() {
        int v = top->data;
        IntNode* t = top;
        top = top->next;
        delete t;
        return v;
    }
    
    int peek() {
        return top->data;
    }
    
    bool empty() {
        return top == nullptr;
    }
};

// Структура для стека символов (char) - уже есть, переименуем для ясности
struct CharNode {
    char data;
    CharNode* next;
    CharNode(char v) : data(v), next(nullptr) {}
};

struct CharStack {
    CharNode* top;
    CharStack() : top(nullptr) {}
    
    void push(char v) {
        CharNode* n = new CharNode(v);
        n->next = top;
        top = n;
    }
    
    char pop() {
        char v = top->data;
        CharNode* t = top;
        top = top->next;
        delete t;
        return v;
    }
    
    char peek() {
        return top->data;
    }
    
    bool empty() {
        return top == nullptr;
    }
};

// Функция 1: Преобразование в обратную польскую запись (использует CharStack)
string toRPN(string s) {
    CharStack ops;
    string out;
    
    for (char c : s) {
        if (c == '0' || c == '1') {
            out += c;
        }
        else if (c == '(') {
            ops.push(c);
        }
        else if (c == ')') {
            while (ops.peek() != '(') {
                out += ops.pop();
            }
            ops.pop(); // удаляем '('
        }
        else if (c == '!') {
            ops.push(c);
        }
        else if (c == '&') {
            while (!ops.empty() && (ops.peek() == '!' || ops.peek() == '&')) {
                out += ops.pop();
            }
            ops.push(c);
        }
        else if (c == '|' || c == '^') {
            while (!ops.empty() && (ops.peek() == '!' || ops.peek() == '&' || ops.peek() == '|' || ops.peek() == '^')) {
                out += ops.pop();
            }
            ops.push(c);
        }
    }
    
    while (!ops.empty()) {
        out += ops.pop();
    }
    
    return out;
}

// Функция 2: Вычисление обратной польской записи (использует IntStack)
int evalRPN(string s) {
    IntStack st;
    cout << s << endl;
    for (char c : s) {
        if (c == '0' || c == '1') {
            st.push(c - '0'); // '0' -> 0, '1' -> 1
        }
        else if (c == '!') {
            int a = st.pop();
            st.push(!a);
        }
        else if (c == '&') {
            int b = st.pop();
            int a = st.pop();
            st.push(a && b);
        }
        else if (c == '|') {
            int b = st.pop();
            int a = st.pop();
            st.push(a || b);
        }
        else if (c == '^') {
            int b = st.pop();
            int a = st.pop();
            st.push(a ^ b); // XOR
        }
    }
    
    return st.pop();
}

int main() {
    string expr;
    getline(cin, expr);
    
    string rpn = toRPN(expr);
    cout << evalRPN(rpn) << endl;
    
    return 0;
}
#include <iostream>
#include <string>
#include <stack>
#include <sstream>
#include <cctype>

using namespace std;

// Структура узла с строковым значением
struct Node {
    string data;
    Node* next;
    Node(const string& value) : data(value), next(nullptr) {}
};

// Стек для строк
struct StringStack {
    Node* top;
    
    StringStack() : top(nullptr) {}
    
    void push(const string& value) {
        Node* newNode = new Node(value);
        newNode->next = top;
        top = newNode;
    }
    
    string pop() {
        string value = top->data;
        Node* temp = top;
        top = top->next;
        delete temp;
        return value;
    }
    
    string peek() {
        return top->data;
    }
    
    bool isEmpty() {
        return top == nullptr;
    }
};

// Функция 1: Преобразование в обратную польскую запись
string toRPN(const string& expression) {
    StringStack operators;
    string output;
    
    for (size_t i = 0; i < expression.length(); i++) {
        char c = expression[i];
        
        // Если число
        if (isdigit(c)) {
            while (i < expression.length() && isdigit(expression[i])) {
                output += expression[i];
                i++;
            }
            output += ' ';
            i--;
        }
        // Если скобка открывающая
        else if (c == '(') {
            operators.push(string(1, c));
        }
        // Если скобка закрывающая
        else if (c == ')') {
            while (operators.peek() != "(") {
                output += operators.pop();
                output += ' ';
            }
            operators.pop(); // Удаляем '('
        }
        // Если оператор
        else if (c == '+' || c == '-' || c == '*' || c == '/') {
            // Определяем приоритет
            int priority = (c == '+' || c == '-') ? 1 : 2;
            
            // Выталкиваем операторы с более высоким или равным приоритетом
            while (!operators.isEmpty() && operators.peek() != "(") {
                string topOp = operators.peek();
                int topPriority = (topOp == "+" || topOp == "-") ? 1 : 2;
                if (topPriority >= priority) {
                    output += operators.pop();
                    output += ' ';
                } else {
                    break;
                }
            }
            operators.push(string(1, c));
        }
    }
    
    // Выталкиваем оставшиеся операторы
    while (!operators.isEmpty()) {
        output += operators.pop();
        output += ' ';
    }
    
    return output;
}

// Функция 2: Вычисление обратной польской записи
int evaluateRPN(const string& rpn) {
    stack<int> values;
    stringstream ss(rpn);
    string token;
    
    while (ss >> token) {
        // Если число
        if (isdigit(token[0])) {
            values.push(stoi(token));
        }
        // Если оператор
        else {
            int b = values.top(); values.pop();
            int a = values.top(); values.pop();
            
            if (token == "+") values.push(a + b);
            else if (token == "-") values.push(a - b);
            else if (token == "*") values.push(a * b);
            else if (token == "/") values.push(a / b);
        }
    }
    
    return values.top();
}

// Главная функция
int main() {
    string expression;
    cout << "Enter expression: ";
    getline(cin, expression);
    
    string rpn = toRPN(expression);
    cout << "RPN: " << rpn << endl;
    
    int result = evaluateRPN(rpn);
    cout << "Result: " << result << endl;
    
    return 0;
}
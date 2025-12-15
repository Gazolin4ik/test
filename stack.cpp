#include <iostream>

using namespace std;

const int MAX_SIZE = 100; 

class Stack {
private:
    int data[MAX_SIZE]; 
    int topIndex;       

public:
    Stack() : topIndex(-1) {}

    void push(int value) {
        if (isFull()) {
            cout << "Стек переполнен! Невозможно добавить элемент." << endl;
            return;
        }
        data[++topIndex] = value; 
    }

    void pop() {
        if (isEmpty()) {
            cout << "Стек пуст! Невозможно удалить элемент." << endl;
            return;
        }
        topIndex--; 
    }

    int top() {
        if (isEmpty()) {
            cout << "Стек пуст! Нет элементов для просмотра." << endl;
            return -1; // Возвращаем значение по умолчанию
        }
        return data[topIndex];
    }

    bool isEmpty() {
        return topIndex == -1;
    }

    bool isFull() {
        return topIndex == MAX_SIZE - 1;
    }

    void print() {
        if (isEmpty()) {
            cout << "Стек пуст!" << endl;
            return;
        }
        cout << "Содержимое стека: ";
        for (int i = 0; i <= topIndex; i++) {
            cout << data[i] << " ";
        }
        cout << endl;
    }
};

int main() {
    Stack stack;
    
    cout << "=== Демонстрация работы стека ===" << endl << endl;
    
    // Добавляем элементы в стек
    cout << "Добавляем элементы в стек:" << endl;
    stack.push(10);
    stack.print();
    
    stack.push(20);
    stack.print();
    
    stack.push(30);
    stack.print();
    
    stack.push(40);
    stack.print();
    
    cout << "\nВерхний элемент: " << stack.top() << endl;
    
    // Удаляем элементы из стека
    cout << "\nУдаляем элементы из стека:" << endl;
    while (!stack.isEmpty()) {
        cout << "Удален элемент: " << stack.top() << endl;
        stack.pop();
        stack.print();
    }
    
    // Проверка на пустой стек
    cout << "\nПопытка получить элемент из пустого стека:" << endl;
    stack.top();
    
    return 0;
}

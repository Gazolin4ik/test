#include <iostream>

using namespace std;

// Узел односвязного списка
struct Node {
    int data;
    Node* next;
    
    Node(int value) : data(value), next(nullptr) {}
};

class LinkedList {
private:
    Node* head; // Указатель на первый узел

public:
    LinkedList() : head(nullptr) {}

    // Добавить элемент в начало списка
    void pushFront(int value) {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
    }

    // Добавить элемент в конец списка
    void pushBack(int value) {
        Node* newNode = new Node(value);
        if (head == nullptr) {
            head = newNode;
            return;
        }
        Node* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newNode;
    }

    // Удалить элемент из начала списка
    void popFront() {
        if (isEmpty()) {
            cout << "Список пуст! Невозможно удалить элемент." << endl;
            return;
        }
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    // Удалить элемент по значению
    void remove(int value) {
        if (isEmpty()) {
            cout << "Список пуст! Невозможно удалить элемент." << endl;
            return;
        }
        
        if (head->data == value) {
            popFront();
            return;
        }
        
        Node* current = head;
        while (current->next != nullptr && current->next->data != value) {
            current = current->next;
        }
        
        if (current->next != nullptr) {
            Node* temp = current->next;
            current->next = current->next->next;
            delete temp;
        } else {
            cout << "Элемент " << value << " не найден в списке." << endl;
        }
    }

    // Проверить, пуст ли список
    bool isEmpty() {
        return head == nullptr;
    }

    // Получить первый элемент
    int front() {
        if (isEmpty()) {
            cout << "Список пуст! Нет элементов для просмотра." << endl;
            return -1;
        }
        return head->data;
    }

    // Вывести все элементы списка
    void print() {
        if (isEmpty()) {
            cout << "Список пуст!" << endl;
            return;
        }
        cout << "Содержимое списка: ";
        Node* current = head;
        while (current != nullptr) {
            cout << current->data;
            if (current->next != nullptr) {
                cout << " -> ";
            }
            current = current->next;
        }
        cout << endl;
    }

    // Деструктор для освобождения памяти
    ~LinkedList() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

int main() {
    LinkedList list;
    
    cout << "=== Демонстрация работы односвязного списка ===" << endl << endl;
    
    // Добавляем элементы в конец
    cout << "Добавляем элементы в конец списка:" << endl;
    list.pushBack(10);
    list.print();
    
    list.pushBack(20);
    list.print();
    
    list.pushBack(30);
    list.print();
    
    // Добавляем элементы в начало
    cout << "\nДобавляем элементы в начало списка:" << endl;
    list.pushFront(5);
    list.print();
    
    list.pushFront(1);
    list.print();
    
    cout << "\nПервый элемент: " << list.front() << endl;
    
    // Удаляем элементы
    cout << "\nУдаляем элементы из списка:" << endl;
    cout << "Удаляем первый элемент:" << endl;
    list.popFront();
    list.print();
    
    cout << "\nУдаляем элемент со значением 20:" << endl;
    list.remove(20);
    list.print();
    
    cout << "\nУдаляем все оставшиеся элементы:" << endl;
    while (!list.isEmpty()) {
        cout << "Удален элемент: " << list.front() << endl;
        list.popFront();
        list.print();
    }
    
    return 0;
}


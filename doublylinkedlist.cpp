#include <iostream>

using namespace std;

// Узел двухсвязного списка
struct Node {
    int data;
    Node* next;  // Указатель на следующий узел
    Node* prev;  // Указатель на предыдущий узел
    
    Node(int value) : data(value), next(nullptr), prev(nullptr) {}
};

class DoublyLinkedList {
private:
    Node* head; // Указатель на первый узел
    Node* tail; // Указатель на последний узел

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr) {}

    // Добавить элемент в начало списка
    void pushFront(int value) {
        Node* newNode = new Node(value);
        if (isEmpty()) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
    }

    // Добавить элемент в конец списка
    void pushBack(int value) {
        Node* newNode = new Node(value);
        if (isEmpty()) {
            head = tail = newNode;
        } else {
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
    }

    // Удалить элемент из начала списка
    void popFront() {
        if (isEmpty()) {
            cout << "Список пуст! Невозможно удалить элемент." << endl;
            return;
        }
        if (head == tail) {
            delete head;
            head = tail = nullptr;
        } else {
            Node* temp = head;
            head = head->next;
            head->prev = nullptr;
            delete temp;
        }
    }

    // Удалить элемент из конца списка
    void popBack() {
        if (isEmpty()) {
            cout << "Список пуст! Невозможно удалить элемент." << endl;
            return;
        }
        if (head == tail) {
            delete head;
            head = tail = nullptr;
        } else {
            Node* temp = tail;
            tail = tail->prev;
            tail->next = nullptr;
            delete temp;
        }
    }

    // Удалить элемент по значению
    void remove(int value) {
        if (isEmpty()) {
            cout << "Список пуст! Невозможно удалить элемент." << endl;
            return;
        }
        
        Node* current = head;
        while (current != nullptr && current->data != value) {
            current = current->next;
        }
        
        if (current == nullptr) {
            cout << "Элемент " << value << " не найден в списке." << endl;
            return;
        }
        
        if (current == head) {
            popFront();
        } else if (current == tail) {
            popBack();
        } else {
            current->prev->next = current->next;
            current->next->prev = current->prev;
            delete current;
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

    // Получить последний элемент
    int back() {
        if (isEmpty()) {
            cout << "Список пуст! Нет элементов для просмотра." << endl;
            return -1;
        }
        return tail->data;
    }

    // Вывести все элементы списка от начала к концу
    void printForward() {
        if (isEmpty()) {
            cout << "Список пуст!" << endl;
            return;
        }
        cout << "Содержимое списка (от начала к концу): ";
        Node* current = head;
        while (current != nullptr) {
            cout << current->data;
            if (current->next != nullptr) {
                cout << " <-> ";
            }
            current = current->next;
        }
        cout << endl;
    }

    // Вывести все элементы списка от конца к началу
    void printBackward() {
        if (isEmpty()) {
            cout << "Список пуст!" << endl;
            return;
        }
        cout << "Содержимое списка (от конца к началу): ";
        Node* current = tail;
        while (current != nullptr) {
            cout << current->data;
            if (current->prev != nullptr) {
                cout << " <-> ";
            }
            current = current->prev;
        }
        cout << endl;
    }

    // Деструктор для освобождения памяти
    ~DoublyLinkedList() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

int main() {
    DoublyLinkedList list;
    
    cout << "=== Демонстрация работы двухсвязного списка ===" << endl << endl;
    
    // Добавляем элементы в конец
    cout << "Добавляем элементы в конец списка:" << endl;
    list.pushBack(10);
    list.printForward();
    
    list.pushBack(20);
    list.printForward();
    
    list.pushBack(30);
    list.printForward();
    
    // Добавляем элементы в начало
    cout << "\nДобавляем элементы в начало списка:" << endl;
    list.pushFront(5);
    list.printForward();
    
    list.pushFront(1);
    list.printForward();
    
    cout << "\nПервый элемент: " << list.front() << endl;
    cout << "Последний элемент: " << list.back() << endl;
    
    // Выводим в обратном порядке
    cout << "\nВывод списка в обратном порядке:" << endl;
    list.printBackward();
    
    // Удаляем элементы
    cout << "\nУдаляем элементы из списка:" << endl;
    cout << "Удаляем первый элемент:" << endl;
    list.popFront();
    list.printForward();
    
    cout << "\nУдаляем последний элемент:" << endl;
    list.popBack();
    list.printForward();
    
    cout << "\nУдаляем элемент со значением 20:" << endl;
    list.remove(20);
    list.printForward();
    
    cout << "\nУдаляем все оставшиеся элементы:" << endl;
    while (!list.isEmpty()) {
        cout << "Удален элемент: " << list.front() << endl;
        list.popFront();
        list.printForward();
    }
    
    return 0;
}


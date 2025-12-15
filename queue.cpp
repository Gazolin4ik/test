#include <iostream>

using namespace std;

const int MAX_SIZE = 100; 

class Queue {
private:
    int data[MAX_SIZE]; 
    int frontIndex;     // Индекс начала очереди
    int rearIndex;      // Индекс конца очереди
    int count;          // Количество элементов в очереди

public:
    Queue() : frontIndex(0), rearIndex(-1), count(0) {}

    void enqueue(int value) {
        if (isFull()) {
            cout << "Очередь переполнена! Невозможно добавить элемент." << endl;
            return;
        }
        rearIndex = (rearIndex + 1) % MAX_SIZE; // Циклический массив
        data[rearIndex] = value;
        count++;
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Очередь пуста! Невозможно удалить элемент." << endl;
            return;
        }
        frontIndex = (frontIndex + 1) % MAX_SIZE; // Циклический массив
        count--;
    }

    int front() {
        if (isEmpty()) {
            cout << "Очередь пуста! Нет элементов для просмотра." << endl;
            return -1; // Возвращаем значение по умолчанию
        }
        return data[frontIndex];
    }

    bool isEmpty() {
        return count == 0;
    }

    bool isFull() {
        return count == MAX_SIZE;
    }

    void print() {
        if (isEmpty()) {
            cout << "Очередь пуста!" << endl;
            return;
        }
        cout << "Содержимое очереди (от начала к концу): ";
        int current = frontIndex;
        for (int i = 0; i < count; i++) {
            cout << data[current] << " ";
            current = (current + 1) % MAX_SIZE;
        }
        cout << endl;
    }
};

int main() {
    Queue queue;
    
    cout << "=== Демонстрация работы очереди ===" << endl << endl;
    
    // Добавляем элементы в очередь
    cout << "Добавляем элементы в очередь:" << endl;
    queue.enqueue(10);
    queue.print();
    
    queue.enqueue(20);
    queue.print();
    
    queue.enqueue(30);
    queue.print();
    
    queue.enqueue(40);
    queue.print();
    
    cout << "\nПервый элемент (front): " << queue.front() << endl;
    
    // Удаляем элементы из очереди
    cout << "\nУдаляем элементы из очереди:" << endl;
    while (!queue.isEmpty()) {
        cout << "Удален элемент: " << queue.front() << endl;
        queue.dequeue();
        queue.print();
    }
    
    // Проверка на пустую очередь
    cout << "\nПопытка получить элемент из пустой очереди:" << endl;
    queue.front();
    
    return 0;
}


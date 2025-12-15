#include <iostream>
#include <vector>

using namespace std;

// Функция для пузырьковой сортировки
void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    
    // Внешний цикл для проходов по массиву
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false; // Флаг для оптимизации
        
        // Внутренний цикл для сравнения соседних элементов
        for (int j = 0; j < n - i - 1; j++) {
            // Если текущий элемент больше следующего, меняем их местами
            if (arr[j] > arr[j + 1]) {
                // Обмен через временную переменную
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = true;
            }
        }
        
        // Если за проход не было обменов, массив уже отсортирован
        if (!swapped) {
            break;
        }
    }
}

// Функция для вывода массива
void printArray(const vector<int>& arr) {
    for (int i = 0; i < arr.size(); i++) {
        cout << arr[i];
        if (i < arr.size() - 1) {
            cout << " ";
        }
    }
    cout << endl;
}

int main() {
    // Пример использования
    vector<int> arr = {64, 34, 25, 12, 22, 11, 90, 5};
    
    cout << "Исходный массив: ";
    printArray(arr);
    
    bubbleSort(arr);
    
    cout << "Отсортированный массив: ";
    printArray(arr);
    
    return 0;
}


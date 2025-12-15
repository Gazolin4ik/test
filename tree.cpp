#include <iostream>

using namespace std;

// Узел бинарного дерева
struct TreeNode {
    int data;
    TreeNode* left;   // Указатель на левого потомка
    TreeNode* right;  // Указатель на правого потомка
    
    TreeNode(int value) : data(value), left(nullptr), right(nullptr) {}
};

class BinarySearchTree {
private:
    TreeNode* root; // Корень дерева

    // Вспомогательная функция для вставки
    TreeNode* insertHelper(TreeNode* node, int value) {
        if (node == nullptr) {
            return new TreeNode(value);
        }
        
        if (value < node->data) {
            node->left = insertHelper(node->left, value);
        } else if (value > node->data) {
            node->right = insertHelper(node->right, value);
        }
        
        return node;
    }

    // Вспомогательная функция для поиска
    TreeNode* searchHelper(TreeNode* node, int value) {
        if (node == nullptr || node->data == value) {
            return node;
        }
        
        if (value < node->data) {
            return searchHelper(node->left, value);
        } else {
            return searchHelper(node->right, value);
        }
    }

    // Найти минимальный узел в поддереве
    TreeNode* findMin(TreeNode* node) {
        while (node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    // Вспомогательная функция для удаления
    TreeNode* removeHelper(TreeNode* node, int value) {
        if (node == nullptr) {
            return node;
        }
        
        if (value < node->data) {
            node->left = removeHelper(node->left, value);
        } else if (value > node->data) {
            node->right = removeHelper(node->right, value);
        } else {
            // Узел найден, нужно его удалить
            if (node->left == nullptr) {
                TreeNode* temp = node->right;
                delete node;
                return temp;
            } else if (node->right == nullptr) {
                TreeNode* temp = node->left;
                delete node;
                return temp;
            }
            
            // Узел имеет двух потомков
            TreeNode* temp = findMin(node->right);
            node->data = temp->data;
            node->right = removeHelper(node->right, temp->data);
        }
        
        return node;
    }

    // Обход дерева в порядке: левое поддерево -> корень -> правое поддерево (inorder)
    void inorderHelper(TreeNode* node) {
        if (node != nullptr) {
            inorderHelper(node->left);
            cout << node->data << " ";
            inorderHelper(node->right);
        }
    }

    // Обход дерева в порядке: корень -> левое поддерево -> правое поддерево (preorder)
    void preorderHelper(TreeNode* node) {
        if (node != nullptr) {
            cout << node->data << " ";
            preorderHelper(node->left);
            preorderHelper(node->right);
        }
    }

    // Обход дерева в порядке: левое поддерево -> правое поддерево -> корень (postorder)
    void postorderHelper(TreeNode* node) {
        if (node != nullptr) {
            postorderHelper(node->left);
            postorderHelper(node->right);
            cout << node->data << " ";
        }
    }

    // Получить высоту дерева
    int getHeight(TreeNode* node) {
        if (node == nullptr) {
            return 0;
        }
        int leftHeight = getHeight(node->left);
        int rightHeight = getHeight(node->right);
        return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
    }

    // Вспомогательная функция для вывода дерева (горизонтальная визуализация)
    void printTreeHelper(TreeNode* node, string prefix, bool isLast) {
        if (node == nullptr) {
            return;
        }
        
        cout << prefix;
        cout << (isLast ? "└── " : "├── ");
        cout << "[" << node->data << "]" << endl;
        
        if (node->left == nullptr && node->right == nullptr) {
            return;
        }
        
        string newPrefix = prefix + (isLast ? "    " : "│   ");
        
        if (node->right != nullptr && node->left != nullptr) {
            printTreeHelper(node->right, newPrefix, false);
            printTreeHelper(node->left, newPrefix, true);
        } else if (node->right != nullptr) {
            printTreeHelper(node->right, newPrefix, true);
        } else if (node->left != nullptr) {
            printTreeHelper(node->left, newPrefix, true);
        }
    }

    // Альтернативная визуализация (вертикальная, повернутая на 90 градусов)
    void printVerticalHelper(TreeNode* node, int space, bool showConnections) {
        if (node == nullptr) {
            return;
        }
        
        space += 6;
        
        printVerticalHelper(node->right, space, true);
        
        cout << endl;
        for (int i = 6; i < space; i++) {
            cout << " ";
        }
        
        if (showConnections && space > 6) {
            cout << "┌───";
        }
        cout << "[" << node->data << "]";
        if (node->left != nullptr || node->right != nullptr) {
            cout << "───┐";
        }
        
        printVerticalHelper(node->left, space, false);
    }

    // Освобождение памяти
    void destroyTree(TreeNode* node) {
        if (node != nullptr) {
            destroyTree(node->left);
            destroyTree(node->right);
            delete node;
        }
    }

public:
    BinarySearchTree() : root(nullptr) {}

    // Вставить элемент в дерево
    void insert(int value) {
        root = insertHelper(root, value);
    }

    // Найти элемент в дереве
    bool search(int value) {
        TreeNode* result = searchHelper(root, value);
        return result != nullptr;
    }

    // Удалить элемент из дерева
    void remove(int value) {
        if (!search(value)) {
            cout << "Элемент " << value << " не найден в дереве." << endl;
            return;
        }
        root = removeHelper(root, value);
    }

    // Проверить, пусто ли дерево
    bool isEmpty() {
        return root == nullptr;
    }

    // Обход в порядке inorder (отсортированный порядок)
    void inorder() {
        if (isEmpty()) {
            cout << "Дерево пусто!" << endl;
            return;
        }
        cout << "  ↳ Inorder обход (отсортированный): ";
        inorderHelper(root);
        cout << endl;
    }

    // Обход в порядке preorder
    void preorder() {
        if (isEmpty()) {
            cout << "Дерево пусто!" << endl;
            return;
        }
        cout << "  ↳ Preorder обход: ";
        preorderHelper(root);
        cout << endl;
    }

    // Обход в порядке postorder
    void postorder() {
        if (isEmpty()) {
            cout << "Дерево пусто!" << endl;
            return;
        }
        cout << "  ↳ Postorder обход: ";
        postorderHelper(root);
        cout << endl;
    }

    // Вывести дерево (горизонтальная визуализация)
    void print() {
        if (isEmpty()) {
            cout << "┌─────────────────┐" << endl;
            cout << "│  Дерево пусто!  │" << endl;
            cout << "└─────────────────┘" << endl;
            return;
        }
        cout << "\n╔════════════════════════════════════════╗" << endl;
        cout << "║     Визуализация бинарного дерева      ║" << endl;
        cout << "╚════════════════════════════════════════╝" << endl;
        cout << "\nКорень дерева:" << endl;
        printTreeHelper(root, "", true);
        cout << endl;
    }

    // Вывести дерево вертикально (альтернативный вид)
    void printVertical() {
        if (isEmpty()) {
            cout << "Дерево пусто!" << endl;
            return;
        }
        cout << "\nВертикальная визуализация (повернуто на 90°):" << endl;
        printVerticalHelper(root, 0, false);
        cout << endl << endl;
    }

    // Деструктор
    ~BinarySearchTree() {
        destroyTree(root);
    }
};

int main() {
    BinarySearchTree tree;
    
    cout << "╔══════════════════════════════════════════════════════════╗" << endl;
    cout << "║  Демонстрация работы бинарного дерева поиска (BST)      ║" << endl;
    cout << "╚══════════════════════════════════════════════════════════╝" << endl << endl;
    
    // Вставляем элементы
    cout << "┌─────────────────────────────────────────────────────────┐" << endl;
    cout << "│  Шаг 1: Вставка элементов в дерево                       │" << endl;
    cout << "└─────────────────────────────────────────────────────────┘" << endl;
    int values[] = {50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45};
    cout << "Вставляем: ";
    for (int i = 0; i < 11; i++) {
        tree.insert(values[i]);
        cout << values[i];
        if (i < 10) cout << ", ";
    }
    cout << endl << endl;
    
    // Выводим дерево
    tree.print();
    
    // Различные обходы дерева
    cout << "┌─────────────────────────────────────────────────────────┐" << endl;
    cout << "│  Шаг 2: Обходы дерева                                     │" << endl;
    cout << "└─────────────────────────────────────────────────────────┘" << endl;
    tree.inorder();
    tree.preorder();
    tree.postorder();
    cout << endl;
    
    // Поиск элементов
    cout << "┌─────────────────────────────────────────────────────────┐" << endl;
    cout << "│  Шаг 3: Поиск элементов                                  │" << endl;
    cout << "└─────────────────────────────────────────────────────────┘" << endl;
    int searchValues[] = {30, 25, 100, 50};
    for (int i = 0; i < 4; i++) {
        if (tree.search(searchValues[i])) {
            cout << "  ✓ Элемент " << searchValues[i] << " найден в дереве" << endl;
        } else {
            cout << "  ✗ Элемент " << searchValues[i] << " не найден в дереве" << endl;
        }
    }
    cout << endl;
    
    // Удаление элементов
    cout << "┌─────────────────────────────────────────────────────────┐" << endl;
    cout << "│  Шаг 4: Удаление элементов                               │" << endl;
    cout << "└─────────────────────────────────────────────────────────┘" << endl;
    
    cout << "\n  → Удаляем элемент 20 (лист):" << endl;
    tree.remove(20);
    tree.inorder();
    tree.print();
    
    cout << "\n  → Удаляем элемент 30 (узел с одним потомком):" << endl;
    tree.remove(30);
    tree.inorder();
    tree.print();
    
    cout << "\n  → Удаляем элемент 50 (корень, узел с двумя потомками):" << endl;
    tree.remove(50);
    tree.inorder();
    tree.print();
    
    cout << "\n╔══════════════════════════════════════════════════════════╗" << endl;
    cout << "║  Демонстрация завершена!                                 ║" << endl;
    cout << "╚══════════════════════════════════════════════════════════╝" << endl;
    
    return 0;
}


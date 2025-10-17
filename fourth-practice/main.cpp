#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>

using namespace std;

// Структура узла бинарного дерева
struct TreeNode {
    string data;
    TreeNode* left;
    TreeNode* right;
    
    TreeNode(const string& value) : data(value), left(nullptr), right(nullptr) {}
};

class BST {
private:
    TreeNode* root;
    
    // Вспомогательная функция для вставки элемента
    TreeNode* insert(TreeNode* node, const string& value) {
        if (node == nullptr) {
            return new TreeNode(value);
        }
        
        if (value < node->data) {
            node->left = insert(node->left, value);
        } else if (value > node->data) {
            node->right = insert(node->right, value);
        }
        // Если значение уже существует, не добавляем дубликат
        
        return node;
    }
    
    // Прямой обход (preorder): корень -> левое -> правое
    void preorderTraversal(TreeNode* node, ofstream& file) {
        if (node != nullptr) {
            file << node->data << " ";
            preorderTraversal(node->left, file);
            preorderTraversal(node->right, file);
        }
    }
    
    // Симметричный обход (inorder): левое -> корень -> правое
    void inorderTraversal(TreeNode* node, ofstream& file) {
        if (node != nullptr) {
            inorderTraversal(node->left, file);
            file << node->data << " ";
            inorderTraversal(node->right, file);
        }
    }
    
    // Обратный обход (postorder): левое -> правое -> корень
    void postorderTraversal(TreeNode* node, ofstream& file) {
        if (node != nullptr) {
            postorderTraversal(node->left, file);
            postorderTraversal(node->right, file);
            file << node->data << " ";
        }
    }
    
    // Вычисление высоты дерева
    int calculateHeight(TreeNode* node) {
        if (node == nullptr) {
            return 0;
        }
        
        int leftHeight = calculateHeight(node->left);
        int rightHeight = calculateHeight(node->right);
        
        return 1 + max(leftHeight, rightHeight);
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
    BST() : root(nullptr) {}
    
    ~BST() {
        destroyTree(root);
    }
    
    // Задание 1: Построение дерева по файлу данных
    void buildFromFile(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "Ошибка: не удается открыть файл " << filename << endl;
            return;
        }
        
        string word;
        while (file >> word) {
            root = insert(root, word);
        }
        
        file.close();
        cout << "Дерево успешно построено из файла " << filename << endl;
    }
    
    // Задание 2: Применение процедур обходов с сохранением в файл
    void saveTraversals(const string& outputFile) {
        ofstream file(outputFile);
        if (!file.is_open()) {
            cout << "Ошибка: не удается создать файл " << outputFile << endl;
            return;
        }
        
        file << "Прямой обход (preorder): ";
        preorderTraversal(root, file);
        file << endl;
        
        file << "Симметричный обход (inorder): ";
        inorderTraversal(root, file);
        file << endl;
        
        file << "Обратный обход (postorder): ";
        postorderTraversal(root, file);
        file << endl;
        
        file.close();
        cout << "Результаты обходов сохранены в файл " << outputFile << endl;
    }
    
    // Задание 3: Подсчет высоты дерева
    int getHeight() {
        return calculateHeight(root);
    }
    
    // Дополнительная функция для вывода дерева на экран (симметричный обход)
    void printInorder() {
        cout << "Содержимое дерева (отсортированное): ";
        printInorderHelper(root);
        cout << endl;
    }
    
private:
    void printInorderHelper(TreeNode* node) {
        if (node != nullptr) {
            printInorderHelper(node->left);
            cout << node->data << " ";
            printInorderHelper(node->right);
        }
    }
};

int main() {
    BST tree;
    
    cout << "=== Лабораторная работа №4: Сортирующее бинарное дерево ===" << endl;
    
    // Проверка существования файла с данными
    string inputFilename = "input_data.txt";
    ifstream checkFile(inputFilename);
    
    if (!checkFile.is_open()) {
        // Создание файла с тестовыми данными только если его нет
        cout << "Файл " << inputFilename << " не найден. Создаем тестовый файл..." << endl;
        ofstream testFile(inputFilename);
        if (testFile.is_open()) {
            testFile << "apple banana cherry date elderberry fig grape\n";
            testFile << "10 5 15 3 7 12 18 1 6 8 11 13 16 20\n";
            testFile << "programming data structures algorithms sorting\n";
            testFile.close();
            cout << "Создан тестовый файл " << inputFilename << endl;
        }
    } else {
        checkFile.close();
        cout << "Используется существующий файл " << inputFilename << endl;
    }
    
    // Задание 1: Построение дерева
    cout << "\n--- Задание 1: Построение дерева ---" << endl;
    tree.buildFromFile(inputFilename);
    
    // Вывод содержимого дерева
    tree.printInorder();
    
    // Задание 2: Обходы дерева
    cout << "\n--- Задание 2: Обходы дерева ---" << endl;
    string outputFilename = "traversals_output.txt";
    tree.saveTraversals(outputFilename);
    
    // Задание 3: Высота дерева
    cout << "\n--- Задание 3: Высота дерева ---" << endl;
    int height = tree.getHeight();
    cout << "Высота дерева: " << height << endl;
    
    // Сохранение высоты в файл
    ofstream heightFile("height_output.txt");
    if (heightFile.is_open()) {
        heightFile << "Высота бинарного дерева: " << height << endl;
        heightFile.close();
        cout << "Высота дерева сохранена в файл height_output.txt" << endl;
    }
    
    cout << "\nВсе задания выполнены!" << endl;
    
    return 0;
}

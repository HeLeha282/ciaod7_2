#include "WorkWithTree.h"
using namespace std;

// функция для рекурсивного удаления дерева
void WorkWithTree::deleteTree(Node* node) {
    if (node) {//если не nullptr
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }
}

// Рекурсивное построение дерева
// Формат: <формула>::=цифра | (<формула><знак операции><формула>)
Node* WorkWithTree::buildTreeRecursive(const string& expression, int& index) {
    if (index >= expression.length()) {
        return nullptr;
    }

    char current = expression[index];

    if (isdigit(current)) {
        // если цифра
        string number;
        while (index < expression.length() && isdigit(expression[index])) {
            number += expression[index];
            index++;
        }
        return new Node(number);
    }
    else if (current == '(') {
        // если начинается подвыражение
        index++; // Пропускаем '('
        Node* left = buildTreeRecursive(expression, index);

        // ожидаем знак операции
        char op = expression[index];
        index++;
        Node* opNode = new Node(string(1, op));
        opNode->left = left;

        Node* right = buildTreeRecursive(expression, index);
        opNode->right = right;

        if (expression[index] == ')') {
            index++; // пропускаю ')'
        }
        return opNode;
    }
    return nullptr;
}

// Вывод структуры дерева 
void WorkWithTree::displayTreeRecursive(Node* node, int level) {
    if (node) {
        string indent(level * 4, ' ');


        cout << indent << "|---" << "[" << node->data << "]" << endl;

        displayTreeRecursive(node->right, level + 1);
        displayTreeRecursive(node->left, level + 1);
    }
}

// Подсчет узлов с заданным значением
int WorkWithTree::countNodesWithValueRecursive(Node* node, int targetValue) {
    if (!node) {
        return 0;
    }

    int count = 0;
    // проверка, является ли узел листом и совпадает ли значение
    if (isdigit(node->data[0])) {
        try {
            if (stoi(node->data) == targetValue) {
                count = 1;
            }
        }
        catch (...) {
            //игнорирую ошибки , если это не число
        }
    }

    return count +
        countNodesWithValueRecursive(node->left, targetValue) +
        countNodesWithValueRecursive(node->right, targetValue);
}

// Находит глубину самого левого листа, нужно для проверки деорева на полноту
int WorkWithTree::depth(Node* node) {
    int d = 0;
    while (node != nullptr) {
        d++;
        node = node->left;
    }
    return d;
}

// проверка дерева на полноту:
// Дерево полное, если
// 1. Все внутренние узлы имеют 2 потомка.
// 2. Все листья находятся на одной глубине (равной глубине самого левого листа).
bool WorkWithTree::isCompleteRecursive(Node* node, int d, int level) {
    if (!node) {
        return true; // Пустое поддерево
    }

    // Если это лист
    if (!node->left && !node->right) {
        return (level == d - 1); //проверка, находится ли на уровне d-1
    }

    // если это внутренний узел с одним потомком , то возвращаем false
    if (!node->left || !node->right) {
        return false;
    }

    // рекусривная проверка поддеревев
    return isCompleteRecursive(node->left, d, level + 1) &&
        isCompleteRecursive(node->right, d, level + 1);
}

// поиск максимального значения
int WorkWithTree::findMaxRecursive(Node* node, int& currentMax) {
    if (!node) {
        return currentMax;
    }

    // Проверяем, является ли узел листом (операндом - числом)
    if (isdigit(node->data[0])) {
        try {
            currentMax = max(currentMax, stoi(node->data));
        }
        catch (...) {
            // Игнорируем ошибки преобразования
        }
    }

    findMaxRecursive(node->left, currentMax);
    findMaxRecursive(node->right, currentMax);

    return currentMax;
}



WorkWithTree::WorkWithTree() : root(nullptr)
{
}


void WorkWithTree::createTree(const string& expression) {
    deleteTree(root); // удаленгие старого дерева, если оно есть
    int index = 0;
    root = buildTreeRecursive(expression, index);
    if (root) {
        cout << "Дерево успешно построено из выражения: " << expression << endl;
    }
    else {
        cout << "Ошибка при построении дерева. Проверьте формат выражения." << endl;
    }
}

void WorkWithTree::displayTree() {
    if (!root) {
        cout << "Дерево пусто." << endl;
        return;
    }
    cout << "\nСтруктура дерева выражений:\n";
    displayTreeRecursive(root, 0);
    cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~" << endl;

}

// функция 1: определить, сколько узлов дерева содержат заданное значение
int WorkWithTree::countNodesWithValue(int targetValue) {
    if (!root) return 0;
    return countNodesWithValueRecursive(root, targetValue);
}

// функция 2: Определить, является ли дерево полным (perfect)
bool WorkWithTree::isComplete() {
    if (!root) return true; // пустое дерево - полное
    int d = depth(root);
    return isCompleteRecursive(root, d);
}

// функция 3: найти максимальное значение, хранящееся в узлах дерева 
int WorkWithTree::findMaxValue() {
    if (!root) {
        cout << "Дерево пусто. Максимальное значение не может быть найдено." << endl;
        return -1;
    }

    int currentMax = -2147483648; // INT_MIN
    return findMaxRecursive(root, currentMax);
}
WorkWithTree::~WorkWithTree()
{
    deleteTree(root);
}

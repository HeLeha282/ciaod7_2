#include <iostream>
#include <string>
#include <sstream>
#include <algorithm>
#include <cmath>

#include "WorkWithTree.h"
using namespace std;


int main() {
    setlocale(LC_ALL, "ru-RU");
    WorkWithTree tree;
    string currentExpression = "Нет";

    // Тестовые примеры
    string test1 = "(5+3)";
    string test2 = "((5+3)*((12-2)/(3+2)))";//вывод делает специально сначала правое потом левое поддерво, но при этом 
    //если бы мы захотели посчитать значение выражения по дереву , то левый это первый операнд, а правый второй операнд
    //не наоборот
    string test3 = "((2+3)*(4-1))"; // полное дерево глубины 2
    string test4 = "((2+3)+4)";  //неполное дерево

    int choice;
    do {
        cout << "\n==============================================" << endl;
        cout << "Управление бинарным деревом выражений" << endl;
        cout << "Текущее выражение: " << currentExpression << endl;
        cout << "----------------------------------------------" << endl;
        cout << "1. Создать дерево (1.1)" << endl;
        cout << "2. Вывести дерево на экран (1.2)" << endl;
        cout << "3. Определить, сколько узлов содержат заданное значение (2.1)" << endl;
        cout << "4. Определить, является ли дерево полным (2.2)" << endl;
        cout << "5. Найти максимальное значение (2.3)" << endl;
        cout << "6. Запустить тестовые примеры (Тестирование 2.2)" << endl;
        cout << "0. Выход" << endl;
        cout << "----------------------------------------------" << endl;
        cout << "Введите ваш выбор: ";

        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Очистка буфера

        switch (choice) {
        case 1: {
            cout << "Введите выражение (например, ((5+3)*(12/3))): ";
            string inputExpr;
            getline(cin, inputExpr);
            // Удаляем пробелы для корректного парсинга
            // remove_if удаляет переносит пробелы в конец строки и возвращает итератор на первый пробел
            // erase удаляет от этого итератора до inputExpr.end() (конца строки).
            inputExpr.erase(remove_if(inputExpr.begin(), inputExpr.end(), ::isspace), inputExpr.end());
            tree.createTree(inputExpr);
            currentExpression = inputExpr;
            break;
        }
        case 2:
            tree.displayTree();
            break;
        case 3: {
            cout << "Введите число для поиска: ";
            int target;
            if (!(cin >> target)) {
                cout << "некорректный ввод" << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }
            int count = tree.countNodesWithValue(target);
            cout << "Узлов со значением " << target << ": " << count << " шт." << endl;
            break;
        }
        case 4: {
            bool complete = tree.isComplete();
            cout << "Дерево " << (complete ? "ЯВЛЯЕТСЯ" : "НЕ ЯВЛЯЕТСЯ") << " полным" << endl;
            break;
        }
        case 5: {
            int maxValue = tree.findMaxValue();
            if (maxValue != -1) {
                cout << "Максимальное числовое значение в узлах дерева = " << maxValue << "" << endl;
            }
            break;
        }
        case 6:
            cout << "\n\n\n=== ЗАПУСК ТЕСТОВ ===\n";

            // Тест 1: Простое выражение, неполное
            cout << "\n[ТЕСТ 1] Выражение: " << test1 <<  endl;
            tree.createTree(test1);
            tree.displayTree();
            cout << "Узлов со значением 5: " << tree.countNodesWithValue(5) << endl; 
            cout << "Дерево полное: " << (tree.isComplete() ? "Да" : "Нет") << endl;
            cout << "Максимальное значение: " << tree.findMaxValue() << endl; 

            // Тест 2: неполное
            cout << "\n------------------------------------------------------------------";
            cout << "\n[ТЕСТ 2] Выражение: " << test2 << endl;
            tree.createTree(test2);
            tree.displayTree();
            cout << "Узлов со значением 3: " << tree.countNodesWithValue(3) << endl; 
            cout << "Дерево полное: " << (tree.isComplete() ? "Да" : "Нет") << endl;
            cout << "Максимальное значение: " << tree.findMaxValue() << endl; 

            // Тест 3: полное дерево
            cout << "\n------------------------------------------------------------------";
            cout << "\n[ТЕСТ 3] Выражение: " << test3 << endl;
            tree.createTree(test3);
            tree.displayTree();
            cout << "Дерево полное: " << (tree.isComplete() ? "Да" : "Нет") << endl;
            cout << "Максимальное значение: " << tree.findMaxValue() << endl; 

            // Тест 4: неполное дерево
            cout << "\n------------------------------------------------------------------";
            cout << "\n[ТЕСТ 4] Выражение: " << test4 << endl;
            tree.createTree(test4);
            tree.displayTree();
            cout << "Дерево полное: " << (tree.isComplete() ? "Да" : "Нет") << endl;
            cout << "Максимальное значение: " << tree.findMaxValue() << endl; 

            cout << "\n--- тестирование завершено ---\n";
            currentExpression = test4;
            break;
        case 0:
            cout << "завершение работы программы." << endl;
            break;
        default:
            cout << "некорректный выбор. Нужно ввести число от 0 до 6." << endl;
            break;
        }
    } while (choice != 0);
    return 0;
}
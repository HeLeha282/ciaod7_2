#pragma once
#include <iostream>
#include "Node.h"



class WorkWithTree {
private:
    Node* root;
    void deleteTree(Node* node);
    Node* buildTreeRecursive(const std::string& expression, int& index);
    void displayTreeRecursive(Node* node, int level);
    int countNodesWithValueRecursive(Node* node, int targetValue);
    int depth(Node* node);
    bool isCompleteRecursive(Node* node, int d, int level = 0);
    int findMaxRecursive(Node* node, int& currentMax);

public:
    WorkWithTree();
    void createTree(const std::string& expression);
    void displayTree();
    int countNodesWithValue(int targetValue);
    bool isComplete();
    int findMaxValue();


    ~WorkWithTree();
};
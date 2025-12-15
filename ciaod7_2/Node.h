#pragma once
#include <iostream>
#include <string>


struct Node {
    std::string data; // цифра или знак операции
    Node* left;
    Node* right;

    Node(std::string val);
};
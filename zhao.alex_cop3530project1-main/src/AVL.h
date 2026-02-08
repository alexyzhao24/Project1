#ifndef zhao_alex_cop3530_AVL_H
#define zhao_alex_cop3530_AVL_H


#include <iostream>
#include <sstream>
#include <vector>
#include <cstring>
#include <string>

#include <string>

struct Node {
    //Node Attributes
    std::string name;
    std::string ufid;
    Node* left;
    Node* right;
    int height;
    
    Node(const std::string& name_, const std::string& ufid_) : name(name_), ufid(ufid_), left(nullptr), right(nullptr), height(1) {

    }
};

//Functions 
class AVLTree {
private:
    Node* root = nullptr;
    int count = 0;
    Node* insertHelper(Node* node, std::string name, std::string ufid);
    Node* removeIDHelper(Node* node, std::string ufid);
    Node* removeSuccessor(Node* node, std::string);
    
    int height(Node* node);
    int getHeight(Node* node);
    std::string removeQuotes(std::string s);
    bool nameValidity(std::string name);
    bool idValidity(std::string ufid);
    bool hasName(Node* node, std::string name);
    bool hasID(Node* node, std::string ufid);
    int calcBalance(Node* node);
    Node* rotLeft(Node* x);
    Node* rotRight(Node* y);
    Node* rotRL(Node* node);
    Node* rotLR(Node* node);

    void searchIDHelper(Node* node, std::string ufid);
    void searchNameHelper(Node* node, std::string name);
    void inOrder(Node* node, int& printed);
    void preOrder(Node* node, int& printed);
    void postOrder(Node* node, int& printed);
    
    std::vector<std::string> parseInputs(std::string commandLine);
    void executeCommands (std::vector<std::string> tokens);
    void deleteAll(Node* node);

public:
    AVLTree() : root(nullptr), count(0) {

    }
    ~AVLTree();
    void insert(std::string name, std::string ufid);
    void command(std::string commandLine); 
    void removeID(std::string ufid);
    void findID(std::string ufid);
    void findName(std::string name);
    void inOrderPrint();
    void preOrderPrint();
    void postOrderPrint();
    void countPrint();
    void printLevelCount();
    bool inOrderRemoval(int n);


};


#endif
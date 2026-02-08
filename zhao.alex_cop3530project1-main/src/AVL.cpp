#include "AVL.h"
#include <iostream>
#include <sstream>
#include <functional>
#include <algorithm>
#include <cctype>
#include <vector>
#include <stdexcept>

void destroy(Node* node) {
    if(node) {
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
}
AVLTree::~AVLTree() {
    destroy(root);
    root = nullptr;
}

void AVLTree::deleteAll(Node* node) {
    if(!node) {
        return;
    }
    deleteAll(node->left);
    deleteAll(node->right);
    delete node;
}

int AVLTree::height(Node* node) {
    if(!node) {
        return 0;
    }
    return 1+ std::max(height(node->left), height(node->right));
}

int AVLTree::getHeight(Node* node) {
    return node ? height(node) : 0;
    //height of a single node
}


Node* AVLTree::insertHelper(Node* node, std::string name, std::string ufid) {
    if (!node) {
        count++;
        return new Node(name, ufid);
    }
    if (ufid < node->ufid) {
        node->left = insertHelper(node->left, name, ufid);
    } else if (ufid > node->ufid) {
        node->right = insertHelper(node->right, name, ufid);
    } else {
        return node; 
    }
    int balance = calcBalance(node);
    if (balance > 1 && ufid < node->left->ufid) {
        return rotRight(node);
    }
    if (balance < -1 && ufid > node->right->ufid) {
        return rotLeft(node);
    }
    if (balance > 1 && ufid > node->left->ufid) {
        return rotLR(node);
    }
    if (balance < -1 && ufid < node->right->ufid) {
        return rotRL(node);
    }
    return node;
}

Node* AVLTree::removeIDHelper(Node* node, std::string ufid) {
    if (!node) {
        return node;
    }
    if (ufid < node->ufid) {
        node->left = removeIDHelper(node->left, ufid);
    } else if (ufid > node->ufid) {
        node->right = removeIDHelper(node->right, ufid);
    } else {
        if (!node->left || !node->right) {
            Node* temp = node->left ? node->left : node->right;
            if (!temp) {
                delete node;
                count--;
                return nullptr;
            } else {
                Node* old = node;
                node = temp;
                delete old;
                count--;
            }
        } else {
            Node* succ = removeSuccessor(node->right, ufid);
            node->name = succ->name;
            node->ufid = succ->ufid;
            node->right = removeIDHelper(node->right, succ->ufid);
        }
    }

    int balance = calcBalance(node);
    if (balance > 1 && calcBalance(node->left) >= 0) {
        return rotRight(node);
    }
    if (balance > 1 && calcBalance(node->left) < 0) {
        return rotLR(node);
    }
    if (balance < -1 && calcBalance(node->right) <= 0) {
        return rotLeft(node);
    }
    if (balance < -1 && calcBalance(node->right) > 0) {
        return rotRL(node);
    }
    return node;
}

Node* AVLTree::removeSuccessor(Node* node, std::string) {
    Node* curr = node;
    while (curr && curr->left) {
        curr = curr->left;
    }
    return curr;
}




std::string AVLTree::removeQuotes(std::string s) {
    if (s.size() >= 2 && s.front() == '"' && s.back() == '"') {
        return s.substr(1,s.size() - 2);
    }
    return s;
    //quote removal from either side or both
}

bool AVLTree::nameValidity(std::string name) {
    if(name.empty()) {
        return false;
    }
    bool hasABC = false;
    for(char c : name) {
        if(!std::isalpha(c) && c != ' ') {
            return false;
        }
        if(std::isalpha(c)) {
            hasABC = true;
        }
    }
    return hasABC;
    //take quoted or unquoted
    //true if token has one or more alphabetic and has only letters/spaces after removing
}

bool AVLTree::idValidity(std::string ufid) {
    if(ufid.size() != 8) {
        return false;
    }
    return std::all_of(ufid.begin(), ufid.end(), ::isdigit);
}

bool AVLTree::hasName(Node* node, std::string name) {
    if(!node) {
        return false;
    }
    if(node->name == name) {
        return true;
    }
    return hasName(node->left, name) || hasName(node->right, name);
}

bool AVLTree::hasID(Node* node, std::string ufid) {
    if(!node) {
        return false;
    }
    if(ufid==node->ufid) {
        return true;
    }
    return ufid < node->ufid ? hasID(node->left, ufid) : hasID(node->right, ufid);
}

int AVLTree::calcBalance(Node* node) {
    if(!node) {
        return 0;
    }
    return getHeight(node->left) - getHeight(node->right);
}


//ALL ROTATIONS
/////////////////////////////
//basics
Node* AVLTree::rotLeft(Node* node) {
    Node* r = node->right;
    Node* rl = r->left;
    r->left = node;
    node->right = rl;
    return r;
}

Node* AVLTree::rotRight(Node* node) {
    Node* l = node->left;
    Node* lr = l->right;
    l->right = node;
    node->left = lr;
    return l;
}
//twos
Node* AVLTree::rotLR(Node* node) {
    node->left = rotLeft(node->left);
    return rotRight(node);
}
Node* AVLTree::rotRL(Node* node) {
    node->right = rotRight(node->right);
    return rotLeft(node);
}
////////////////////////////

void AVLTree::searchIDHelper(Node* node, std::string ufid) {
    Node* current = node;
    while(current) {
        if(ufid == current->ufid) {
            std::cout << current->name << std::endl;
            return;
        }
        current = ufid < current->ufid ? current->left : current->right;
    }
    std::cout << "unsuccessful" << std::endl;
}

void AVLTree::searchNameHelper(Node* node, std::string name) {
    bool found = false;
    std::function<void(Node*)> result = [&](Node* n) {
        if(!n) {
            return;
        }
        if(n->name == name) {
            std::cout << n->ufid << std::endl;
            found = true;
        }
        result(n->left);
        result(n->right);
    };
    result(node);
    if(!found) {
        std::cout << "unsuccessful" << std::endl;
    }
}

//ALL TRAVERSALS
/////////////////
void AVLTree::inOrder(Node* node, int& x) {
    if (!node) {
        return;
    }
    inOrder(node->left, x);
    if (x > 0) {
        std::cout << ", ";
    }
    std::cout << node->name;
    x++;
    inOrder(node->right, x);
}

void AVLTree::preOrder(Node* node, int& x) {
    if(!node) { return; }
    if(x > 0) {
        std::cout << ", ";
    }
    std::cout << node->name;
    x++;
    preOrder(node->left, x);
    preOrder(node->right, x);
}

void AVLTree::postOrder(Node* node, int& x) {
    if(!node) {return; }
    postOrder(node->left, x);
    postOrder(node->right, x);
    if(x > 0) {
        std::cout << ", ";
    }
    std::cout << node->name << ", " << node->ufid;
    x++;
}
////////////////////

std::vector<std::string> AVLTree::parseInputs(std::string line) {
    std::vector<std::string> result;
    std::string current;
    bool quotes = false;
    for (char c : line) {
        if (c=='"') { 
            current.push_back(c); 
            quotes=!quotes; 
            if(!quotes){
                result.push_back(current); 
                current.clear();
            } 
        } else if (isspace(c) && !quotes) { 
            if(!current.empty()){
                result.push_back(current); current.clear();
            } 
        } else {
            current.push_back(c);
        }
    }
    if(!current.empty()) {
        result.push_back(current);
    }
    return result;
}



void AVLTree::executeCommands(std::vector<std::string> commands) {
    if(commands.empty()) {
        std::cout<< "unsuccessful" << std::endl;
        return;
    }
    std::string comm = commands[0];
    if(comm == "insert" && commands.size() == 3) {
        std::string name = removeQuotes(commands[1]);
        std::string id = commands[2];
        if(!nameValidity(name) || !idValidity(id) || hasID(root, id)) {
            std::cout << "unsuccessful" << std::endl;
            return;
        }
        root = insertHelper(root, name, id);
        std::cout << "successful" << std::endl;
    } else if (comm == "remove" && commands.size() == 2) {
        removeID(commands[1]);
    } else if (comm == "search" && commands.size() == 2){
        std::string token = commands[1];
        if(token.front() =='"') {
            findName(token);

        } else {
            findID(token);
        }
    } else if (comm == "printInorder") {
        inOrderPrint();
    } else if (comm == "printPreorder") {
        preOrderPrint();
    } else if (comm == "printPostorder") {
        postOrderPrint();
    } else if (comm == "printLevelCount") {
        printLevelCount();
    } else if (comm == "removeInorder" && commands.size() == 2) {
        int i = std::stoi(commands[1]);
        if(inOrderRemoval(i)) {
            std::cout << "successful" << std::endl;
        } else {
            std::cout << "unsuccessful" << std::endl;
        }
    } else {
        std::cout << "unsuccessful" << std::endl;
    }
}

void AVLTree::insert(std::string name, std::string ufid) {
    name = removeQuotes(name);
    if(!nameValidity(name) || !idValidity(ufid) || hasID(root, ufid)) {
        std::cout << "unsuccessful" << std::endl;
        return;
    }
    root = insertHelper(root, name, ufid);
    std::cout<< "successful" <<std::endl;
}



void AVLTree::removeID(std::string ufid) {
    if(!hasID(root, ufid) || !idValidity(ufid)) {
        std::cout << "unsuccessful" << std::endl;
        return;
    }
    root = removeIDHelper(root, ufid);
    std::cout << "successful" << std::endl;
}

void AVLTree::findID(std::string ufid) {
    if(!idValidity(ufid)) {
        std::cout << "unsuccessful" << std::endl;
        return;
    }
    searchIDHelper(root, ufid);
}

void AVLTree::findName(std::string name) {
    name = removeQuotes(name);
    if(!nameValidity(name)) {
        std::cout << "unsuccessful" << std::endl;
        return;
    }
    searchNameHelper(root, name);
}

void AVLTree::inOrderPrint() {
    int x = 0;
    inOrder(root, x);
    std::cout << std::endl;
}

void AVLTree::preOrderPrint() {
    int c = 0;
    preOrder(root, c);
    std::cout << std::endl;
}

void AVLTree::postOrderPrint() {
    int c = 0;
    postOrder(root, c);
    std::cout << std::endl;
}

void AVLTree::countPrint() { std::cout << count << std::endl; }

void AVLTree::printLevelCount() {
    std::cout << getHeight(root) << std::endl;
}

bool AVLTree::inOrderRemoval(int n) {
    std::vector<Node*> nodes;
    std::function<void(Node*)> collect = [&](Node* node) {
        if (!node) {
            return;
        }
        collect(node->left);
        nodes.push_back(node);
        collect(node->right);
    };
    collect(root);
    if (n < 0 || n >= (int)nodes.size()) {
        return false;
    }
    root = removeIDHelper(root, nodes[n]->ufid);
    return true;
}

void AVLTree::command(std::string commandLine) {
    executeCommands(parseInputs(commandLine));
}
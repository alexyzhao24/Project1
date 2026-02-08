#include <iostream>
#include "AVL.h"
#include <string>
using namespace std;

//1. must comment main() when unit testing code because catch uses its own main().
//2. must submit this main.cpp file and any header files you have on gradescope.
int main(){
	AVLTree tree;
	int numCommands = 0;
	if(!(std::cin >> numCommands)) {
		return 0;
	}
	std::cin.ignore();
	std::string command;
	for(int i = 0; i < numCommands;++i) {
		std::getline(std::cin, command);
		if(!command.empty()) {
			tree.command(command);
		} else {

		}
	}
	return 0;
}

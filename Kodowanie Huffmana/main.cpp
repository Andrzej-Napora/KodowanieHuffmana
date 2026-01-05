#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <vector>
#include <queue>
#include "Header.h"

using namespace std;

int main()
{
	std::string source_path = "../resources/proba.txt";
	std::string bin_path = "../resources/Binary.txt";
	std::string test_path = "../resources/test.txt";
	std::map<unsigned char, unsigned int> letter_count = zliczanieLiter(source_path);
	
	Node* root = creatingRoot(letter_count);
	std::map<unsigned char,std::string> HuffmanCode = CodeAssign(root);

	savingHeader(bin_path, letter_count);
	savingBinaryFile(source_path, bin_path, HuffmanCode);
	fileDekompression(bin_path, test_path);
}
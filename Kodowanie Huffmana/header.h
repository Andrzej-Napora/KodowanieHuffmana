#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <vector>
#include <queue>

struct Node
{
	unsigned int freq{};
	unsigned char data{};
	Node* left = nullptr;
	Node* right = nullptr;

	Node(unsigned int freq, unsigned char data)
	{
		this->freq = freq;
		this->data = data;
		Node* left = nullptr;
		Node* right = nullptr;
	}
	Node(unsigned int freq,unsigned char data, Node *left, Node* right)
	{
		this->freq = freq;
		this->data = data;
		this->left = left;
		this->right = right;
	}
};

class cmp
{
public:
	bool operator()(Node* l, Node* r)
	{
		if (l->freq > r->freq)
			return true;
		else
			return false;
	}
};

std::map<unsigned char, unsigned int> zliczanieLiter(const std::string& source_path);

Node* creatingRoot(const std::map<unsigned char, unsigned int>& mapa);

void recursiveAssign(Node* node, std::string& code, std::map<unsigned char, std::string>& codes);

std::map<unsigned char, std::string> CodeAssign(Node* node);

void savingBinaryFile(const std::string& source_path, const std::string& bin_path,
	std::map<unsigned char, std::string>& HuffmanCode);

void savingHeader(const std::string& bin_path, const std::map<unsigned char, unsigned int>& letter_count);

void fileDekompression(const std::string& source_path, const std::string& final_path);

std::map<unsigned char, unsigned int> headerReader(std::ifstream& ifile);

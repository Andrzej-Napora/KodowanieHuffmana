#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <vector>
#include <queue>
#include "Header.h"

std::map<unsigned char,unsigned int> zliczanieLiter(const std::string& source_path) 
{
	std::ifstream ifile(source_path, std::ios::binary);
	std::map<unsigned char, unsigned int> letter_count;
	if (ifile.good())
	{
		std::string data_chunk;
		unsigned short twoBajt = std::numeric_limits<unsigned short>::max();
		data_chunk.resize(2*twoBajt);
		while (ifile.read(&data_chunk[0], 2 * twoBajt) || ifile.gcount() > 0)
		{
			int bytes_to_read = ifile.gcount();
			for (int i = 0; i < bytes_to_read; i++)
			{
				letter_count[data_chunk[i]]++;
			}
		}
	}
	else
		std::cerr << "Blad poczas zliczania znakow" << std::endl;
	return letter_count;
}

Node* creatingRoot(const std::map<unsigned char,unsigned int>& mapa)
{
	std::priority_queue<Node*,std::vector<Node*>,cmp> queue;
	for (auto& [data, freq] : mapa)
	{
		Node* temp = new Node(freq,data);
		queue.push(temp);
	}
	while(queue.size()>1)
	{
		Node* temp_left = queue.top();
		queue.pop();
		Node* temp_right = queue.top();
		queue.pop();
		Node* temp_node = new Node(temp_left->freq + temp_right->freq, '\0',temp_left,temp_right);
		queue.push(temp_node);
	}
	return queue.top();
}

std::map<unsigned char, std::string> CodeAssign(Node* root)
{
	std::map<unsigned char, std::string> codes;
	std::string code0, code1;
	if (root->left != nullptr)
	{
		code0.push_back('0');
		recursiveAssign(root->left, code0, codes);
	}
	if (root->right != nullptr)
	{
		code1.push_back('1');
		recursiveAssign(root->right, code1, codes);
	}
	return codes;
}

void recursiveAssign(Node* node, std::string& code, std::map<unsigned char, std::string>& codes)
{
	if (node->left == nullptr && node->right == nullptr)
	{
		codes[node->data] = code;
		return;
	}
	if (node->left != nullptr)
	{
		code.push_back('0');
		recursiveAssign(node->left, code, codes);
		code.pop_back();
	}
	if (node->right != nullptr)
	{
		code.push_back('1');
		recursiveAssign(node->right, code, codes);
		code.pop_back();
	}
}
void savingHeader(const std::string& bin_path, const std::map<unsigned char, unsigned int>& letter_count)
{
	std::ofstream ofile(bin_path, std::ios::binary);
	if (ofile.good())
	{
		unsigned short size = letter_count.size();
		ofile.write(reinterpret_cast<const char*>(&size), sizeof(size));
		for (const auto& [data, freq] : letter_count)
		{
			ofile.write(reinterpret_cast<const char*>(&data), sizeof(data));
			ofile.write(reinterpret_cast<const char*>(&freq), sizeof(freq));
		}
	}
	else
		std::cerr << "Blad zapisu Naglowka" << std::endl;
}

void savingBinaryFile(const std::string& source_path, const std::string& bin_path, 
	std::map<unsigned char, std::string>& HuffmanCode)
{
	std::ifstream ifile(source_path,std::ios::binary);
	std::ofstream ofile(bin_path,std::ios::binary | std::ios::app);
	if (ifile.good() && ofile.good())
	{
		std::string data_chunk;
		unsigned char buffer{};
		char bit_count{};
		unsigned short twoBajt = std::numeric_limits<unsigned short>::max();
		data_chunk.resize(2 * twoBajt);
		while (ifile.read(&data_chunk[0], 2 * twoBajt) || ifile.gcount()>0)
		{	
			int bytes_to_read = ifile.gcount();
			for(int i =0; i<bytes_to_read ; i++)
			{
				const std::string& bit_string = HuffmanCode[static_cast<unsigned char>(data_chunk[i])];
				for (auto& bit : bit_string)
				{
					buffer <<= 1;
					if (bit == '1')
						buffer |= 1;
					bit_count++;
					if (bit_count == 8)
					{
						ofile.put(buffer);
						buffer = 0;
						bit_count = 0;
					}
				}
			}
		}
		if (bit_count != 0)
		{
			buffer <<= 8 - bit_count;
			ofile.put(buffer);
		}
	}
	else
	{
		std::cerr << "Blad w trakcie zapisu do pliku danych binarnych" << std::endl;
	}
}

void fileDekompression(const std::string& source_path, const std::string& final_path)
{
	std::ifstream ifile(source_path, std::ios::binary);
	std::ofstream ofile(final_path, std::ios::binary);
	if (ifile.good() && ofile.good())
	{
		std::map<unsigned char, unsigned int> letter_count = headerReader(ifile);
		Node* root = creatingRoot(letter_count);
		Node* current_node = root;

		long long chars_to_deocde{};
		long long decoded_chars{};
		for (auto& [data, freq] : letter_count)
			chars_to_deocde += freq;

		unsigned short twoBajt = std::numeric_limits<unsigned short>::max();
		std::string data_chunk;
		data_chunk.resize(2 * twoBajt);
		while (ifile.read(&data_chunk[0], 2 * twoBajt) || ifile.gcount() > 0)
		{
			int bytes_to_read = ifile.gcount();
			for (int i=0;i<bytes_to_read;i++)
			{
				char bit_count{};
				while(bit_count<8)
				{
					bool bit_one = ((static_cast<unsigned char>(data_chunk[i]) & 128) == 128);
					data_chunk[i] <<= 1;
					bit_count++;
					if (bit_one)
						current_node = current_node->right;
					else
						current_node = current_node->left;
					if (current_node->left == nullptr && current_node->right == nullptr)
					{
						ofile.put(current_node->data);
						current_node = root;
						decoded_chars++;
						if (decoded_chars >= chars_to_deocde)
							return;
					}
				}
			}

		}

	}
	else
		std::cerr << "Blad otwierania pliku przy dekompresji" << std::endl;
}

std::map<unsigned char, unsigned int> headerReader(std::ifstream& ifile)
{
	std::map<unsigned char, unsigned int> letter_count;
	unsigned short size{};
	unsigned char data{};
	unsigned int freq{};
	ifile.read(reinterpret_cast<char*>(&size), sizeof(size));
	for (int i = 0; i < size; i++)
	{
		ifile.read(reinterpret_cast<char*>(&data), sizeof(data));
		ifile.read(reinterpret_cast<char*>(&freq), sizeof(freq));
		letter_count[data] = freq;
	}
	return letter_count;
}

#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <iostream>
#include <fstream>
#include "vector.h"

const int HUFFMAN_TABLE_SIZE = 256;

struct HuffmanNode {
    unsigned char ch;
    size_t freq;
    HuffmanNode* left;
    HuffmanNode* right;
};

class Huffman {
private:
    HuffmanNode* root;
    void fillTree(Vector<HuffmanNode*>& nodes);
    void deleteTree(HuffmanNode* node);
public:
    Huffman() : root(nullptr) {}
    ~Huffman();
    void compress(std::ifstream& infile, std::ofstream& outfile, char method);
    void decompress(std::ifstream& infile, std::ofstream& outfile);
};

#endif

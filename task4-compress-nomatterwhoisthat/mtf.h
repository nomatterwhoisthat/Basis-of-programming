#ifndef MTF_H
#define MTF_H

#include <iostream>
#include <fstream>

const int TABLE_SIZE = 256;

class MTF {
public:
    static void compress(std::ifstream& infile, std::ofstream& outfile, char method);
    static void decompress(std::ifstream& infile, std::ofstream& outfile);
};

#endif

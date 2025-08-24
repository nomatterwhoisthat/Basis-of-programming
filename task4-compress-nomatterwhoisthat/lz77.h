#ifndef LZ77_H
#define LZ77_H

#include <iostream>
#include <string>
#include <fstream>

const int WINDOW_SIZE = 128;

class LZ77 {
public:
    static void compress(std::ifstream& infile, std::ofstream& outfile, char method);
    static void decompress(std::ifstream& infile, std::ofstream& outfile);
};

#endif

#include <iostream>

#include "lz77.h"
#include "mtf.h"
#include "huffman.h"
#include <cstring>

int main(int argc, char** argv) {
    Huffman h;

    if (argc == 2) {
        if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "?") == 0) {
            std::cout << "doc\n";
            exit(0);
        }
    } else if (argc == 4) {
        std::ifstream infile(argv[2], std::ifstream::binary);
        if (!infile.is_open()) {
            std::cout << "infile is not opened\n";
            exit(1);
        }

        std::ofstream outfile(argv[3], std::ofstream::binary);
        
        if (strcmp(argv[1], "-mtf") == 0) {
            std::cout << "make mtf\n";
            MTF::compress(infile, outfile, 0b00000001);
        } else if (strcmp(argv[1], "-huffman") == 0) {
            std::cout << "make huffman\n";
            h.compress(infile, outfile, 0b00000100);
        } else if (strcmp(argv[1], "-lz77") == 0) {
            std::cout << "make lz77\n";
            LZ77::compress(infile, outfile, 0b00000010);
        } else if (strcmp(argv[1], "-d") == 0) {
            char method;
            infile.read(&method, sizeof(method));
            if (static_cast<int>(method & 0b00000001) != 0 && static_cast<int>(method & 0b00000110) == 0) {
                std::cout << "decompress mtf\n";
                MTF::decompress(infile, outfile);
            } else if (static_cast<int>(method & 0b00000010) != 0 && static_cast<int>(method & 0b00000101) == 0) {
                std::cout << "decompress lz77\n";
                LZ77::decompress(infile, outfile);
            } else if (static_cast<int>(method & 0b00000100) != 0 && static_cast<int>(method & 0b00000011) == 0) {
                std::cout << "decompress huffman\n";
                h.decompress(infile, outfile);
            } else if (static_cast<int>(method & 0b00000101) != 0 && static_cast<int>(method & 0b00000010) == 0) {
                std::cout << "decompress mtf and huffman\n";
                std::ofstream middle_out("temp_decode", std::ios::binary);
                h.decompress(infile, middle_out);
                middle_out.close();
                middle_out.clear();

                std::ifstream middle_in("temp_decode", std::ios::binary);
                if (!middle_in.is_open()) {
                    std::cout << "middle file is not open\n";
                    infile.close();
                    outfile.close();
                    exit(1);
                }
                MTF::decompress(middle_in, outfile);
                middle_in.close();
            } else if (static_cast<int>(method & 0b00000011) != 0 && static_cast<int>(method & 0b00000100) == 0) {
                std::cout << "decompress lz77 and huffman\n";
                std::ofstream middle_out("temp_decode", std::ios::binary);
                h.decompress(infile, middle_out);
                middle_out.close();

                std::ifstream middle_in("temp_decode", std::ios::binary);
                if (!middle_in.is_open()) {
                    std::cout << "middle file is not open\n";
                    infile.close();
                    outfile.close();
                    exit(1);
                }
                LZ77::decompress(middle_in, outfile);
                middle_in.close();
            } else if (static_cast<int>(method & 0b00000111) != 0) {
                std::cout << "decompress mtf, lz77 and huffman\n";
                std::ofstream middle_out_1("temp_decode_huf", std::ios::binary);
                h.decompress(infile, middle_out_1);
                middle_out_1.close();

                std::ofstream middle_out_2("temp_decode_lz77", std::ios::binary);
                std::ifstream middle_in_1("temp_decode_huf", std::ios::binary);
                if (!middle_in_1.is_open()) {
                    std::cout << "middle1 file is not open\n";
                    infile.close();
                    outfile.close();
                    middle_out_2.close();
                    exit(1);
                }
                LZ77::decompress(middle_in_1, middle_out_2);
                middle_in_1.close();
                middle_out_2.close();

                std::ifstream middle_in_2("temp_decode_lz77", std::ios::in|std::ios::binary);
                if (!middle_in_2.is_open()) {
                    std::cout << "middle2 file is not open\n";
                    infile.close();
                    outfile.close();
                    exit(1);
                }
                MTF::decompress(middle_in_2, outfile);
                middle_in_2.close();
            } else {
                std::cout << "undefined method\n";
                infile.close();
                outfile.close();
                exit(1);
            }
        } else {
            std::cout << "this method doesn't exist\n";
            infile.close();
            outfile.close();
            exit(1);
        }
        infile.close();
        outfile.close();
    } else if (argc == 5) {
        std::ifstream infile(argv[3], std::ifstream::binary);
        if (!infile.is_open()) {
            std::cout << "infile is not opened\n";
            exit(1);
        }

        std::ofstream outfile(argv[4], std::ofstream::binary);

        if (strcmp(argv[1], "-mtf") == 0 && strcmp(argv[2], "-huffman") == 0) {
            std::cout << "make compress mtf and huffman\n";
            std::ofstream middle_out("temp_encode", std::ios::binary);
            MTF::compress(infile, middle_out, char());
            middle_out.close();
            middle_out.clear();

            std::ifstream middle_in("temp_encode", std::ios::binary);
            if (!middle_in.is_open()) {
                std::cout << "middle file is not open\n";
                infile.close();
                outfile.close();
                exit(1);
            }
            middle_in.seekg(0, std::ios::beg);
            h.compress(middle_in, outfile, 0b00000101);
            middle_in.close();
        } else if (strcmp(argv[1], "-lz77") == 0 && strcmp(argv[2], "-huffman") == 0) {
            std::cout << "make compress lz77 and huffman\n";

            std::ofstream middle_out("temp_encode", std::ios::binary);
            LZ77::compress(infile, middle_out, char());
            middle_out.close();

            std::ifstream middle_in("temp_encode", std::ios::binary);
            if (!middle_in.is_open()) {
                std::cout << "middle file is not open\n";
                infile.close();
                outfile.close();
                exit(1);
            }
            middle_in.seekg(0, std::ios::beg);
            h.compress(middle_in, outfile, 0b00000011);
            middle_in.close();
        } else {
            std::cout << "this method doesn't exist\n";
            infile.close();
            outfile.close();
            exit(1);
        }
        infile.close();
        outfile.close();
    } else if (argc == 6) {
        std::ifstream infile(argv[4], std::ifstream::binary);
        if (!infile.is_open()) {
            std::cout << "infile is not opened\n";
            exit(1);
        }

        std::ofstream outfile(argv[5], std::ofstream::binary);

        if (strcmp(argv[1], "-mtf") == 0 && strcmp(argv[2], "-lz77") == 0 && strcmp(argv[3], "-huffman") == 0) {
            std::ofstream middle_out_1("temp_encode_mtf", std::ios::binary);
            MTF::compress(infile, middle_out_1, char());
            middle_out_1.close();

            std::ofstream middle_out_2("temp_encode_lz77", std::ios::binary);
            std::ifstream middle_in_1("temp_encode_mtf", std::ios::binary);
            if (!middle_in_1.is_open()) {
                std::cout << "middle1 file is not open\n";
                infile.close();
                outfile.close();
                middle_out_2.close();
                exit(1);
            }
            middle_in_1.seekg(0, std::ios::beg);
            LZ77::compress(middle_in_1, middle_out_2, char());
            middle_in_1.close();
            middle_out_2.close();

            std::ifstream middle_in_2("temp_encode_lz77", std::ios::binary);
            if (!middle_in_2.is_open()) {
                std::cout << "middle2 file is not open\n";
                infile.close();
                outfile.close();
                exit(1);
            }
            middle_in_2.seekg(0, std::ios::beg);
            h.compress(middle_in_2, outfile, 0b00000111);
            middle_in_2.close();
        } else {
            std::cout << "this method doesn't exist\n";
            infile.close();
            outfile.close();
            exit(1);
        }

        infile.close();
        outfile.close();
    } else {
        std::cout << "You have entered too few or many arguements\n";
        exit(1);
    }
}

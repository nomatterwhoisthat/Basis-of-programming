#include "boolexpr.h"
#include <cstring>
#include <fstream>
#include <iostream>
#include <vector>
#include <string>

void printFullSystem(const std::vector<BooleanExpression>& expressions) {
    std::cout << "T0\t" << "T1\t" << "S\t" << "L\t" << "M\t\n";
    for (auto expr : expressions) {
        std::cout << expr.isRetainZero() << '\t' << expr.isRetainOne() << '\t' << expr.isSelfSame() << '\t' << expr.isLinear() << '\t' << expr.isMonotonous() << '\n';
    }
}

int main(int argc, char* argv[]) {

    try {
        if (argc == 2) {
            if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "?") == 0) {
                std::cout << "This is documentation for a program that evaluates Boolean expressions\n-h / ? - outputs the program documentation\n-cnf <input file> <output file> - counts CNFs for Boolean expressions from <input file> and outputs them in <output file>\n-dnf <input file> <output file> - counts DNFs for Boolean expressions from <input file> and outputs them in <output file>\n-isfull <input file> <output file> - checks for completeness of a system of boolean functions from <input file> and outputs the result in <output file>\n\n";
                exit(0);
            } else {
                std::cout << "You have entered an invalid option. Try again."<<std::endl;
                exit(1);
            }
        } else if (argc != 4) {
            std::cout << "You have entered too few arguements!"<<std::endl;
            exit(1);
        }
    } catch (const std::exception& ex) {
        std::cerr << "An unknown error occurred: " << ex.what() << std::endl;
        exit(1);
    }

    std::ifstream in(argv[2]);
    if (!in.is_open()) {
        std::cout << "In file is not opened\n";
        exit(1);
    }
    std::ofstream out(argv[3]);

    std::vector<BooleanExpression> expressions;
   
    try {
        std::string content;
        while (std::getline(in, content)) {
            content.erase(content.find_last_not_of(" \n\r\t")+1); // simple right trim function
            if (!content.empty() && content != "()") { // если строка непустая и не равна (), то будем считывать для нее выражения
                expressions.push_back(BooleanExpression(content.c_str()));
            }
        }

        if (strcmp(argv[1], "-cnf") == 0) {
            for (auto expr : expressions) {
                out << expr.cnf() << '\n';
            }
        } else if (strcmp(argv[1], "-dnf") == 0) {
            for (auto expr : expressions) {
                out << expr.dnf() << '\n';
            }
        } else if (strcmp(argv[1], "-isfull") == 0) {
            if (isFullSystem(expressions)) {
                out << "yes";
            } else {
                out << "no";
            }
        } else if (strcmp(argv[1], "-zh") == 0) {
            for (auto expr : expressions) {
                out << expr.zhegalkin() << '\n';
            }
        } else {
            throw std::runtime_error("Invalid option. Try again.");
        }
    } catch (...) {
        out << "error";
    }

    in.close();
    out.close();
    return 0;
}

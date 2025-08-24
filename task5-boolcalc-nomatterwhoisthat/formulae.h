#ifndef FORMULAE_H
#define FORMULAE_H

#include <string>
#include <stack>
#include <cstring>
#include <vector>
#include "formulaenode.h"
#include "errors.h"


class Formula {
    static FormulaNode* Postfix2Tree_(const char*);
    static void Infix2Postfix_(const char*, char*);
    static void InfixFilter_(std::string const&, char*);

    static unsigned char ActionsTable_[][13];
    static int ActionsRowNumber(char ch);
    static int ActionsColNumber(char ch);
    FormulaNode* root_;
public:
    Formula(std::string const& in_str) {
        size_t Len = in_str.size();
        Len = (Len < 10) ? 20 : 2 * Len;
        char* str_infix = new char[Len];
        char* str_postfix = new char[Len];

        try {
            InfixFilter_(in_str, str_infix);
            Infix2Postfix_(str_infix, str_postfix);
            root_ = Postfix2Tree_(str_postfix);
        }
        catch (...) {
            delete[] str_postfix;
            delete[] str_infix;
            root_ = nullptr;
            throw;
        }
        delete[] str_infix;
        delete[] str_postfix;
    }
    Formula(Formula const&);
    Formula(Formula&&) noexcept;
    Formula& operator=(Formula const&);
    Formula& operator=(Formula&&) noexcept;
    ~Formula() {
        delete root_;
    }

    bool calc()const {
        if (root_ !=  nullptr) {
            return root_->calc();
        }
        return false;
    }
    std::string str()const {
        if (root_ != nullptr) {
            return root_->str();
        }
        return std::string("");
    }
};

#endif

#ifndef ERRORS_H
#define ERRORS_H
#include <string>

class Error {
public:
    virtual std::string what() const {
        return std::string("Unknown error");
    }
};
//--------------------------------------------------------------------------
class ErrorDivideByZero : public Error {
public:
    std::string what()const{
        return std::string("Divide by zero");
    }
};
//--------------------------------------------------------------------------
class ErrorPostfix : public Error {
    std::string str_;
    int index_;
public:
    ErrorPostfix(const char* s, int position)
            : str_(s), index_(position) {}
    std::string what()const {
        return std::string("Error in postfix string '") + str_
               + std::string("' at position ")
               + std::to_string(index_+1);
    }
};
//--------------------------------------------------------------------------
class ErrorUnknownFunction : public Error {
    std::string funname_;
public:
    ErrorUnknownFunction(const char* s) : funname_(s){}
    ErrorUnknownFunction(char s) : funname_(1, s) {}
    std::string what()const {
        return std::string("Unknown function name ") + funname_;
    }
};
//--------------------------------------------------------------------------
class ErrorFunctionsTable : public Error {
public:
    std::string what()const {
        return std::string("Functions Table: Out of bounds");
    }
};
//--------------------------------------------------------------------------
class ErrorRValue : public Error {
public:
    std::string what()const {
        return std::string("Error RValue");
    }
};
//--------------------------------------------------------------------------
class ErrorBracketsClose : public Error {
    std::string str_;
    int index_;
public:
    ErrorBracketsClose(const char* s, int position) : str_(s), index_(position) {}
    std::string what()const {
        return std::string("Error with brackets. There are no ( for ) in '") + str_
               + std::string("' at position ") + std::to_string(index_ + 1);
    }
};
//--------------------------------------------------------------------------
class ErrorBracketsOpen : public Error {
    std::string str_;
    int index_;
public:
    ErrorBracketsOpen(const char* s, int position) : str_(s), index_(position) {}
    std::string what()const {
        return std::string("Error with brackets. There are no ) for ( in '") + str_
               + std::string("' at position ") + std::to_string(index_ + 1);
    }
};
//--------------------------------------------------------------------------
class ErrorFunctionBrackets : public Error {
    std::string str_;
    int index_;
public:
    ErrorFunctionBrackets(const char* s, int position) : str_(s), index_(position) {}
    std::string what()const {
        return std::string("Error with brackets after function in '") + str_
               + std::string("' at position ") + std::to_string(index_ + 1);
    }
};
//--------------------------------------------------------------------------
class ErrorBrackets : public Error {
    std::string str_;
public:
    ErrorBrackets(const char* s = "Error brackets struct") : str_(s) {}
    std::string what() const {
        return str_;
    }
};
//--------------------------------------------------------------------------
class InfixError : public Error {
    std::string str_;
public:
    InfixError(const char* s="Unknown character") : str_(s) {}
    std::string what()const {
        return str_;
    }
};

class BigNumber : public Error {
    std::string str_;
public:
    BigNumber(const char* s = "Too big number!") : str_(s) {}
    std::string what() const {
        return str_;
    }
};

class SyntaxError : public Error {
    std::string str_;
public:
    SyntaxError(const char* s = "Syntax Error") : str_(s) {}
    std::string what() const {
        return str_;
    }
};

#endif

#include "formulae.h"
//-----------------------------------------------------
// строим из постфиксного выражения дерево
FormulaNode* Formula::Postfix2Tree_(const char* str) {
    int index = 0;
    std::stack<FormulaNode*> S;
    char ch;
    FormulaNode* result = nullptr;
    FormulaNode* left = nullptr;
    FormulaNode* right = nullptr;
    try {
        while ((ch = str[index]) != '\0') {
            left = right = nullptr;
            switch (ch) {
                case '&':
                    if (S.empty()) {
                        throw 1;
                    } 
                    right = S.top(); 
                    S.pop();

                    if (S.empty()) {
                        throw 1;
                    } 
                    left = S.top(); 
                    S.pop();

                    result = new ConjuctNode(left, right);
                    break;
                case 'v':
                    if (S.empty()) {
                        throw 1;
                    } 
                    right = S.top(); 
                    S.pop();

                    if (S.empty()) {
                        throw 1;
                    } 
                    left = S.top(); 
                    S.pop();

                    result = new DisjunctNode(left, right);
                    break;
                case '~':
                    if (S.empty()) {
                        throw 1;
                    } 
                    right = S.top(); 
                    S.pop();

                    result = new NegationNode(right);
                    break;
                case '>':
                    if (S.empty()) {
                        throw 1;
                    } 
                    right = S.top(); 
                    S.pop();

                    if (S.empty()) {
                        throw 1;
                    } 
                    left = S.top(); 
                    S.pop();

                    result = new ImplicationNode(left, right);
                    break;
                case '<':
                    if (S.empty()) {
                        throw 1;
                    } 
                    right = S.top(); 
                    S.pop();

                    if (S.empty()) {
                        throw 1;
                    } 
                    left = S.top(); 
                    S.pop();

                    result = new ReverseImplicationNode(left, right);
                    break;
                case '+':
                    if (S.empty()) {
                        throw 1;
                    } 
                    right = S.top(); 
                    S.pop();

                    if (S.empty()) {
                        throw 1;
                    } 
                    left = S.top(); 
                    S.pop();

                    result = new SumByModNode(left, right);
                    break;
                case '|':
                    if (S.empty()) {
                        throw 1;
                    } 
                    right = S.top(); 
                    S.pop();

                    if (S.empty()) {
                        throw 1;
                    } 
                    left = S.top(); 
                    S.pop();

                    result = new ChefferStrokeNode(left, right);
                    break;
                case '^':
                    if (S.empty()) {
                        throw 1;
                    } 
                    right = S.top(); 
                    S.pop();

                    if (S.empty()) {
                        throw 1;
                    } 
                    left = S.top(); 
                    S.pop();

                    result = new PierNode(left, right);
                    break;
                case '=':
                    if (S.empty()) {
                        throw 1;
                    } 
                    right = S.top(); 
                    S.pop();

                    if (S.empty()) {
                        throw 1;
                    } 
                    left = S.top(); 
                    S.pop();

                    result = new EqNode(left, right);
                    break;
                default:
                    if (ch >= '0' && ch <= '9') {
                        result = new NumNode(ch - '0');
                    } else if ((ch >= 'a' && ch <= 'z') ||
                             (ch >= 'A' && ch <= 'Z')) {
                        std::string c;
                        c += ch;
                        c += str[index + 1];
                        index++;
                        result = new ParamNode(c);
                    } else {
                        throw SyntaxError();
                    }
            }
            S.push(result);
            ++index;
        }
        if (S.size() > 1) {
            left = right = nullptr;
            throw 2;
        }
        result = S.top();
        return result;
    }
    catch (int E) {
        delete left;
        delete right;
        left = right = nullptr;
        while (!S.empty()) {
            left = S.top();
            S.pop();
            delete left;
        }
        left = nullptr;
        delete result;
        result = nullptr;
        throw ErrorPostfix(str, index);
    }
}

//-----------------------------------------------------
unsigned char Formula::ActionsTable_[][13] = {
        //\0(1) &(2) V(3) ~(4) >(5) <(6) +(7) =(8) |(9) ^(10) ( (11) ) (12) P (13)
        { 4,1,1,1,1,1,1,1,1,1,1,5,6},// \0
        { 2,2,2,1,2,2,2,2,2,2,1,2,6},// &
        { 2,1,2,1,2,2,2,2,2,2,1,2,6},// V
        { 2,2,2,2,2,2,2,2,2,2,1,2,6},// ~
        { 2,1,1,1,2,2,1,2,2,2,1,2,6},// >
        { 2,1,1,1,2,2,1,2,2,2,1,2,6},// <
        { 2,1,2,1,2,2,2,2,2,2,1,2,6},// +
        { 2,1,1,1,1,1,1,2,2,2,1,2,6},// =
        { 2,1,1,1,1,1,1,1,2,2,1,2,6}, // |
        { 2,1,1,1,1,1,1,1,2,2,1,2,6}, // ^
        {5,1,1,1,1,1,1,1,1,1,1,3,6}, // (
};
// Действия:
//1 - кладем в стек
//2 - получаем символ из стека и выводим его
//3 - удаляем ')' из стека и '('
//4 - Конец автомата
//5 - ошибка в последовательности скобок
//6 - записываем из входного потока в выходной
//-----------------------------------------------------
// сопоставляем символу его позицию в таблице
int Formula::ActionsRowNumber(char ch) {
    switch (ch) {
        case 0: return 0;
        case '&':return 1;
        case 'v':return 2;
        case '~':return 3;
        case '>':return 4;
        case '<':return 5;
        case '+':return 6;
        case '=': return 7;
        case '|': return 8;
        case '^': return 9;
        case '(': return 10;
        default: throw SyntaxError();
    }
}
//-----------------------------------------------------
int Formula::ActionsColNumber(char ch) {
    switch (ch) {
        case 0: return 0;
        case '&':return 1;
        case 'v':return 2;
        case '~':return 3;
        case '>':return 4;
        case '<':return 5;
        case '+':return 6;
        case '=': return 7;
        case '|': return 8;
        case '^': return 9;
        case '(': return 10;
        case ')': return 11;
    }
    if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9')) {
        return 12;
    }
    return 13;
}
//-----------------------------------------------------
// переводим из инфиксной записи в постфиксную
void Formula::Infix2Postfix_(const char* instr, char* outstr) {
    int i = 0;
    int j = 0;
    int row;
    int col;
    unsigned char action;
    std::stack<char> S;
    do {
        col = ActionsColNumber(instr[i]);
        row = S.empty() ? 0 : ActionsRowNumber(S.top());
        action = ActionsTable_[row][col];
        switch (action) {
            case 1: S.push(instr[i]); ++i; break;
            case 2: 
                if (S.empty()) {
                    throw SyntaxError();
                }
                outstr[j] = S.top(); 
                ++j; 
                S.pop(); 
                break;
            case 3: S.pop(); ++i; break;
            case 4: outstr[j] = '\0'; break;
            case 5: throw ErrorBrackets();
            case 6:
                outstr[j] = instr[i];
                ++j;
                ++i;
                if (instr[i - 1] >= 'x' && instr[i - 1] <= 'z') {
                    outstr[j] = instr[i];
                    ++j;
                    ++i;
                }
                break;
        }
    } while (action != 4);
}

// убираем лишние символы из входной строки
void Formula::InfixFilter_(std::string const&instr, char* outstr) {
    int i = 0;
    int j = 0;
    char ch;
    char buf[256]; int bufLen = 0;
    short num = 0;
    char buf_num;
    while ((ch = instr[i++]) != 0) {
        if (num == 1) {
            buf_num = ch;
            num = 2;
            continue;
        }
        if (ch == ' ' || ch == '\t') {
            continue;
        }

        if ((ch >= 'a' && ch <= 'z' && ch != 'v') || (ch >= 'A' && ch <= 'Z' && ch != 'V') ||
                                                    (ch >= '0' && ch <= '9')) {
            buf[bufLen++] = ch;
            num = 1;
        } else {
            if (bufLen == 1) {
                outstr[j++] = buf[0]; bufLen = 0;
            }
            if (num == 2 && !(buf[0] >= '0' && buf[0] <= '9')) {
                outstr[j++] = buf_num;
                num = 0;
            }
            outstr[j++] = ch;
        }
    }
    if (bufLen > 0) {
        outstr[j++] = buf[0];
    }
    if (num == 2) {
        outstr[j++] = buf_num;
    }
    outstr[j] = '\0';
}

Formula::Formula(const Formula& F) {
    for (short i = 0; i < 11; ++i) {
        for (short j = 0; j < 13; ++j) {
            ActionsTable_[i][j] = Formula::ActionsTable_[i][j];
        }
    }
    root_ = F.root_;
}

Formula::Formula(Formula&& F) noexcept {
    for (short i = 0; i < 11; ++i) {
        for (short j = 0; j < 13; ++j) {
            ActionsTable_[i][j] = Formula::ActionsTable_[i][j];
        }
    }
    root_ = F.root_;
    F.root_ = nullptr;
}

Formula& Formula::operator=(const Formula& F) {
    if (this != &F) {
        for (short i = 0; i < 11; ++i) {
            for (short j = 0; j < 13; ++j) {
                ActionsTable_[i][j] = Formula::ActionsTable_[i][j];
            }
        }
        root_ = F.root_;
    }
    return *this;
}

Formula &Formula::operator=(Formula && F) noexcept {
    if (this != &F) {
        for (short i = 0; i < 11; ++i) {
            for (short j = 0; j < 13; ++j) {
                ActionsTable_[i][j] = Formula::ActionsTable_[i][j];
            }
        }
        root_ = F.root_;
        F.root_ = nullptr;
    }
    return *this;
}

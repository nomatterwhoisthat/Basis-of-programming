#ifndef FORMULAENODE_H
#define FORMULAENODE_H

#include <string>
#include <iostream>
#include <cmath>
#include <set>
#include "errors.h"
#include "avltree.h"

class FormulaNode {
public:
    virtual bool calc() const = 0;
    virtual std::string str() const = 0;
    virtual ~FormulaNode() {}
};
//------------------------------------------------------
class NumNode : public FormulaNode {
    const int num_;
public:
    NumNode(int x) : num_(x) {
        if (x < 0 || x > 1) {
            throw BigNumber();
        }
    }
    bool calc() const { return num_ != 0; }
    std::string str() const {
        return std::to_string(num_);
    }
};
//------------------------------------------------------
class BinNode : public FormulaNode {
protected:
    FormulaNode* left_, * right_;
public:
    BinNode(FormulaNode* L, FormulaNode* R) : left_(L), right_(R) {}
    ~BinNode() {
        delete left_;
        delete right_;
        left_ = right_ = nullptr;
    }
};
//------------------------------------------------------
class OneNode : public FormulaNode {
protected:
    FormulaNode* node_;
public:
    OneNode(FormulaNode* n) : node_(n) {}
    ~OneNode() {
        delete node_;
        node_ = nullptr;
    }
};
class ParamValue {
    std::string ch_;
    bool val_;
public:
    ParamValue(std::string const& c, bool value) : ch_(c), val_(value) {}
    void SetValue(bool value) { val_ = value; }
    bool getValue() const { return val_; }
    std::string getChar() const { return ch_; }
    // операторы нужны, чтобы можно было хранить объекты класса в дереве AVLTree
    bool operator<(const ParamValue& X)const { return ch_ < X.ch_; }
    bool operator==(const ParamValue& X) const { return ch_ == X.ch_; }
};
//------------------------------------------------------
namespace global {
    extern AVLTree<ParamValue> Workspace;
    extern std::set<std::string> variables;
}
//--------------------------------------------------------
class ParamNode : public FormulaNode {
    std::string ch_;
public:
    ParamNode(std::string const& s) : ch_(s) { }
    // либо получаем значение параметра из дерева, либо сохраняем его
    bool calc() const {
        global::variables.emplace(ch_);
        auto pos=global::Workspace.find(ParamValue(ch_, false));
        if (pos != global::Workspace.end()) {
            return (*pos).getValue();
        }
        bool tmp = false;
        global::Workspace.insert(ParamValue(ch_, tmp));
        return tmp;
    }
    std::string str() const {
        return ch_;
    }
};
//------------------------------------------------------
class ConjuctNode : public BinNode {
public:
    ConjuctNode(FormulaNode* L, FormulaNode* R) : BinNode(L,R) {}
    bool calc()const { 
        // если left_->calc() будет false, то не будет считаться right_->calc(), поэтому сохраняем в отдельные переменные (это важно, потому что нужно сохранить переменные в дереве)
        bool leftCalc = left_->calc();
        bool rightCalc = right_->calc();
        return leftCalc && rightCalc; 
    }
    std::string str() const {
        return "(" + left_->str() + " & " + right_->str() + ")";
    }
};
//------------------------------------------------------
class DisjunctNode : public BinNode {
public:
    DisjunctNode(FormulaNode* L, FormulaNode* R) : BinNode(L,R) {}
    bool calc()const {
        bool leftCalc = left_->calc();
        bool rightCalc = right_->calc();
        return leftCalc || rightCalc; 
    }
    std::string str() const {
        return "(" + left_->str() + " v " + right_->str() + ")";
    }
};
//------------------------------------------------------
class NegationNode : public OneNode {
public:
    NegationNode(FormulaNode* x) : OneNode(x) {}
    bool calc() const { return !node_->calc(); }
    std::string str() const {
        return '~' + node_->str();
    }
};
//------------------------------------------------------
class ImplicationNode : public BinNode {
public:
    ImplicationNode(FormulaNode* L, FormulaNode* R) : BinNode(L,R) {}
    bool calc()const {
        bool leftCalc = left_->calc();
        bool rightCalc = right_->calc();
        return !(leftCalc && !rightCalc);
    }
    std::string str() const {
        return "(" + left_->str() + " > " + right_->str() + ")";
    }
};
//------------------------------------------------------
class ReverseImplicationNode : public BinNode {
public:
    ReverseImplicationNode(FormulaNode* L, FormulaNode* R) : BinNode(L,R) {}
    bool calc()const {
        bool leftCalc = left_->calc();
        bool rightCalc = right_->calc();
        return !(rightCalc && !leftCalc);
    }
    std::string str() const {
        return "(" + left_->str() + " < " + right_->str() + ")";
    }
};
//------------------------------------------------------
class SumByModNode : public BinNode {
public:
    SumByModNode(FormulaNode* L, FormulaNode* R) : BinNode(L,R) {}
    bool calc()const {
        bool rightCalc = right_->calc();
        bool leftCalc = left_->calc();
        return !((rightCalc && leftCalc) || (!rightCalc && !leftCalc));
    }
    std::string str() const {
        return "(" + left_->str() + " + " + right_->str() + ")";
    }
};
//------------------------------------------------------
class EqNode : public BinNode {
public:
    EqNode(FormulaNode* L, FormulaNode* R) : BinNode(L,R) {}
    bool calc()const {
        return right_->calc() == left_->calc();
    }
    std::string str() const {
        return "(" + left_->str() + " = " + right_->str() + ")";
    }
};
//------------------------------------------------------
class ChefferStrokeNode : public BinNode {
public:
    ChefferStrokeNode(FormulaNode* L, FormulaNode* R) : BinNode(L,R) {}
    bool calc()const {
        bool left_b = left_->calc();
        bool right_b = right_->calc();
        return !(left_b && right_b);
    }
    std::string str() const {
        return "(" + left_->str() + " | " + right_->str() + ")";
    }
};
//------------------------------------------------------
class PierNode : public BinNode {
public:
    PierNode(FormulaNode* L, FormulaNode* R) : BinNode(L,R) {}
    bool calc()const {
        bool leftCalc = left_->calc();
        bool rightCalc = right_->calc();
        return !leftCalc && !rightCalc;
    }
    std::string str() const {
        return "(" + left_->str() + " ^ " + right_->str() + ")";
    }
};
//------------------------------------------------------
#endif

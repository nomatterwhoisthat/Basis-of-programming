#ifndef BOOLEXPR_H
#define BOOLEXPR_H

#include "formulae.h"
#include <fstream>
#include <string>

// количество условий в критерии Поста
const int numOfConditions = 5;

class BooleanExpression {
    Formula* formula_;
    std::set<std::string> local_variables; // уникальные переменные, встречающиеся в выражении (например: x1, x3)
    std::string saved_input; // исходное выражение сохраняем для string()

    bool* getResultTable(bool** table_truth, int num_of_values, int num_of_combinations);
    std::string getDnfStr(bool* values, int num_of_values);
    std::string getCnfStr(bool* values, int num_of_values);
    std::string getPolynomZhegalkin(bool** table_truth, bool const* convRes, int num_of_variables, int num_of_combinations);
    static AVLTree<ParamValue>::iterator getWorkspaceValue(std::string const& ch);
public:
    BooleanExpression(const char* formula_str) : formula_(new Formula(std::string(formula_str))), saved_input(std::string(formula_str)) {
        global::variables.clear(); // очищаем глобальное сет, сохраняющее все переменные, которые участвовали в процессе вычисления формулы
        formula_->calc();
        local_variables = global::variables; // сохраняем полученные глобальные переменный в локальный сет
    }

    BooleanExpression(BooleanExpression const&);
    BooleanExpression(BooleanExpression&&) noexcept;
    BooleanExpression& operator=(BooleanExpression const&);
    BooleanExpression& operator=(BooleanExpression&&) noexcept;

    ~BooleanExpression() {
        delete formula_;
    }

    std::string cnf();
    std::string dnf();
    std::string zhegalkin();
    operator std::string() const {
        return saved_input;
    };

    bool isRetainZero();
    bool isRetainOne();
    bool isMonotonous();
    bool isLinear();
    bool isSelfSame();

    inline static bool isFullSystem(const std::vector<BooleanExpression>& expressions);
};

// проверка на полноту по критерию Поста (колво выполненных условий в каждом столбце не равно колву выражений)
inline bool isFullSystem(const std::vector<BooleanExpression>& expressions) {
    int counter[numOfConditions]{0};
    for (auto expr : expressions) {
        if (expr.isRetainOne()) {
            counter[0]++;
        }
        if (expr.isRetainZero()) {
            counter[1]++;
        }
        if (expr.isMonotonous()) {
            counter[2]++;
        }
        if (expr.isLinear()) {
            counter[3]++;
        }
        if (expr.isSelfSame()) {
            counter[4]++;
        }
    }

    for (int i = 0; i < numOfConditions; ++i) {
        if (counter[i] == expressions.size()) {
            return false;
        }
    }

    return true;
}

#endif //BOOLEXPR_H

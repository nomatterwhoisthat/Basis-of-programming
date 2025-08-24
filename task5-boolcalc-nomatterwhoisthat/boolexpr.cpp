#include "boolexpr.h"

BooleanExpression::BooleanExpression(BooleanExpression const& other) : formula_(new Formula(other.saved_input)) {
    if (this != &other) {
        this->saved_input = other.saved_input;
        this->local_variables = other.local_variables;
    }
}

BooleanExpression::BooleanExpression(BooleanExpression&& other) noexcept {
    this->formula_ = other.formula_;
    this->saved_input = std::move(other.saved_input);
    this->local_variables = std::move(other.local_variables);

    other.formula_ = nullptr;
}

BooleanExpression& BooleanExpression::operator=(BooleanExpression const& other) {
    if (this != &other) {
        delete formula_;
        formula_ = new Formula(other.saved_input);
        saved_input = other.saved_input;
        local_variables = other.local_variables;
    }
    return *this;
}

BooleanExpression& BooleanExpression::operator=(BooleanExpression&& other) noexcept {
    delete formula_;
    formula_ = other.formula_;
    this->saved_input = std::move(other.saved_input);
    this->local_variables = std::move(other.local_variables);

    other.formula_ = nullptr;
    return *this;
}

// получаем значение переменной из глобального дерева переменных (сначала пробуем найти со значение false, потом с true)
AVLTree<ParamValue>::iterator BooleanExpression::getWorkspaceValue(std::string const& ch) {
    auto findWithFalseValue = global::Workspace.find(ParamValue{
        ch, false
    });
    if (findWithFalseValue != global::Workspace.end()) {
        return findWithFalseValue;
    }

    auto findWithTrueValue = global::Workspace.find(ParamValue{
        ch, true
    });
    if (findWithTrueValue != global::Workspace.end()) {
        return findWithTrueValue;
    }

    return global::Workspace.end();
}

// создаем таблицу истинности
bool** generateTruthTable(int num_of_variables, int num_of_combinations) {
    bool** truth_table = new bool*[num_of_combinations];
    for (int i = 0; i < num_of_combinations; ++i) {
        truth_table[i] = new bool[num_of_variables];
    }

    for (int j = 0; j < num_of_variables; ++j) {
        int halfPeriod = 1 << (num_of_variables - j - 1);
        bool value = false;

        for (int i = 0; i < num_of_combinations; ++i) {
            truth_table[i][j] = value;
            if ((i + 1) % halfPeriod == 0) {
                value = !value;
            }
        }
    }

    return truth_table;
}

// получаем строку dnf из строки в таблице истинности + заполняем глобальные переменные, чтобы затем вычислить формулу
std::string BooleanExpression::getDnfStr(bool* values, int num_of_values) {
    std::string result = "(";
    auto iter = local_variables.begin();
    for (int i = 0; i < num_of_values; ++i, ++iter) {
        auto workspace_iter = getWorkspaceValue(*iter);
        (*workspace_iter).SetValue(values[i]);
        if (values[i]) {
            result += *iter;
        } else {
            result += "~" + *iter;
        }
        if (i != num_of_values - 1) {
            result += " & ";
        }
    }
    result += ")";
    return result;
}

// считаем dnf
std::string BooleanExpression::dnf() {
    if (saved_input == "0" || saved_input == "1") {
        return saved_input;
    }

    int num_of_variables = int(local_variables.size());
    int num_of_combinations = 1 << num_of_variables;

    std::string result;

    bool** truth_table = generateTruthTable(num_of_variables, num_of_combinations);
    for (int i = 0; i < num_of_combinations; ++i) {
        std::string dnf_str = getDnfStr(truth_table[i], num_of_variables);
        if (formula_->calc()) {
            if (result.empty()) {
                result += dnf_str;
            } else {
                result += " v " + dnf_str;
            }
        }
    }

    for (int i = 0; i < num_of_combinations; ++i) {
        delete[] truth_table[i];
    }
    delete[] truth_table;

    return result;
}

// получаем строку cnf из строки в таблице истинности + заполняем глобальные переменные, чтобы затем вычислить формулу
std::string BooleanExpression::getCnfStr(bool* values, int num_of_values) {
    std::string result = "(";
    auto iter = local_variables.begin();
    for (int i = 0; i < num_of_values; ++i, ++iter) {
        auto workspace_iter = getWorkspaceValue(*iter);
        (*workspace_iter).SetValue(values[i]);
        if (!values[i]) {
            result += *iter;
        } else {
            result += "~" + *iter;
        }
        if (i != num_of_values - 1) {
            result += " v ";
        }
    }
    result += ")";
    return result;
}

// считаем cnf
std::string BooleanExpression::cnf() {
    if (saved_input == "0" || saved_input == "1") {
        return saved_input;
    }

    int num_of_variables = int(local_variables.size());
    int num_of_combinations = 1 << num_of_variables;
    
    std::string result;

    // для каждой строки в таблице истинности находим cnf строку
    bool** truth_table = generateTruthTable(num_of_variables, num_of_combinations);
    for (int i = 0; i < num_of_combinations; ++i) {
        std::string cnf_str = getCnfStr(truth_table[i], num_of_variables);
        if (!formula_->calc()) {
            if (result.empty()) {
                result += cnf_str;
            } else {
                result += " & " + cnf_str;
            }
        }
    }

    for (int i = 0; i < num_of_combinations; ++i) {
        delete[] truth_table[i];
    }
    delete[] truth_table;

    return result;
}

// возвращает вектор с результатами вычислений формулы для каждой строки в таблице истинности
bool* BooleanExpression::getResultTable(bool** table_truth, int num_of_values, int num_of_combinations) {
    bool* result = new bool[num_of_combinations];
    for (int i = 0; i < num_of_combinations; ++i) {
        auto iter = local_variables.begin();
        for (int j = 0; j < num_of_values; ++j, ++iter) {
            auto workspace_iter = getWorkspaceValue(*iter);
            (*workspace_iter).SetValue(table_truth[i][j]);
        }
        result[i] = formula_->calc();
    }
    return result;
}

// считаем вектор свертки для полинома жегалкина методом треугольника
bool* getConvolutionResult(bool const* input, int size) {
    bool* result = new bool[size + 1];
    int count = 0;
    result[count++] = input[0];
    if (size == 1) {
        delete[] input;
        return result;
    }
    while (size != 1) {
        bool* tmp = new bool[size];
        result[count++] = input[0] ^ input[1];
        for (int i = 0; i < size - 1; ++i) {
            tmp[i] = input[i] ^ input[i + 1];   
        }
        delete[] input;
        input = tmp;
        size--;
    }
    result[count] = *input;
    delete[] input;
    return result;
}

// возращает с итоговое выражение с полиномом жегалкина
std::string BooleanExpression::getPolynomZhegalkin(bool** table_truth, bool const* convRes, int num_of_variables, int num_of_combinations) {
    std::string result;
    for (int i = 0; i < num_of_combinations; ++i) {
        if (convRes[i]) {
            std::string term = "(";
            auto iter = local_variables.begin();
            for (int j = 0; j < num_of_variables; ++j, ++iter) {
                if (table_truth[i][j]) {
                    if (term == "(") {
                        term += *iter;
                    } else {
                        term += " & " + *iter;
                    }
                }
            }
            term += ")";
            if (term == "()") {
                term = "1";
            }
            
            if (result.empty()) {
                result = term;
            } else {
                result += " + " + term;
            }
        }
    }
    return result;
}

std::string BooleanExpression::zhegalkin() {
    if (saved_input == "0" || saved_input == "1") {
        return saved_input;
    }

    int num_of_variables = int(local_variables.size());
    int num_of_combinations = 1 << num_of_variables;

    std::string result;

    bool** truth_table = generateTruthTable(num_of_variables, num_of_combinations);
    bool* res = getResultTable(truth_table, num_of_variables, num_of_combinations);
    bool* convResult = getConvolutionResult(res, num_of_combinations);
    result = getPolynomZhegalkin(truth_table, convResult, num_of_variables, num_of_combinations);

    for (int i = 0; i < num_of_combinations; ++i) {
        delete[] truth_table[i];
    }
    delete[] truth_table;

    delete[] convResult;

    return result;
}

// проверка формулы на сохранение нуля
bool BooleanExpression::isRetainZero() {
    int num_of_variables = int(local_variables.size());
    auto iter = local_variables.begin();
    for (int i = 0; i < num_of_variables; ++i, ++iter) {
        auto workspace_iter = getWorkspaceValue(*iter);
        (*workspace_iter).SetValue(false);
    }
    return !formula_->calc();
}

// проверка формулы на сохранение единицы
bool BooleanExpression::isRetainOne() {
    int num_of_variables = int(local_variables.size());
    auto iter = local_variables.begin();
    for (int i = 0; i < num_of_variables; ++i, ++iter) {
        auto workspace_iter = getWorkspaceValue(*iter);
        (*workspace_iter).SetValue(true);
    }
    return formula_->calc();
}

// проверка формулы на монотонность
bool BooleanExpression::isMonotonous() {
    int num_of_variables = int(local_variables.size());
    int num_of_combinations = 1 << num_of_variables;

    bool** truth_table = generateTruthTable(num_of_variables, num_of_combinations);
    bool* result = getResultTable(truth_table, num_of_variables, num_of_combinations);
    
    // 0 0 1 - монотонна, 0 1 0 - немонотонна
    bool wasOne = false;
    for (int i = 0; i < num_of_combinations; ++i) {
        if (result[i]) {
            wasOne = true;
        } else if (!result[i] && wasOne) {
            for (int i = 0; i < num_of_combinations; ++i) {
                delete[] truth_table[i];
            }
            delete[] truth_table;

            delete[] result;
            return false;
        }
    }

    for (int i = 0; i < num_of_combinations; ++i) {
        delete[] truth_table[i];
    }
    delete[] truth_table;

    delete[] result;

    return true;
}

// проверяет, что нет в каждой строке таблицы истинности не более 1 true при значении свертки формулы равной true
bool checkOnLinear(bool** truth_table, bool const* convResult, int num_of_variables, int num_of_combinations) {
    for (int i = 0; i < num_of_combinations; ++i) {
        if (convResult[i]) {
            int count = 0;
            for (int j = 0; j < num_of_variables; ++j) {
                if (truth_table[i][j]) {
                    ++count;
                }
            }
            if (count > 1) {
                return false;
            }
        }
    }
    return true;
}

bool BooleanExpression::isLinear() {
    int num_of_variables = int(local_variables.size());
    int num_of_combinations = 1 << num_of_variables;

    bool result;

    bool** truth_table = generateTruthTable(num_of_variables, num_of_combinations);
    bool* res = getResultTable(truth_table, num_of_variables, num_of_combinations);
    bool* convResult = getConvolutionResult(res, num_of_combinations);
    result = checkOnLinear(truth_table, convResult, num_of_variables, num_of_combinations);

    for (int i = 0; i < num_of_combinations; ++i) {
        delete[] truth_table[i];
    }
    delete[] truth_table;

    delete[] convResult;

    return result;
}

// проверка на самодвойственность  (1 0 1 0 - самодвойствена)
bool BooleanExpression::isSelfSame() {
    int num_of_variables = int(local_variables.size());
    int num_of_combinations = 1 << num_of_variables;

    bool** truth_table = generateTruthTable(num_of_variables, num_of_combinations);
    bool* res = getResultTable(truth_table, num_of_variables, num_of_combinations);
    for (int i = 0, j = num_of_combinations - 1; i < j; ++i, --j) {
        if (res[i] == res[j]) {
            for (int i = 0; i < num_of_combinations; ++i) {
                delete[] truth_table[i];
            }
            delete[] truth_table;

            delete[] res;
            return false;
        }
    }

    for (int i = 0; i < num_of_combinations; ++i) {
        delete[] truth_table[i];
    }
    delete[] truth_table;

    delete[] res;

    return true;
}

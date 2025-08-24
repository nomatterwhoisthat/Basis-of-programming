#include "formulaenode.h"
namespace global {
    AVLTree<ParamValue> Workspace; // хранит в себе ВСЕ переменные и их значения (например: x1 = 1, x2 = 0)
    std::set<std::string> variables; // сохраняет переменные, которые участвовали в вычислении формулы
}

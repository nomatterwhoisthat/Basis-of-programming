#include "mtf.h"
//Cчитывам элемент и если найдется такой же в нашей таблице,то возращаем его номер
int getPosInVec(int const* v, int elem) {
    for (int i = 0; i < TABLE_SIZE; ++i) {
        if (v[i] == elem) {
            return i;
        }
    }
    return -1;
}

void MTF::compress(std::ifstream& infile, std::ofstream& outfile, char method) {
    if (method != char()) {
        outfile.write(&method, sizeof(method));
    }

    int* table = new int[TABLE_SIZE]{0};
    //Присваиваем каждому элемету таблицы номер
    for (int i = 0; i < TABLE_SIZE; ++i) {
        table[i] = i;
    }

    while (infile.peek() != EOF) {
        //Получаем номер нашего элемента
        int pos = getPosInVec(table, int(infile.get()));
        //Выводим позицию
        outfile.put(static_cast<char>(pos));
        
        int elem = table[pos];
        //Смещаем нашу таблицн на один элемент 
        for (int j = pos; j > 0; --j) {
            table[j] = table[j - 1];
        }
       //Переносим наш входной элемент в нулевую позицию
        table[0] = elem;
    }

    delete[] table;
}

void MTF::decompress(std::ifstream& infile, std::ofstream& outfile) {
    int* table = new int[TABLE_SIZE]{0};
     //Присваиваем каждому элемету таблицы номер
    for (int i = 0; i < TABLE_SIZE; ++i) {
        table[i] = i;
    }

    while (infile.peek() != EOF) {
        int pos = int(infile.get());
        //Присваиваем переменной эдемент на данной позиции в таблице
        int ch = table[pos];
        //Выводим символ
        outfile.put(static_cast<char>(ch));
        //Смещаем нашу таблицн на один элемент 
        for (int j = pos; j > 0; --j) {
            table[j] = table[j - 1];
        }
        //Переносим наш входной элемент в нулевую позицию
        table[0] = ch;
    }

    delete[] table;
}

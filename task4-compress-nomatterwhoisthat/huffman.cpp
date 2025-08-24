#include "huffman.h"
#include "vector.h"

void Huffman::deleteTree(HuffmanNode* node) {
    if (node != nullptr) {
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }
}
//рекурсивно удалить дерево с корня
Huffman::~Huffman() {
    deleteTree(root);
}

int partition(Vector<HuffmanNode*>& vec, int start, int end) {
    HuffmanNode* pivot = vec[end];
    int i = start - 1;

    for (int j = start; j < end; j++) {
        if (vec[j]->freq < pivot->freq) {
            i++;
            std::swap(vec[i], vec[j]);
        }
    }

    std::swap(vec[i + 1], vec[end]);

    return i + 1;
}

void quicksort(Vector<HuffmanNode*>& vec, int start, int end) {
    if (start < end) {
        int partition_idx = partition(vec, start, end);
        quicksort(vec, start, partition_idx - 1);
        quicksort(vec, partition_idx + 1, end);
    }
}

//считаем сколько раз каждый элемент встретился и записываем данные в вектор
void fillFreqVec(std::ifstream& infile, Vector<HuffmanNode*>& nodes) {
    Vector<size_t> table;
    for (int i = 0; i < HUFFMAN_TABLE_SIZE; ++i) {
        table.push(0);
    }

    while (infile.peek() != EOF) {
        unsigned char ch = infile.get();
        table[int(ch)]++;
    }

    for (int i = 0; i < table.size(); ++i) {
        if (table[i] != 0) {
            nodes.push(new HuffmanNode{static_cast<unsigned char>(i), table[i]});
        }
    }
    //двигаем указатель файла в начало
    infile.seekg(0, std::ios::beg);
}
//находит элемент с минимальной частотой и удаляет его из вектора
HuffmanNode* getNodeWithMinFreq(Vector<HuffmanNode*>& nodes) {
    int minInd = 0;
    size_t minFreq = nodes[0]->freq;

    for (int i = 1; i < nodes.size(); ++i) {
        if (nodes[i]->freq < minFreq) {
            minFreq = nodes[i]->freq;
            minInd = i;
        }
    }

    HuffmanNode* minNode = nodes[minInd];
    nodes.erase(minInd);
    return minNode;
}
//строим дерево хаффмана, записываем оставшийся элемент массива в корень
void Huffman::fillTree(Vector<HuffmanNode*>& nodes) {
    while (nodes.size() > 1) {
        HuffmanNode* left = getNodeWithMinFreq(nodes);
        HuffmanNode* right = getNodeWithMinFreq(nodes);

        HuffmanNode* n = new HuffmanNode{'\0', left->freq + right->freq, nullptr, nullptr};
        n->left = left;
        n->right = right;
        nodes.push(n);
        quicksort(nodes, 0, nodes.size() - 1);
    }
    root = nodes[0];
}
//обходим дерево и присваем каждому символу его код
void coding(Vector<std::string>& codes, HuffmanNode* node, const std::string& code) {
    if (node == nullptr) {
        return;
    }

    if (node->left == nullptr && node->right == nullptr) {
        codes[int(node->ch)] = code;
    }

    coding(codes, node->left, code + "0");
    coding(codes, node->right, code + "1");
}

void writeTable(Vector<HuffmanNode*>& nodes, std::ofstream& outfile) {
    //Мы записываем в выходной файл символы и их частоту
    for (int i = 0; i < nodes.size(); ++i) {
        outfile.put(static_cast<char>(nodes[i]->ch));
        outfile.write(reinterpret_cast<char*>(&nodes[i]->freq), sizeof(nodes[i]->freq));
    }
    //Два '\n' нужно для того,чтобы понять ,что мы заполнили всю таблицу (символ - частота) в выходной файл
    outfile.put('\n');
    outfile.put('\n');
    outfile.put('\n'); // хранит в себе shift, то сколько бит нужно считать в последнем байту (игнорируем ненужные, чтобы не плодить лишние символы)
}

void Huffman::compress(std::ifstream& infile, std::ofstream& outfile, char method) {
    outfile.write(&method, sizeof(method));
    //вектор хранит символы таблицы таблицы аски и ноды хаффмана (позиция векторе = символу в таблице аски символа)
    Vector<HuffmanNode*> nodes;
    fillFreqVec(infile, nodes);
    int nodes_size = nodes.size();

    writeTable(nodes, outfile);

    quicksort(nodes, 0, nodes.size() - 1);
    fillTree(nodes);

    //сопоставляет каждому символу его код
    Vector<std::string> codes;
    for (int i = 0; i < HUFFMAN_TABLE_SIZE; ++i) {
        codes.push("");
    }
    //обрабатываем случай, когда в дереве 1 элемент (чтобы не заполнило код пустой строкой)
    if (nodes_size == 1) {
        codes[int(nodes[0]->ch)] = "0";
    } else {
        coding(codes, root, "");
    }

    long start_pos = outfile.tellp(); // запоминаем текущую позицию
    int shift = 0;
    //байт, который будет записан в сжатый файл
    unsigned char code = char();
    while (infile.peek() != EOF) {
        unsigned char ch = infile.get();
        for (int i = 0; i < codes[int(ch)].size(); ++i) {
            if (codes[int(ch)][i] == '1') {
                code |= 1 << shift; // устанавливаем 1 в нужный бит
            }
            ++shift;

            if (shift % 8 == 0) {
                // std::cout << " code:" << code << ' ';
                outfile.put(static_cast<char>(code));
                code = char();
                shift = 0;
            }
        }
    }
    if (shift != 0) {
        outfile.put(static_cast<char>(code));
    }

    // перемещаемся на третий '\n' и записываем вместо него shift
    outfile.seekp(start_pos - 1);
    char offset = static_cast<char>(shift);
    outfile.write(&offset, 1);
    outfile.seekp(std::ios::end);
}

// заполняем вектор (позиция символа в таблице аски - частота)
void read_table(std::ifstream& infile, Vector<HuffmanNode*>& nodes) {
    while (true) {
        unsigned char ch = infile.get();
        if (ch == '\n' && infile.peek() == '\n') {
            infile.get();
            break;
        }
        size_t freq;
        infile.read(reinterpret_cast<char*>(&freq), sizeof(freq));
        nodes.push(new HuffmanNode{ch, freq, nullptr, nullptr});
    }
}

struct Found {
    unsigned char ch;
    bool found;
};

// ищем символ, код которого совпадает с переданным
Found getCharByCode(const Vector<std::string>& codes, const std::string& code) {
    for (int i = 0; i < codes.size(); ++i) {
        if (codes[i] == code) {
            return Found{static_cast<unsigned char>(i), true};
        }
    }
    return Found{char(), false};
}

void Huffman::decompress(std::ifstream& infile, std::ofstream& outfile) {
    // делаем аналогичные действия, что и при кодировании, чтобы в итоге получить вектор (позиция символа в таблице аски - его код)
    Vector<HuffmanNode*> nodes;
    read_table(infile, nodes);
    int nodes_size = nodes.size();
    
    quicksort(nodes, 0, nodes.size() - 1);
    fillTree(nodes);

    Vector<std::string> codes;
    for (int i = 0; i < HUFFMAN_TABLE_SIZE; ++i) {
        codes.push("");
    }

    if (nodes_size == 1) {
        codes[int(nodes[0]->ch)] = "0";
    } else {
        coding(codes, root, "");
    }

    // считываем байт, который означает сколько бит нужно считать в последнем байте (игнорируем лишние биты)
    unsigned char offsetCh = infile.get();
    int offset = static_cast<int>(offsetCh);

    std::string code;
    while (infile.peek() != EOF) {
        unsigned char ch = infile.get();
        for (int i = 0; i < 8; ++i) {
            if ((ch & (1 << i)) != 0) { // проверяем равен ли нужный бит единице
                code += "1";
            } else {
                code += "0";
            }
            Found f = getCharByCode(codes, code);
            if (f.found) {
                if (!(infile.peek() == EOF && i >= offset && offset != 0)) {
                    outfile.put(static_cast<char>(f.ch));
                }
                code = "";
            }
        }
    }
}

#include "lz77.h"

void LZ77::compress(std::ifstream& infile, std::ofstream& outfile, char method) {
    if (method != char()) {
        outfile.write(&method, sizeof(method));
    }

    std::string input((std::istreambuf_iterator<char>(infile)), (std::istreambuf_iterator<char>()));
    std::string buf;

    for (int i = 0; i < input.size(); ++i) {
        int match_pos = 0;
        int match_len = 0;

        for (int j = 0; j < buf.size(); ++j) {
            int len = 0;
            //Cчитаем длину совпадающих символов с буфером
            while (i + len < input.size() && len < WINDOW_SIZE && buf[(j + len) % buf.size()] == input[i + len]) {
                ++len;
            }
            if (len >= match_len && len != 0) {
                match_len = len;
                match_pos = int(buf.size()) - j;
            }
        }
        //Кладем в буфер совпадающую подстроку
        for (int j = 0; j < match_len; ++j) {
            buf.push_back(input[i + j]);
        }

        bool wasSet = false;
        unsigned char next = char();
        //Выделяем следующий символ после совпадающей подстроки и кладем в буфер
        if (i + match_len < input.size()) {
            next = input[i + match_len];
            buf.push_back(static_cast<char>(next));
            wasSet = true;
        }
        //Если длина буфера больше длины окна,то удаляем ведущие символы
        while (buf.size() > WINDOW_SIZE) {
            buf.erase(buf.begin());
        }
        //Переходим к следующей позиции
        i += match_len;

        outfile.put(static_cast<char>(match_pos));
        outfile.put(static_cast<char>(match_len));
        outfile.put(static_cast<char>(next));
        if (!wasSet) {
            outfile.put(static_cast<char>(WINDOW_SIZE + 1));
        }
    }
}

void LZ77::decompress(std::ifstream& infile, std::ofstream& outfile) {
    std::string buf;

    while (infile.peek() != EOF) {
        int pos = int(infile.get());
        int len = int(infile.get());
        char next = char(infile.get());

        std::string seen;
        //i - позиция в буфере
        //j - счетчик совпадающей строки
        for (int i = int(buf.size()) - pos, j = 0; j < len; i = (i + 1) % int(buf.size()), ++j) {
            seen.push_back(buf[i]);//записываем совпадающую подстроку
            outfile.write(&buf[i], sizeof(buf[i]));
        }

        for (int i = 0; i < seen.size(); ++i) {
            buf.push_back(seen[i]);//записываем его в буфер
        }

        buf.push_back(next);

        while (buf.size() > WINDOW_SIZE) {
            buf.erase(buf.begin());//удаляем ведущие символы так,чтобы длина буфера была не больше длины окна
        }

        if (int(infile.peek()) != WINDOW_SIZE + 1) {
            outfile.write(&next, sizeof(next));
        } else {
            break;
        }
    }
}


#include "DataBase.h"
char* generate_error(const char* left, const char* right, bool dyn_arr, char** source = nullptr) {
	int sum_size = int(strlen(left)) + int(strlen(right));
	char* new_str = new char[sum_size + 1]{0};
	int i = 0;
	while (i < strlen(left)) {
		new_str[i] = left[i];
		i++;
	}
    int j = strlen(left);
	while (j < sum_size) {
		new_str[j] = right[j - strlen(left)];
		++j;
	}
	delete[] source;

	if (dyn_arr) {
		delete[] right;
	}
	return new_str;
}

void free_memory(char** str, int size, int k = -2) {
	int i = 0;
	while (i < size) {
		if (i != k) {
			delete[]str[i];
			str[i] = nullptr;
		}
		i++;
	}
	if (k == -2) {
		delete[] str;
	}
}

int main() {
	BD bd;
	const int size = 10;// количество слов в методе add
	const int n = 64;
	bool exit = false;
	while (!exit) {
		std::cout << "> ";
		char method[n]{ 0 };//массив,который будет хранить в себе методы
		std::cin.getline(method, sizeof(method));
		int i = 0;
		int j = 0;
		bool space = false;
		while (i < n) {
			if (method[i] == ' ') {
				if (space || (i + 1 < n && method[i + 1] == ',')) {
					++i;
					continue;
				}
				space = true;
			}
			else {
				space = false;
			}
			method[j++] = method[i++];
		}
		char first[7]{ 0 };
		for (int i = 0; method[i] != ' ' && method[i] != '\0'; i++) {
			first[i] = method[i];
		}
		if (strcmp(first, "load") == 0) {
			char* fname = new char[n] {0};
			int i = 5;
			int j = 0;
			while (method[i] != '\0') {
				fname[j++] = method[i++];
			}
			
			bd.load_BD(fname);
			delete[]fname;
		}
		else if (strcmp(first, "save") == 0) {
			char* fname = new char[n] {0};
			int i = 5;
			int j = 0;
			while (method[i] != '\0') {
				fname[j++] = method[i++];
			}
			bd.save_BD(fname);
			delete[]fname;
		}
		else if (strcmp(first, "export") == 0) {
			char* fname = new char[n] {0};
			int i = 7;
			int j = 0;
			while (method[i] != '\0') {
				fname[j++] = method[i++];
			}
			bd.export_BD(fname);
			delete[]fname;
		}

		else if (strcmp(first, "delete") == 0) {
			char* id = new char[n] {0};
			int i = 7;
			int j = 0;
			while (method[i] != '\0') {
				id[j++] = method[i++];
			}
			bd.delete_(atoi(id));
			delete[]id;
		}
		else if (strcmp(first, "dom") == 0) {
			char* ticker = new char[n] {0};
			int i = 4;
			int j = 0;
			while (method[i] != '\0') {
				ticker[j++] = method[i++];
			}
			bd.dom_ticker(ticker);
			delete[]ticker;
		}
		else if (strcmp(first, "print") == 0) {
			bd.print_BD();
		}
		else if (strcmp(first, "clear") == 0) {
			bd.clear();
		}
		else if (strcmp(first, "quit") == 0) {
			exit = true;
		}
		else if (strcmp(first, "add") == 0) {
			char** words = new char* [size];
			int words_size[size]{ 0 };
			for (int i = 0; i < size; ++i) {
				words[i] = new char[n]{0};
			}
			char* date = new char[n] {0};
			char* time = new char[n] {0};
			int size_d = 0;
			int size_t = 0;
			int i = 4;
			int j = 0;
			int count = 0;
			bool wrong_date_format = false;
			while( method[i] != '\0') {
				if (method[i] == ',' && method[i + 1] == ' ') {
					i++;
					continue;
				}
				if (method[i] != ' ') {
					if (count < 3) {
						date[size_d++] = method[i];
					}
					else if (count >= 3 && count < 6) {
						time[size_t++] = method[i];
					}
				}
				if (method[i] == ' ' || (count < 3 && method[i] == '.') || (count < 6 && method[i] == ':') || method[i] == ',' || method[i] == '/') {
					if (method[i] == '/') {
						wrong_date_format = true;
					}
					count++;
					j= 0;
					i++;
					continue;
				}
				words[count][j++] = method[i++];
				words_size[count]++;
			}
			if (atoi(words[0]) == 0 || atoi(words[1]) == 0 || atoi(words[2]) == 0 || wrong_date_format) {
				free_memory(words, size);
				char error[20] = "Wrong date format: ";
				char* err = generate_error(error, date, true);
				std::cout << err << '\n';
				delete[]err;
				continue;
			}

			if (atoi(words[0]) < 0 || atoi(words[0]) > 31 || (atoi(words[0]) == 29 && atoi(words[1]) == 2)) {
				free_memory(words, size, 0);
				delete[]date;
				char error[23] = "Day value is invalid: ";
				char* err = generate_error(error, words[0], true, words);
				std::cout << err << '\n';
				delete[]err;
				continue;
			}

			if (atoi(words[1]) < 0 || atoi(words[1]) > 12) {
				free_memory(words, size, 1);
				delete[]date;
				char error[25] = "Month value is invalid: ";
				char* err = generate_error(error, words[1], true, words);
				std::cout << err << '\n';
				delete[]err;
				continue;
			}

			if (atoi(words[2]) < 0 || atoi(words[2]) > 9999) {
				free_memory(words, size, 2);
				delete[] date;
				char error[24] = "Year value is invalid: ";
				char* err = generate_error(error, words[2], true, words);
				std::cout << err << '\n';
				delete[]err;
				continue;
			}

			if ((atoi(words[3]) == 0 && strcmp(words[3], "00") != 0) || (atoi(words[4]) == 0 && strcmp(words[4], "00") != 0) || (atoi(words[5]) == 0 && strcmp(words[5], "00") != 0)) {
				free_memory(words, size);
				char error[20] = "Wrong time format: ";
				char* err = generate_error(error, time, true);
				std::cout << err << '\n';
				delete[]err;
				continue;
			}

			if ((atoi(words[3]) < 0 || atoi(words[3]) > 23) || (atoi(words[4]) < 0 || atoi(words[4]) > 59) || (atoi(words[5]) < 0 || atoi(words[5]) > 59)) {
				free_memory(words, size);
				char error[24] = "Time value is invalid: ";
				char* err = generate_error(error, time, true);
				std::cout << err << '\n';
				delete[]err;
				continue;
			}

			if ((strcmp(words[7], "buy") != 0) && (strcmp(words[7], "sell") != 0)) {
				free_memory(words, size, 7);
				char error[18] = "Unknown command: ";
				char* err = generate_error(error, words[7], true, words);
				std::cout << err << '\n';
				delete[]err;
				continue;
			}

			bool request = true;
			if (strcmp(words[7], "buy") == 0) {
				request = true;
			}
			else if (strcmp(words[7], "sell") == 0) {
				request = false;
			}

			bd.add(Data{ atoi(words[0]),atoi(words[1]),atoi(words[2]),atoi(words[3]),atoi(words[4]),atoi(words[5]) }, words[6], atoi(words[8]), request, atof(words[9]));
			free_memory(words, size);
			delete[]date;
			delete[]time;
		}
		else {
			char error[18] = "Unknown command: ";
			char* err = generate_error(error, first, false);
			std::cout << err << '\n';
			delete[]err;
		}

	}
	return 0;
}

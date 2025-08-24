#ifndef DATABASE
#define DATABASE

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>

struct Data {
	int day;
	int month;
	int year;
	int hour;
	int minute;
	int seconds;
};

struct Apply {
	char ticker[32];
	bool request;
	int quantity;
	double price;
	int ID_Apply;
	Data time;
};

class BD {
private:
	Apply* vector;
	int capacity;
	int length;
	int ID;
	void resize() {
		Apply* new_vector = new Apply[capacity * 2];
		for (int i = 0; i < capacity; ++i) {
			new_vector[i] = vector[i];
		}
		delete[]vector;
		capacity *= 2;
		vector = new_vector;
	}

	template <typename T>
	void sort(bool (*comparator)(const T&, const T&), Apply* vector, int length) {
		// choose sort
		for (int j = 0; j < length - 1; ++j) {
			int k = j;
			for (int i = k + 1; i < length; ++i) {
				if (comparator(vector[i], vector[k])) {
					k = i;
				}
			}
			if (j < k) {
				std::swap(vector[j], vector[k]);
			}
		}
	}

	bool static compare_str(const char a[32], char* str) {
		for (int i = 0; i < strlen(str); ++i) {
			if (i > 32) {
				return false;
			}
			if (a[i] >= 'A' && a[i] <= 'Z') {
				if (str[i] >= 'A' && str[i] <= 'Z') {
					if (char('a' + (a[i] - 'A')) != char('a' + (str[i] - 'A'))) {
						return false;
					}
				}
				else {
					if (char('a' + (a[i] - 'A')) != str[i]) {
						return false;
					}
				}
			}
			else {
				if (str[i] >= 'A' && str[i] <= 'Z') {
					if (a[i] != char('a' + (str[i] - 'A'))) {
						return false;
					}
				}
				else {
					if (a[i] != str[i]) {
						return false;
					}
				}
			}
		}
		return true;
	}

public:

	BD() : capacity(10), length(0), ID(1) {
		vector = new Apply[capacity];
	};

	~BD() {
		delete[] vector;
	};

	void add(Data time, char* ticker, int quantity, bool request, double price);
	void delete_(int ID);
	void clear();
	void load_BD(const char* filename);
	void save_BD(const char* filename);
	void export_BD(const char* filename);
	void print_BD();
	void dom_ticker(char* ticker);
};

#endif

#include "DataBase.h"

bool decrease_of_date(const Apply& a1, const Apply& a2) {
	if (a1.time.year > a2.time.year) {
		return true;
	}
	if (a1.time.month > a2.time.month) {
		return true;
	}
	if (a1.time.day > a2.time.day) {
		return true;
	}
	if (a1.time.hour > a2.time.hour) {
		return true;
	}
	if (a1.time.minute > a2.time.minute) {
		return true;
	}
	if (a1.time.seconds > a2.time.seconds) {
		return true;
	}
	return false;
}

bool sortByTimeAndPrice(const Apply& a1, const Apply& a2) {
	if (a1.time.year != a2.time.year) {
		return a1.time.year < a2.time.year;
	}
	if (a1.time.month != a2.time.month) {
		return a1.time.month < a2.time.month;
	}
	if (a1.time.day != a2.time.day) {
		return a1.time.day < a2.time.day;
	}
	if (a1.time.hour != a2.time.hour) {
		return a1.time.hour < a2.time.hour;
	}
	if (a1.time.minute != a2.time.minute) {
		return a1.time.minute < a2.time.minute;
	}
	if (a1.time.seconds != a2.time.seconds) {
		return a1.time.seconds < a2.time.seconds;
	}
	if (a1.price != a2.price) {
		return a1.price > a2.price;
	}
	return a1.time.seconds < a2.time.seconds;
}

bool increase_of_date(const Apply& a1, const Apply& a2) {
	if (a1.time.year < a2.time.year) {
		return true;
	}
	if (a1.time.month < a2.time.month) {
		return true;
	}
	if (a1.time.day < a2.time.day) {
		return true;
	}
	if (a1.time.hour < a2.time.hour) {
		return true;
	}
	if (a1.time.minute < a2.time.minute) {
		return true;
	}
	if (a1.time.seconds < a2.time.seconds) {
		return true;
	}
	return false;
}

bool decrease_price(const Apply& first, const Apply& second) {
	return first.price > second.price;
}

bool increase_price(const Apply& first, const Apply& second) {
	return first.price < second.price;
}

void BD::add(Data time, char* ticker, int quantity, bool request, double price) {
	if (length + 1 > capacity) {
		resize();
	}

	// For buy
	sort(increase_price, vector, length);
	for (int i = 0; i < length; ++i) {
		if (compare_str(vector[i].ticker, ticker)) {
			if (request && !vector[i].request) {
				if (vector[i].price <= price) {
					if (vector[i].quantity <= quantity) {
						quantity -= vector[i].quantity;
						vector[i].quantity = 0;
					}
					else {
						vector[i].quantity -= quantity;
						quantity = 0;
					}
				}
			}
		}
	}

	// For sell
	sort(decrease_price, vector, length);
	for (int i = 0; i < length; ++i) {
		if (compare_str(vector[i].ticker, ticker)) {
			if (!request && vector[i].request) {
				if (vector[i].price >= price) {
					if (vector[i].quantity <= quantity) {
						quantity -= vector[i].quantity;
						vector[i].quantity = 0;
					}
					else {
						vector[i].quantity -= quantity;
						quantity = 0;
					}
				}
			}
		}
	}

	Apply req;
	memcpy(req.ticker, ticker, 32);
	req.request = request;
	req.quantity = quantity;
	req.price = price;
	req.ID_Apply = ID;
	req.time = time;
	vector[length] = req;
	++length;
	++ID;
}

void BD::delete_(int ID) {
	for (int i = 0; i < length; ++i) {
		if (vector[i].ID_Apply == ID) {
			for (int j = i; j < length - 1; ++j) {
				vector[j] = vector[j + 1];
			}
			break;
		}
	}
	--length;
}

void BD::clear() {
	int* ids = new int[length];
	int count = 0;
	for (int i = 0; i < length; ++i) {
		if (vector[i].quantity == 0) {
			ids[count++] = vector[i].ID_Apply;
		}
	}
	for (int i = 0; i < count; ++i) {
		delete_(ids[i]);
	}
	delete[] ids;
}

void BD::load_BD(const char* filename) {
	std::ifstream in(filename, std::ios_base::binary);
	if (!in.is_open()) {
		std::cout << "Can not open database " << filename << std::endl;
		return;
	}
	in.read((char*)&ID, sizeof(int));
	in.read((char*)&capacity, sizeof(int));
	in.read((char*)&length, sizeof(int));
	delete[] vector;
	vector = new Apply[capacity];
	in.read((char*)vector, sizeof(Apply) * length);
	in.close();
}

void BD::save_BD(const char* filename) {
	std::ofstream out(filename, std::ios::binary);
	if (!out.is_open()) {
		std::cout << "Can not write to file " << std::endl;
		return;
	}
	out.write((char*)&ID, sizeof(int));
	out.write((char*)&capacity, sizeof(int));
	out.write((char*)&length, sizeof(int));
	out.write((char*)vector, sizeof(Apply) * length);
	out.close();
}


void BD::export_BD(const char* filename) {
	std::ofstream out(filename);
	if (!out.is_open()) {
		std::cout << "Can not write to file " << filename << std::endl;
		return;
	}
	sort(sortByTimeAndPrice, vector, length);
	out << std::fixed;
	out.precision(2);
	for (int i = 0; i < length; ++i) {
		if (vector[i].request) {
			out << std::setfill('0') << std::setw(4) << vector[i].time.year << "." << std::setfill('0') << std::setw(2) << vector[i].time.month << "." << std::setfill('0') << std::setw(2) << vector[i].time.day << " " << std::setfill('0') << std::setw(2) << vector[i].time.hour << ":" << std::setfill('0') << std::setw(2) << vector[i].time.minute << ":" << std::setfill('0') << std::setw(2) << vector[i].time.seconds << ", " << vector[i].ticker << ", " << "buy" << ", " << vector[i].quantity << ", " << vector[i].price << "\n";

		}
		else {
			out << std::setfill('0') << std::setw(4) << vector[i].time.year << "." << std::setfill('0') << std::setw(2) << vector[i].time.month << "." << std::setfill('0') << std::setw(2) << vector[i].time.day << " " << std::setfill('0') << std::setw(2) << vector[i].time.hour << ":" << std::setfill('0') << std::setw(2) << vector[i].time.minute << ":" << std::setfill('0') << std::setw(2) << vector[i].time.seconds << ", " << vector[i].ticker << ", " << "sell" << ", " << vector[i].quantity << ", " << vector[i].price << "\n";

		}
	}
	out.close();
}

void BD::print_BD() {
	for (int i = 0; i < length; ++i) {
		if (vector[i].request) {
			std::cout << vector[i].ID_Apply << ", " << std::setfill('0') << std::setw(4) << vector[i].time.year << "." << std::setfill('0') << std::setw(2) << vector[i].time.month << "." << std::setfill('0') << std::setw(2) << vector[i].time.day << " " << std::setfill('0') << std::setw(2) << vector[i].time.hour << ":" << std::setfill('0') << std::setw(2) << vector[i].time.minute << ":" << std::setfill('0') << std::setw(2) << vector[i].time.seconds << ", " << vector[i].ticker << ", " << "buy" << ", " << vector[i].quantity << ", " << vector[i].price << std::endl;
		}
		else {
			std::cout << vector[i].ID_Apply << ", " << std::setfill('0') << std::setw(4) << vector[i].time.year << "." << std::setfill('0') << std::setw(2) << vector[i].time.month << "." << std::setfill('0') << std::setw(2) << vector[i].time.day << " " << std::setfill('0') << std::setw(2) << vector[i].time.hour << ":" << std::setfill('0') << std::setw(2) << vector[i].time.minute << ":" << std::setfill('0') << std::setw(2) << vector[i].time.seconds << ", " << vector[i].ticker << ", " << "sell" << ", " << vector[i].quantity << ", " << vector[i].price << std::endl;
		}
	}
}

void BD::dom_ticker(char* ticker) {
	int count_buy = 0;
	int count_sell = 0;
	Apply* buy = new Apply[length];
	Apply* sell = new Apply[length];
	for (int i = 0; i < length; ++i) {
		if (compare_str(vector[i].ticker, ticker)) {
			if (vector[i].request) {
				buy[count_buy++] = vector[i];
			}
			else if (!vector[i].request) {
				sell[count_sell++] = vector[i];
			}
		}
	}
	sort(decrease_of_date, sell, count_sell);
	sort(decrease_price, sell, count_sell);
	sort(increase_of_date, buy, count_buy);
	sort(decrease_price, buy, count_buy);
	std::cout << std::fixed;
	std::cout.precision(2);
	for (int i = 0; i < count_sell; ++i) {
		std::cout << "sell, " << sell[i].price << ", " << sell[i].quantity << ", " << std::setfill('0') << std::setw(4) << sell[i].time.year << "." << std::setfill('0') << std::setw(2) << sell[i].time.month << "." << std::setfill('0') << std::setw(2) << sell[i].time.day << " " << std::setfill('0') << std::setw(2) << sell[i].time.hour << ":" << std::setfill('0') << std::setw(2) << sell[i].time.minute << ":" << std::setfill('0') << std::setw(2) << sell[i].time.seconds << '\n';
	}
	for (int i = 0; i < count_buy; ++i) {
		std::cout << "buy, " << buy[i].price << ", " << buy[i].quantity << ", " << std::setfill('0') << std::setw(4) << buy[i].time.year << "." << std::setfill('0') << std::setw(2) << buy[i].time.month << "." << std::setfill('0') << std::setw(2) << buy[i].time.day << " " << std::setfill('0') << std::setw(2) << buy[i].time.hour << ":" << std::setfill('0') << std::setw(2) << buy[i].time.minute << ":" << std::setfill('0') << std::setw(2) << buy[i].time.seconds << '\n';
	}
	delete[]buy;
	delete[]sell;
}

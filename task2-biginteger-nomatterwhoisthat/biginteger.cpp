#include "biginteger.h"


void BigInteger::print() const {
	if (size_ == 0) {
		std::cout << "0\n";
		return;
	}

	if (!sign_) {
		std::cout << "-";
	}

	//std::cout << vector_[size_ - 1];
	for (int i = size_ - 1; i >= 0; --i) {
		std::cout << vector_[i];
	}

	std::cout << "\n";
}

BigInteger::BigInteger() : size_(0), sign_(true), vector_(nullptr) {
	vector_ = new int[1];
	vector_[0] = 0;
	
}
void BigInteger::normalize() {
	//Убираем ведущие нули
	while (size_ > 1 && vector_[size_ - 1] == 0) {
		--size_;
	}

	// Проверяем знаки
	if (size_ == 1 && vector_[0] == 0) {
		sign_ = true;
	}

	if (vector_[size_ - 1] < 0) {
		sign_ = !sign_;
		vector_[size_ - 1] = -vector_[size_ - 1];
	}
}

std::string to_string(const BigInteger& A) {
	if (A == 0) {
		return "0";
	}

	std::string res;
	if (A.size_ == 1) {
          if (!A.sign_) {
            res += '-';
          }
         }


	//Преобразуем в строку
	for (int i = A.size_ - 1; i >= 0; --i) {
		ull cur = A.vector_[i];
		for (int j = 0; j < BASE_LEN; ++j) {
			res += char(cur % 10 + '0');
			cur /= 10;
		}
	}

	//Избавляемся от лишних символов
	while (res.size() > 1 && res.back() == '0') {
		res.pop_back();
	}

	// Переворачиваем строку
	unsigned int left = (res[0] == '-') ? 1 : 0;
	unsigned int right = res.size() - 1;
	while (left < right) {
		std::swap(res[left], res[right]);
		++left;
		--right;
	}

	return res;
}



BigInteger::BigInteger(ll n) {
	//handle the case when the number is 0
	if (n == 0) {
		size_ = 0;
		sign_ = true;
		vector_ = nullptr;
		return;
	}
	if (n > 0) {
		sign_=true;
		n *= (int)sign_;
	}
	//check the sign
	else {
		sign_=false;
		n *= (-1);
	}

	//determine the number of digits
	size_ = 0;
	ll temp = n;
	while (temp!=0) {
		temp /= BASE;
		size_++;
	}
	vector_ = new int[size_];//array for our number eith the certain size

	//сохраняем цифры числа в массив от наименее значимого(единиц) до наиболее значимого
	int i = 0;
	while (i < size_) {
		vector_[i] = (int)(n % BASE);
		n /= BASE;
		i++;
	}

}

BigInteger::BigInteger(ull n) {
	//handle the case when the number is 0
	if (n == 0) {
		size_ = 0;
		sign_ = true;
		vector_ = nullptr;
		return;
	}

	sign_ = true;//знак будет положительным для unsigned long long
	
	size_ = 0;
	ull temp = n;
	while (temp!=0) {
		temp /= BASE;
		size_++;
	}
	vector_ = new int[size_];//array for our number eith the certain size

	//сохраняем цифры числа в массив от наименее значимого(единиц) до наиболее значимого
	int i = 0;
	while (i < size_) {
		vector_[i] = (int)(n % BASE);
		n /= BASE;
		i++;
	}
}

BigInteger::BigInteger(int n) : BigInteger(static_cast<ll>(n)) {}
BigInteger::BigInteger(unsigned int n) : BigInteger(static_cast<ull>(n)) {}
BigInteger::BigInteger(l n) : BigInteger(static_cast<ll>(n)) {}
BigInteger::BigInteger(ul n) : BigInteger(static_cast<ull>(n)) {}

BigInteger::BigInteger(const std::string& s) {
	int start = 0;
	if (s[0] == '-') {
		sign_ = true;
		start = 1;
	}
	else {
		sign_ = false;
	}
	size_ =int( (s.size() - start + BASE_LEN - 1) / BASE_LEN);
	vector_ = new int[size_];
	std::memset(vector_, 0, size_ * sizeof(int));
	for (int i = start; i < s.size(); i++) {
		int digit = s[i] - '0';
		int index =(int)( (s.size() - i - 1 + BASE_LEN) / BASE_LEN - 1);
		vector_[index] = vector_[index] * 10 + digit;
	}
	normalize();
	
}


BigInteger::BigInteger(const BigInteger& other) : size_(other.size_), sign_(other.sign_), vector_(new  int[other.size_]) {
    for (int i = 0; i < size_; ++i) {
        vector_[i] = other.vector_[i];
    }
}


BigInteger& BigInteger::operator= (const BigInteger& other) {
	if (this != &other) {
		delete[] vector_; 

		size_ = other.size_;
		sign_ = other.sign_;
		vector_ = new int[size_];

		if (other.vector_ != nullptr) {
			std::memcpy(vector_, other.vector_, size_ * sizeof(int));
		}
	}

	return *this;
}




BigInteger::BigInteger(BigInteger&& other) noexcept
	: vector_(other.vector_), size_(other.size_), sign_(other.sign_)
{
	other.vector_ = nullptr;
	other.size_ = 0;
	other.sign_ = false;
}


BigInteger& BigInteger::operator=(BigInteger&& other)noexcept {
	if (this != &other) {
		swap(other);
	}
	return *this;
}

BigInteger::~BigInteger() { 
	delete[] vector_;
}


bool operator==(const BigInteger& a, const BigInteger& b) {
	if (a.sign_ != b.sign_ || a.size_ != b.size_) {
		return false;
	}
	for (int i = 0; i < a.size_; ++i) {
		if (a.vector_[i] != b.vector_[i]) {
			return false;
		}
	}
	return true;
}

bool operator==(const int& a, const BigInteger& b) {
	return BigInteger(a) == b;
}

bool operator!=(const BigInteger& a, const BigInteger& b) {
	return !(a == b);
}


bool operator>(const BigInteger& a, const BigInteger& b) {
	if (a.sign_ != b.sign_) {
		return (int)a.sign_ < (int)b.sign_;
	}

	if (a.size_ != b.size_) {
		return (a.size_ > b.size_) ^ a.sign_;
	}

	for (int i = a.size_ - 1; i >= 0; i--) {
		if (a.vector_[i] != b.vector_[i]) {
			return (a.vector_[i] < b.vector_[i]) ^ a.sign_;
		}
	}

	return false;
}

bool operator>=(const BigInteger& a, const BigInteger& b) {
	return ((a > b) || (a == b));
}


bool operator<(const BigInteger& a, const BigInteger& b) {
	return b > a;
}

bool operator<=(const BigInteger& a, const BigInteger& b) {
	return ((a < b) || (a == b));
}


BigInteger BigInteger::operator-() const {
	BigInteger tmp(*this);
	if (tmp.size_ == 1 && tmp[0] == 0) {
		tmp.sign_ = false;
	}
	else {
		tmp.sign_ = !tmp.sign_;
	}
	return tmp;
}



BigInteger BigInteger::operator+() const {
	BigInteger tmp(*this);
	return tmp;
}



BigInteger operator-(const BigInteger& a, const BigInteger& b) {
	 if (b == 0) {
	  //Если второй операнд равен нулю, то вычитание становится ненужной операцией, поэтому возвращается исходное значение a
	  return a;
	 }
	 if (a == b) {
	 // Разность двух чисел равна 0
	  return BigInteger(0);
	 }
	 if (a.sign_ != b.sign_) {
	  // вычитание отрицательного числа эквивалентно сложению их абсолютных значений
	  return a + (-b);
	 }
		if (a < b) {
	 // вычитание большего числа из меньшего - отрицательное число
	  return -(b - a);
	 }

	  // Если a >= b, то вычитание большего числа из меньшего приведет к получению отрицательного числа
	  int size = a.size_;
	  int* result = new int[size]();

	  int carry = 0;
	  for (int i = 0; i < size; i++) {
	   int diff = a.vector_[i] - carry;
	   if (i < b.size_) {
	    diff -= b.vector_[i];
	   }
	   if (diff < 0) {
	    carry = 1;
	    diff += BASE;
	   }
	   else {
	    carry = 0;
	   }
	   result[i] = diff;
	  }

	  // Удаляем ведущие нули
	  while (size > 0 && result[size - 1] == 0) {
	   size--;
	  }

	  BigInteger difference(result, size, a.sign_);
	  return difference;
}


BigInteger BigInteger::abs() const {
	BigInteger result(*this);
	result.sign_ = true;
	return result;
}

BigInteger operator+(const BigInteger& a, const BigInteger& b) {
	// Если один из операндов отрицателен, мы можем просто вычесть абсолютные значения
	if (a.sign_ != b.sign_) {
		return a - (-b);
	}

	int size = std::max(a.size_, b.size_) + 1;
	int* result = new int[size]();

	ull carry = 0;
	bool all_zero = true;  // Флаг для проверки равна ли сумма абсолютных значений нулю
	for (int i = 0; i < size; i++) {
		ull sum = carry;
		if (i < a.size_) {
			sum += static_cast<ull>(a.vector_[i]);
		}
		if (i < b.size_) {
			sum += static_cast<ull>(b.vector_[i]);
		}
		result[i] = static_cast<int>(sum % BASE);
		carry = sum / BASE;
		// Проверяем, является ли сумма абсолютных значений ненулевой
		if (result[i] != 0) { 
			all_zero = false;
		}
	}

	if (all_zero) { 
		delete[] result;
		return BigInteger(0);
	}

	while (size > 0 && result[size - 1] == 0) {
		size--;
	}

	BigInteger sum(result, size, a.sign_);
	return sum;
}


BigInteger& BigInteger::operator+=(const BigInteger& b) {
	*this = *this + b;
	return *this;
}

BigInteger& BigInteger::operator-=(const BigInteger& b) {
	*this = *this - b;
	return *this;
}
// Prefix decrement operator (--x)
BigInteger& BigInteger::operator--() {
	*this = *this - 1;
	return *this;
}

// Postfix decrement operator (x--)
BigInteger BigInteger::operator--(int) {
	BigInteger result(*this);
	*this = *this - 1;
	return result;
}

// Prefix increment operator (++x)
BigInteger& BigInteger::operator++() {
	*this += 1;
	return *this;
}

// Postfix increment operator (x++)
BigInteger BigInteger::operator++(int) {
	BigInteger result(*this);
	*this += 1;
	return result;
}



BigInteger operator*(const BigInteger& a, const BigInteger& b) {
	BigInteger result;
	result.sign_ = (a.sign_ == b.sign_);// Устанавливаем знак результата в зависимости от равенства знаков операндов
	result.resize(a.size_ + b.size_);// Изменяем размер вектора результата для хранения произведения
	for (int i = a.size_ - 1; i >= 0; --i) {
		int carry = 0;
		for (int j = b.size_ - 1; j >= 0; --j) {
			long long prod = (long long)a.vector_[i] * (long long)b.vector_[j] + (long long)result.vector_[i + j + 1] + carry;// Вычисляем произведение текущих цифр и прибавляем значение из предыдущего разряда и перенос
			result.vector_[i + j + 1] = (int)(prod % BASE);// Записываем последнюю цифру произведения в текущий разряд результата
			carry = (int)(prod / BASE);// Вычисляем перенос для следующего разряда
		}
		result.vector_[i] = carry;// Записываем оставшийся перенос в старший разряд результата
	}
	 // Если старший разряд результата равен нулю, удаляем ведущие нули
	if (result.vector_[0] == 0) {
		result.normalize();
	}
	return std::move(result);
}


BigInteger& BigInteger::operator*=(const BigInteger& other) {
	*this = *this * other;
	return *this;
}

void BigInteger::resize(int new_size) {
	if (new_size > size_) {
		int diff = new_size - size_;
		int* new_vector = new int[new_size];
		for (int i = 0; i < size_; ++i) {
			new_vector[i + diff] = vector_[i];
		}
		for (int i = 0; i < diff; ++i) {
			new_vector[i] = 0;
		}
		size_ = new_size;
		delete[] vector_;
		vector_ = new_vector;
	}
}



BigInteger operator/(const BigInteger& a, const BigInteger& b) {
	BigInteger result;

	bool new_sign = (a.sign_ == b.sign_);// Определяем знак результата в зависимости от равенства знаков операндов
	BigInteger dividend = (a.sign_ ? a : -a);
	BigInteger divisor = (b.sign_  ? b : -b);
	
	 // Генерируем исключение, если делитель равен нулю
	if (divisor == 0) {
		throw std::runtime_error("Division by zero.");
	}
        // Если делимое меньше делителя, результат равен нулю
	if (dividend < divisor) {
		return BigInteger(0);
	}
        // Если делимое равно делителю, результат равен 1 или -1 в зависимости от знака
	if (dividend == divisor) {
		return (new_sign ? BigInteger(1) : BigInteger(-1));
	}
	
	BigInteger tmp(0);
	BigInteger div(0);


	while ((tmp + divisor.abs()) <= dividend.abs()) {
		tmp += divisor.abs();
		div += 1;
	}

	new_sign = (a.sign_ == b.sign_);
	result = div;
	result.sign_ = new_sign;

	return result;
}

BigInteger& BigInteger::operator/=(const BigInteger& other) {
	*this = *this / other;
	return *this;
}

BigInteger operator%(const BigInteger& a, const BigInteger& b) {
	BigInteger quotient = a / b;
	BigInteger result = a - (quotient * b);
	return result;
}

BigInteger& BigInteger::operator%=(const BigInteger& other) {
	*this = *this % other;
	return *this;
}

int main() {
	BigInteger a = 10;
	(a /= 2) /= 2;
	a.print();
	BigInteger b = -23 % 5;
	b %= 2;
	b.print();
}



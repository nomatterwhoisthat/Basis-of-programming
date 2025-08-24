#include "BigInt.h"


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

BigInteger::BigInteger() : size_(0), sign_(true) {
	vector_ = nullptr;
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

	// if (vector_[size_ - 1] < 0) {
	// 	sign_ = !sign_;
	// 	vector_[size_ - 1] = -vector_[size_ - 1];
	// }
}
std::string ll_to_str(ll n) {

  std::string str;
  std::string res_str;

  ll num = n;

  int index = 0;
  
  if (num < 0) {
    num *= -1;
    str.push_back('-');
    res_str.push_back('-');
    ++index;
  }


  for(;num!=0;){
	 str.push_back(static_cast<char>(num % BASE_LEN + '0'));
    num /= BASE_LEN;
  }
  
  int i = static_cast<int>(str.size()) - 1;
  while (i>=index)
  {
	res_str.push_back(str[i]);
	--i;
  }
  

  return res_str;

}
std::string str_sum(const std::string& first, const std::string& second) {
    // Определяем  размер строк,которые будем складывать
    const std::string& str_1 = (first.length() >= second.length()) ? first : second;
    const std::string& str_2 = (first.length() < second.length()) ? first : second;

    std::string res ;
    int carry = 0;

    for (int i = static_cast<int>(str_1.length()-1), j = static_cast<int>(str_2.length() - 1); i >= 0; --i, --j) {
        int digit_1 = (i >= 0) ? (str_1[i] - '0') : 0;
        int digit_2 = (j >= 0) ? (str_2[j] - '0') : 0;

        int sum = digit_1 + digit_2 + carry;
        carry = sum / 10; // Считаем остаток для следующей итерации
        res.insert(res.begin(), static_cast<char>(sum % 10 + '0'));
	
    }

   
    if (carry > 0) {
        res = static_cast<char>('0' + carry) + res;
    }

    return res;
}

std::string str_mult(std::string first_str, std::string second_str) {

 
  if (first_str == "0" || second_str == "0") {
    return "0";
  }

  
  if (second_str == "1") {
    return first_str;
  }

  if (first_str == "1") {
    return second_str;
  }

  
  std::string result ;
  std::string tmp ;

  int count = 0;
  int num = 0;
  int i = static_cast<int>(second_str.length()) - 1;
  
  
  while (i >= 0) {
    tmp = "0";
    num = second_str[i] - '0'; // Получаем текущей символ,как число

   
    for (int j = 0; j < num; ++j) {
      tmp = str_sum(first_str,tmp);
    }

   
    for (int k = 0; k < count; ++k) {
      tmp += "0";
    }

    ++count;

  
    result = str_sum(result, tmp); 

    --i;
  }

  return result;
}


std::string to_string(const BigInteger& A) {

  std::string result = "0";
  std::string max_size = "2147483648";
  
  if (A == 0) {
	return result;
  }
  std::string deg= "2147483648";
  result = ll_to_str(A.vector_[0]);
  std::string temp;
 
  int index=1;
  while(index<A.size_){
	temp = str_mult(deg, ll_to_str(A.vector_[index]));
    result = str_sum(result,temp);
    deg = str_mult(deg, (std::string)max_size);
	++index;
  }

  if (result.empty()) {
    result = "0";
    return result;
  }

  if (!A.sign_) {
    std::string neg_res = "-";
    neg_res += result;
    return neg_res;
  }

  return result;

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
	vector_ = new int[size_]{0};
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
	vector_ = new int[size_]{0};
	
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


BigInteger::BigInteger(std::string str) : size_(1){
	size_t str_length = str.length();
	if (str.length() == 0)
	   { 
		throw std::invalid_argument(str); 
		}

	//Проверяем знак
	if (str[0] == '-') {
        sign_ = false;
        str.erase(0, 1);
        --str_length;
    } else {
        sign_ = true;
    }

	if (str_length == 0) {
        throw std::invalid_argument("Invalid input");
    }
	

	vector_ = new int[size_]{0};
	vector_[0] = 0;
	int num_of_bits = 0;
   while (true) {
 //Выделяем последний бит строки 
    int last_bit = static_cast<int>(str[str_length - 1]) % 2;

// Считаем его значение 
int bit_val = (1 << num_of_bits++) * last_bit;

// Присваиваем его соотвествующему элементу
vector_[size_ - 1] += bit_val;
        //Проверяем всю ли строку мы обработали
		bool tmp=divide_into_two(str);
        if (tmp) {
            break;
        }

        if (num_of_bits % 31 == 0) {
			int* tmp = new int[size_ + 1]{0};
            for (int i = 0; i < size_; ++i) {
                tmp[i] = vector_[i];
            }
			delete[] vector_;
			vector_ = tmp;
			++size_;
			num_of_bits = 0;
			
		}
	}
}



bool BigInteger::divide_into_two(std::string& str) {
	
	//result нужен для распознования строки из 0
	bool result = true;

	size_t length = str.length();
	int first = 0;
	int new_digit = 0;

	for (int i = 0; i < length; ++i) {

		int second = static_cast<int>(str[i] - '0');
        if (second == 0 || second == 1) {
           new_digit = 0;
       } else if (second == 2 || second == 3) {
           new_digit = 1;
       } else if (second == 4 || second == 5) {
           new_digit = 2;
       } else if (second == 6 || second == 7) {
          new_digit = 3;
       } else if (second == 8 || second == 9) {
          new_digit = 4;
       } else {
          throw std::invalid_argument(str);
       }

     if (first % 2 != 0) {
         new_digit += 5;
      }
	    //Преобразование числа в символ
		if (new_digit != 0) 
		{ 
			result = false; 
		}
		str[i] = static_cast<char>(new_digit + '0');

		//Передвигаемся на одну позицию
		first = second;
	}

	return result;
}






BigInteger::BigInteger(const BigInteger& other) : size_(other.size_), sign_(other.sign_) {
    if (other.vector_ != nullptr) {
        vector_ = new int[size_]{0};
		for (int i = 0; i < size_; ++i) {
				vector_[i] = other.vector_[i];
			}
        //std::copy(other.vector_, other.vector_ + size_, vector_);
    } else {
        vector_ = nullptr;
    }
}


BigInteger& BigInteger::operator= (const BigInteger& other) {
	if (this != &other) {
		delete[] vector_;
		vector_ = nullptr;
		size_ = other.size_;
		sign_ = other.sign_;

		if (other.vector_ != nullptr) {
			vector_ = new int[size_]{0};
			for (int i = 0; i < size_; ++i) {
				vector_[i] = other.vector_[i];
			}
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
        delete[] vector_;
        vector_ = nullptr;
        size_ = other.size_;
        sign_ = other.sign_;

        vector_ = other.vector_;
        other.vector_ = nullptr; 
        other.size_ = 0;
        other.sign_ = false;
    }

	return *this;
}

BigInteger::~BigInteger() { 
	delete[] vector_;
	vector_ = nullptr;
}

bool operator==(const BigInteger& a, const BigInteger& b) {
	if (a.sign_ != b.sign_) {
        return (a.size_ == 0) && (b.size_ == 0);
    } 

	if(a.size_ != b.size_) {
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
		return a.sign_;
	}

	if (a.size() != b.size()) {
		return a.size()>b.size();
	}

	if (a.vector_ == nullptr || b.vector_ == nullptr) {
        throw std::runtime_error("Null vector encountered");
    }
	for (int i = a.size_ - 1; i >= 0; i--) {
		if (a.vector_[i] != b.vector_[i]) {
			return (a.vector_[i] < b.vector_[i]) ^ a.sign_;
		}
	}

	return false;
}

bool operator>=(const BigInteger& a, const BigInteger& b) {
	return !(a < b);
}


bool operator<(const BigInteger& a, const BigInteger& b) {
	return b > a;
}

bool operator<=(const BigInteger& a, const BigInteger& b) {
	return !(b < a);
}

BigInteger BigInteger::operator-() const {
    BigInteger tmp(*this);
	tmp.sign_=!tmp.sign_;
    return tmp;
}


BigInteger BigInteger::operator+() const {
	BigInteger tmp(*this);
	return tmp;
}



BigInteger operator-(const BigInteger& a, const BigInteger& b) {
	if(a.sign_==b.sign_ and a==b){
		return BigInteger(0);
	}
	return a + (-b);
}


BigInteger BigInteger::abs() const {
	BigInteger result(*this);
	result.sign_ = true;
	return result;
}

BigInteger operator+(const BigInteger& a, const BigInteger& b) {
	
	/*for (int index = 0; index < ((a.size_ < b.size_) ? b.size_ : a.size_); ++index){
		int aDigit = (index < a.size_) ? a.vector_[index] : 0;
		int bDigit = (index < b.size_) ? b.vector_[index] : 0;
		std::cout << "a[" << index << "]: " << aDigit << std::endl;
		std::cout << "b[" << index << "]: " << bDigit << std::endl << std::endl;
	}*/

	if (b == 0){
		return BigInteger(a);
	}
	if (a == 0){
		return BigInteger(b);
	}

	if (a.sign_ != b.sign_ && a.abs() == b.abs()){
		return BigInteger(0);
	}



	BigInteger result;
	//delete[] result.vector_;
     
	 if(a.size_ < b.size_){
		result.size_=b.size_+1;
	 }else{
		result.size_=a.size_+1;
	 }
	
	result.vector_ = new int[result.size_]{0};

	if (a.sign_ == b.sign_){
		result.sign_ = b.sign_;
		int carry = 0;
		for (int i = 0; i < result.size_; ++i){
		    ll sum = carry;

			if (i < b.size_){
				sum += b.vector_[i];
			}

			if (i < a.size_){
				sum += a.vector_[i];
			}
			
			result.vector_[i] = static_cast<int>(sum % BASE);
			carry = static_cast<int>(sum / BASE);
		}
	}else{
		if (a.abs() < b.abs()){
			result.sign_ = b.sign_;

			int carry = 0;
			for (int i = 0; i < b.size_; ++i){
				int diff = b.vector_[i] - carry;
				if (i < a.size_){
					diff -= a.vector_[i];
				}
				if (diff < 0){
					carry = 1;
					diff += static_cast<int>(BASE);
				}else{
					carry = 0;
				}
				result.vector_[i] = diff;
			}
		}else if(a.abs()>=b.abs()){
			result.sign_ = a.sign_;

			int carry = 0;
			for (int i = 0; i < a.size_; ++i){
				ll diff = a.vector_[i] - carry;
				if (i < b.size_){
					diff -= b.vector_[i];
				}
				if (diff < 0){
					carry = 1;
					diff += BASE;
				}else{
					carry = 0;
				}
				result.vector_[i] = static_cast<int>(diff);
			}
		}
	}

	// if (result != 0) {
	// 	result.normalize();
	// }
	result.normalize();
	return result;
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
	if (b == 0 || a == 0){
		return BigInteger(0);
	}
	if (a == 1){
		return b;
	}
	if (b == 1){
		return a;
	}

    result.sign_ = (a.sign_ == b.sign_);
	// std::cout << "a sign: " << a.sign_ << '\n';
	// std::cout << "b sign: " << b.sign_ << '\n';
	// std::cout << "result sign: " << result.sign_ << '\n';
	// std::cout << "a size: " << a.size_ << '\n';
	// std::cout << "b size: " << b.size_ << '\n';

    // Calculate the total size needed for the result
    result.size_ = a.size_ + b.size_;
	//std::cout << "result size: " << total_size << '\n';
    //result.resize(total_size);
	if (result.size_ == 0) {
		return BigInteger();
	}
	//delete[] result.vector_;
	result.vector_ = new int[result.size_]{0};

    // Perform long multiplication
    for (int i = 0; i < a.size_; ++i) {
        int carry = 0;
        for (int j = 0; j < b.size_; ++j) {
			// std::cout<<"a="<<a.vector_[i]<<'\n';
			// std::cout<<"b="<<b.vector_[j]<<'\n';
			// std::cout<<"result="<<result.vector_[i + j]<<'\n';
			// std::cout<<"carry="<<carry<<'\n';
			if (a.vector_ != nullptr && b.vector_ != nullptr && result.vector_ != nullptr) {
				ull prod = (ull)a.vector_[i] * (ull)b.vector_[j] + (ull)result.vector_[i + j] + carry;
				int tmp = static_cast<int>(prod % BASE);
				result.vector_[i + j] = tmp;
				carry = static_cast<int>(prod / BASE);
			} else {
				throw std::runtime_error("Null vector encountered");
			}
        }

        if (carry > 0) {
            result.vector_[i + b.size_] += carry;
        }
    }

	// std::cout << "before operator*: \n";
	// result.print();
	// std::cout << "sign: " << result.sign_ << '\n';
    // Normalize the result
    result.normalize();
	// std::cout<<"operator*:"<<std::endl;
	// std::cout << "sign: " << result.sign_ << '\n';
    //result.print();
    return result;
}


BigInteger& BigInteger::operator*=(const BigInteger& other) {
	*this = *this * other;
	return *this;
}

// void BigInteger::resize() {
// 	int* tmp = new int[size_ + 1]{0};
//             for (int i = 0; i < size_; ++i) {
//                 tmp[i] = vector_[i];
//             }
// 			delete[] vector_;
// 			vector_ = tmp;
// 			++size_;
// }



BigInteger operator/(const BigInteger& a, const BigInteger& b) {
    
    if (b == BigInteger(0)) {
        throw std::runtime_error("Division by zero");
    }

   
    if (b == BigInteger(1)) {
        return a;
    } 
	
    if (b == BigInteger(-1)) {
        return -a;
    }

	if (a.abs() < b.abs()){
		return BigInteger(0);
	}

    
    bool res_sign = (a.sign_ == b.sign_);

    
    BigInteger dividend = (a.sign_ ? a : -a);
    BigInteger divisor = (b.sign_ ? b : -b);

    
    BigInteger quotient(0);
	delete[] quotient.vector_;

	quotient.size_ = a.size_ - b.size_ + 1;
	quotient.vector_ = new int[quotient.size_]{0};

   
    for (int i = quotient.size_ - 1; i >= 0; --i) {
        int left = 0;
        int right = BASE - 1;
    	int digit = 0;

        while (left < right) {
            int mid = (right - left) / 2 + left;
			quotient.vector_[i] = mid;
            BigInteger product = divisor * quotient;

            if (product < dividend) {
                digit = mid;
                left = mid + 1;
            } else if (product > dividend){
                right = mid;
            } else {
				digit = mid;
				break;
			}
        }

        quotient.vector_[i] = digit;
    }

    quotient.normalize();
    quotient.sign_ = res_sign;

    return quotient;
}

BigInteger& BigInteger::operator/=(const BigInteger& other) {
	*this = *this / other;
	return *this;
}

BigInteger operator%(const BigInteger& a, const BigInteger& b) {
	BigInteger quotient = a / b;
	BigInteger mult = quotient * b;
	BigInteger result = a - mult;
	return result;
}


BigInteger& BigInteger::operator%=(const BigInteger& other) {
	*this = *this % other;
	return *this;
}




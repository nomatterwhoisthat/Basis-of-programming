#ifndef CHECK
#define CHECK
#include <iostream>
#include <string>
#include <limits>   

typedef long long ll;
typedef unsigned long long ull;
typedef unsigned long ul;
typedef long l;

constexpr ull BASE = 1ULL << 31;
const unsigned int BASE_LEN = 10; // Number of digits in base

class BigInteger {
private:
	
	int* vector_;//the array to store digits
	int size_;// the number of digits in array
	bool sign_;// positive or negative
	static bool divide_into_two(std::string&);

public:
	
	//default constructor
	BigInteger();
	//сonstructors from numeric types
	BigInteger(ll n);
	BigInteger(ull n);
	// Остальных конструкторы от числовых типов мы можем преобразовать к unsigned long long / long long
	BigInteger(int n);
	BigInteger(unsigned int n);
	BigInteger(l n);
	BigInteger(ul n);
	BigInteger(int* vec, int size, bool sign): vector_(vec), size_(size), sign_(sign) {}
    //constructor for string
	void normalize();
	BigInteger(std::string);
	//copy constructor
	BigInteger(const BigInteger& other);
	//operator= for copy constructor
	BigInteger& operator=(const BigInteger& other);
	//move constructor
	BigInteger(BigInteger&& other)noexcept;
	//operator= for move constructor
	BigInteger& operator=(BigInteger&& other)noexcept;
	//destructor
	unsigned int operator[](int i) const { return vector_[i]; };
	~BigInteger();
	
	void print()const;
	void resize();
	int size()const{
		return size_;
	}
	
	friend bool operator<(BigInteger const&, BigInteger const&);
	friend bool operator>(BigInteger const&, BigInteger const&);
	friend bool operator<=(BigInteger const&, BigInteger const&);
	friend bool operator>=(BigInteger const&, BigInteger const&);
	friend bool operator==(BigInteger const&, BigInteger const&);
	friend bool operator!=(BigInteger const&, BigInteger const&);
	friend bool operator==(const int& a, const BigInteger& b);
	
	BigInteger operator-()const;
	BigInteger operator+()const;
	BigInteger abs() const;
	BigInteger& operator--();
	BigInteger operator--(int);
	BigInteger& operator++();
	BigInteger operator++(int);
	
	
	friend BigInteger operator+(const BigInteger&, const BigInteger&);
	friend BigInteger operator-(const BigInteger&, const BigInteger&);
	friend BigInteger operator*(const BigInteger&,const BigInteger&);
	friend BigInteger operator/(const BigInteger&, const BigInteger&);
	friend BigInteger operator%(const BigInteger&, const BigInteger&);
	
	
    BigInteger& operator+=(const BigInteger&);
	BigInteger& operator-=(const BigInteger&);
	BigInteger& operator*=(const BigInteger&);
	BigInteger& operator/=(const BigInteger&);
	BigInteger& operator%=(const BigInteger&);
	friend std::string ll_to_str(ll num) ;
	friend std::string str_sum(const std::string& , const std::string& ) ;
	friend std::string str_mult(std::string, std::string ) ;
	friend std::string to_string(const BigInteger& );
	static BigInteger compute_gcd(const BigInteger& a, const BigInteger& b) {
	
	if(a.get_size()==0 and b.get_size()==1){
		return BigInteger(0);
	}
		BigInteger x = a.abs();
		BigInteger y = b.abs();

		for (; y != 0; ) {
			BigInteger temp = y;
			
			y = x % y;
			x = std::move(temp);
		}


		return x;
	}

	size_t to_size_t() const {
		if (size_ > 1 || (size_ == 1 && vector_[0] > std::numeric_limits<size_t>::max())) {
			throw std::overflow_error("BigInteger is out of range for size_t");
		}
		return static_cast<size_t>(vector_[0]);
	}

	bool get_sign()const{
		return sign_;
	}

	int get_size()const {
		return size_;
	}
};


#endif

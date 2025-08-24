#ifndef CHECK
#define CHECK
#include <iostream>
#include <cstring>
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned long ul;
typedef long l;

constexpr ull BASE = 1LL << 32;
const unsigned int BASE_LEN = 10; // Number of digits in base

class BigInteger {
private:
	
	int* vector_;//the array to store digits
	//int capacity; // Capacity of the digits array
	int size_;// the number of digits in array
	bool sign_;// positive or negative
	void swap(BigInteger& other) {
		std::swap(vector_, other.vector_);
		std::swap(size_, other.size_);
		std::swap(sign_, other.sign_);
	}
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
	BigInteger(const std::string&);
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
	void resize(int);
	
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
	
	friend std::string to_string(const BigInteger& );
};
#endif

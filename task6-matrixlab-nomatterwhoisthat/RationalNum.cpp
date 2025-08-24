#include <iostream>
#include "BigInt.h"
#include "RationalNum.h"

void RationalNum::normalize()
{
    if (numer_.size()== 0)
    {
        numer_=0;
        denomin_ = 1;
    }
    else
    {
        if (denomin_ < 0 && numer_ > 0)
        {
            denomin_ = denomin_.abs();
            numer_ = -numer_;
        }

        if (numer_ < 0 && denomin_ < 0)
        {
            numer_ = numer_.abs();
            denomin_ = denomin_.abs();
        }

        BigInteger gcd_ = BigInteger::compute_gcd(numer_, denomin_);

        numer_ /= gcd_;
        denomin_ /= gcd_;
    }
}

    // Constructors
RationalNum::RationalNum() {
    numer_=0;
    denomin_=1;
}
RationalNum::RationalNum(const BigInteger& numer, const BigInteger& denomin) {
    numer_=numer;
    denomin_=denomin; 
    normalize();
}
   
   //copy constructor
RationalNum::RationalNum(const BigInteger& numer){
    numer_=numer;
    denomin_=1;
    normalize();
    //std::cout << "Rational copied from another instance" << std::endl;  
}

    // operator= for copy
RationalNum& RationalNum::operator=(const RationalNum& other) {
    if (this != &other) {
          numer_ = other.numer_;
          denomin_ = other.denomin_;
    }
    return *this;
 }

BigInteger RationalNum::get_numer()const{
    return numer_;
}

BigInteger RationalNum::get_denomin()const{
    return denomin_;
}
RationalNum::RationalNum(int val){
    numer_=val;
    denomin_=1;
    normalize();
}

RationalNum::RationalNum(size_t val){
    numer_=val;
    denomin_=1;
    normalize();
}



bool RationalNum::operator==(const RationalNum& other)const{
    bool result=(numer_==other.numer_)and(denomin_==other.denomin_);
    return result;
}

bool RationalNum::operator!=(const RationalNum& other)const{
    bool result=!(*this==other);
    return result;
}

bool RationalNum::operator>(const RationalNum& other)const{
    bool result=(numer_*other.denomin_ > other.numer_*denomin_);
    return result;
}


bool RationalNum::operator<(const RationalNum& other)const{
    bool result=(numer_*other.denomin_ < other.numer_*denomin_);
    return result;
}

bool RationalNum::operator>=(const RationalNum& other)const{
    bool result=!(*this < other);
    return result;
}


bool RationalNum::operator<=(const RationalNum& other)const{
    bool result=!(*this > other);
    return result;
}

RationalNum RationalNum::operator-() const{
    BigInteger new_numer=-numer_;
    return RationalNum(new_numer, denomin_);
}

RationalNum& RationalNum::operator+=(const RationalNum& other) {
    *this=*this+other;
    normalize();
    return *this;
    
}

RationalNum& RationalNum::operator-=(const RationalNum& other) {
    *this = *this - other;
    normalize();
    return *this;
}

RationalNum& RationalNum::operator*=(const RationalNum& other) {
    *this=*this*other;
    return *this;
}


RationalNum& RationalNum::operator/=(const RationalNum& other) {
    *this=*this/other;
    return *this;
}

RationalNum RationalNum::operator+(const RationalNum& other) const {
    BigInteger new_denomin = denomin_ * other.denomin_;
    BigInteger new_numer = numer_ * other.denomin_ + other.numer_ * denomin_;
    return RationalNum(new_numer, new_denomin);
}

 
RationalNum RationalNum::operator-(const RationalNum& other) const {
    BigInteger new_denomin = denomin_ * other.denomin_;
    BigInteger new_numer = numer_ * other.denomin_ - other.numer_ * denomin_;
    return RationalNum(new_numer, new_denomin);
}
    
RationalNum RationalNum::operator*(const RationalNum& other) const {
    BigInteger new_denomin = denomin_ * other.denomin_;
    BigInteger new_numer = numer_ * other.numer_;
    return RationalNum(new_numer, new_denomin);
}


RationalNum RationalNum::operator/(const RationalNum& other) const {
    BigInteger new_denomin = denomin_ * other.numer_;
    BigInteger new_numer = numer_ * other.denomin_;
    return RationalNum(new_numer, new_denomin);
}


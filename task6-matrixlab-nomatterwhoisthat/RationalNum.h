#ifndef RationalNumber_H
#define RationalNumber_H
#include <iostream>
#include "BigInt.h"

class RationalNum {
private:
    BigInteger numer_;
    BigInteger denomin_;

public:

    void normalize();
// Constructors
    RationalNum();
    RationalNum(const BigInteger& numer, const BigInteger& denomin);
    RationalNum(int );
    RationalNum(size_t);
//copy constructor
        RationalNum(const BigInteger& );
// operator= for copy
    RationalNum& operator=(const RationalNum& ) ;
//getters
    BigInteger get_numer()const;
    BigInteger get_denomin()const;


//bool operators
    bool operator==(const RationalNum& )const;
    bool operator!=(const RationalNum& )const;
    bool operator>(const RationalNum& )const;
    bool operator<(const RationalNum& )const;
    bool operator>=(const RationalNum& )const;
    bool operator<=(const RationalNum& )const;

//arithmetic operators
    RationalNum operator-() const;
    RationalNum& operator+=(const RationalNum&);
    RationalNum& operator-=(const RationalNum& );
    RationalNum& operator*=(const RationalNum&);
    RationalNum& operator/=(const RationalNum& );
    RationalNum operator+(const RationalNum& )const;
    RationalNum operator-(const RationalNum& ) const;
    RationalNum operator*(const RationalNum& ) const;
    RationalNum operator/(const RationalNum& ) const;

};
#endif

#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include <vector>
#include "RationalNum.h"
#include <iomanip>

class Matrix{
private:
    size_t rows_;
    size_t cols_;
    RationalNum** el_ ;
    void create_matrix(){
    el_ = new RationalNum*[rows_];
        for (size_t i = 0; i < rows_; ++i) {
            el_[i] = new RationalNum[cols_];
        }
    }

public:
    Matrix();
    Matrix(size_t numRows,size_t numCols);
    Matrix(const RationalNum&);
    Matrix(const std::vector<std::vector<RationalNum>>&);
    Matrix(const Matrix&);
    Matrix(Matrix&&)noexcept;
    ~Matrix();

    Matrix& operator=(const Matrix&);
    Matrix& operator=(Matrix&&)noexcept;


    friend Matrix operator+(const Matrix&,const Matrix&);
    friend Matrix operator-(const Matrix&,const Matrix&);
    friend Matrix operator*(const Matrix&,const Matrix&);
    friend Matrix operator/(const Matrix&,const Matrix&);
    friend Matrix operator*(const RationalNum& , const Matrix& ) ;
    static Matrix zeros(const BigInteger&,const BigInteger&);
    static Matrix ones(const BigInteger&,const BigInteger&);
    static Matrix eye(const BigInteger&);
    static Matrix div(const Matrix&,const Matrix&);
    static Matrix min_matrix(const Matrix& , const Matrix& );
    static Matrix max_matrix(const Matrix& , const Matrix& );
    static Matrix linspace(const RationalNum&,const RationalNum&,const BigInteger&);
    static Matrix vertcat(const std::vector<Matrix>&);
    static Matrix horzcat(const std::vector<Matrix>&);
    RationalNum sum()const;
    RationalNum mult()const;
    RationalNum determinant()const;
    Matrix operator-()const;
    Matrix inv()const;
    Matrix transpose()const;
    Matrix main_diag() const;

//getters
    size_t num_of_rows() const { return rows_; }
    size_t numb_of_cols() const { return cols_; }


    const RationalNum* operator[](size_t row) const {
    if (row >= rows_ || row < 0) {
        throw std::out_of_range("Row index out of bounds");
    }
    return el_[row];
    }

    RationalNum*& operator[](size_t row) {
    if (row >= rows_ || row < 0) {
        throw std::out_of_range("Row index out of bounds");
    }
    return el_[row];
    }

    friend std::ostream& operator<<(std::ostream& out, const Matrix& matrix)
    {
    out << " = ";
    if (matrix.rows_ == 1 && matrix.cols_ == 1)
    {
        if (matrix.el_[0][0].get_denomin().abs() == 1) {
            out << to_string(matrix.el_[0][0].get_numer());
        }
        else {
            out << to_string(matrix.el_[0][0].get_numer()) << '/' << to_string(matrix[0][0].get_denomin());
        }
    }
    else
    {
        size_t* width = new size_t[matrix.cols_];
        for (size_t j = 0; j < matrix.cols_; ++j)
        {
            width[j] = 0;
            for (size_t i = 0; i < matrix.rows_; ++i)
            {
                std::string element_str;
                if (matrix[i][j].get_denomin().abs() == 1)
                {
                    element_str = to_string(matrix[i][j].get_numer());
                }  else
                {
                    element_str = to_string(matrix[i][j].get_numer()) + '/' + to_string(matrix[i][j].get_denomin());
                }
                    
                    if (element_str.length() > width[j]) {
                width[j] =element_str.length() ;
                }
            }
        }
        out << "[" << '\n';
        for (size_t i = 0; i < matrix.rows_; i++) {
            for (size_t j = 0; j < matrix.cols_; j++) {
                std::string element_str;
                if (matrix[i][j].get_denomin().abs() == 1)
                {
                    element_str = to_string(matrix[i][j].get_numer());
                }
                else
                {
                    element_str = to_string(matrix[i][j].get_numer()) + '/' + to_string(matrix[i][j].get_denomin());
                }
                int space_num = static_cast<int>(width[j] + 1);
                if (j == 0)
                {
                    --space_num; 
                }
                out << std::setw(space_num) << element_str;
            }
            out << '\n';
        }
        out << ']';
        delete[] width;
    }
    return out;
    }
};

#endif

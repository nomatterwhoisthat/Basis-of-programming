#include "Matrix.h"
#include <stdexcept>

Matrix::Matrix():rows_(0),cols_(0),el_(nullptr){}

Matrix::Matrix(size_t numRows,size_t numCols){
    rows_= numRows;
    cols_= numCols;
    create_matrix();
}

Matrix::Matrix(const RationalNum& scalar_):rows_(1),cols_(1){
   create_matrix();
   el_[0][0]=scalar_;
 }

Matrix::Matrix(const std::vector<std::vector<RationalNum>>& matrix_el_) : rows_(matrix_el_.size()), cols_(matrix_el_[0].size()) {
    create_matrix();

    for (size_t i = 0; i < rows_; ++i) {
        for (size_t j = 0; j < cols_; ++j) {
            el_[i][j] = matrix_el_[i][j];
        }
    }
}


Matrix::~Matrix(){
    if(el_!=nullptr){
        for(size_t i=0;i<rows_;++i){
        delete[]el_[i];
        }
        delete[]el_;
        el_=nullptr;
    } 
 
}



Matrix::Matrix(const Matrix& other):rows_(other.rows_),cols_(other.cols_){
    create_matrix();
    for(size_t i=0;i<rows_;i++){
        for(size_t j=0;j<cols_;j++){
            el_[i][j]=other.el_[i][j];
        }
    }
}

Matrix::Matrix(Matrix&& other)noexcept:rows_(other.rows_),cols_(other.cols_),el_(other.el_){
    other.rows_=0;
    other.cols_=0;
    other.el_=nullptr;
}

Matrix& Matrix::operator=(const Matrix& other){
    if(this != &other){
        if(el_!=nullptr){
        for(size_t i=0;i<rows_;i++){
        delete[] el_[i];
        }
        delete[]el_;
        el_=nullptr;
    } 
    rows_=other.rows_;
    cols_=other.cols_;
    create_matrix();

    for(size_t i=0;i<rows_;i++){
        for(size_t j=0;j<cols_;j++){
        el_[i][j]=other.el_[i][j];
        }
    }
    }
    return *this;
}

Matrix& Matrix::operator=(Matrix&& other)noexcept{
        if(el_!=nullptr){
            for(size_t i=0;i<rows_;i++){
                delete[] el_[i];
            }
            delete[]el_;
            el_=nullptr;
        }
        el_ = other.el_;
        rows_=other.rows_;
    cols_=other.cols_;
    other.rows_=0;
    other.cols_=0;
    other.el_=nullptr;
    return *this;
}


Matrix operator+(const Matrix& first,const Matrix& second){
    if((first.rows_!=second.rows_) or (first.cols_!=second.cols_)){
        //Мы можем складывать матрицы только одного размера
        throw std::invalid_argument("Matrices must have the same dimensions for addition");
    }

    Matrix result(first.rows_,first.cols_);

    for(size_t i=0;i<first.rows_;i++){
        for(size_t j=0;j<first.cols_;j++){
        //Поэлементно складываем
        result.el_[i][j]=first.el_[i][j]+second.el_[i][j];
        }
    }

    return result;
}


Matrix operator-(const Matrix& first,const Matrix& second){
    if((first.rows_!=second.rows_) or (first.cols_!=second.cols_)){
        //Мы можем складывать матрицы только одного размера
        throw std::invalid_argument("Matrices must have the same dimensions for addition");
    }
    
    Matrix result(first.rows_,first.cols_);

    for(size_t i=0;i<first.rows_;i++){
        for(size_t j=0;j<first.cols_;j++){
        if (first.el_[i][j] == second.el_[i][j]) { 
            result.el_[i][j] = RationalNum(0,1);
        //  std::cout<<"res:"<<result.el_[i][j] <<'\n';
        } else {
            result.el_[i][j] = first.el_[i][j] - second.el_[i][j];
        //  std::cout<<"res:"<<result.el_[i][j] <<'\n';
            }
        }
    }

    return result;
}

Matrix operator*(const Matrix& first,const Matrix& second){

    if(first.rows_==1 and first.cols_==1){
        return operator*(first[0][0],second);
    }

    if(second.rows_==1 and second.cols_==1){
        return operator*(second[0][0],first);
    }
    if (first.cols_ != second.rows_) {
        //размер столбца первой матрицы должен совпадать с размером строки  второй матрицы
        throw std::invalid_argument("The number of columns in the left matrix must match the number of rows in the right matrix");
        }

    Matrix result(first.rows_,second.cols_);

        for (size_t i = 0; i < first.rows_; ++i) {
            for (size_t j = 0; j < second.cols_; ++j) {
                for (size_t k = 0; k <first.cols_; ++k) {
                  result.el_[i][j] += first.el_[i][k] * second.el_[k][j];
                
                }
            }
        }

    return result;
}


Matrix operator/(const Matrix& first, const Matrix& second) {
    if (first.cols_ != second.rows_) {
        //размер столбца первой матрицы должен совпадать с размером строки  второй матрицы
        throw std::invalid_argument("The number of columns in the left matrix must match the number of rows in the right matrix");
    }

     if(first.rows_==1 and first.cols_==1 and second.rows_==1 and second.cols_==1){
        Matrix result(RationalNum(1) / second[0][0] * first[0][0]);
        return result;
    }   

    Matrix inverse = second.inv();
    std::cout<<"Inv:"<<inverse<<'\n';
    Matrix result = first * inverse;

    return result;
}

RationalNum Matrix::sum()const{
    RationalNum new_res(0,1);
    for(size_t i=0;i<rows_;i++){
        for(size_t j=0;j<cols_;j++){
        new_res += el_[i][j];
        }
    }
    return new_res;
}

RationalNum Matrix::mult()const{   
    RationalNum result (1,1) ; 

    for (size_t i = 0; i < rows_; ++i) {
        for (size_t j = 0; j <cols_; ++j) {
            result *= el_[i][j];
        }
    }

    return result;
}

Matrix Matrix::div(const Matrix& first, const Matrix& second) { 
    Matrix result(first.rows_, first.numb_of_cols());

    for (size_t i = 0; i < first.num_of_rows(); ++i) {
        for (size_t j = 0; j < first.numb_of_cols(); ++j) {
            result[i][j] = first[i][j] / second[i][j];
        }
    }

    return result;
}


Matrix Matrix::operator-() const {
    Matrix result(rows_, cols_);
    
    for (size_t i = 0; i < rows_; ++i) {
        for (size_t j = 0; j < cols_; ++j) {
            result.el_[i][j] = -el_[i][j];
        }
    }
    
    return result;
}

Matrix Matrix::zeros(const BigInteger& n, const BigInteger& m) {
    if (n<0 or m<0) {
        throw std::invalid_argument("Row and column counts must be positive");
    }

    Matrix result(n.to_size_t(), m.to_size_t());

    for (size_t i = 0; i < result.rows_; ++i) {
        for (size_t j = 0; j < result.cols_; ++j) {
           result.el_[i][j] = RationalNum();
        }
    }

    return result;
}

Matrix Matrix::ones(const BigInteger& n, const BigInteger& m) {
    Matrix result(n.to_size_t(), m.to_size_t());
    for (size_t i = 0; i <result.rows_; ++i) {
        for (size_t j = 0; j < result.cols_; ++j) {
            result.el_[i][j] = RationalNum(1);
        }
    }
    return result;
}

Matrix Matrix::transpose() const{
    Matrix result(cols_, rows_); 
    for (size_t i = 0; i < rows_; i++) {
        for (size_t j = 0; j < cols_; j++) {
            result.el_[j][i] = el_[i][j]; 
        }
    }
    return result;
}

 Matrix Matrix ::eye(const BigInteger& n) {
    Matrix result(n.to_size_t(), n.to_size_t());
    for (size_t i = 0; i < result.rows_; ++i) {
        for (size_t j = 0; j < result.cols_; ++j) {
            if (i == j) {
                result[i][j] = RationalNum(1);
            } else {
                result[i][j] = RationalNum();
            }
        }
    }
    return result;
}

RationalNum Matrix::determinant() const {
    if (rows_ != cols_) {
        throw std::runtime_error("Matrix is not square");
    }
    size_t n = rows_;
    Matrix A(*this);
 //   std::cout<<"A:"<<A<<'\n';
    RationalNum det = 1;
    
    for (size_t i = 0; i < n; ++i) {
        if (A[i][i] == RationalNum()) {
            size_t j = i + 1;
            while (j < n && A[j][i] == RationalNum()) {
                ++j;
            }
            if (j == n) {
                return RationalNum();
            }
            std::swap(A[i], A[j]);
            det *=(-1); 
        }
        
        for (size_t j = i + 1; j < n; ++j) {
            RationalNum tmp= A[j][i] / A[i][i];
            for (size_t k = i; k < n; ++k) {
                // std::cout<<"A[j][k]"<<A[j][k]<<'\n';
                // std::cout<<"A[i][k]="<<A[i][k]<<'\n';
                // std::cout<<"factor:"<<factor<<'\n';
                A[j][k] -= tmp * A[i][k];
               // std::cout<<"A:"<<A[j][k]<<'\n';
            }
        }
        det *= A[i][i];
    }

    return det;
}


Matrix operator*(const RationalNum& num, const Matrix& matrix) {
    Matrix result(matrix);

    for (size_t i = 0; i < result.rows_; ++i) {
        for (size_t j = 0; j < result.cols_; ++j) {
            result[i][j] *= num ;
        }
    }
    
    return result;
}

Matrix Matrix::inv() const {
    if (rows_ != cols_) {
        throw std::runtime_error("Matrix is not square.");
    }

    size_t n = rows_;
    Matrix A(*this); 
    Matrix identity = Matrix::eye(n);

    for (size_t i = 0; i < n; ++i) {
        if (A[i][i] == RationalNum()) {
            size_t j = i + 1;
            while (j < n && A[j][i] == RationalNum()) {
                ++j;
            }
            if (j == n) {
                throw std::runtime_error("Matrix is not invertible (determinant is zero).");
            }
            std::swap(A[i], A[j]);
            std::swap(identity[i], identity[j]);
        }

        RationalNum diag = A[i][i];
        for (size_t j = 0; j < n; ++j) {
            A[i][j] /= diag;
            identity[i][j] /= diag;
        }

        for (size_t j = 0; j < n; ++j) {
            if (j != i) {
                RationalNum tmp = A[j][i];
                for (size_t k = 0; k < n; ++k) {
                    A[j][k] -= tmp * A[i][k];
                  //  std::cout<<"A:"<<A[j][k]<<'\n';
                    identity[j][k] -= tmp * identity[i][k];
                    //std::cout<<"Indentity:"<<identity[j][k]<<'\n';
                }
            }
        }
    }

    return identity;
}


Matrix Matrix::min_matrix(const Matrix& A, const Matrix& B)
{
    
    if (A.num_of_rows() != B.num_of_rows()|| A.numb_of_cols() != B.numb_of_cols())
    {
        throw std::invalid_argument("Cannot compare matrices of incompatible sizes.");
    }

    Matrix result( A.num_of_rows(),A.numb_of_cols());

    for (size_t i = 0; i <  A.num_of_rows(); ++i)
    {
        for (size_t j = 0; j < A.numb_of_cols(); ++j)
        {
            result[i][j] = std::min(A[i][j], B[i][j]);
        }
    }

    return result;
}
Matrix Matrix::max_matrix(const Matrix& A, const Matrix& B)
{
    
    if (A.num_of_rows() != B.num_of_rows()|| A.numb_of_cols() != B.numb_of_cols())
    {
        throw std::invalid_argument("Cannot compare matrices of incompatible sizes.");
    }

    Matrix result( A.num_of_rows(),A.numb_of_cols());

    for (size_t i = 0; i <  A.num_of_rows(); ++i)
    {
        for (size_t j = 0; j < A.numb_of_cols(); ++j)
        {
            result[i][j] = std::max(A[i][j], B[i][j]);
        }
    }

    return result;
}

   Matrix Matrix::vertcat(const std::vector<Matrix>& matrices) {
    
    size_t total_rows = 0;
    size_t common_cols = matrices[0].cols_;

    // проверяем число столбцов и считаем количество строк
    for (const Matrix& matrix : matrices) {
        if (matrix.cols_ != common_cols) {
            throw std::invalid_argument("Matrices must have the same number of columns for vertical concatenation.");
        }
        total_rows += matrix.rows_;
    }

    
    Matrix result(total_rows, common_cols);

    size_t current = 0;

    // Записываем значение матрицы в новую матрицу
    for (const Matrix& matrix : matrices) {
        for (size_t i = 0; i < matrix.rows_; ++i) {
            for (size_t j = 0; j < matrix.cols_; ++j) {
                result[current + i][j] = matrix[i][j];
            }
        }
        current += matrix.rows_;
    }

    return result;
}


Matrix Matrix::horzcat(const std::vector<Matrix>& matrices) {
    
    size_t total_cols = 0;
    size_t common_rows = matrices[0].rows_;

    // проверяем число строк и считаем количество столбцов
    for (const Matrix& matrix : matrices) {
        if (matrix.rows_ != common_rows) {
            throw std::invalid_argument("Matrices must have the same number of rows for horizontal concatenation.");
        }
        total_cols += matrix.cols_;
    }

    
    Matrix result(common_rows, total_cols);

    size_t current = 0;

    // Записываем значение матрицы в новую матрицу
    for (const Matrix& matrix : matrices) {
        for (size_t i = 0; i < matrix.rows_; ++i) {
            for (size_t j = 0; j < matrix.cols_; ++j) {
                result[i][current + j] = matrix[i][j];
            }
        }
        current += matrix.cols_;
    }

    return result;
}


Matrix Matrix::linspace(const RationalNum& x0, const RationalNum& x1, const BigInteger& n) {
    if (n == 0) {
        throw std::invalid_argument("n must be greater than 0");
    }

    Matrix result(1,n.to_size_t());

    if (n == 1) {
        result[0][0] = x0;
        return result;
    }

    RationalNum step = (x1 - x0) / RationalNum(n - 1);

    for (size_t i = 0; i < n; i++) {
        RationalNum tmp=step * RationalNum(i);
        result[0][i] = x0 +tmp;
    }

    return result;
}

Matrix Matrix::main_diag() const {
    Matrix result(1, rows_);
    for (int i = 0; i < rows_; ++i) {
        result[0][i] = el_[i][i];
    }

    return result;
}

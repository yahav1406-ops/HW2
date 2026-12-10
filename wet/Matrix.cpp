#include "Matrix.h"
#include <cmath>
#include "Utilities.h"


void swap(int& currentValue, int& tempValue);
void swap(int*& currentData, int*& tempData);
void swap(Matrix& current, Matrix& temp);

Matrix::Matrix() : row(0), col(0), data(nullptr){}

Matrix::Matrix(const int height, const int width,const int value) : row(height), col(width), data(nullptr) {
   // if(row == 0 && col != 0 || row != 0 && col == 0) -> the matrix will be empty
    if(row != 0 && col != 0) {
        data = new int[getSize()]();
        if(value != 0){
            for(int i = 0; i < getSize(); i++){
            data[i] = value;
            }
        }
    }
}

Matrix::Matrix(const Matrix& other) : row(other.row), col(other.col), data(nullptr) {
	if(row != 0 && col != 0) {
        data = new int[other.getSize()]();
		for(int i = 0; i < other.getSize(); i++){
			data[i] = other.data[i];
		}
	}
}

Matrix::~Matrix(){
	delete[] data;
}

Matrix& Matrix::operator=(const Matrix& other){
	if(this == &other){
		return *this;
	}
	Matrix temp(other);
	swap(*this, temp);
	return *this;
}

void swap(Matrix& current, Matrix& temp){
	swap(current.row, temp.row);
	swap(current.col, temp.col);
	swap(current.data, temp.data);
}

void swap(int& currentValue, int& tempValue){
	int temp = currentValue;
	currentValue = tempValue;
	tempValue = temp;
}

void swap(int*& currentData, int*& tempData){
	int* temp = currentData;
	currentData = tempData;
	tempData = temp;
}

Matrix& Matrix::operator+=(const Matrix& other){
    if(row != other.row || col != other.col){ // + is only defined for the same size matrix
        exitWithError(MatamErrorType::UnmatchedSizes);
    }

    if(data == nullptr){ //it's enough to check only one matrix
        return *this;
    }

    for(int i = 0; i < getSize(); i++){
        data[i] += other.data[i];
    }
    return *this;
}

Matrix operator+(const Matrix& matrix1, const Matrix& matrix2){
    Matrix temp(matrix1);
    return temp += matrix2;
}

Matrix& Matrix::operator-=(const Matrix& other){
    if(row != other.row || col != other.col){ // - is only defined for the same size matrix
        exitWithError(MatamErrorType::UnmatchedSizes);
    }

    if(data == nullptr){ //it's enough to check only one matrix
        return *this;
    }

    for(int i = 0; i < getSize(); i++){
        data[i] -= other.data[i];
    }

    return *this;
}

Matrix operator-(const Matrix& matrix1, const Matrix& matrix2){
    Matrix temp(matrix1);
    return temp -= matrix2;
}

Matrix Matrix::operator-() const{
    if(data == nullptr){
        return Matrix(*this);
    }

    Matrix minusMatrix(*this);
    for(int i = 0; i < minusMatrix.getSize(); i++){
        minusMatrix.data[i] = -minusMatrix.data[i];
    }
    return minusMatrix;
}
Matrix& Matrix::operator*=(const Matrix& other) {
    //checking if multiplication is possible: for A * B col(A) has to equal row(B)
    if (col != other.row) {
        exitWithError(MatamErrorType::UnmatchedSizes);
    }
    Matrix product(row, other.col);
    //Matrices are multiplied row by column,like so:
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < other.col; j++) {
            int sum = 0;
            for (int k = 0; k < col; k++) {
                sum += data[i * col + k] * other.data[k * other.col + j];
            }
            product.data[i * other.col + j] = sum;
        }
    }

    swap(*this, product);
    return *this;
}

Matrix& Matrix::operator*=(int scalar) {
    int size = getSize();
    for (int i = 0; i < size; i++) {
        data[i] *= scalar;
    }
    return *this;
}
Matrix operator*(const Matrix& matrix1, const Matrix& matrix2) {
    Matrix productMatrix(matrix1);
    productMatrix *= matrix2;
    return productMatrix;
}

Matrix operator*(const Matrix& matrix, int scalar) {
    Matrix temp(matrix);
    temp *= scalar;
    return temp;
}
// this is the same as the one before but reversing the operands, so naturally it does the same exact thing :)
Matrix operator*(int scalar, const Matrix& matrix) {
    return matrix * scalar;
}

bool operator==(const Matrix& matrix1, const Matrix& matrix2){
    if(matrix1.row != matrix2.row || matrix1.col != matrix2.col){
        return false;
    }
    if(matrix1.data == nullptr){
        return true;
    }
    for(int i = 0; i < matrix1.getSize(); i++){
        if(matrix1.data[i] != matrix2.data[i]){
            return false;
        }
    }
    return true;
}

bool operator!=(const Matrix& matrix1, const Matrix& matrix2){
    return !(matrix1 == matrix2);
}

int Matrix::getSize() const{
    return row * col;
}

int& Matrix::operator()(int r, int c) {
    if (r < 0 || r >= row || c < 0 || c >= col) {
        exitWithError(MatamErrorType::OutOfBounds);
    }
    return data[r * col + c];
}

int Matrix::operator()(int r, int c) const {
    if (r < 0 || r >= row || c < 0 || c >= col) {
        exitWithError(MatamErrorType::OutOfBounds);
    }
    return data[r * col + c];
}

Matrix Matrix::rotateClockwise() const {
        Matrix rotated(col, row);
        for (int i = 0; i < row; i++) {
            for (int j = 0; j < col; j++) {
                rotated.data[j * row + (row - 1 - i)] = data[i * col + j];
            }
        }
        return rotated;
}
// We could rotate counterclockwise, but this is more fun :)
Matrix Matrix::rotateCounterClockwise() const {
    return rotateClockwise().rotateClockwise().rotateClockwise();
}

double Matrix::CalcFrobeniusNorm(const Matrix& matrix) {
    int size = matrix.getSize();
    double sum = 0;
    for(int i = 0; i < size; i++) {
        double val = matrix.data[i];
        sum += val * val;
    }
    return std::sqrt(sum);
}

std::ostream& operator<<(std::ostream& os, const Matrix& matrix) {
    if (matrix.getSize() == 0) {
        return os;
    }
    for (int i = 0; i < matrix.row; ++i) {
        os << "|";
        for (int j = 0; j < matrix.col; ++j) {
            os << matrix(i, j) << "|";
        }
        os << std::endl;
    }
    return os;
}
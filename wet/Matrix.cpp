#include "Matrix.h"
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
#pragma once
#include <iostream>

class Matrix{
    public:
        Matrix(); //empty constructor
        Matrix(const int r,const int c,const int value = 0); //parameters constructor
        Matrix(const Matrix& other); //copy constructor
        ~Matrix(); //destructor
        Matrix& operator=(const Matrix& other); //assigment
        Matrix& operator+=(const Matrix& other);
        Matrix& operator-=(const Matrix& other);
        Matrix operator-() const;
        Matrix& operator*=(const Matrix& other);
        Matrix& operator*=(int scalar);
        int& operator()(int row, int col);
        const int& operator()(int row, int col) const;
        friend bool operator==(const Matrix& matrix1, const Matrix& matrix2);
        friend std::ostream& operator<<(std::ostream& os, const Matrix& matrix);
        static double CalcFrobeniusNorm (const Matrix& matrix);
        Matrix rotateClockwise() const;
        Matrix rotateCounterClockwise() const;
        Matrix transpose() const;
        int getSize() const;
        static int CalcDeterminant(const Matrix& matrix);
    private:
        int row;
        int col;
        int* data;
        friend void swap(Matrix& current, Matrix& temp);
        Matrix minorijMatrix(int r, int c) const;
        int RecursionDeterminant() const;
};

Matrix operator+(const Matrix& matrix1, const Matrix& matrix2);
Matrix operator-(const Matrix& matrix1, const Matrix& matrix2);
bool operator==(const Matrix& matrix1, const Matrix& matrix2);
bool operator!=(const Matrix& matrix1, const Matrix& matrix2);
Matrix operator*(const Matrix& matrix1, const Matrix& matrix2);
Matrix operator*(const Matrix& matrix, int scalar);
Matrix operator*(int scalar, const Matrix& matrix);
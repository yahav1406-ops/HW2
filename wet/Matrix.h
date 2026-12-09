#pragma once

class Matrix{
    public:
        Matrix(); //empty constructor
        Matrix(const int height,const int width,const int value = 0); //parameters constructor
        Matrix(const Matrix& other); //copy constructor
        ~Matrix(); //destructor
        Matrix& operator=(const Matrix& other); //assigment
        Matrix& operator+=(const Matrix& other);
        Matrix& operator-=(const Matrix& other);
        Matrix operator-() const;
        friend bool operator==(const Matrix& matrix1, const Matrix& matrix2);
        int getSize() const;
    private:
        int row;
        int col;
        int* data;


        friend void swap(Matrix& current, Matrix& temp);
};

Matrix operator+(const Matrix& matrix1, const Matrix& matrix2);
Matrix operator-(const Matrix& matrix1, const Matrix& matrix2);
bool operator==(const Matrix& matrix1, const Matrix& matrix2);
bool operator!=(const Matrix& matrix1, const Matrix& matrix2);

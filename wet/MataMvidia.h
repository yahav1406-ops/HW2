#pragma once
#include <iostream>
#include "Matrix.h"
#include <string>

class MataMvidia {
    public:
    MataMvidia(const std::string& FilmName, const std::string& creatorName,
                   const Matrix* frames, int length);
    MataMvidia(const MataMvidia& other);
    ~MataMvidia();
    MataMvidia& operator=(const MataMvidia& other);
    Matrix& operator[](int index);
    const Matrix& operator[](int index) const;
    MataMvidia& operator+=(const MataMvidia& other);
    private:
    int length;
    std::string FilmName;
    std::string creatorName;
    Matrix* frames;
    friend void swap(MataMvidia& current, MataMvidia& temp);
};
#include "MataMvidia.h"
#include "Utilities.h"
static void swap(int& currentValue, int& tempValue);
static void swap(std::string& currentValue, std::string& tempValue);
static void swap(Matrix*& currentFrames, Matrix*& tempFrames);
void swap(MataMvidia& current, MataMvidia& temp);

MataMvidia::MataMvidia(const std::string& FilmName, const std::string& creatorName,
                       const Matrix* inputFrames, int length)
    : length(length), FilmName(FilmName), creatorName(creatorName), frames(nullptr) {
    if (length > 0) {
        frames = new Matrix[length];
        for (int i = 0; i < length; i++) {
            frames[i] = inputFrames[i];
        }
    }
}
MataMvidia::~MataMvidia() {
    delete[] frames;
}

MataMvidia& MataMvidia::operator=(const MataMvidia& other) {
    if (this == &other) {
        return *this;
    }
    MataMvidia temp(other);
    swap(*this, temp);
    return *this;
}

MataMvidia::MataMvidia(const MataMvidia& other)
    : length(other.length), FilmName(other.FilmName), creatorName(other.creatorName), frames(nullptr) {
    if (length > 0) {
        frames = new Matrix[length];
        for (int i = 0; i < length; i++) {
            frames[i] = other.frames[i];
        }
    }
}
void swap(MataMvidia& current, MataMvidia& temp) {
    ::swap(current.length, temp.length);
    ::swap(current.FilmName, temp.FilmName);
    ::swap(current.creatorName, temp.creatorName);
    ::swap(current.frames, temp.frames);
}

static void swap(int& currentValue, int& tempValue) {
    int temp = currentValue;
    currentValue = tempValue;
    tempValue = temp;
}

static void swap(std::string& currentValue, std::string& tempValue) {
    std::string temp = currentValue;
    currentValue = tempValue;
    tempValue = temp;
}

static void swap(Matrix*& currentFrames, Matrix*& tempFrames) {
    Matrix* temp = currentFrames;
    currentFrames = tempFrames;
    tempFrames = temp;
}

Matrix& MataMvidia::operator[](int index) {
    if (index < 0 || index >= length) {
        exitWithError(MatamErrorType::OutOfBounds);
    }
    return frames[index];
}

const Matrix& MataMvidia::operator[](int index) const {
    if (index < 0 || index >= length) {
        exitWithError(MatamErrorType::OutOfBounds);
    }
    return frames[index];
}

MataMvidia& MataMvidia::operator+=(const MataMvidia& other) {
    if (other.length == 0) {
        return *this;
    }
    int newLength = length + other.length;
    Matrix* newFrames = new Matrix[newLength];
    for (int i = 0; i < length; i++) {
        newFrames[i] = frames[i];
    }
    for (int i = 0; i < other.length; i++) {
        newFrames[length + i] = other.frames[i];
    }
    delete[] frames;
    frames = newFrames;
    length = newLength;
    return *this;
}

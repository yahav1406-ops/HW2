

class Matrix{
    public:
        Matrix();
        Matrix(int row, int col, int value = 0);
        Matrix(const Matrix& other);
        ~Matrix();

        Matrix& operator=(const Matrix& other);
    private:
        int row;
        int col;
        int* data;


        friend void swap(Matrix& first, Matrix& second);
};

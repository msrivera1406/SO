#ifndef MATRIX_HPP
#define MATRIX_HPP

class Matrix{
    public: 
        int rows, cols; 
        double* data; 
        Matrix(int r, int c);
        Matrix(const Matrix& other); //funciona cuando sea crea una nueva matrix y se copia otra 
        Matrix& operator=(const Matrix& other); //se usa cuando ya existía la matriz y le copias otra
        ~Matrix(); 

        void randomFill(); 
        static Matrix multiply(const Matrix& a, const Matrix& b); 
        static Matrix add(const Matrix& a, const Matrix& b); 
        static Matrix hadamard(const Matrix& a, const Matrix& b); 
        static Matrix substract(const Matrix& a, const Matrix& b); 
        static Matrix multiplyScalar(const Matrix& a, double n); 
        Matrix transpose() const; 
        void map(double (*func)(double)); 
        void print() const;
}; 
#endif
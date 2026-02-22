#include "Matrix.hpp"
#include <iostream>
#include <random>
#include <cstring>

Matrix::Matrix(int r, int c): rows(r), cols(c){
    data=new double[rows*cols]; 
    for(int i=0; i<rows*cols; i++){
        data[i]=0.0;
    }
}
Matrix::~Matrix(){
    delete[] data; 
}

Matrix::Matrix(const Matrix& other): rows(other.rows), cols(other.cols){
    data=new double[rows*cols]; 
    std::memcpy(data, other.data, rows*cols*sizeof(double)); 
}
Matrix& Matrix::operator=(const Matrix& other){
    if(this==&other)
        return *this; 
    delete[] data; 
    rows=other.rows; 
    cols=other.cols; 

    data=new double[rows*cols]; 
    std::memcpy(data, other.data, rows*cols*sizeof(double)); 

    return *this; 
}
void Matrix::randomFill(){
    static std::random_device rd; 
    static std::mt19937 gen(rd()); 

    static std::normal_distribution<double> d(0.0, 1.0); 
    
    for(int i=0; i<rows*cols; i++){
        data[i]=d(gen); 
    }
}

Matrix Matrix::multiply(const Matrix& A, const Matrix& B){
    if(A.cols!=B.rows){
        throw std::runtime_error("Dimensiones incompatibles para multiplicar"); 
    }
    Matrix result(A.rows, B.cols); 
    double sum=0; 
    for(int i=0; i<A.rows; i++){
        for(int j=0; j<B.cols; j++){
            sum=0; 
            for(int k=0; k<A.cols; k++){
                sum+=A.data[i*A.cols+k]*B.data[k*B.cols+j]; 
            }
            result.data[i*result.cols+j]=sum; 
        }
    }
    return result; 
}

Matrix Matrix::add(const Matrix& A, const Matrix& B){
    if(A.rows!=B.rows || A.cols!=B.cols){
        throw std::runtime_error("Dimensiones distintas para sumar"); 
    }
    Matrix result(A.rows, A.cols); 
    for(int i=0; i<A.rows*A.cols; i++){
        result.data[i]=A.data[i]+B.data[i]; 
    }
    return result;
}
Matrix Matrix::transpose() const{
    Matrix result(cols, rows); 
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
            result.data[j*rows+i]=data[i*cols+j]; 
        }
    }
    return result; 

}

Matrix Matrix::hadamard(const Matrix& A, const Matrix& B){
    if(A.rows!=B.rows || A.cols!=B.cols){
        throw std::runtime_error("Dimensiones distintas para sumar"); 
    }
    Matrix result(A.rows, A.cols); 
    for(int i=0; i<A.rows*A.cols; i++){
        result.data[i]=A.data[i]*B.data[i]; 
    }
    return result; 
}

Matrix Matrix::substract(const Matrix& A, const Matrix& B){
    if(A.rows!=B.rows || A.cols!=B.cols){
        throw std::runtime_error("Dimensiones distintas para restar"); 
    }
    Matrix result(A.rows, A.cols); 
    for(int i=0; i<A.rows*A.cols; i++){
        result.data[i]=A.data[i]-B.data[i]; 
    }
    return result; 
}
Matrix Matrix::multiplyScalar(const Matrix& A, double n){
    Matrix result(A.rows, A.cols); 
    for(int i=0; i<A.rows*A.cols; i++){
        result.data[i]=A.data[i]*n; 
    }
    return result; 
}

void Matrix::map(double (*func)(double)){
    for(int i=0; i<rows*cols; i++){
        data[i]=func(data[i]); 
    }
}

void Matrix::print() const{
    for(int i=0; i<rows; i++){
        std::cout<<"["; 
        for(int j=0; j<cols; j++){
            std::cout<<data[i*cols+j]<<" "; 
        }
        std::cout<<"]"<<"\n"; 
    }
}
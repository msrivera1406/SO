#ifndef LAYER_HPP
#define LAYER_HPP

#include "Matrix.hpp"

class Layer{
    private: 
        Matrix weights; 
        Matrix biases; 
        Matrix last_input; 
        Matrix last_output; 

    public:
        Layer(int input_size, int neurons); 

        Matrix forward(const Matrix& input); 
        Matrix backward(const Matrix& output_gradient, double learning_rate); 
        Matrix getWeights(){return weights;}
        Matrix getBiases(){return biases;}
}; 

#endif
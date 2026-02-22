#include "Layer.hpp"
#include <cmath>
#include <iostream>

double sigmoid(double x){
    return 1.0/(1.0+exp(-x)); 
}
double sigmoid_derivative(double y){
    return y*(1.0-y); 
}
Layer::Layer(int input_size, int neurons):
    weights(neurons, input_size), biases(neurons,1), 
    last_input(1,1), last_output(1,1){
    weights.randomFill(); 
    biases.randomFill(); 
}

Matrix Layer::forward(const Matrix& input){
    last_input=input; 

    Matrix output=Matrix::multiply(weights, input); 

    output=Matrix::add(output, biases); 

    output.map(sigmoid); 

    last_output=output; 

    return output; 
}
Matrix Layer::backward(const Matrix& output_gradient, double learning_rate){
    //1. Gradiente=output_gradient ⊙ derivada_sigmoide(last_output)
    Matrix gradients=last_output; 
    gradients.map(sigmoid_derivative); 
    gradients=Matrix::hadamard(output_gradient, gradients); 

    //2. dW=(gradiente*alpha)· last_inputT
    Matrix gradients_with_lr=Matrix::multiplyScalar(gradients, learning_rate); 
    Matrix inputs_T=last_input.transpose(); 
    Matrix weight_deltas=Matrix::multiply(gradients_with_lr, inputs_T); 

    //3. Error=WT · gradiente
    Matrix weights_T=weights.transpose(); 
    Matrix input_gradient=Matrix::multiply(weights_T, gradients); 

    //4. Actualizar el peso y sesgos
    weights=Matrix::add(weights, weight_deltas); 
    biases=Matrix::add(biases, gradients_with_lr); 

    return input_gradient; 
}
#include "Network.hpp"

Network::Network(){

}
void Network::addLayer(int input_size, int neurons){
    layers.emplace_back(input_size, neurons); 
}
void Network::train(Matrix input, Matrix target, double learning_rate){
    Matrix output=feedForward(input); 
    Matrix error=Matrix::substract(target, output); 

    for(int i=layers.size()-1; i>=0; i--){
        error=layers[i].backward(error, learning_rate); 
    }
}
Matrix Network::feedForward(Matrix input){
    Matrix temp=input; 
    for(auto& layer:layers){
        temp=layer.forward(temp); 
    }
    return temp; 
}
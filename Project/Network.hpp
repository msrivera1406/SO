#ifndef NETWORK_HPP
#define NETWORK_HPP

#include <vector>
#include "Layer.hpp"

class Network
{
    private:
        std::vector <Layer> layers; 
    public:
        Network(); 
        void addLayer(int input_size, int neurons); 
        Matrix feedForward(Matrix input); 
        void train(Matrix input, Matrix target, double learning_rate); 
        std::vector<Layer>& getLayers(){return layers;}
}; 

#endif
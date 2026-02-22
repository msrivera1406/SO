#include "Matrix.hpp"
#include "Layer.hpp"
#include "Network.hpp"
#include <iostream>
#include <vector>


int main(){
    
    Network net; 

    net.addLayer(2,4); 
    net.addLayer(4,1); 

   std::vector<Matrix> inputs; 
   std::vector<Matrix> targets; 

    // Caso 1: 0 XOR 0 = 0
    Matrix in1(2, 1); in1.data[0] = 0.0; in1.data[1] = 0.0;
    Matrix tg1(1, 1); tg1.data[0] = 0.0;
    inputs.push_back(in1); targets.push_back(tg1);

    // Caso 2: 0 XOR 1 = 1
    Matrix in2(2, 1); in2.data[0] = 0.0; in2.data[1] = 1.0;
    Matrix tg2(1, 1); tg2.data[0] = 1.0;
    inputs.push_back(in2); targets.push_back(tg2);

    // Caso 3: 1 XOR 0 = 1
    Matrix in3(2, 1); in3.data[0] = 1.0; in3.data[1] = 0.0;
    Matrix tg3(1, 1); tg3.data[0] = 1.0;
    inputs.push_back(in3); targets.push_back(tg3);

    // Caso 4: 1 XOR 1 = 0
    Matrix in4(2, 1); in4.data[0] = 1.0; in4.data[1] = 1.0;
    Matrix tg4(1, 1); tg4.data[0] = 0.0;
    inputs.push_back(in4); targets.push_back(tg4);

    int epochs=50000; 
    double learning_rate=0.5; 

    std::cout<<"Iniciando entrenamiento ("<<epochs<<" epochs)...\n"; 

    for(int i=0; i<epochs; i++){
        for(size_t j=0; j<inputs.size(); j++){
            net.train(inputs[j], targets[j], learning_rate); 
        }
    }
    std::cout<<"Entrenamiento finalizado \n\n"; 

    std::cout<<"Resultados de prediccion: \n"; 
    for (size_t i = 0; i < inputs.size(); i++) {
        Matrix output = net.feedForward(inputs[i]);
        
        std::cout << "Entrada: [" << inputs[i].data[0] << ", " << inputs[i].data[1] << "] ";
        std::cout << "-> Esperado: " << targets[i].data[0] << " ";
        std::cout << "-> Prediccion: " << output.data[0] << "\n";
    }

};
#include <iostream>
#include <fstream>

int main(){
    std::ofstream outputFile("texto.txt"); 

    if(outputFile.is_open()){
        outputFile<<"Escribiendo texto de prueba\n"; 
        outputFile<<"Hola"; 
        outputFile.close(); 
        std::cout<<"Se escribio correctamente el archivo\n"; 
    }else{
        std::cout<<"No se pudo abrir el archivo\n"; 
    }
}
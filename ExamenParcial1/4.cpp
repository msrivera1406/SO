#include <iostream>
#include <thread>
#include <mutex>
#include <fstream>
#include <string>

std::mutex mtx; 
std::ofstream archivo("salida_p4.txt"); 

void escribirLineaArchivo(short num){
    std::string mensaje="Hola del thread numero "+ std::to_string(num)+ "\n";
    std::lock_guard<std::mutex> lock(mtx);
    if(archivo.is_open())archivo<<mensaje; 
}
int main(){
    {
        std::jthread t1(escribirLineaArchivo, 1); 
        std::jthread t2(escribirLineaArchivo, 2); 
        std::jthread t3(escribirLineaArchivo, 3); 
        std::jthread t4(escribirLineaArchivo, 4); 
        std::jthread t5(escribirLineaArchivo, 5); 
    }
    archivo.close();
    return 0; 
}
#include "Mapa.h"
#include <iostream>
#include <stdexcept>
Mapa::Mapa(): numCuartos(0){}
void Mapa::generar(Codice& codice, std::mt19937& gen, int numCuartos, int pasillosExtra){
    this->numCuartos = numCuartos;
    for(int i = 1; i <= numCuartos; i++){
        cuartos[i] = Cuarto(i, codice.monstruoAleatorio(gen));
    }
}
Cuarto& Mapa::obtenerCuarto(int numero){
    if(numero < 1 || numero > numCuartos){
        throw std::out_of_range("Numero de cuarto invalido");
    }
    return cuartos[numero];
}
const Cuarto& Mapa::obtenerCuarto(int numero) const{
    if(numero < 1 || numero > numCuartos){
        throw std::out_of_range("Numero de cuarto invalido");
    }
    return cuartos[numero];
}
int Mapa::getNumCuartos() const{
    return numCuartos;
}
void Mapa::mostrarMapa() const{
    for(int i = 1; i<=numCuartos; i++){
        std::cout<<cuartos[i]<<std::endl;
    }
}
bool Mapa::agregarPasillo(int a, int b, int peso){
    if(a == b){
        return false;
    }
    if(adyacencia[a].buscar(Arista(b,0)) != -1){
        return false;
    }
    adyacencia[a].insertarFinal(Arista(b,peso));
    adyacencia[b].insertarFinal(Arista(a,peso));
    return true;
}
const listaDoble<Arista>& Mapa::vecinos(int cuarto) const{
    return adyacencia[cuarto];
}
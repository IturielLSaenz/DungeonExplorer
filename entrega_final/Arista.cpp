// implementacion de Arista.h
#include "Arista.h"
#include <iostream>

Arista::Arista(): destino(0),peso(0){}
Arista::Arista(const int destino,const int peso): destino(destino),peso(peso){}

int Arista::getDestino() const{
    return this->destino;
}
int Arista::getPeso() const{
    return this->peso;
}
bool Arista::operator==(const Arista& otro) const{
    return this->destino == otro.destino;
}
std::ostream& operator<<(std::ostream& os, const Arista& a){
    os<<"Cuarto: "<<a.getDestino()<<" Trampa: "<<a.getPeso();
    return os;
}
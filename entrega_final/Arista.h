/*
    Clase Arista.h
    Autor: Ituriel Liebes Saenz
    Matricula: A01236794
    11/28/2026
*/
#pragma once
#include <ostream>

class Arista{
    private:
        int destino; // Numero del cuarto al que lleva el pasillo
        int peso; // Daño de la trampa del pasillo (1 a 10)
    public:
        Arista();
        Arista(const int,const int);
        // getters
        int getDestino() const;
        int getPeso() const;
        bool operator==(const Arista& otro) const;
};
std::ostream& operator<<(std::ostream& os, const Arista& a);

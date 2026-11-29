#pragma once
#include "listaDoble.h"
#include "Arista.h"
#include "Cuarto.h"
#include "Codice.h"

class Mapa{
    private:
        static const int MAX_CUARTOS = 20; // aqui se puede cambiar para determinar el maximo de cuartos
        Cuarto cuartos[MAX_CUARTOS + 1];
        listaDoble<Arista> adyacencia[MAX_CUARTOS + 1];
        int numCuartos;
    public:
        Mapa();
        void generar(Codice& codice, std::mt19937& gen, int numCuartos = 20, int pasillosExtra = 10); // agrego el generador random aqui para que la semilla controle toda la partida.
        Cuarto& obtenerCuarto(int); // combate y modificacion
        const Cuarto& obtenerCuarto(int) const; // lectura
        int getNumCuartos()const;
        void mostrarMapa() const;
        void pasillosExtra();
        bool agregarPasillo(int a, int b, int peso);
        const listaDoble<Arista>& vecinos(int cuarto) const;
        bool esConexo() const;
        int dijkstra(int origen, int destino, listaDoble<int>& ruta) const;
};
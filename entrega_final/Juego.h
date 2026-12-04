#pragma once
#include "Codice.h"
#include "LibroHechizos.h"
#include "Mapa.h"
#include "Jugador.h"
#include <string>
#include <random> // para poder usar mt19937 gen y semillas

class Juego{
    private:
        Codice codice;
        LibroHechizos libro;
        Mapa mapa;
        std::mt19937 gen; // para semillas y random de toda la partida.

        // metodos privados, accesibles solo en esta clase
        int tirarDado(int caras);
        bool combatir(Jugador& jugador, Cuarto& cuarto);
        bool intentarHechizo(Jugador& jugador, Monstruo& monstruo, bool& seCuro); // seCuro es para saber si se curo el turno anterior
        // nuevos metodos privados
        void mostrarPasillos(int actual, const Jugador& jugador) const;
        void usarCheat(int actual) const;
        int pedirDestino(int actual, int& usoCheat);
        std::string rutaAString(const listaDoble<int>& ruta) const;
    public:
        Juego(unsigned int semilla);
        void ejecutar();
};
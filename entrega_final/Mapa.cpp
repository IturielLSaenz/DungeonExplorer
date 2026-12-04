#include "Mapa.h"
#include <iostream>
#include <stdexcept>
Mapa::Mapa(): numCuartos(0){}
void Mapa::generar(Codice& codice, std::mt19937& gen, int numCuartos, int pasillosExtra){
    this->numCuartos = numCuartos;
    for(int i = 1; i <= numCuartos; i++){
        cuartos[i] = Cuarto(i, codice.monstruoAleatorio(gen));
    }
    for(int i = 1; i <=MAX_CUARTOS; i++){
        adyacencia[i].limpiar();
    }
    std::uniform_int_distribution<int> distPeso(1,10);
    for(int i = 2; i<=numCuartos; i++){
        std::uniform_int_distribution<int> distJ(1,i-1);
        int j = distJ(gen);
        int peso = distPeso(gen);
        agregarPasillo(i,j,peso);
    }
    std::uniform_int_distribution<int> distCuarto(1,numCuartos);
    int agregados = 0;
    while(agregados<pasillosExtra){
        int a = distCuarto(gen);
        int b = distCuarto(gen);
        int peso = distPeso(gen);
        if(agregarPasillo(a,b,peso) == true){
            agregados++;
        }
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
        for(int j = 0; j < adyacencia[i].tamano(); j++){
            std::cout<<" "<<adyacencia[i].obtener(j)<<std::endl;
        }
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
bool Mapa::esConexo() const{
    // para no crear una clase extra de queue, voy a meterla en esta misma funcion
    int cola[MAX_CUARTOS + 1];
    int frente = 0;
    int fin = 0;
    
    bool visitado[MAX_CUARTOS + 1];
    for(int i = 1; i<=numCuartos; i++){
        visitado[i] = false;
    }
    visitado[1] = true;
    cola[fin] = 1;
    fin++;
    int contador = 1;

    while(frente < fin){
        int u = cola[frente];
        frente++;

        for(int k = 0; k < adyacencia[u].tamano(); k++){
            int v = adyacencia[u].obtener(k).getDestino();
            if(visitado[v]!=true){
                visitado[v] = true;
                contador++;
                cola[fin] = v;
                fin++;
            }
        }
    }
    return contador == numCuartos;
}

int Mapa::dijkstra(int origen, int destino, listaDoble<int>& ruta) const{
    int dist[MAX_CUARTOS + 1];
    bool visitado[MAX_CUARTOS + 1];
    const int INF = 1000000; // esto si fue una sugerencia de la IA Claude.
    int previo[MAX_CUARTOS + 1];

    for(int i = 1; i <= numCuartos; i++){
        dist[i] = INF;
        visitado[i] = false;
        previo[i] = -1;
    }
    dist[origen] = 0;

    for(int movimiento = 0; movimiento < numCuartos; movimiento++){
        int n = -1;
        for(int i = 1; i <= numCuartos; i++){
            if(!visitado[i] && (n == -1 || dist[i] < dist[n])){
                n = i;
            }
        }
        if(n == -1 || dist[n] == INF){
            break;
        }
        visitado[n] = true;

        for(int j = 0; j < adyacencia[n].tamano(); j++){
            const Arista& a = adyacencia[n].obtener(j);
            int v = a.getDestino(); // vertice
            int nuevaDist = dist[n] + a.getPeso();
            if(!visitado[v] && nuevaDist < dist[v]){
                dist[v] = nuevaDist;
                previo[v] = n;
            }
        }
    }
    ruta.limpiar();
    if(dist[destino] == INF){
        return -1;
    }
    for(int i = destino; i != -1; i = previo[i]){
        ruta.insertarInicio(i);
    }
    return dist[destino];
}
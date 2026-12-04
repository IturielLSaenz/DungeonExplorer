#include "Juego.h"
#include <iostream>
#include <string>
#include "listaDoble.h"
#include "Hechizo.h"
#include "Arista.h"

Juego::Juego(unsigned int semilla):gen(semilla){}
int Juego::tirarDado(int caras){
    std::uniform_int_distribution<int> dist(1,caras);
    return dist(gen);
}
bool Juego::intentarHechizo(Jugador& jugador, Monstruo& monstruo, bool& seCuro){
    bool puedeCurarse = !seCuro;
    seCuro = false;
    
    listaDoble<Hechizo> disponibles = jugador.getLibro().filtrarPorCostoMaximo(jugador.getMP());
    if(disponibles.estaVacia()){
        return false;
    }
    // el jugador se cura si baja de 30 de hp
    if(jugador.getHP()<30 && puedeCurarse){
        for(int i = 0; i < disponibles.tamano(); i++){
            const Hechizo& h = disponibles.obtener(i);
            if(h.getEfecto()=="Curacion"){
                jugador.gastarMP(h.getCostoMP());
                int cura = h.tirarEfecto(gen);
                jugador.curar(cura);
                seCuro = true;
                std::cout<<jugador.getNombre()<<" uso "<<h.getNombre()
                <<" +"<<cura<<" HP. HP del jugador: "<<jugador.getNombre()<<": "<<jugador.getHP()
                <<" | Monstruo: "<<monstruo.getName()<<" HP del monstruo: "<<monstruo.getHp()<<std::endl;
                return true;
            }
        }
    }
    int mejor = -1;
    int mejorPromedio = 0;
    for(int i = 0; i < disponibles.tamano();i++){
        const Hechizo& h = disponibles.obtener(i);
        if(h.getEfecto()=="Danio"){
            int promedio = h.getNumDados() * (h.getDado() + 1);
            if(promedio > mejorPromedio){
                mejorPromedio = promedio;
                mejor = i;
            }
        }
    }
    if(mejor == -1){
        return false;
    }
    const Hechizo& h = disponibles.obtener(mejor);
    jugador.gastarMP(h.getCostoMP());
    int danio = h.tirarEfecto(gen);
    monstruo.recibirDanio(danio);
    std::cout<<jugador.getNombre()<<" uso "<<h.getNombre()
    <<" "<<danio<<" HP. HP del jugador: "<<jugador.getNombre()<<": "<<jugador.getHP()
    <<" | Monstruo: "<<monstruo.getName()<<" HP del monstruo: "<<monstruo.getHp()<<std::endl;
    return true;
}
bool Juego::combatir(Jugador& jugador, Cuarto& cuarto){
    Monstruo& monstruo = cuarto.getMonstruo();
    std::cout<<"\n===Cuarto "<<cuarto.getNumero()<<": aparece "<<monstruo.getName()<<" [HP: "<<monstruo.getHp()<<"] ==="<<std::endl;
    
    bool seCuro = false;

    while(jugador.estaVivo() && monstruo.estaVivo()){
        int golpe = tirarDado(10);
        jugador.recibirDanio(golpe);
        // bitacora de partida
        std::cout<<monstruo.getName()<<" ataca con: 1d10 = "<<golpe<<" | HP "<<
        jugador.getNombre()<<": "<<jugador.getHP()<<" | HP "<<monstruo.getName()<<": "<<
        monstruo.getHp()<<std::endl;
        // turno del jugador
        if(jugador.estaVivo()){
            if(!intentarHechizo(jugador,monstruo,seCuro)){
                int ataque = tirarDado(10);
                monstruo.recibirDanio(ataque);
                // bitacora de partida, jugador como atacante
                std::cout<<jugador.getNombre()<<" ataca con: 1d10 = "<<ataque<<" | HP "<<
                monstruo.getName()<<": "<<monstruo.getHp()<<" | HP "<<jugador.getNombre()<<": "<<
                jugador.getHP()<<std::endl;
            }
        }
    }
    if(jugador.estaVivo()){
        jugador.registrarVictoria(monstruo);
        cuarto.conquistar();
        int curacion = (tirarDado(20) + tirarDado(20));
        jugador.curar(curacion);
        std::cout<<jugador.getNombre()<<" ha derrotado a: "<<monstruo.getName()
        <<" y recupera 2d20 en puntos de vida: "<<curacion<<" HP | HP: "<<jugador.getHP()<<std::endl;
        return true;
    }
    std::cout<<"El jugador: "<<jugador.getNombre()<<" ha muerto. GG."<<std::endl;
    return false;
}
void Juego::ejecutar(){
    int numMonstruos =  codice.cargarDesdeArchivo("data/monsters.csv");
    int numHechizos = libro.cargarDesdeArchivo("data/spells.csv");
    if(numMonstruos == 0 || numHechizos == 0){
        std::cerr<<"No se encontraron/pudieron cargar los datos. Revisa que esten los csv en /data/"<<std::endl;
        return;
    }
    // llenando datos del jugador
    // nombre
    std::string nombre;
    std::cout<<"Ingresa tu nombre de jugador: ";
    std::getline(std::cin,nombre);
    // raza
    int opcion = 0;
    std::cout<<"Raza (1 = Elf, 2 = Human, 3 = Dwarf): ";
    // validacion de raza!
    while(!(std::cin>>opcion) || opcion < 1 || opcion > 3){
        std::cin.clear();
        std::cin.ignore(10000000000000000,'\n'); // ignora los datos invalidos para permitir volver a escribirlos, investigado en internet
        std::cout<<"Seleccion invalida, ingresa 1, 2 o 3: ";
    }
    Raza raza = static_cast<Raza>(opcion-1); // static_cast convierte el numero en enum, facilita el uso
    Jugador jugador(nombre,raza,libro);
    mapa.generar(codice,gen);
    if(!mapa.esConexo()){
        std::cerr<<"El mapa generado no es conexo"<<std::endl; // mensaje de error, sugerencia de mi Padre
        return;
    }
    int actual = 1;
    int salida = mapa.getNumCuartos();
    int usoCheat = 0;
    listaDoble<int> camino;
    camino.insertarFinal(actual);
    std::string estado;
    
    while(jugador.estaVivo()){
        Cuarto& cuarto = mapa.obtenerCuarto(actual);

        if(cuarto.getMonstruo().estaVivo()){
            if(!combatir(jugador,cuarto)){
                estado = "Derrotado en el cuarto: "+std::to_string(actual)+" "+cuarto.getMonstruo().getName();
                break;
            }
        }
        if(actual == salida && cuarto.estaConquistado()){
            estado = "Victoria, ha llegado al cuarto salida: "+std::to_string(salida);
            break;
        }
        mostrarPasillos(actual,jugador);
        int destino = pedirDestino(actual,usoCheat);
        
        if(destino == -1){
            estado = "Ha abandonado la partida en el cuarto: "+std::to_string(actual);
            break;
        }
        const listaDoble<Arista>& pasillos = mapa.vecinos(actual);
        int peso = pasillos.obtener(pasillos.buscar(Arista(destino,0))).getPeso();
        jugador.recibirDanio(peso);
        std::cout<<"Cruzar el pasillo: "<<actual<<" con destino: "<<destino<<" [Trampa: "<<peso<<"HP] HP "<<jugador.getNombre()<<": "<<jugador.getHP()<<std::endl;
        camino.insertarFinal(destino);
        if(!jugador.estaVivo()){
            estado = "Ha muerto en el pasillo: "+std::to_string(actual)+" -> "+std::to_string(destino);
            break;
        }
        actual = destino;
    }
    std::cout<<"\n===== FIN DEL JUEGO ====="<<std::endl;
    jugador.mostrarResumen(estado,rutaAString(camino),usoCheat);
}
void Juego::mostrarPasillos(int actual, const Jugador& jugador) const{
    const Cuarto& cuarto = mapa.obtenerCuarto(actual);
    std::cout<<"\nCuarto "<<actual<<" ("<<cuarto.getMonstruo().getName()
    <<(cuarto.estaConquistado() ? ", conquistado" : "")<<")   HP: "<<jugador.getHP()
    <<"   MP: "<<jugador.getMP()<<std::endl;
    std::cout<<"Pasillos:"<<std::endl;
    const listaDoble<Arista>& pasillos = mapa.vecinos(actual);
    for(int i = 0; i < pasillos.tamano(); i++){
        const Arista& a = pasillos.obtener(i);
        std::cout<<" -> Cuarto "<<a.getDestino()<<" trampa: "<<a.getPeso();
        if(mapa.obtenerCuarto(a.getDestino()).estaConquistado()){
            std::cout<<" [CONQUISTADO]";
        }
        std::cout<<std::endl; // si cae en el else
    }
}
void Juego::usarCheat(int actual) const{
    listaDoble<int> ruta;
    int salida = mapa.getNumCuartos();
    int costo = mapa.dijkstra(actual,salida,ruta);
    std::cout<<"CHEAT ACTIVADO"<<std::endl;
    std::cout<<"Ruta con menor danio hasta: "<<salida<<std::endl;
    std::cout<<rutaAString(ruta)<<" danio total: "<<costo<<" HP"<<std::endl;
}
int Juego::pedirDestino(int actual, int& usoCheat){
    const listaDoble<Arista>& pasillos = mapa.vecinos(actual);
    while(true){
        std::cout<<"Elige el cuarto destino: ";
        std::string input;
        if(!(std::cin>>input)){
            return -1; // si no hay input, se abandona el juego
        }
        if(input=="DIJKSTRA"){
            usoCheat++;
            usarCheat(actual);
            continue;
        }
        int destino = 0;
        try{
            destino = std::stoi(input);
        }catch(const std::exception&){
            std::cout<<"Input no validop. Escribe el numero de cuarto o utiliza el cheat code."<<std::endl;
            continue;
        }
        if(pasillos.buscar(Arista(destino,0)) == -1){
            std::cout<<"No hay pasillo del cuarto "<<actual<<" al cuarto "<<destino<<std::endl;
            continue;
        }
        return destino;
    }
}
    std::string Juego::rutaAString(const listaDoble<int>& ruta) const{
        std::string texto;
        for(int i = 0; i < ruta.tamano(); i++){
            if(i>0){
                texto+=" -> ";
            }
            texto += std::to_string(ruta.obtener(i));
        }
        return texto;
    }
    

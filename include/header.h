#ifndef HEADER_H
#define HEADER_H

#include <string>

#define MAX_JUGADORES 5
#define MAX_CARRERAS 100

struct Jugador {
    std::string nombre;
    char simbolo;
    int victorias = 0;
    int empates = 0;
    int derrotas = 0;
    int carrerasJugadas = 0;
};

struct Carrera {
    std::string fechaHora;
    std::string ganador;
    std::string participantes[MAX_JUGADORES];
    int posiciones[MAX_JUGADORES];
    int puntajes[MAX_JUGADORES];
    int numJugadores = 0;
};

extern Carrera histCarr[MAX_CARRERAS];
extern int numCarr;
extern int lastSavedCarr;

void gotoxy(int x, int y);
void ocultarCursor();
int avanceAleatorio();

void registrarJugadores(Jugador jugs[], int &numJugs);
void playRace(Jugador jugs[], int numJugs);
void dibujarPista(Jugador jugs[], int numJugs, int pos[], int pistaLength);

void mostrarEstadisticas(Jugador jugs[], int numJugs);
void mostrarResumenCarreras();
void mostrarOrdenLlegada();
void guardarHistorialArchivo();
void mostrarTop3(Jugador jugadores[], int numJugs);

#endif

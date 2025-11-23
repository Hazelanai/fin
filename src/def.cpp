#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <limits>
#include <fstream>
#include <windows.h>
#include "../include/header.h"

using namespace std;

Carrera histCarr[MAX_CARRERAS];
int numCarr = 0;
int lastSavedCarr = 0;

void gotoxy(int x, int y) {
    COORD c;
    c.X = (SHORT)x;
    c.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void ocultarCursor() {
    HANDLE hCon = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cci;
    cci.dwSize = 1;
    cci.bVisible = FALSE;
    SetConsoleCursorInfo(hCon, &cci);
}

int avanceAleatorio() {
    return (rand() % 6) + 1;
}


void registrarJugadores(Jugador jugs[], int &numJugs) {
    int cantidad;

    cout << "Cuantos jugadores desea registrar? (2 a 5): ";
    while (!(cin >> cantidad) || cantidad < 2 || cantidad > 5) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Cantidad invalida. Intente de nuevo (2-5): ";
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (numJugs + cantidad > MAX_JUGADORES) {
        cout << "No puede registrar tantos jugadores. Maximo total = 5.\n";
        cantidad = MAX_JUGADORES - numJugs;
        if (cantidad <= 0) {
            cout << "No hay espacio para más jugadores.\n";
            return;
        }
        cout << "Se registrarán solo " << cantidad << " jugadores.\n";
    }

    for (int i = 0; i < cantidad; i++) {
        string nombre;
        bool ok = false;

        while (!ok) {
            cout << "Nombre jugador " << (numJugs + 1) << ": ";
            getline(cin, nombre);

            while (!nombre.empty() && isspace(nombre.front())) nombre.erase(nombre.begin());
            while (!nombre.empty() && isspace(nombre.back())) nombre.pop_back();

            if (nombre.empty()) {
                cout << "Nombre vacio. Intente de nuevo.\n";
                continue;
            }

            bool existe = false;
            for (int j = 0; j < numJugs; j++) {
                string a = jugs[j].nombre;
                string b = nombre;

                for (char &c : a) c = tolower(c);
                for (char &c : b) c = tolower(c);

                if (a == b) {
                    existe = true;
                    break;
                }
            }
            if (existe) {
                cout << "Ese jugador ya está registrado.\n";
                continue;
            }

            jugs[numJugs].nombre = nombre;
            for (char c : nombre) {
                if (!isspace(c)) {
                    jugs[numJugs].simbolo = toupper(c);
                    break;
                }
            }

            jugs[numJugs].victorias = 0;
            jugs[numJugs].empates = 0;
            jugs[numJugs].derrotas = 0;
            jugs[numJugs].carrerasJugadas = 0;

            numJugs++;
            ok = true;
        }
    }

    cout << "Registro completado" << endl;
}

void dibujarPista(Jugador jugs[], int numJugs, int pos[], int pistaLength) {
    system("cls");

    for (int i = 0; i < numJugs; i++) {
        for (int c = 0; c < pistaLength; c++) {
            if (c == pos[i]) cout << jugs[i].simbolo;
            else cout << ".";
        }
        cout << " | " << jugs[i].nombre << "\n";
    }
}

void playRace(Jugador jugs[], int numJugs) {
    ocultarCursor();

    int pistaLength = 60;

    CONSOLE_SCREEN_BUFFER_INFO csbi;
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    if (GetConsoleScreenBufferInfo(hConsole, &csbi)) {
        int width = csbi.srWindow.Right - csbi.srWindow.Left - 10;
        if (width < 20) width = 20;
        if (width > 120) width = 120;
        pistaLength = width;
    }

    int pos[MAX_JUGADORES] = {0};

    time_t t = time(nullptr);
    string fecha = ctime(&t);
    if (!fecha.empty() && fecha.back() == '\n') fecha.pop_back();

    if (numCarr < MAX_CARRERAS) {
        histCarr[numCarr].fechaHora = fecha;
        histCarr[numCarr].numJugadores = numJugs;

        for (int i = 0; i < numJugs; i++)
            histCarr[numCarr].participantes[i] = jugs[i].nombre;
    }

    bool terminado = false;

    while (!terminado) {

    for (int i = 0; i < numJugs; i++) {

        if (pos[i] < pistaLength - 1) {
            pos[i] += avanceAleatorio();

            if (pos[i] >= pistaLength - 1)
                pos[i] = pistaLength - 1;
        }

        if (pos[i] == pistaLength - 1) {
            terminado = true;
            break; 
        }
    }

    dibujarPista(jugs, numJugs, pos, pistaLength);
    Sleep(80);
}


    // DISTANCIAS y ordenamiento
    int dist[MAX_JUGADORES];
    int idx[MAX_JUGADORES];

    for (int i = 0; i < numJugs; i++) {
        dist[i] = pos[i];
        idx[i] = i;
    }

    for (int i = 0; i < numJugs - 1; i++) {
        for (int j = 0; j < numJugs - i - 1; j++) {
            if (dist[j] < dist[j + 1]) {
                int td = dist[j]; dist[j] = dist[j + 1]; dist[j + 1] = td;
                int ti = idx[j]; idx[j] = idx[j + 1]; idx[j + 1] = ti;
            }
        }
    }

    int finishPos = pistaLength - 1;

    int winners[MAX_JUGADORES];
    int countW = 0;

    
    for (int i = 0; i < numJugs; i++) {
        if (pos[i] == finishPos) {
            winners[countW++] = i;
        }
    }

    if (countW == 1) {
        int ganadorIdx = winners[0];
        histCarr[numCarr].ganador = jugs[ganadorIdx].nombre;
        jugs[ganadorIdx].victorias++;
        cout << "Ganador: " << jugs[ganadorIdx].nombre << "\n";

    } else if (countW > 1) {
        histCarr[numCarr].ganador = "Empate";
        cout << "Ganador: EMPATE entre ";

        for (int i = 0; i < countW; i++) {
            int id = winners[i];
            cout << jugs[id].nombre;
            if (i + 1 < countW) cout << ", ";
            jugs[id].empates++;
        }
        cout << "\n";

    } else {
        // Nadie llegó → ganador por mayor distancia
        int ganadorIdx = idx[0];
        histCarr[numCarr].ganador = jugs[ganadorIdx].nombre;
        jugs[ganadorIdx].victorias++;
        cout << "Ganador: " << jugs[ganadorIdx].nombre << "\n";
    }

    // Actualizar estadísticas
    for (int i = 0; i < numJugs; i++) {
        jugs[i].carrerasJugadas++;
        jugs[i].derrotas = jugs[i].carrerasJugadas - jugs[i].victorias - jugs[i].empates;
    }

    // Guardar orden en historial
    if (numCarr < MAX_CARRERAS) {
        for (int p = 0; p < numJugs; p++) {
            histCarr[numCarr].posiciones[p] = idx[p];
            histCarr[numCarr].puntajes[p] = (numJugs - p) * 2; 
        }
        numCarr++;
    }

    // ORDEN DE LLEGADA LIMPIO
    cout << "--- Orden de llegada ---" << endl;

    int ultimo = 1;
    int anterior = dist[0];

    for (int p = 0; p < numJugs; p++) {
        int id = idx[p];
        int lugar;

        if (p > 0 && dist[p] == anterior)
            lugar = ultimo;
        else {
            lugar = p + 1;
            ultimo = lugar;
        }

        anterior = dist[p];

        cout << lugar << "#: " << jugs[id].nombre << "\n";
    }

    cout << "------------------------ " << endl;

    cout << "Presione ENTER para continuar..." << endl;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void mostrarEstadisticas(Jugador jugs[], int numJugs) {
    if (numJugs == 0) {
        cout << "No hay jugadores registrados\n";
        return;
    }

    for (int i = 0; i < numJugs; i++) {
        cout << "Jugador: " << jugs[i].nombre << "\n";
        cout << "  Victorias: " << jugs[i].victorias << "\n";
        cout << "  Empates: " << jugs[i].empates << "\n";
        cout << "  Derrotas: " << jugs[i].derrotas << "\n";
        cout << "  Carreras jugadas: " << jugs[i].carrerasJugadas << "\n";
        cout << "--------------------------\n";
    }
}

void mostrarResumenCarreras() {
    if (numCarr == 0) {
        cout << "No se ha jugado ninguna carrera " << endl;
        return;
    }

    for (int c = 0; c < numCarr; c++) {
        cout << "Carrera " << (c + 1) << " - " << histCarr[c].fechaHora << "\n";
        cout << "Ganador: " << histCarr[c].ganador << "\n";

        int n = histCarr[c].numJugadores;

        int ultimo = 1;
        int anterior = histCarr[c].puntajes[0];

        for (int p = 0; p < n; p++) {

            int id = histCarr[c].posiciones[p];
            int valor = histCarr[c].puntajes[p];

            int lugar;

            if (p > 0 && valor == anterior)
                lugar = ultimo;
            else {
                lugar = p + 1;
                ultimo = lugar;
            }

            anterior = valor;

            cout << lugar << "#: " << histCarr[c].participantes[id] << "\n";
        }

        cout << "\n";
    }
}

void guardarHistorialArchivo() {
    if (lastSavedCarr >= numCarr) {
        cout << "No hay nuevas carreras para guardar" << endl;
        return;
    }

    ofstream archivo("historialCarreras.txt", ios::app);
    if (!archivo) {
        cout << "Error abriendo archivo\n";
        return;
    }

    for (int c = lastSavedCarr; c < numCarr; c++) {

        archivo << "=====================================" << endl;
        archivo << "Carrera " << (c + 1) << "\n";
        archivo << "Fecha: " << histCarr[c].fechaHora << "\n";
        archivo << "Ganador: " << histCarr[c].ganador << "\n\n";

        archivo << "Orden de llegada:\n";

        int n = histCarr[c].numJugadores;
        int ultimo = 1;
        int anterior = histCarr[c].puntajes[0];

        for (int p = 0; p < n; p++) {

            int id = histCarr[c].posiciones[p];
            int valor = histCarr[c].puntajes[p];

            int lugar;

            if (p > 0 && valor == anterior)
                lugar = ultimo;
            else {
                lugar = p + 1;
                ultimo = lugar;
            }

            anterior = valor;

            archivo << lugar << "#: " << histCarr[c].participantes[id] << "\n";
        }

        archivo << "=====================================" << endl;
    }

    archivo.close();
    lastSavedCarr = numCarr;
}

void mostrarOrdenLlegada() {
    if (numCarr == 0) {
        cout << "No se ha jugado ninguna carrera" << endl;
        return;
    }

    for (int c = 0; c < numCarr; c++) {

        cout << "Carrera " << (c + 1) << " - " << histCarr[c].fechaHora << endl;

        int n = histCarr[c].numJugadores;

        int ultimo = 1;
        int anterior = histCarr[c].puntajes[0];

        for (int p = 0; p < n; p++) {

            int id = histCarr[c].posiciones[p];
            int valor = histCarr[c].puntajes[p];

            int lugar;

            if (p > 0 && valor == anterior)
                lugar = ultimo;
            else {
                lugar = p + 1;
                ultimo = lugar;
            }

            anterior = valor;

            cout << lugar << "#: " << histCarr[c].participantes[id] << endl;
        }

        cout << "\n";
    }
}

void mostrarTop3(Jugador jugs[], int numJugs) {
    if (numJugs == 0) {
        cout << "No hay jugadores registrados" << endl;
        return;
    }

    Jugador copia[MAX_JUGADORES];
    for (int i = 0; i < numJugs; i++)
        copia[i] = jugs[i];

    for (int i = 0; i < numJugs - 1; i++) {
        for (int j = 0; j < numJugs - i - 1; j++) {
            if (copia[j].victorias < copia[j + 1].victorias) {
                Jugador tmp = copia[j];
                copia[j] = copia[j + 1];
                copia[j + 1] = tmp;
            }
        }
    }

    int top = (numJugs < 3 ? numJugs : 3);

    cout << "--- Top 3 jugadores ---" << endl;

    for (int i = 0; i < top; i++) {
        cout << (i + 1) << "# "
             << copia[i].nombre
             << " | Victorias: " << copia[i].victorias
             << " | Empates: " << copia[i].empates
             << " | Derrotas: " << copia[i].derrotas
             << " | Jugadas: " << copia[i].carrerasJugadas
             << "\n";
    }

    cout << "------------------------" << endl;
}

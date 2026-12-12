#include <iostream>
#include <limits>
#include <cstdlib>
#include "idiomas.h"
#include "sudoku.h"

using namespace std;


void limpiarConsola();
void pausarConsola(int idiomaActual);
void mostrarMenu(int idiomaActual);
int leerEnteroSeguro(int idiomaActual, string mensajePrompt);
void cambiarIdioma(int &idiomaActual);
void jugarPartida(int tableroBase[N][N], int idiomaActual);

int main() {
    int idiomaActual = ESPANOL;
    int opcion = 0;

	int tableroPrueba[N][N] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };
    
    do {
        limpiarConsola();
        mostrarMenu(idiomaActual);
        opcion = leerEnteroSeguro(idiomaActual, TEXTOS[idiomaActual][5]);

        switch (opcion) {
            case 1:
                jugarPartida(tableroPrueba, idiomaActual);
    			break;
            case 2:
                cout << "\n" << TEXTOS[idiomaActual][8] << endl;
                system("pause");
                break;
            case 3:
                cambiarIdioma(idiomaActual);
                break;
            case 4:
                cout << "\n" << TEXTOS[idiomaActual][9] << endl;
                break;
            default:
                cout << "\n" << TEXTOS[idiomaActual][6] << endl;
                system("pause");
                break;
        }
    } while (opcion != 4);

    return 0;
}

void limpiarConsola() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pausarConsola(int idiomaActual) {
    cout << "\n" << TEXTOS[idiomaActual][21];
    cin.get();
}

void mostrarMenu(int idiomaActual) {
    cout << TEXTOS[idiomaActual][0] << "\n\n";
    cout << TEXTOS[idiomaActual][1] << "\n";
    cout << TEXTOS[idiomaActual][2] << "\n";
    cout << TEXTOS[idiomaActual][3] << "\n";
    cout << TEXTOS[idiomaActual][4] << "\n\n";
}

int leerEnteroSeguro(int idiomaActual, string mensajePrompt) {
    int entrada;
    cout << mensajePrompt;
    while (!(cin >> entrada)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << TEXTOS[idiomaActual][6] << "\n" << mensajePrompt;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return entrada;
}

void cambiarIdioma(int &idiomaActual) {
    if (idiomaActual == ESPANOL) {
        idiomaActual = INGLES;
    } else {
        idiomaActual = ESPANOL;
    }
}
    
    void jugarPartida(int tableroBase[N][N], int idiomaActual) {
    int tableroJuego[N][N];
    inicializarTablero(tableroBase, tableroJuego);

    while (true) {
        limpiarConsola();
        mostrarTablero(tableroJuego);
        
        if (tableroCompleto(tableroJuego)) {
            cout << TEXTOS[idiomaActual][19] << endl;
            pausarConsola(idiomaActual);
            break;
        }
        
        cout << TEXTOS[idiomaActual][10] << endl;
        int fila = leerEnteroSeguro(idiomaActual, TEXTOS[idiomaActual][11]);

        if (fila == 0) {
            cout << TEXTOS[idiomaActual][20] << endl;
            pausarConsola(idiomaActual);
            break;
        }
        
        int col = leerEnteroSeguro(idiomaActual, TEXTOS[idiomaActual][12]);
        int valor = leerEnteroSeguro(idiomaActual, TEXTOS[idiomaActual][13]);
        
        if (fila < 1 || fila > 9 || col < 1 || col > 9 || valor < 0 || valor > 9) {
            cout << "\n" << TEXTOS[idiomaActual][14] << endl;
            pausarConsola(idiomaActual);
            continue;
        }
        
        int f = fila - 1;
        int c = col - 1;
        
        if (tableroBase[f][c] != 0) {
            cout << "\n" << TEXTOS[idiomaActual][15] << endl;
            pausarConsola(idiomaActual);
            continue;
        }
        
        if (valor == 0) {
            tableroJuego[f][c] = 0;
            cout << "\n" << TEXTOS[idiomaActual][18] << endl;
            pausarConsola(idiomaActual);
            continue;
        }
        
        if (tableroJuego[f][c] == valor || esMovimientoValido(tableroJuego, f, c, valor)) {
            tableroJuego[f][c] = valor;
            cout << "\n" << TEXTOS[idiomaActual][17] << endl;
        } else {
            cout << "\n" << TEXTOS[idiomaActual][16] << endl;
        }
        pausarConsola(idiomaActual);
    }
}
#ifndef SUDOKU_H
#define SUDOKU_H

#include <iostream>
#include <limits>
#include "idiomas.h"

using namespace std;

const int N = 9;

void inicializarTablero(int base[N][N], int juego[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            juego[i][j] = base[i][j];
        }
    }
}

void mostrarTablero(int juego[N][N]) {
    cout << "\n    1 2 3   4 5 6   7 8 9\n";
    cout << "  +-------+-------+-------+\n";

    for (int i = 0; i < N; i++) {
        cout << i + 1 << " | ";
        for (int j = 0; j < N; j++) {
            if (juego[i][j] == 0) {
                cout << ". ";
            } else {
                cout << juego[i][j] << " ";
            }

			if ((j + 1) % 3 == 0) {
                cout << "| ";
            }
        }
        cout << "\n";
        
        if ((i + 1) % 3 == 0) {
            cout << "  +-------+-------+-------+\n";
        }
    }
}

bool esMovimientoValido(int juego[N][N], int fila, int col, int num) {
    for (int j = 0; j < N; j++) {
        if (juego[fila][j] == num) return false;
    }

    for (int i = 0; i < N; i++) {
        if (juego[i][col] == num) return false;
    }

    int inicioFila = (fila / 3) * 3;
    int inicioCol = (col / 3) * 3;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (juego[inicioFila + i][inicioCol + j] == num) {
                return false;
            }
        }
    }

    return true;
}

bool tableroCompleto(int juego[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (juego[i][j] == 0) return false;
        }
    }
    return true;
}

bool resolverSudoku(int tablero[N][N]) {
    int fila = -1, col = -1;
    bool hayVacia = false;

    for (int i = 0; i < N && !hayVacia; i++) {
        for (int j = 0; j < N && !hayVacia; j++) {
            if (tablero[i][j] == 0) {
                fila = i;
                col = j;
                hayVacia = true;
            }
        }
    }
    
    if (!hayVacia) {
        return true;
    }
    
    for (int num = 1; num <= 9; num++) {
        if (esMovimientoValido(tablero, fila, col, num)) {
            tablero[fila][col] = num;
            if (resolverSudoku(tablero)) {
                return true;
            }
            tablero[fila][col] = 0;
        }
    }
    return false;
}

void darPista(int tableroJuego[N][N], int idiomaActual) {
    int copia[N][N];
    inicializarTablero(tableroJuego, copia);
    
    if (resolverSudoku(copia)) {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (tableroJuego[i][j] == 0) {
                    cout << "\n" << TEXTOS[idiomaActual][29] << copia[i][j]
                         << TEXTOS[idiomaActual][30] << (i + 1)
                         << TEXTOS[idiomaActual][31] << (j + 1) << "." << endl;
                    return;
                }
            }
        }
    } else {
        cout << "\n" << TEXTOS[idiomaActual][32] << endl;
    }
}
    
#endif
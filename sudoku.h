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

#endif
/* Archivo: sudoku.h
 * Descripción: Contiene el motor lógico del Sudoku, renderizado en consola,
 * validaciones de reglas y el algoritmo recursivo de Backtracking para pistas.*/

#ifndef SUDOKU_H
#define SUDOKU_H

#include <iostream>
#include <limits>
#include "idiomas.h"

using namespace std;

// Dimensión fija del tablero estándar de Sudoku (9x9)
const int N = 9;

// Copia el contenido de tableroBase en tableroJuego al iniciar una nueva partida
// o crea una copia temporal para que el algoritmo de pistas no altere el tablero real.
void inicializarTablero(int base[N][N], int juego[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            juego[i][j] = base[i][j];
        }
    }
}
// Renderiza la matriz 9x9 en consola con coordenadas (1-9) y separadores visuales
// cada 3 filas y 3 columnas usando el operador módulo (% 3). Los ceros se muestran como '.'.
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

// Verifica si colocar 'num' en (fila, col) cumple las tres reglas del Sudoku:
// 1. No existe en la misma fila.
// 2. No existe en la misma columna.
// 3. No existe en su subcuadrante 3x3 (ubicado con la fórmula (coord / 3) * 3).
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
// Recorre el tablero buscando ceros; retorna true solo si todas las casillas están llenas.
bool tableroCompleto(int juego[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (juego[i][j] == 0) return false;
        }
    }
    return true;
}

// ALGORITMO RECURSIVO (Backtracking): Resuelve el tablero buscando la primera casilla vacía.
// - Caso base: No hay casillas vacías (retorna true).
// - Paso recursivo: Prueba valores del 1 al 9 válidos y se llama a sí misma.
// - Backtrack: Si un camino no lleva a solución, revierte la casilla a 0 y prueba el siguiente número.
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
// Genera una pista lógica resolviendo una copia oculta del tablero actual.
// Sugiere el valor exacto para la primera casilla vacía o avisa si el tablero no tiene solución.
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
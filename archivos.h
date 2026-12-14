 /* Archivo: archivos.h
 * Descripción: Gestiona la lectura del archivo CSV de tableros (Parser) y la
 * persistencia de partidas en curso (guardado y carga en archivo de texto plano).*/

#ifndef ARCHIVOS_H
#define ARCHIVOS_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdlib>
#include "sudoku.h"

using namespace std;

// Elimina espacios, tabulaciones y saltos de línea residuales (\r, \n)
// para evitar fallos de lectura entre distintos sistemas operativos.
string limpiarCadena(string texto) {
    string resultado = "";
    for (size_t i = 0; i < texto.length(); i++) {
        char c = texto[i];
        if (c != ' ' && c != '\r' && c != '\n' && c != '\t') {
            resultado += c;
        }
    }
    return resultado;
}

// Valida estrictamente que la cadena leída tenga exactamente 81 caracteres numéricos ('0'-'9').
bool esCadenaTableroValida(string datos) {
    if (datos.length() != 81) return false;
    for (int i = 0; i < 81; i++) {
        if (datos[i] < '0' || datos[i] > '9') {
            return false;
        }
    }
    return true;
}

// Parser CSV: Abre 'tableros.csv', separa dificultad y datos con coma (','),
// almacena en un vector dinámico solo los tableros válidos de la dificultad elegida,
// selecciona uno al azar y convierte cada char a int mediante resta ASCII (c - '0').
bool cargarTableroCSV(string nombreArchivo, string dificultadBuscada, int tableroBase[N][N]) {
    ifstream archivo(nombreArchivo.c_str());
    if (!archivo.is_open()) {
        return false;
    }

    vector<string> tablerosValidos;
    string linea;

    while (getline(archivo, linea)) {
        if (linea.empty()) continue;

        stringstream ss(linea);
        string dif, datos;
        
        if (getline(ss, dif, ',') && getline(ss, datos)) {
            dif = limpiarCadena(dif);
            datos = limpiarCadena(datos);

            if (dif == dificultadBuscada && esCadenaTableroValida(datos)) {
                tablerosValidos.push_back(datos);
            }
        }
    }
    archivo.close();
    
    if (tablerosValidos.empty()) {
        return false;
    }
    
    int indiceAleatorio = rand() % tablerosValidos.size();
    string elegido = tablerosValidos[indiceAleatorio];
    
    int k = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            tableroBase[i][j] = elegido[k] - '0';
            k++;
        }
    }

    return true;
}

// Persistencia (Escritura): Guarda tableroBase (línea 1) y tableroJuego (línea 2).
// Se guardan ambas matrices para preservar el bloqueo de pistas originales al reanudar.
bool guardarPartida(string nombreArchivo, int tableroBase[N][N], int tableroJuego[N][N]) {
    ofstream archivo(nombreArchivo.c_str());
    if (!archivo.is_open()) {
        return false;
    }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            archivo << tableroBase[i][j];
        }
    }
    archivo << "\n";

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            archivo << tableroJuego[i][j];
        }
    }
    archivo << "\n";

    archivo.close();
    return true;
}
// Persistencia (Lectura): Recupera ambas matrices desde 'partida_guardada.txt',
// validando previamente que el archivo exista y que ambas líneas sean íntegras.
bool cargarPartidaGuardada(string nombreArchivo, int tableroBase[N][N], int tableroJuego[N][N]) {
    ifstream archivo(nombreArchivo.c_str());
    if (!archivo.is_open()) {
        return false;
    }

    string lineaBase, lineaJuego;
    if (!getline(archivo, lineaBase) || !getline(archivo, lineaJuego)) {
        archivo.close();
        return false;
    }
    archivo.close();

    lineaBase = limpiarCadena(lineaBase);
    lineaJuego = limpiarCadena(lineaJuego);

    if (!esCadenaTableroValida(lineaBase) || !esCadenaTableroValida(lineaJuego)) {
        return false;
    }

    int k = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            tableroBase[i][j] = lineaBase[k] - '0';
            tableroJuego[i][j] = lineaJuego[k] - '0';
            k++;
        }
    }

    return true;
}
#endif
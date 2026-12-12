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

bool esCadenaTableroValida(string datos) {
    if (datos.length() != 81) return false;
    for (int i = 0; i < 81; i++) {
        if (datos[i] < '0' || datos[i] > '9') {
            return false;
        }
    }
    return true;
}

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

#endif
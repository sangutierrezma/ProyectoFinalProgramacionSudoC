#include <iostream>
#include <limits>
#include "idiomas.h"

using namespace std;


void limpiarConsola();
void mostrarMenu(int idiomaActual);
int leerOpcionSegura(int idiomaActual);
void cambiarIdioma(int &idiomaActual);

int main() {
    int idiomaActual = ESPANOL;
    int opcion = 0;

    do {
        limpiarConsola();
        mostrarMenu(idiomaActual);
        opcion = leerOpcionSegura(idiomaActual);

        switch (opcion) {
            case 1:
                cout << "\n" << TEXTOS[idiomaActual][7] << endl;
                system("pause"); 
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

void mostrarMenu(int idiomaActual) {
    cout << TEXTOS[idiomaActual][0] << "\n\n";
    cout << TEXTOS[idiomaActual][1] << "\n";
    cout << TEXTOS[idiomaActual][2] << "\n";
    cout << TEXTOS[idiomaActual][3] << "\n";
    cout << TEXTOS[idiomaActual][4] << "\n\n";
    cout << TEXTOS[idiomaActual][5];
}

int leerOpcionSegura(int idiomaActual) {
    int entrada;
    while (!(cin >> entrada)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << TEXTOS[idiomaActual][6] << "\n" << TEXTOS[idiomaActual][5];
    }
    return entrada;
}

void cambiarIdioma(int &idiomaActual) {
    if (idiomaActual == ESPANOL) {
        idiomaActual = INGLES;
    } else {
        idiomaActual = ESPANOL;
    }
}
#include <iostream>
#include <limits>
#include <cstdlib>
#include <ctime>
#include "idiomas.h"
#include "sudoku.h"
#include "archivos.h"

using namespace std;


void limpiarConsola();
void pausarConsola(int idiomaActual);
void mostrarMenu(int idiomaActual);
int leerEnteroSeguro(int idiomaActual, string mensajePrompt);
void cambiarIdioma(int &idiomaActual);
void jugarPartida(int tableroBase[N][N], int tableroJuego[N][N], int idiomaActual);

int main() {
    int idiomaActual = ESPANOL;
    int opcion = 0;
    
    srand(time(0));
    int tableroBase[N][N];
    int tableroJuego[N][N];
    
    do {
        limpiarConsola();
        mostrarMenu(idiomaActual);
        opcion = leerEnteroSeguro(idiomaActual, TEXTOS[idiomaActual][5]);

        switch (opcion) {
            case 1:{
			limpiarConsola();
    		cout << TEXTOS[idiomaActual][22] << "\n\n";
    		cout << TEXTOS[idiomaActual][23] << "\n";
    		cout << TEXTOS[idiomaActual][24] << "\n";
    		cout << TEXTOS[idiomaActual][25] << "\n";
    		cout << TEXTOS[idiomaActual][26] << "\n\n";

    		int difOpcion = leerEnteroSeguro(idiomaActual, TEXTOS[idiomaActual][5]);
    		string dificultad = "";

    		if (difOpcion == 1) dificultad = "FACIL";
    		else if (difOpcion == 2) dificultad = "MEDIO";
    		else if (difOpcion == 3) dificultad = "DIFICIL";
    		else break;
    		
    		if (cargarTableroCSV("tableros.csv", dificultad, tableroBase)) {
        	inicializarTablero(tableroBase, tableroJuego); // Copia base -> juego
			jugarPartida(tableroBase, tableroJuego, idiomaActual);
    		} else {
        	cout << "\n" << TEXTOS[idiomaActual][27] << endl;
        	pausarConsola(idiomaActual);
    		}
    		break;
    	}
            case 2:
				if (cargarPartidaGuardada("partida_guardada.txt", tableroBase, tableroJuego)) {
        		jugarPartida(tableroBase, tableroJuego, idiomaActual);
    			} else {
        		cout << "\n" << TEXTOS[idiomaActual][35] << endl;
        		pausarConsola(idiomaActual);
    }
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
    
    void jugarPartida(int tableroBase[N][N], int tableroJuego[N][N], int idiomaActual) {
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
       
	    if (fila == -1) {
            darPista(tableroJuego, idiomaActual);
            pausarConsola(idiomaActual);
            continue;
        } 
        
        if (fila == -2) {
         if (guardarPartida("partida_guardada.txt", tableroBase, tableroJuego)) {
             cout << "\n" << TEXTOS[idiomaActual][33] << endl;
         	} else {
             cout << "\n" << TEXTOS[idiomaActual][34] << endl;
         	}
         	pausarConsola(idiomaActual);
         	continue;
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
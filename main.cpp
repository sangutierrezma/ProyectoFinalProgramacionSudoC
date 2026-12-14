
/* Proyecto: SudoC++ (Sudoku de Consola Bilingüe)
 * Autor: Santiago Gutiérrez Márquez
 * Archivo: main.cpp
 * Descripción: Punto de entrada del programa. Orquesta el menú principal,
 * el blindaje de entradas por consola y el ciclo interactivo de partida.*/
 
#include <iostream>
#include <limits>
#include <cstdlib>
#include <ctime>
#include "idiomas.h"
#include "sudoku.h"
#include "archivos.h"

using namespace std;

// Limpia la pantalla de la consola para mantener la interfaz ordenada entre turnos.
void limpiarConsola();

// Detiene la ejecución hasta que el usuario presione Enter, permitiendo leer los mensajes.
void pausarConsola(int idiomaActual);

// Imprime el menú principal utilizando el diccionario del idioma activo.
void mostrarMenu(int idiomaActual);

// Blindaje de entrada: Garantiza que el programa solo acepte números enteros.
// Si el usuario ingresa texto, limpia las banderas de error (cin.clear) y vacía el búfer
// con numeric_limits para evitar bucles infinitos.
int leerEnteroSeguro(int idiomaActual, string mensajePrompt);

// Alterna entre Español e Inglés. Usa paso por referencia (&idiomaActual)
// para modificar la variable original de main() sin recurrir a variables globales.
void cambiarIdioma(int &idiomaActual);

// Ciclo principal de juego: Muestra el tablero, verifica victoria y procesa comandos:
// 0 = Salir al menú | -1 = Pedir pista (Backtracking) | -2 = Guardar partida.
// Valida rangos (1-9), protege las casillas fijas de tableroBase y permite borrar con valor 0.
void jugarPartida(int tableroBase[N][N], int tableroJuego[N][N], int idiomaActual);

// Función principal: Inicializa la semilla aleatoria (srand), declara las matrices paralelas
// (tableroBase y tableroJuego) y ejecuta el bucle do-while del menú principal.
int main() {
	// Estado inicial de la sesión: idioma por defecto y matrices paralelas del tablero
    int idiomaActual = ESPANOL;
    int opcion = 0;
    
    // Inicializa la semilla aleatoria con el reloj del sistema para variar el tablero elegido del CSV
    srand(time(0));
    int tableroBase[N][N]; // Almacena las pistas originales inmutables
    int tableroJuego[N][N]; // Almacena el progreso editable del jugador
    
    // Bucle principal del menú: se repite hasta que el usuario elija la opción 4 (Salir)
    do {
        limpiarConsola();
        mostrarMenu(idiomaActual);
        opcion = leerEnteroSeguro(idiomaActual, TEXTOS[idiomaActual][5]);

        switch (opcion) {
        	// Llaves obligatorias por declaración de variables locales dentro del case
                // Submenú de selección de dificultad
            case 1:{
			limpiarConsola();
    		cout << TEXTOS[idiomaActual][22] << "\n\n";
    		cout << TEXTOS[idiomaActual][23] << "\n";
    		cout << TEXTOS[idiomaActual][24] << "\n";
    		cout << TEXTOS[idiomaActual][25] << "\n";
    		cout << TEXTOS[idiomaActual][26] << "\n\n";

    		int difOpcion = leerEnteroSeguro(idiomaActual, TEXTOS[idiomaActual][5]);
    		string dificultad = "";
			
			// Mapea la opción numérica a la etiqueta exacta esperada en 'tableros.csv'
    		if (difOpcion == 1) dificultad = "FACIL";
    		else if (difOpcion == 2) dificultad = "MEDIO";
    		else if (difOpcion == 3) dificultad = "DIFICIL";
    		else break; // Si elige 4 o un valor fuera de rango, retorna al menú principal
    		
    		// Intenta cargar un tablero aleatorio; si tiene éxito, sincroniza ambas matrices e inicia
    		if (cargarTableroCSV("tableros.csv", dificultad, tableroBase)) {
        	inicializarTablero(tableroBase, tableroJuego); 
			jugarPartida(tableroBase, tableroJuego, idiomaActual);
    		} else {
        	cout << "\n" << TEXTOS[idiomaActual][27] << endl;
        	pausarConsola(idiomaActual);
    		}
    		break;
    	}
            case 2:
            	// Intenta restaurar ambas matrices desde el archivo de guardado previo
				if (cargarPartidaGuardada("partida_guardada.txt", tableroBase, tableroJuego)) {
        		jugarPartida(tableroBase, tableroJuego, idiomaActual);
    			} else {
        		cout << "\n" << TEXTOS[idiomaActual][35] << endl;
        		pausarConsola(idiomaActual);
    }
    		break;
            case 3:
            	// Modifica idiomaActual por referencia sin reiniciar el programa
                cambiarIdioma(idiomaActual);
                break;
            case 4:
                cout << "\n" << TEXTOS[idiomaActual][9] << endl;
                break;
            default:
            	// Captura opciones numéricas fuera del rango válido (1-4)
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
    // Ciclo interactivo de turnos: solo finaliza al ganar la partida o al ingresar 0
    while (true) {
        limpiarConsola();
        mostrarTablero(tableroJuego);
        
        // Condición de victoria: verifica si todas las casillas están llenas sin ceros
        if (tableroCompleto(tableroJuego)) {
            cout << TEXTOS[idiomaActual][19] << endl;
            pausarConsola(idiomaActual);
            break;
        }
        
        // Lectura del primer parámetro (fila o comando especial)
        cout << TEXTOS[idiomaActual][10] << endl;
        int fila = leerEnteroSeguro(idiomaActual, TEXTOS[idiomaActual][11]);

		// Comando 0: Abandona la partida actual y regresa al menú principal
        if (fila == 0) {
            cout << TEXTOS[idiomaActual][20] << endl;
            pausarConsola(idiomaActual);
            break;
        }
       
		// Comando -1: Ejecuta Backtracking sobre una copia oculta para sugerir una jugada
	    if (fila == -1) {
            darPista(tableroJuego, idiomaActual);
            pausarConsola(idiomaActual);
            continue; // Reinicia el turno sin pedir columna ni valor
        } 
        
        // Comando -2: Guarda tableroBase y tableroJuego en texto plano para reanudar luego
        if (fila == -2) {
         if (guardarPartida("partida_guardada.txt", tableroBase, tableroJuego)) {
             cout << "\n" << TEXTOS[idiomaActual][33] << endl;
         	} else {
             cout << "\n" << TEXTOS[idiomaActual][34] << endl;
         	}
         	pausarConsola(idiomaActual);
         	continue;
     }
     	
     	// Lectura del resto de coordenadas y valor a insertar (0 permite borrar)
        int col = leerEnteroSeguro(idiomaActual, TEXTOS[idiomaActual][12]);
        int valor = leerEnteroSeguro(idiomaActual, TEXTOS[idiomaActual][13]);
        
        // 1. Validación de rangos permitidos antes de acceder a la matriz
        if (fila < 1 || fila > 9 || col < 1 || col > 9 || valor < 0 || valor > 9) {
            cout << "\n" << TEXTOS[idiomaActual][14] << endl;
            pausarConsola(idiomaActual);
            continue;
        }
        
        // Conversión de coordenadas humanas (1-9) a índices de arreglo en C++ (0-8)
        int f = fila - 1;
        int c = col - 1;
        
        // 2. Protección de pistas originales: impide sobreescribir o borrar celdas de tableroBase
        if (tableroBase[f][c] != 0) {
            cout << "\n" << TEXTOS[idiomaActual][15] << endl;
            pausarConsola(idiomaActual);
            continue;
        }
        
        // 3. Borrado de casilla editable si el jugador ingresa 0
        if (valor == 0) {
            tableroJuego[f][c] = 0;
            cout << "\n" << TEXTOS[idiomaActual][18] << endl;
            pausarConsola(idiomaActual);
            continue;
        }
        
        // 4. Validación de reglas del Sudoku (permite reingresar el mismo número ya puesto)
        if (tableroJuego[f][c] == valor || esMovimientoValido(tableroJuego, f, c, valor)) {
            tableroJuego[f][c] = valor;
            cout << "\n" << TEXTOS[idiomaActual][17] << endl;
        } else {
            cout << "\n" << TEXTOS[idiomaActual][16] << endl;
        }
        pausarConsola(idiomaActual);
    }
}
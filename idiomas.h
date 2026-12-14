 /* Archivo: idiomas.h
 * Descripción: Centraliza el sistema bilingüe (Español/Inglés) del proyecto SudoC++.
 * Decisiones de diseño: Se usa una matriz constante para evitar texto quemado en el código
 * y permitir el cambio de idioma en tiempo real cambiando únicamente un índice entero.*/
 
// Guardas de inclusión: evitan errores de redefinición si este archivo se incluye varias veces
#ifndef IDIOMAS_H
#define IDIOMAS_H

#include <string>
using namespace std;

// Constantes simbólicas que representan las filas de la matriz TEXTOS
const int ESPANOL = 0;
const int INGLES = 1;

// Diccionario bilingüe: 2 filas (idiomas) x 36 columnas (mensajes del sistema)
const string TEXTOS[2][36] = {
	// Fila 0: Textos en Español (índices 0 al 35)
    {
        "¡BIENVENIDO A SUDOC++!",
        "1. Nueva Partida",
        "2. Cargar Partida Guardada",
        "3. Cambiar Idioma (Actual: Espanol)",
        "4. Salir",
        "Seleccione una opcion: ",
        "Opcion no valida. Intente de nuevo.",
        "Iniciando nueva partida...",
        "Cargando partida...",
        "Gracias por jugar. Saliendo...",
        "\n--- CONTROLES DE PARTIDA ---",
        "Ingrese Fila (1-9), -1 para Pista, -2 Guardar o 0 para salir: ",
        "Ingrese Columna (1-9): ",
        "Ingrese Valor (1-9, o 0 para borrar): ",
        "ERROR: Coordenadas o valor fuera de rango (1-9).",
        "BLOQUEADO: No puedes modificar un numero inicial del tablero.",
        "MOVIMIENTO INVALIDO: El numero se repite en fila, columna o cuadrante 3x3.",
        "Movimiento realizado con exito.",
        "Casilla borrada.",
        "\n¡FELICIDADES! Has completado el Sudoku correctamente.",
        "Volviendo al menu principal...",
        "Presione Enter para continuar...",
        "\n SELECCIONE DIFICULTAD ",
        "1. Facil",
        "2. Medio",
        "3. Dificil",
        "4. Volver al menu",
        "ERROR: No se pudo cargar un tablero desde 'tableros.csv'.",
        "Tablero cargado exitosamente.",
        "PISTA: Prueba colocar el numero ",
        " en la Fila ",
        ", Columna ",
        "AVISO: El tablero actual no tiene solucion. Revisa tus jugadas anteriores.",
        "Partida guardada exitosamente en 'partida_guardada.txt'.",
        "ERROR: No se pudo guardar la partida.",
        "ERROR: No hay ninguna partida guardada disponible."
    },
    // Fila 1: Textos en Inglés (índices 0 al 35)
    {
        "WELCOME TO SUDOC++!",
        "1. New Game",
        "2. Load Saved Game",
        "3. Change Language (Current: English)",
        "4. Exit",
        "Select an option: ",
        "Invalid option. Please try again.",
        "Starting new game...",
        "Loading saved game...",
        "Thanks for playing. Exiting...",
        "\n--- GAME CONTROLS ---",
        "Enter Row (1-9), -1 for Hint, -2 Save or 0 to exit: ",
        "Enter Column (1-9): ",
        "Enter Value (1-9, or 0 to clear): ",
        "ERROR: Coordinates or value out of range (1-9).",
        "LOCKED: You cannot modify an initial board number.",
        "INVALID MOVE: Number repeats in row, column, or 3x3 box.",
        "Move successfully placed.",
        "Cell cleared.",
        "\nCONGRATULATIONS! You have solved the Sudoku!",
        "Returning to main menu...",
        "Press Enter to continue...",
        "\n SELECT DIFFICULTY ",
        "1. Easy",
        "2. Medium",
        "3. Hard",
        "4. Back to menu",
        "ERROR: Could not load a board from 'tableros.csv'.",
		"Board loaded successfully.",
        "HINT: Try placing the number ",
        " at Row ",
        ", Column ",
        "WARNING: The current board has no solution. Check your previous moves.",
        "Game saved successfully to 'partida_guardada.txt'.",
        "ERROR: Could not save the game.",
        "ERROR: No saved game found."
    }
};

#endif
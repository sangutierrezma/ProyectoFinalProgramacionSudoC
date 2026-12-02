#ifndef IDIOMAS_H
#define IDIOMAS_H

#include <string>
using namespace std;

const int ESPANOL = 0;
const int INGLES = 1;

const string TEXTOS[2][22] = {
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
        "Ingrese Fila (1-9) o 0 para salir al menu: ",
        "Ingrese Columna (1-9): ",
        "Ingrese Valor (1-9, o 0 para borrar): ",
        "ERROR: Coordenadas o valor fuera de rango (1-9).",
        "BLOQUEADO: No puedes modificar un numero inicial del tablero.",
        "MOVIMIENTO INVALIDO: El numero se repite en fila, columna o cuadrante 3x3.",
        "Movimiento realizado con exito.",
        "Casilla borrada.",
        "\n¡FELICIDADES! Has completado el Sudoku correctamente.",
        "Volviendo al menu principal...",
        "Presione Enter para continuar..."
    },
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
        "Enter Row (1-9) or 0 to exit to menu: ",
        "Enter Column (1-9): ",
        "Enter Value (1-9, or 0 to clear): ",
        "ERROR: Coordinates or value out of range (1-9).",
        "LOCKED: You cannot modify an initial board number.",
        "INVALID MOVE: Number repeats in row, column, or 3x3 box.",
        "Move successfully placed.",
        "Cell cleared.",
        "\nCONGRATULATIONS! You have solved the Sudoku!",
        "Returning to main menu...",
        "Press Enter to continue..."
    }
};

#endif
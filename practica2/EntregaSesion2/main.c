/* Nombre y Apellidos: Luis Barba Cepedello
 * Fecha: 20/09/2022
 * Grupo: 3
 * Practica 2: Lector de expresiones y creador de arboles de expresion
 */

#include <stdio.h>
#include <stdlib.h>
#include "abin.h"
#include "FuncionesExpresion.h"
#include "recorridos.h"

int main(int argc, char** argv) {
    char expresion[50];
    abin A;
    
    crear(&A);
    
    // Se le pide al usuario la expresion que se quiere transformar el arbol
    printf("Introduzca la expresion matematica infija: ");
    scanf("%s",expresion);
    
    // La funcion devolvera el arbol
    A = arbolExpresion(expresion);
    
    // Se imprimen las expresiones prefija y postfija
    printf("\nExpresion prefija: \n");
    preorden(A);
    printf("\nExpresion postfija: \n");
    postorden(A);
    
    destruir(&A);
    
    return (EXIT_SUCCESS);
}


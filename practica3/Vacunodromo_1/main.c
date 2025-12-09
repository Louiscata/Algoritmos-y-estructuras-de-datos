/* Nombre y Apellidos: Luis Barba Cepedello
 * Fecha: 27/09/2022
 * Grupo: 3
 * Practica 3: Vacunodromo estructurado con arboles de busqueda binarios
 */

#include <stdio.h>
#include <stdlib.h>
#include "vacunodromo.h"
#include "abb.h"
#include "string.h"
#define MAXNOMBRE 50

int main(int argc, char** argv) {
    char opcion, archivo[MAX];
    TABB A = NULL;
    TVACUNODROMO vacunodromo = NULL;
    
    //Si no se pasa ningun archivo por linea de comandos, se pide el archivo en el que el usuario quiere guardar los datos
    crearAbb(&A);
    if(argc < 2 || strcmp(argv[1], "-f")){
        printf("Introduzca el nombre del archivo en el que desea guardar los datos: ");
        scanf("%s", archivo);
        printf("\n\n");
    }
    
    cargarArchivo(&A, argc, argv);
    
    do{
        printf("-----------------------------------------------------\n");
        printf("Bienvenido/a al programa de gestion PacVac. Opciones:\n"
        "\nGestion de la base de datos:\n"
        "A. Anhadir Paciente\n"
        "L. Listar Pacientes por orden alfabetico\n"
        "E. Eliminar Paciente\n"
        "S. Salir\n"
        "\nGestion del vacunodromo:\n"
        "C. Crear cola de vacunacion\n"
        "V. Vacunar\n"
        "\nSeleccione una opcion: ");
        scanf("%s", &opcion);
        printf("-----------------------------------------------------\n");
        
        switch(opcion){
            case 'A' : case 'a' :
                crearPaciente(&A);
                break;
            case 'L' : case 'l' :
                imprimirAbb(A);
                break;
            case 'E' : case 'e' :
                eliminarPaciente(&A);
                break;
            case 'S' : case 's' :
                actualizarArchivo(&A, archivo, argc, argv);
                destruirAbb(&A);
                destruirVacunodromo(&vacunodromo);
                break;
            case 'C' : case 'c' :
                crearVacunodromo(A, &vacunodromo);
                break;
            case 'V' : case 'v' :
                vacunarPaciente(&vacunodromo, &A);
                break;
            default : 
                printf("Opcion no valida. Vuelva a intentarlo.\n");
                break;
        }
    }while(opcion != 's' && opcion != 'S');
    
    return (EXIT_SUCCESS);
}


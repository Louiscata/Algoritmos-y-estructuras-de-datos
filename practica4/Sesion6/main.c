#include <stdio.h>
#include <stdlib.h>
#include "ETSEMaps.h"

/*
 * Programa que muestra el uso del TAD grafo de números enteros
 */

int main(int argc, char** argv) {
    //Grafo de números enteros
    grafo G; //grafo
    char opcion;

    //Creo el grafo
    crear_grafo(&G);
    
    //Inicializar el grafo
    inicializar_grafo_archivo(&G);
        
    do {
        printf("------------MENU------------\n");
        printf("a. Insertar nuevo vertice\n");
        printf("b. Eliminar vertice\n");
        printf("c. Crear arco autopista\n");
        printf("d. Crear arco carretera\n");
        printf("e. Eliminar arco autopista\n");
        printf("f. Eliminar arco carretera\n");
        printf("i. Imprimir grafo\n");
        printf("j. Imprimir ruta mas corta\n");
        printf("k. Imprimir ruta mas rapida\n");
        printf("l. Imprimir ruta mas economica\n");
        printf("m. Imprimir la infraestructura de coste minimo de conexiones entre las ciudades\n");
        printf("s. Salir\n");
        printf("----------------------------\n\n");

        printf("Opcion: ");
        scanf(" %c", &opcion); 

        switch (opcion) {
            case 'a':case'A':
                introducir_vertice(&G);
                break;
            case 'b':case 'B':
                eliminar_vertice(&G);
                break;
            case 'c': case 'C':
                nuevo_arco_autopista(&G);
                break;
            case 'd': case 'D':
                nuevo_arco_carretera(&G);
                break;
            case 'e': case 'E':
                eliminar_arco_carretera(&G);
                break;
            case 'f': case 'F':
                eliminar_arco_carretera(&G);
                break;
            case 'i': case 'I':
                imprimir_grafo(G);
                break;
            case 'j': case 'J':
                FloydWarshall(G, 'd');
                break;
            case 'k': case 'K':
                FloydWarshall(G, 'v');
                break;
            case 'l': case 'L':
                FloydWarshall(G, 'c');
                break;
            case 'm': case 'M':
                Prim(G);
                break;
            case 's': case 'S':
                opcion='s';
                break;
            default:
                printf("Opción equivocada\n");
        }
        printf("\n");
    } while (opcion != 's');

    //Al salir, guardamos los datos en el archivo y liberamos la memoria del TAD
    guardar_grafo_archivo(G);
    borrar_grafo(&G);

    return (EXIT_SUCCESS);
}


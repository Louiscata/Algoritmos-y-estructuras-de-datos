/* Nombre y Apellidos: Luis Barba Cepedello
 * Fecha: 15/09/2022
 * Practica 1: Prueba de manejo de Arboles Binarios
 */

#include <stdlib.h>
#include <stdio.h>

#include "abin.h"
#include "recorridos.h"
#include "funcionesArboles.h"

int main(int argc, char** argv) {

    abin Arbol, aux;
    tipoelem E;

    // Creamos el arbol
    crear(&Arbol);
    printf("Arbol creado con exito");
    
    // Insertamos la raiz
    insizq(&Arbol, 'R');

    // Insertamos el resto de elementos
    
    // Elementos del segundo nivel
    insizq(&Arbol, 'P');
    insder(&Arbol, 'T');

    // Elementos del tercer nivel
    aux = izq(Arbol);
    insizq(&aux, 'M');
    insder(&aux, 'Q');
    
    aux = der(Arbol);
    insizq(&aux, 'S');
    insder(&aux, 'V');
    
    // Elementos del cuarto nivel
    aux = izq(izq(Arbol));
    insizq(&aux, 'A');
    insder(&aux, 'O');
    
    aux = der(der(Arbol));
    insizq(&aux, 'U'); 
    
    // Mostramos la informacion pedida relativa al arbol
    printf("\nAltura del arbol: %d", AlturaArbol(Arbol));
    printf("\nRecorrido en anchura:\n");    anchura(Arbol);
    
    // Eliminacion manual del subarbol izquierdo del nodo P
/*    
    aux = izq(Arbol);
    supizq(&aux);
    printf("\nSubarbol izquierdo del nodo P eliminado");
*/
    
    // Eliminacion automatica del subarbol izquierdo del nodo P
    aux = NULL;
    // Se le pregunta al usuario el nodo
    printf("\nIntroduzca el elemento cuyo subarbol izquierdo desea eliminar: ");   scanf("%c", &E);
    buscar(Arbol, E, &aux); // buscar() se encuentra en funcionesArboles.c
    // Si el nodo no se encuentra en el arbol, aux permanece como NULL
    if(aux == NULL){
        printf("No se ha encontrado el elemento");
    }
    // Si el nodo se encuentra
    else{
        supizq(&aux);
        printf("Subarbol izquierdo del nodo %c eliminado", E);
    }
    
    // Continuamos mostrando informacion
    printf("\nRecorrido preorden:\n");    preorden(Arbol);
    printf("\nAltura del arbol: %d", AlturaArbol(Arbol));
    printf("\nNumero de nodos: %d\n", NumeroNodos(Arbol));

    // Liberamos memoria asociada al arbol:
    destruir(&Arbol);

    return (EXIT_SUCCESS);
}

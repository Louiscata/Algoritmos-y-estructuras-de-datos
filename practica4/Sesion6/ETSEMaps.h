#ifndef FUNCIONES_H
#define FUNCIONES_H

#include "grafo.h"

//FUNCIONES DEL PROGRAMA DE PRUEBA DE GRAFOS
//Opción a del menú, introducir un vertice en el grafo
void introducir_vertice(grafo *G);

//Opción b del menú, eliminar un vértice del grafo
void eliminar_vertice(grafo *G);

//Opción c del menú, crear una relación entre dos vértices
void nuevo_arco_autopista(grafo *G);

//Opción d del menú, crear una relación entre dos vértices
void nuevo_arco_carretera(grafo *G);

//Opción e del menú, eliminar una relación entre dos vértices
void eliminar_arco_autopista(grafo *G);

//Opción f del menú, eliminar una relación entre dos vértices
void eliminar_arco_carretera(grafo *G);

//Opción i del menú, imprimir el grafo
void imprimir_grafo(grafo G);

//Cargar los datos del archivo en el grafo
void inicializar_grafo_archivo(grafo* G);

//Guardar los datos del grafo en el archivo
void guardar_grafo_archivo(grafo G);

//Algoritmo de Floyd-Warshall para calcular la ruta mas eficiente entre dos poblaciones
void FloydWarshall(grafo G, char modo);

//Algoritmo de Prim para calcular el arbol de expansion minimo (con tiempo de viaje como peso de los arcos) de las poblaciones
void Prim(grafo G);

#endif	/* FUNCIONES_H */


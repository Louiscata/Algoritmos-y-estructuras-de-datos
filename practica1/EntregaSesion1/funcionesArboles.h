#ifndef FUNCIONESARBOLES_H
#define FUNCIONESARBOLES_H

//Función que calcula la altura del árbol A
// @param A Arbol binario
int AlturaArbol(abin A);

//Función que calcula el número de nodos de un árbol A
// @param A Arbol binario
int NumeroNodos(abin A);

//Función que suma los elementos de un árbol A
// @param A Arbol binario
int SumaElementos(abin A);

//Busca un elemento en un arbol mediante el metodo de preorden. aux no se modifica si no se encuentra el elemento
// @param A Arbol binario
// @param inf Elemento a buscar
// @param inf aux Subarbol del nodo buscado
void buscar(abin A, tipoelem inf, abin *aux);

#endif /* FUNCIONESARBOLES_H */

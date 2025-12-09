#include <stdio.h>
#include <stdlib.h>
#include "grafo.h"
#include <string.h>
#include <math.h>

#define MAXLIN 50

//FUNCIONES DEL PROGRAMA DE PRUEBA DE GRAFOS

typedef struct{
    int vprevio;
    char tipovia;
}tipofw;

void _printMatrix(float matrix[][MAXVERTICES], int V){
   int i,j;
   for(i=0;i<V;i++){
      for(j=0;j<V;j++){
         if (matrix[i][j]==INFINITY)
            printf("%7s","INF");
         else
            printf("%7.2f",matrix[i][j]);
      }
      printf("\n");
   }
}

//Quita el retorno de carro y el salto de linea al final de un string
void _strip_line(char* str){
    str[strcspn(str, "\r\n")] = 0;
}

void introducir_vertice(grafo *G) {
    tipovertice v1;
    v1 = (tipovertice)malloc(MAXNOMBRE*sizeof(char));
    printf("Introduce vertice: ");
    scanf(" %s", v1);
    if (existe_vertice(*G, v1))
        printf("Ese vertice ya esta en el grafo\n");
    else
        insertar_vertice(G, v1);
}

void eliminar_vertice(grafo *G) {
    tipovertice v1;
    v1 = (tipovertice)malloc(MAXNOMBRE*sizeof(char));
    printf("Introduce vertice: ");
    scanf(" %s", v1);
    if (existe_vertice(*G, v1))
        borrar_vertice(G, v1);
    else
        printf("Ese vertice no existe en el grafo\n");
}

void nuevo_arco_autopista(grafo *G) {
    tipovertice v1, v2;
    float d;
    v1 = (tipovertice)malloc(MAXNOMBRE*sizeof(char));
    v2 = (tipovertice)malloc(MAXNOMBRE*sizeof(char));
    //Insertamos una nueva relación pidiendo los datos al usuario controlando que existan los vértices
    printf("Nueva relacion vertice1-->vertice2\n");
    //Vértice origen del arco
    printf("Introduce vertice origen: ");
    scanf(" %s", v1);
    if (!existe_vertice(*G, v1)) {
        printf("El vertice %s no existe en el grafo\n", v1);
        return;
    }
    //Vértice destino del arco
    printf("Introduce vertice destino: ");
    scanf(" %s", v2);
    if (!existe_vertice(*G, v2)) {
        printf("El vertice %s no existe en el grafo\n", v2);
        return;
    }
    //Distancia
    printf("Introduce la distancia: ");
    scanf("%f", &d);
    //Creación del arco
    if (!son_adyacentes_autopista(*G, posicion(*G, v1), posicion(*G, v2)))
        crear_arco_autopista(G, posicion(*G, v1), posicion(*G, v2), d);
}

void nuevo_arco_carretera(grafo *G) {
    tipovertice v1, v2;
    float d;
    v1 = (tipovertice)malloc(MAXNOMBRE*sizeof(char));
    v2 = (tipovertice)malloc(MAXNOMBRE*sizeof(char));
    //Insertamos una nueva relación pidiendo los datos al usuario controlando que existan los vértices
    printf("Nueva relacion vertice1-->vertice2\n");
    //Vértice origen del arco
    printf("Introduce vertice origen: ");
    scanf(" %s", v1);
    if (!existe_vertice(*G, v1)) {
        printf("El vertice %s no existe en el grafo\n", v1);
        return;
    }
    //Vértice destino del arco
    printf("Introduce vertice destino: ");
    scanf(" %s", v2);
    if (!existe_vertice(*G, v2)) {
        printf("El vertice %s no existe en el grafo\n", v2);
        return;
    }
    //Distancia
    printf("Introduce la distancia: ");
    scanf("%f", &d);
    //Creación del arco
    if (!son_adyacentes_carretera(*G, posicion(*G, v1), posicion(*G, v2)))
        crear_arco_carretera(G, posicion(*G, v1), posicion(*G, v2), d);
}

void eliminar_arco_autopista(grafo *G) {
    tipovertice v1, v2;
    float d;
    v1 = (tipovertice)malloc(MAXNOMBRE*sizeof(char));
    v2 = (tipovertice)malloc(MAXNOMBRE*sizeof(char));
    //Eliminamos una relación pidiendo los datos al usuario controlando que existan los vértices
    printf("Eliminar relacion vertice1-->vertice2\n");
    //Vértice origen del arco
    printf("Introduce vertice origen: ");
    scanf(" %s", v1);
    if (!existe_vertice(*G, v1)) {
        printf("El vertice %s no existe en el grafo\n", v1);
        return;
    }
    //Vértice destino del arco
    printf("Introduce vertice destino: ");
    scanf(" %s", v2);
    if (!existe_vertice(*G, v2)) {
        printf("El vertice %s no existe en el grafo\n", v2);
        return;
    }
    //Distancia
    printf("Introduce la distancia: ");
    scanf("%f", &d);
    //Eliminación del arco
    if (son_adyacentes_autopista(*G, posicion(*G, v1), posicion(*G, v2)))
        borrar_arco_autopista(G, posicion(*G, v1), posicion(*G, v2));
}

void eliminar_arco_carretera(grafo *G) {
    tipovertice v1, v2;
    float d;
    v1 = (tipovertice)malloc(MAXNOMBRE*sizeof(char));
    v2 = (tipovertice)malloc(MAXNOMBRE*sizeof(char));
    //Eliminamos una relación pidiendo los datos al usuario controlando que existan los vértices
    printf("Eliminar relacion vertice1-->vertice2\n");
    //Vértice origen del arco
    printf("Introduce vertice origen: ");
    scanf(" %s", v1);
    if (!existe_vertice(*G, v1)) {
        printf("El vertice %s no existe en el grafo\n", v1);
        return;
    }
    //Vértice destino del arco
    printf("Introduce vertice destino: ");
    scanf(" %s", v2);
    if (!existe_vertice(*G, v2)) {
        printf("El vertice %s no existe en el grafo\n", v2);
        return;
    }
    //Distancia
    printf("Introduce la distancia: ");
    scanf("%f", &d);
    //Eliminación del arco
    if (son_adyacentes_carretera(*G, posicion(*G, v1), posicion(*G, v2)))
        borrar_arco_autopista(G, posicion(*G, v1), posicion(*G, v2));
}

//Función que imprime el grafo utilizando num_vertices para saber cuántos vértices tiene
//y array_vertices para recuperar el vector de vértices y recorrerlo

void imprimir_grafo(grafo G) {
    tipovertice *VECTOR; //Para almacenar el vector de vértices del grafo
    int N; //número de vértices del grafo
    
    VECTOR = (tipovertice*)malloc(MAXVERTICES*MAXNOMBRE*sizeof(char));

    //Para recorrerla, simplemente vamos a recorrer la matriz de adyacencia
    N = num_vertices(G);
    VECTOR = array_vertices(G);

    int i, j;
    printf("El grafo actual es:\n");
    for (i = 0; i < N; i++) {
        //Imprimo el vértice
        printf("Vertice(%d): %s\n", i, VECTOR[i]);
        //Chequeo sus arcos
        for (j = 0; j < N; j++)
            if (son_adyacentes_autopista(G, i, j))
                printf("\t==> %s (%f km)\n", VECTOR[j], son_adyacentes_autopista(G, i, j));
        for (j = 0; j < N; j++)
            if (son_adyacentes_carretera(G, i, j))
                printf("\t--> %s (%f km)\n", VECTOR[j], son_adyacentes_carretera(G, i, j));
    }
}

void inicializar_grafo_archivo(grafo* G){
    FILE* archivo;
    tipovertice v1, v2;
    float d;
    char a, s;
    char linea[MAXLIN];
    int i, j;
    
    for(i = 0; i < MAXVERTICES; i++){
        for(j = 0; j < MAXVERTICES; j++){
            crear_arco_autopista(G, i, j, 0.);
            crear_arco_carretera(G, i, j, 0.);
        }
    }
    
    if((archivo = fopen("datos.txt", "r")) == NULL){ //Se abre el archivo
            fprintf(stderr, "\nNo se pudo abrir el archivo.\n");
    }
    else{
        while(strcmp(linea, "fin")){
            fscanf(archivo, "%s", linea);
            if(!strcmp(linea, "fin")){
                break;
            }
            v1 = (tipovertice)malloc(MAXNOMBRE*sizeof(char));
            _strip_line(linea);
            strcpy(v1, linea);
            insertar_vertice(G, v1);
            v1 = NULL;
        }
        fgetc(archivo);
        
        v1 = (tipovertice)malloc(MAXNOMBRE*sizeof(char));
        v2 = (tipovertice)malloc(MAXNOMBRE*sizeof(char));        
        while(fscanf(archivo, "%[^-^=]%c%[^;];%f\n", v1, &a, v2, &d) != EOF){
            if(a == '='){
                crear_arco_autopista(G, posicion(*G, v1), posicion(*G, v2), d);
            }
            else{
                crear_arco_carretera(G, posicion(*G, v1), posicion(*G, v2), d);
            }
            v2 = NULL;
            v1 = NULL;
            v1 = (tipovertice)malloc(MAXNOMBRE*sizeof(char));
            v2 = (tipovertice)malloc(MAXNOMBRE*sizeof(char)); 
        }
        free(v1);
        free(v2);
        fclose(archivo);
    }
}

void guardar_grafo_archivo(grafo G){
    FILE* archivo;
    tipovertice* vertices = array_vertices(G);
    int i, j;
    
    if((archivo = fopen("datos.txt", "w")) == NULL){ //Se abre el archivo
            fprintf(stderr, "\nNo se pudo abrir el archivo.\n");
    }
    else{
        for(i = 0; i < num_vertices(G); i++){
            fprintf(archivo, "%s\n", vertices[i]);
        }
        fprintf(archivo, "fin\n");
        for(i = 0; i < num_vertices(G); i++){
            for(j = num_vertices(G); j > i; j--){
                if(son_adyacentes_autopista(G, i, j) != 0.){
                    fprintf(archivo, "%s=%s;%f\n", vertices[i], vertices[j], son_adyacentes_autopista(G, i, j));
                }
                if(son_adyacentes_carretera(G, i, j) != 0.){
                    fprintf(archivo, "%s-%s;%f\n", vertices[i], vertices[j], son_adyacentes_carretera(G, i, j));
                }
            }
        }
        fclose(archivo);
    }
}

void _imprimir_camino(grafo G, tipofw P[][MAXVERTICES], tipovertice origen, tipovertice destino){
    tipovertice* vertices = array_vertices(G);
    if(strcmp(origen, destino)){
        _imprimir_camino(G, P, origen, vertices[P[posicion(G, origen)][posicion(G, destino)].vprevio]);
    }
    if(P[posicion(G, vertices[P[posicion(G, origen)][posicion(G, destino)].vprevio])][posicion(G, destino)].tipovia != '?'){
        printf("%c ", P[posicion(G, origen)][posicion(G, destino)].tipovia);
    }
    printf("%s ", destino);
}

void FloydWarshall(grafo G, char modo){
    float D[MAXVERTICES][MAXVERTICES], modaut, modcarr;
    int i, j, k;
    tipofw P[MAXVERTICES][MAXVERTICES];
    tipovertice origen, destino;
    
    origen = (tipovertice)malloc(MAXNOMBRE*sizeof(char));
    destino = (tipovertice)malloc(MAXNOMBRE*sizeof(char));
    
    printf("Origen: ");
    scanf(" %s", origen);
    printf("Destino: ");
    scanf(" %s", destino);
        
    switch(modo){
        case 'd' : modaut = 1.; modcarr = 1.; break;
        case 'v' : modaut = 1./120.; modcarr = 1./70.; break;
        case 'c' : modaut = 0.07; modcarr = 0.01; break;
    }
    
    for(i = 0; i < MAXVERTICES; i++){
        for(j = 0; j < MAXVERTICES; j++){
            if((son_adyacentes_autopista(G, i, j)*modaut != 0.) && (son_adyacentes_carretera(G, i, j)*modcarr != 0.) && i != j){
                if(son_adyacentes_autopista(G, i, j)*modaut < son_adyacentes_carretera(G, i, j)*modcarr){
                    D[i][j] = son_adyacentes_autopista(G, i, j)*modaut;
                }
                else{
                    D[i][j] = son_adyacentes_carretera(G, i, j)*modcarr;
                }
            }
            else if(i == j){
                D[i][j] = 0.;
            }
            else{
                D[i][j] = INFINITY;
            }
        }
    }
    
    for(i = 0; i < MAXVERTICES; i++){
        for(j = 0; j < MAXVERTICES; j++){
            if((son_adyacentes_autopista(G, i, j) != 0.)*modaut && (son_adyacentes_carretera(G, i, j) != 0.)*modcarr && i != j){
                if(son_adyacentes_autopista(G, i, j)*modaut < son_adyacentes_carretera(G, i, j)*modcarr){
                    P[i][j].vprevio = i;
                    P[i][j].tipovia = '=';
                }
                else{
                    P[i][j].vprevio = i;
                    P[i][j].tipovia = '-';
                }
            }
            else{
                P[i][j].vprevio = 0;
                P[i][j].tipovia = '?';
            }
        }
    }
    
    for(k = 0; k < MAXVERTICES; k++){
        for(i = 0; i < MAXVERTICES; i++){
            for(j = 0; j < MAXVERTICES; j++){
                if(D[i][j] > (D[i][k] + D[k][j])){
                    D[i][j] = D[i][k] + D[k][j];
                    P[i][j].vprevio = P[k][j].vprevio;
                    P[i][j].tipovia = P[k][j].tipovia;
                }
            }
        }
    }
    
    switch(modo){
        case 'd' : printf("Distancia total de la ruta mas corta: "); break;
        case 'v' : printf("Tiempo total de la ruta mas rapida: "); break;
        case 'c' : printf("Coste total de la ruta mas economica: "); break;
    }
    printf("%f\n", D[posicion(G, origen)][posicion(G, destino)]);
    
    _imprimir_camino(G, P, origen, destino);
    
    printf("\n");
}

void Prim(grafo G){
    tipovertice* vertices = array_vertices(G);
    int i, j, numArcos = 0, vx, vy, selected[num_vertices(G)];
    float minimo, distanciaTotal = 0;
    char via = '?';
    
    for(i = 0; i < num_vertices(G); i++){
        selected[i] = 0;
    }
    
    selected[0] = 1; 
    
    while(numArcos < num_vertices(G) - 1){
        minimo = INFINITY;
        vx = 0;
        vy = 0;
        
        for(i = 0; i < num_vertices(G); i++){
            if(selected[i] == 1){
                for(j = 0; j < num_vertices(G); j++){
                    if(selected[j] != 1 && son_adyacentes_autopista(G, i, j) != 0.){
                        if(minimo > son_adyacentes_autopista(G, i, j)/120.){
                            minimo = son_adyacentes_autopista(G, i, j)/120.;
                            vx = i;
                            vy = j;
                            via = '=';
                        }
                    }
                    if(selected[j] != 1 && son_adyacentes_carretera(G, i, j) != 0.){
                        if(minimo > son_adyacentes_carretera(G, i, j)/70.){
                            minimo = son_adyacentes_carretera(G, i, j)/70.;
                            vx = i;
                            vy = j;
                            via = '-';
                        }
                    }
                }
            }
        }
        selected[vy] = 1;
        numArcos++;
        printf("%10s %c%c %-10s : %f\n", vertices[vx], via, via, vertices[vy], minimo);
        if(via == '='){
            distanciaTotal += son_adyacentes_autopista(G, vx, vy)/120.;
        }
        if(via == '-'){
            distanciaTotal += son_adyacentes_carretera(G, vx, vy)/70.;
        }
    }
    printf("Tiempo total del arbol de costo minimo: %f\n\n", distanciaTotal);
}
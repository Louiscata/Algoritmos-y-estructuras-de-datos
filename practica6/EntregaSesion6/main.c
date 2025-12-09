/* 
 * File:   main.c
 * Author: Luis Barba Cepedello
 *
 * Created on 22 de noviembre de 2022, 9:27
 */

#include <stdio.h>
#include <stdlib.h>

#include "lista.h"

#ifndef N
#define N 6
#endif

/*
int B[N][N] = {{4, 9, 1},
               {7, 2, 3},
               {6, 3, 5}};
*/

/*
int B[N][N] = {{11, 17, 8},
               {9, 7, 6},
               {13, 15, 16}};
*/


int B[N][N]={
    {11,17,8,16,20,14},
    {9,7,6,12,15,18},
    {13,15,16,12,16,18},
    {21,24,28,17,26,20},
    {10,14,12,11,15,13},
    {12,20,19,13,22,17}
};


//Auxiliares
void _inicializarArray(int array[], int tamanho, int valor);
void _copiarArray(int array1[], int array2[], int tamanho);
int _maxMatiz();
int _argMax(NODO x, int i);

//Backtracking
void Backtracking(int modo);
void Generar(int nivel, int s[], int* bact, int modo, int usadas[], int pasos[]);
int SolucionBacktracking(int nivel, int s[], int modo, int usadas[], int pasos[]);
int Criterio(int nivel, int s[], int modo, int usadas[], int pasos[]);
int MasHermanos(int nivel, int s[], int pasos[]);
void Retroceder(int* nivel, int s[], int* bact, int modo, int usadas[], int pasos[]);

//Ramificacion y Poda
void RyPTrivial();
void RyPPrecisa();
//int Usada(NODO x, int t);
void CI_trivial(NODO *x);
void CS_trivial(NODO *x);
void CI_precisa(NODO *x);
void CS_precisa(NODO *x);
void BE(NODO *x);
int SolucionRyP(NODO x);
NODO Seleccionar(TLISTA LNV, TPOSICION *pos);
int _AsignacionVoraz(NODO x);
int _MaximosTareas(NODO x);
NODO _SolAsignacionVoraz(NODO x, int* nodosExplorados);

int main(int argc, char** argv) {
    char opcion;
    int modo;
    float valor;
    
    do{
        printf("\n\n-------------- MENU --------------"
           "\na. Backtracking sin usadas[]"
           "\nb. Backtracking con usadas[]"
           "\nc. RyP con estimaciones triviales"
           "\nd. RyP con estimaciones precisas"
           "\nOpcion: ");
    
        scanf("%c", &opcion);

        printf("----------------------------------");
        
        modo = 1;
        
        switch (opcion) {
            case 'a':
                modo = 0;
            case 'b':
                Backtracking(modo);
                return (EXIT_SUCCESS);
            case 'c':
                RyPTrivial();
                return (EXIT_SUCCESS);
            case 'd':
                RyPPrecisa();
                return (EXIT_SUCCESS);
            default:
                printf("\nOpcion incorrecta. Introduzcala de nuevo: ");
                scanf("%c", &opcion);
        }
    }while(1);
        
    return (EXIT_SUCCESS);
}

///////////////////////////////////////
//AUXILIARES
///////////////////////////////////////
void _inicializarArray(int array[], int tamanho, int valor){
    int i;
    
    for(i = 0; i < tamanho; i++){
        array[i] = valor;
    }
}

void _copiarArray(int array1[], int array2[], int tamanho){
    int i;
    
    for(i = 0; i < tamanho; i++){
        array1[i] = array2[i];
    }
}

int _maxMatriz(){
    int i, j, max = B[0][0];
    
    for(i = 0; i < N; i++){
        for(j = 0; j < N; j++){
            if(B[i][j] > max){
                max = B[i][j];
            }
        }
    }
    
    return max;
}

int _argMax(NODO x, int i){
    int k, j, valorMax = 0;
    
    for(j = 0; j < N; j++){
        if(!x.usadas[j] && B[i][j] > valorMax){
            valorMax = B[i][j];
            k = j;
        }
    }
    
    return k;
}

///////////////////////////////////////
//BACKTRACKING
///////////////////////////////////////

void Backtracking(int modo){
    int nivel = 0, bact = 0, voa = -1;
    int soa[N]; _inicializarArray(soa, N, -1);
    int usadas[N]; _inicializarArray(usadas, N, 0);
    int pasos[5]; _inicializarArray(pasos, 5, 0); // pasos de cada funcion, en el orden del documento
    int numNodos = 1; 
    int i, s[N];;
    float valor = 0;
    
    for(i = 0; i < N; i++){
        s[i] = -1;
    }
    
    do{
        Generar(nivel, s, &bact, modo, usadas, pasos);
        
        if(SolucionBacktracking(nivel, s, modo, usadas, pasos) && bact > voa){
            voa = bact;
            for(i = 0; i < N; i++){
                soa[i] = s[i];
            }
        }
        
        if(Criterio(nivel, s, modo, usadas, pasos)){
            if(nivel < N - 1){
                nivel++;
            }
            numNodos++;
        }
        
        while(!MasHermanos(nivel, s, pasos) && nivel >= 0){
            Retroceder(&nivel, s, &bact, modo, usadas, pasos);
        }
    }while(nivel != -1);
    
    for(i = 0; i < N; i++){
        s[i] = soa[i];
    }
    
    printf("\nPasos Criterio: %d"
           "\nPasos Generar: %d"
           "\nPasos Solucion: %d"
           "\nPasos MasHermanos: %d"
           "\nPasos Retroceder: %d"
           "\nNumero de nodos: %d"
           , pasos[0], pasos[1], pasos[2], pasos[3], pasos[4], numNodos);
    
    printf("\n\nSolucion: ");

    for(int i = 0; i < N; i++){
        printf("%d ", s[i]);
        valor += B[i][s[i]];
    }

    printf("\nValor solucion: %f", valor);
}

void Generar(int nivel, int s[N], int* bact, int modo, int usadas[N], int pasos[5]){
    switch(modo){
        case 0:
            s[nivel]++;
            if(s[nivel] == 0){
                *bact += B[nivel][s[nivel]];
            }
            else{
                *bact += B[nivel][s[nivel]] - B[nivel][s[nivel] - 1];
            }
            pasos[1]++;
            break;
        case 1:
            if(s[nivel] != -1)
                usadas[s[nivel]]--;
            s[nivel]++;
            usadas[s[nivel]]++;
            if(s[nivel] == 0){
                *bact += B[nivel][s[nivel]];
            }
            else{
                *bact += B[nivel][s[nivel]] - B[nivel][s[nivel] - 1];
            }
            pasos[1]++;
            break;            
    }
}

int SolucionBacktracking(int nivel, int s[N], int modo, int usadas[N], int pasos[5]){
    int pasosAntesCriterio = pasos[0];
    
    pasos[2]++;
    
    return nivel == N-1 && Criterio(nivel, s, modo, usadas, pasos);
}

int Criterio(int nivel, int s[N], int modo, int usadas[N], int pasos[5]){
    switch(modo){
        case 0:
            int i;

            for(i = 0; i < nivel; i++){
                pasos[0]++;
                if(s[nivel] == s[i]){
                    return 0;
                }
            }
            return 1;
        case 1:
            pasos[0]++;
            return usadas[s[nivel]] == 1;
    }
}

int MasHermanos(int nivel, int s[N], int pasos[5]){
    pasos[3]++;
    return (s[nivel] < N - 1);
}

void Retroceder(int* nivel, int s[N], int* bact, int modo, int usadas[N], int pasos[5]){
    pasos[4]++;
    *bact -= B[*nivel][s[*nivel]];
    if(modo == 1)
        usadas[s[*nivel]]--;
    s[*nivel] = -1;
    *nivel -= 1;
}

///////////////////////////////////////
//RAMIFICACION Y PODA
///////////////////////////////////////

void RyPTrivial(){
    TLISTA LNV;
    TPOSICION pos;
    NODO raiz, x, y, s;
    float C = 0, valor = 0;
    int i = 0, nodosExplorados = 1;
    
    raiz.bact = 0;
    raiz.nivel = -1;
    raiz.tupla[N]; _inicializarArray(raiz.tupla, N, -1);
    raiz.usadas[N]; _inicializarArray(raiz.usadas, N, 0);
    CI_trivial(&raiz);
    CS_trivial(&raiz);
    BE(&raiz);

    C = raiz.CI;
    crearLista(&LNV);
    insertarElementoLista(&LNV, primeroLista(LNV), raiz);
    pos = primeroLista(LNV);
    
    while(!esListaVacia(LNV)){
        x = Seleccionar(LNV, &pos);
        suprimirElementoLista(&LNV, pos);
        if(x.CS > C){
            for(i = 0; i < N; i++){
                y.nivel = x.nivel + 1;
                _copiarArray(y.tupla, x.tupla, N);
                _copiarArray(y.usadas, x.usadas, N);
                if(!x.usadas[i]){
                    nodosExplorados++;
                    y.tupla[y.nivel] = i;
                    y.usadas[i] = 1;
                    y.bact = x.bact + B[y.nivel][i];
                    CI_trivial(&y);
                    CS_trivial(&y);
                    BE(&y);
                    if(SolucionRyP(y) && y.bact > s.bact){
                        s = y;
                        if(y.bact > C){
                            C = y.bact;
                        }
                    }
                    else if(!SolucionRyP(y) && y.CS > C){
                        insertarElementoLista(&LNV, primeroLista(LNV), y);
                        if(y.CI > C){
                            C = y.CI;
                        }
                    }
                }
            }
        }
    }
    
    printf("\nNodos explorados: %d", nodosExplorados);
    printf("\n\nSolucion: ");

    for(int i = 0; i < N; i++){
        printf("%d ", s.tupla[i]);
        valor += B[i][s.tupla[i]];
    }

    printf("\nValor solucion: %f", valor);
    
    destruirLista(&LNV);
}

void RyPPrecisa(){
    TLISTA LNV;
    TPOSICION pos;
    NODO raiz, x, y, s;
    float C = 0, valor = 0;
    int i, nodosExplorados = 1;
    
    raiz.bact = 0;
    raiz.nivel = -1;
    raiz.tupla[N]; _inicializarArray(raiz.tupla, N, -1);
    raiz.usadas[N]; _inicializarArray(raiz.usadas, N, 0);
    CI_precisa(&raiz);
    CS_precisa(&raiz);
    BE(&raiz);

    C = raiz.CI;
    crearLista(&LNV);
    insertarElementoLista(&LNV, primeroLista(LNV), raiz);
    pos = primeroLista(LNV);
    
    while(!esListaVacia(LNV)){
        x = Seleccionar(LNV, &pos);
        suprimirElementoLista(&LNV, pos);
        if(x.CS > C){
            for(i = 0; i < N; i++){
                y.nivel = x.nivel + 1;
                _copiarArray(y.tupla, x.tupla, N);
                _copiarArray(y.usadas, x.usadas, N);
                if(!x.usadas[i]){
                    nodosExplorados++;
                    y.tupla[y.nivel] = i;
                    y.usadas[i] = 1;
                    y.bact = x.bact + B[y.nivel][i];
                    CI_precisa(&y);
                    CS_precisa(&y);
                    BE(&y);
                    if(!SolucionRyP(y) && y.CS >= C && y.CS == y.CI){
                        nodosExplorados++;
                        s = _SolAsignacionVoraz(y, &nodosExplorados);
                        if(s.bact > C){
                            C = s.bact;
                        }
                        break;
                    }
                    if(SolucionRyP(y) && y.bact > s.bact){
                        s = y;
                        if(y.bact > C){
                            C = y.bact;
                        }
                    }
                    else if(!SolucionRyP(y) && y.CS > C){
                        insertarElementoLista(&LNV, primeroLista(LNV), y);
                        if(y.CI > C){
                            C = y.CI;
                        }
                    }
                }
            }
        }
        else if(x.CS == C && x.CS == x.CI){
            s = _SolAsignacionVoraz(x, &nodosExplorados);
            break;
        }
    }
    
    printf("\nNodos explorados: %d", nodosExplorados);
    printf("\n\nSolucion: ");

    for(int i = 0; i < N; i++){
        printf("%d ", s.tupla[i]);
        valor += B[i][s.tupla[i]];
    }

    printf("\nValor solucion: %f", valor);
    
    destruirLista(&LNV);
}

void BE(NODO *x){
    x->BE = (x->CI + x->CS)/2;
}

void CI_trivial(NODO *x){
    x->CI = x->bact;
}

void CS_trivial(NODO *x){
    x->CS = x->bact + (N - 1 - x->nivel)*_maxMatriz();
}

void CI_precisa(NODO *x){
    x->CI = x->bact + _AsignacionVoraz(*x);
}

void CS_precisa(NODO *x){
    x->CS = x->bact + _MaximosTareas(*x);
}

int SolucionRyP(NODO x){
    return x.nivel == N - 1;
}

NODO Seleccionar(TLISTA LNV, TPOSICION *pos){
    int i;
    float max = 0;
    *pos = primeroLista(LNV);
    NODO x;
    
    for(i = 0; i < longitudLista(LNV); i++){
        recuperarElementoLista(LNV, *pos, &x);
        if(x.BE > max){
            max = x.BE;
        }
        *pos = siguienteLista(LNV, *pos);
    }
    
    *pos = primeroLista(LNV);
    for(i = 0; i < longitudLista(LNV); i++){
        recuperarElementoLista(LNV, *pos, &x);
        if(x.BE == max){
            break;
        }
        *pos = siguienteLista(LNV, *pos);
    }
    
    return x;
}

int _AsignacionVoraz(NODO x){
    int i, k, bacum = 0;
    
    for(i = x.nivel + 1; i < N; i++){
        k = _argMax(x, i);
        x.usadas[k] = 1;
        bacum += B[i][k];
    }
    
    return bacum;
}

int _MaximosTareas(NODO x){
    int i, k, bacum = 0;
    
    for(i = x.nivel + 1; i < N; i++){
        k = _argMax(x, i);
        bacum += B[i][k];
    }
    
    return bacum;
}

NODO _SolAsignacionVoraz(NODO x, int* nodosExplorados){
    int Bmax, tmax, i, j;
    
    for(i = x.nivel + 1; i < N; i++){
        Bmax = -1;
        (*nodosExplorados)++;
        for(j = 0; j < N; j++){
            if(!x.usadas[j] && B[i][j] > Bmax){
                Bmax = B[i][j];
                tmax = j;
            }
        }
        
        x.tupla[i] = tmax;
        x.usadas[tmax] = 1;
        x.bact += Bmax;
    }
    
    x.nivel = N - 1;
    
    return x;
}
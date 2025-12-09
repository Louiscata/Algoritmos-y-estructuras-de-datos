#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "abin.h"
#include "pilaOperadores.h"
#include "pilaOperandos.h"

//Devuelve la prioridad del operador dentro de la pila.
//Prioridad('(')=0
int prioridadDentro(char op) {
    int prior;
    switch (op) {
        case '^': prior = 3;
            break;
        case '*': case '/': prior = 2;
            break;
        case '+': case '-': prior = 1;
            break;
        case '(': prior = 0; //nunca va a entrar en la pila, provoca vaciado
            break;
    }
    return prior;
}

//Devuelve la prioridad del operador fuera de la pila.
//Prioridad('(')=4
int prioridadFuera(char op) {
    int prior;
    switch (op) {
        case '^': prior = 3;
            break;
        case '*': case '/': prior = 2;
            break;
        case '+': case '-': prior = 1;
            break;
        case '(': prior = 4; //para que SIEMPRE entre en la pila
            break;
    }
    return prior;
}

//Devuelve 1 si c es un operador: +, -, /, *, ^, ()
unsigned esOperador(char c) {
    unsigned ope;
    switch (c) {
        case '^': case '*': case '/': case '+': case '-': case '(':
            ope = 1;
            break;
        default:
            ope = 0;
    }
    return ope;
}

//Devuelve 1 si c es un operando: mayúsculas y minúsculas
//completar para caracteres 0 a 9
unsigned esOperando(char c) {
    if ((c >= 65 && c <= 90) || (c >= 97 && c <= 122) || (c >= 48 && c <= 57))
        return 1;
    else
        return 0;
}

/* Esta funcion realiza el siguiente proceso: en extrae el tope de los operandos y los dos topes consecutivos de los
 * operadores, y pone los dos ultimos como subarboles del operador extraido, para luego insertar
 * este nuevo arbol en la pila de operandos
 */
void modularidad_auxiliar(pilaOperadores* Poperadores, pilaOperandos* Poperandos, abin* aux){
    int caux;
    
    caux = topeOperadores(*Poperadores);
    popOperadores(Poperadores);
    crear(aux);
    insizq(aux, caux);
    insArbolder(aux, topeOperandos(*Poperandos));
    popOperandos(Poperandos);
    insArbolizq(aux, topeOperandos(*Poperandos));
    popOperandos(Poperandos);
    pushOperandos(Poperandos, *aux);
}


//Recibe una cadena de caracteres y devuelve el arbol de expresion
//DEBES ESCRIBIR ESTA FUNCIÓN
abin arbolExpresion(char *expr_infija) {
    //Definimos todas las variables necesarias
    pilaOperadores Poperadores;
    pilaOperandos Poperandos;
    abin A, aux;
    char c, caux;
    int i, max = strlen(expr_infija);
    
    //Creamos las pilas y el arbol
    crearPilaOperadores(&Poperadores);
    crearPilaOperandos(&Poperandos);
    crear(&A);
    
    //Este bucle se repetira mientras no se llegue al final de la cadena de caracteres
    for(i = 0; i < max; i++){
        c = expr_infija[i];
        
        //Si el caraceter leido es un operando se anhade a la pila de operandos
        if(esOperando(c)){
            crear(&aux);
            insizq(&aux, c);
            pushOperandos(&Poperandos, aux);
        }
        // Si el caraceter leido es un operador
        else if(esOperador(c)){
            /* Mientras el caracter leido tenga prioridad <= al tope, se va vaciando la pila de operadores
             * hasta que se llegue a un tope con prioridad > que el leido, o hasta que se vacie la pila de operadores.
             */
            while(!esVaciaPilaOperadores(Poperadores) && (prioridadFuera(c) <= prioridadDentro(topeOperadores(Poperadores)))){
                modularidad_auxiliar(&Poperadores, &Poperandos, &aux);
            }
            // Al acabar el proceso, se anhade el operador leido
            pushOperadores(&Poperadores, c);
        }
        // Si el caracter leido es un parentesis derecho, se vacia la pila de operadores hasta llegar a '('
        else if(c = ')'){
            // Mismo bucle while() que el anterior
            while(topeOperadores(Poperadores) != '('){
                modularidad_auxiliar(&Poperadores, &Poperandos, &aux);
            }
            /* Al acabar el proceso, se elimina el tope de los operadores, pues es el parentesis izquierdo que va
             * con el derecho leido.
             */
            popOperadores(&Poperadores);
        }
    } 
    //Cuando ha terminado de leer la cadena, se vacia la pila de operadores. De nuevo, mismo bucle while()
    while(!esVaciaPilaOperadores(Poperadores)){
        modularidad_auxiliar(&Poperadores, &Poperandos, &aux);
    }
    
    // Por ultimo, se libera la memoria de las estructuras auxiliares (las pilas) y se devuelve el arbol
    destruirPilaOperadores(&Poperadores);
    A = topeOperandos(Poperandos);
    destruirPilaOperandos(&Poperandos);
    
    return(A);
}


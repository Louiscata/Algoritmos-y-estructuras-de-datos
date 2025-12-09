#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "vacunodromo.h"
#include "lista.h"
#include "abb.h"
#include "cola.h"
#ifndef MAX
#define MAX 50
#endif
#ifndef MAXLIN
#define MAXLIN 100
#endif

//Funciones auxiliares
void _strip_line(char* str);
void _cola_vacunacion(TABB A, TVACUNODROMO* vacunodromo);
void _imprimir_inorden(TABB A);
void _imprimir_paciente(TIPOELEMENTOABB paciente);
void _guardar_paciente(FILE* fpac, TIPOELEMENTOABB E);
void _actualizar_archivo_preorden(TABB A, FILE* fpac);
//Funciones publicas
void crearPaciente(TABB* A);
void eliminarPaciente(TABB* A);
void imprimirAbb(TABB A);
void crearVacunodromo(TABB A, TVACUNODROMO* vacunodromo);
void destruirVacunodromo(TVACUNODROMO* vacunodromo);
void vacunarPaciente(TVACUNODROMO* vacunodromo, TABB* A);
void actualizarArchivo(TABB* A, char* fnombre, int argc, char** argv);
void cargarArchivo(TABB* A, int argc, char** args);

//FUNCIONES AUXILIARES

//Quita el retorno de carro y el salto de linea al final de un string
void _strip_line(char* str){
    str[strcspn(str, "\r\n")] = 0;
}

//Auxiliar de crearVacunodromo, guarda los datos del abb de la base de datos en la cola del vacunodromo por inorden
void _cola_vacunacion(TABB A, TVACUNODROMO* vacunodromo){
    TIPOELEMENTOABB paciente;
    TIPOELEMENTOLISTA vacuna;
    TPOSICION P;

    if(!esAbbVacio(A)){
        _cola_vacunacion(izqAbb(A), vacunodromo); //Funcion recursiva con inorden
        leerElementoAbb(A, &paciente); //Se recupera el paciente de la raiz
        P = primeroLista(paciente.ListaVacunas);
        do{ //Si la vacuna esta en la lista se anhade el paciente a la cola, si no no
            recuperarElementoLista(paciente.ListaVacunas, P, &vacuna);
            if(!strcmp(vacuna.nomVac, (*vacunodromo)->nombreVacunodromo)){
                anadirElementoCola(&((*vacunodromo)->pacientes), paciente);
                break;
            }
            P = siguienteLista(paciente.ListaVacunas, P);
        }while(P != finLista(paciente.ListaVacunas));

        _cola_vacunacion(derAbb(A), vacunodromo); //Funcion recursiva con inorden
    }
    (*vacunodromo)->npacientes;
}

//Funcion auxiliar de imprimirAbb. Imprime los datos del arbol por inorden
void _imprimir_inorden(TABB A){
    TIPOELEMENTOABB E;
    if(!esAbbVacio(A)){
        _imprimir_inorden(izqAbb(A));
        leerElementoAbb(A, &E);
        _imprimir_paciente(E);
        _imprimir_inorden(derAbb(A));
    }	
}

//Funcion auxiliar de _imprimir_inorden. Imprime los datos de un paciente
void _imprimir_paciente(TIPOELEMENTOABB paciente){
    int i, lon;
    TPOSICION pos;
    TIPOELEMENTOLISTA vacaux;

    pos = primeroLista(paciente.ListaVacunas);
    lon = longitudLista(paciente.ListaVacunas);

    printf("\nNombre del paciente: %s", paciente.ApNombre); //Se imprime el nombre
        
    printf("\nCartilla de vacunacion: ");
    for(i=0;i<lon;i++){ //Se imprimen las vacunas
        recuperarElementoLista(paciente.ListaVacunas, pos, &vacaux);
        printf("\n    Vacuna: %s", vacaux.nomVac);
        printf("\n        Dosis administradas: %d", vacaux.dAdm);
        printf("\n        Dosis totales: %d", vacaux.dMax);
        pos = siguienteLista(paciente.ListaVacunas, pos);
    }
    return;
}

//Funcion auxiliar de _actualizar_archivo_preorden. Guarda los datos de un paciente en el archivo por preorden
void _guardar_paciente(FILE* fpac, TIPOELEMENTOABB E){
    int i;
    TPOSICION P = primeroLista(E.ListaVacunas);
    TIPOELEMENTOLISTA vacuna;
    
    fprintf(fpac, "%s|", E.ApNombre); //Guarda el nombre y el separador
    
    for(i = 0; i < longitudLista(E.ListaVacunas); i++){ //Guarda los datos de cada vacuna
        recuperarElementoLista(E.ListaVacunas, P, &vacuna);
        fprintf(fpac, "%s;", vacuna.nomVac);
        fprintf(fpac, "%d;", vacuna.dAdm);
        fprintf(fpac, "%d;", vacuna.dMax);
        P = siguienteLista(E.ListaVacunas, P);
    }
    fprintf(fpac, "\n"); //Nueva linea
}

//Funcion auxiliar de actualizarArchivo. Recorre el abb de la base de datos por preorden y guarda los datos de cada paciente en el archivo
void _actualizar_archivo_preorden(TABB A, FILE* fpac){
	TIPOELEMENTOABB E;
	if(!esAbbVacio(A)){
            leerElementoAbb(A, &E);
            _guardar_paciente(fpac, E);
            _actualizar_archivo_preorden(izqAbb(A), fpac);	
            _actualizar_archivo_preorden(derAbb(A), fpac);
	}	
}

//FUNCIONES PUBLICAS

void crearPaciente(TABB* A){
    int i, repe, vt;
    char nombre[MAX];
    TPOSICION posicion, posaux;
    TIPOELEMENTOLISTA vacuna, vacheck;
    TIPOELEMENTOABB paciente;
        
    crearLista(&paciente.ListaVacunas);
        
    printf("\nIntroduzca el nombre del paciente: ");
    scanf("%s", paciente.ApNombre);

    vt = 0; //Variable que controla el total de vacunas
    posicion = primeroLista(paciente.ListaVacunas);
    printf("\nAhora debe introducir las vacunas. Cuando desee finalizar, introduzca <<fin>> en el nombre de la vacuna.\n");
    while(1){ //Bucle para guardar las vacunas. No para hasta que se introduzca "fin"
        printf("    Nombre de la vacuna: ");
        scanf("%s", vacuna.nomVac);

        do{ //Si el nombre esta en blanco
            if(strcmp(vacuna.nomVac, "") == 0){
                printf("\n    No se pueden introducir nombres en blanco, Pruebe de nuevo: ");
                scanf("%s", vacuna.nomVac);
            } 
        }while(strcmp(vacuna.nomVac, "") == 0);

        do{ //Si se introduce "fin" de primera
            if(strcmp(vacuna.nomVac, "fin") == 0 && vt == 0){
                printf("\n    Debe introducir al menos una vacuna. Introduzca el nombre de nuevo: ");
                scanf("%s", vacuna.nomVac);
            }
        }while(strcmp(vacuna.nomVac, "fin") == 0 && vt == 0);

        //Si se introduce "fin"
        if(strcmp(vacuna.nomVac, "fin") == 0 && vt != 0){
            printf("\n");
            break;
        }

        //Se comprueba si se repite la vacuna
        repe = 0;
        posaux = primeroLista(paciente.ListaVacunas);
        for(i=0;i<vt;i++){
            recuperarElementoLista(paciente.ListaVacunas, posaux, &vacheck);
            if(strcmp(vacuna.nomVac, vacheck.nomVac) == 0){
                printf("    Esta vacuna esta repetida. El numero de dosis que se introduzca se sumara al almacenado.\n");
                repe++;
                break;
            }
            posaux = siguienteLista(paciente.ListaVacunas, posaux);
        }

        printf("    Dosis totales de la vacuna: ");
        scanf("%d", &(vacuna.dMax));
        vacuna.dAdm = 0;

        //Si la vacuna no es repetida
        if(repe == 0){    
            insertarElementoLista(&paciente.ListaVacunas, posicion, vacuna);          
            posicion = siguienteLista(paciente.ListaVacunas, posicion);
            vt++;
        }
        else{ //Si se repite se suman las dosis
            recuperarElementoLista(paciente.ListaVacunas, posaux, &vacheck);
            vacuna.dMax += vacheck.dMax;
            modificarElementoLista(&paciente.ListaVacunas, posaux, vacuna);
        }
    }
    insertarElementoAbb(A, paciente); //Se guardan los datos del paciente en el abb de la base de datos
}

void eliminarPaciente(TABB* A){
    TIPOELEMENTOABB E;
    printf("\nNombre del paciente a eliminar: ");
    scanf("%s", E.ApNombre);
    
    if(esMiembroAbb(*A, E)){
        suprimirElementoAbb(A, E);
        printf("\nPaciente eliminado con exito\n\n");
    }
    else{
        fprintf(stderr, "El paciente no esta en el arbol");
    return;
    }
}

void imprimirAbb(TABB A){
    printf("\nPacientes:\n");
    _imprimir_inorden(A);
    printf("\n\n");
    return;
}

void crearVacunodromo(TABB A, TVACUNODROMO* vacunodromo){
    if(*vacunodromo != NULL){ //Si ya hay un vacunodromo activo, se sobreescribe el anterior
        printf("\nSe va a sobreescribir el vacunodromo anterior\n");
        destruirVacunodromo(vacunodromo);
    }
    
    if(*vacunodromo == NULL){ //Se comprueba que no es NULL por si hay algun error al sobreescribir el vacundromo
        *vacunodromo = (TVACUNODROMO)malloc(sizeof(VACUNODROMO));
        printf("\nIntroduzca la vacuna que administra el vacunodromo: ");
        scanf("%s", (*vacunodromo)->nombreVacunodromo); //Nombre
        printf("\n");
        ((*vacunodromo)->npacientes) = 0; //Numero de pacientes
        crearCola(&((*vacunodromo)->pacientes));
        _cola_vacunacion(A, vacunodromo); //Se guarda cada paciente
        if(esColaVacia((*vacunodromo)->pacientes)){
            destruirVacunodromo(vacunodromo);
            printf("El vacunodromo no se ha creado: No hay pacientes con esa vacuna\n\n");
        }
        return;
    }
    else{
        fprintf(stderr, "Error al crear el vacunodromo\n\n");
        return;
    }
}

void destruirVacunodromo(TVACUNODROMO* vacunodromo){  
    if(*vacunodromo != NULL){
        destruirCola(&((*vacunodromo)->pacientes));
        free(*vacunodromo);
        *vacunodromo = NULL;
    }
}

void vacunarPaciente(TVACUNODROMO* vacunodromo, TABB* A){
    TIPOELEMENTOCOLA paciente;
    TIPOELEMENTOLISTA vacuna;
    TPOSICION P;

    if(*vacunodromo != NULL){
        consultarPrimerElementoCola((*vacunodromo)->pacientes, &paciente);
        suprimirElementoCola(&(*vacunodromo)->pacientes);
        
        printf("\nVacunando a %s.\n\n", paciente.ApNombre);
        
        P = primeroLista(paciente.ListaVacunas);
        
        do{ //Un bucle que recorre las vacunas hasta encontrar la del vacunodromo
            recuperarElementoLista(paciente.ListaVacunas, P, &vacuna);
            if(!strcmp((*vacunodromo)->nombreVacunodromo, vacuna.nomVac) && vacuna.dAdm < vacuna.dMax){
                vacuna.dAdm++;
                if(vacuna.dAdm < vacuna.dMax){ //Si aun no se alcanza el maximo de dosis, se vuelve a introducir el paciente
                    modificarElementoLista(&(paciente.ListaVacunas), P, vacuna);
                    anadirElementoCola(&(*vacunodromo)->pacientes, paciente);
                }
                else if(vacuna.dAdm == vacuna.dMax){ //Si se alcanza el maximo, se elimina la vacuna
                    suprimirElementoLista(&(paciente.ListaVacunas), P);
                    ((*vacunodromo)->npacientes)--;
                }
            }
            P = siguienteLista(paciente.ListaVacunas, P);
        }while(strcmp((*vacunodromo)->nombreVacunodromo, vacuna.nomVac));
        
        if(esListaVacia(paciente.ListaVacunas)){ //Si el paciente se queda sin vacunas, se elimina del abb de la base de datos
            suprimirElementoAbb(A, paciente);
        }
        
        if(esColaVacia((*vacunodromo)->pacientes)){ //Si no quedan pacientes, se elimina el vacunodromo
            destruirVacunodromo(vacunodromo);
        }
    }
    else{
        printf("\nNo hay un vacunodromo activo\n\n");
    }
}

void actualizarArchivo(TABB* A, char* fnombre, int argc, char** argv){
    FILE* fpac;
    if(argc > 2 && !strcmp(argv[1], "-f")){ //Si se pasa un archivo por linea de comandos con el formato adecuado
        if((fpac = fopen(argv[2], "w")) == NULL){ //Se abre el archivo
            fprintf(stderr,"\nNo se pudo abrir el archivo.\n\n");
        }
        else{
            _actualizar_archivo_preorden(*A, fpac); //Se actualiza el archivo pasado por linea con los datos de los pacientes
            fclose(fpac);
        }
    }
    else{ //Si no se pasa un archivo por linea de comandos con el formato adecuado
        if((fpac = fopen(fnombre, "w")) == NULL){ //Se abre el archivo
            fprintf(stderr,"\nNo se pudo abrir el archivo.\n\n");
        }
        else{
            _actualizar_archivo_preorden(*A, fpac); //Se actualiza el archivo cuyo nombre es <fnombre> con los datos de los pacientes
            fclose(fpac);
        }
    }
    
}

void cargarArchivo(TABB* A, int argc, char** args){
    FILE* fpac;
    char linea[MAXLIN], *fnpac, *flvac, *fvac;
    TPOSICION fpos;
    TIPOELEMENTOLISTA vacuna;
    TIPOELEMENTOABB paciente;
    TLISTA vacunas;
    
    if(argc > 2 && !strcmp(args[1], "-f")){ //Si se pasa una rchivo con el formato adecuado por linea de comandos
        if((fpac = fopen(args[2], "r")) == NULL){ //Se abre el archivo
            fprintf(stderr, "\nNo se pudo abrir el archivo.\n");
        }
        else{
            fgets(linea, MAXLIN, fpac); //Se lee una linea
            do{
                crearLista(&vacunas);
                _strip_line(linea);

                fnpac = strtok(linea, "|"); //Se obtiene el nombre del paciente
                strncpy(paciente.ApNombre, fnpac, MAX);
                flvac = strtok(NULL, "|"); //Separador

                fvac = strtok(flvac, ";"); //Se obtiene el nombre de una vacuna
                fpos = primeroLista(vacunas);
                do{
                    strncpy(vacuna.nomVac, fvac, MAX);
                    fvac = strtok(NULL, ";"); //Se obtienen las dosis arministradas
                    vacuna.dAdm = atoi(fvac);
                    fvac = strtok(NULL, ";"); //Se obtienen las dosis totales
                    vacuna.dMax = atoi(fvac);
                    insertarElementoLista(&vacunas, fpos, vacuna); //Se inserta la vacuna en la lista de vacunas del paciente
                    fpos = siguienteLista(vacunas, fpos);
                    fvac = strtok(NULL, ";"); //Separador
                }while(fvac != NULL);

                paciente.ListaVacunas = vacunas;
                insertarElementoAbb(A, paciente); //Se guarda el paciente
                vacunas = NULL;
            }while(fgets(linea,MAXLIN,fpac)); //Se repite hasta que no queden pacientes
            fclose(fpac);
        }
    }
}
#include <stdio.h>
#include <stdlib.h>
#include "tabla_hash_encadenamiento.h"

//Hay que añadir como parámetro la variable nColisionesI: número de colisiones en inserción
void insercionArchivo(FILE *fp, TablaHash *t, unsigned int tipo, unsigned int K, unsigned* nColisionesI);
//Hay que añadir como parámetro la variable nPasosExtraB: número de pasos extra en búsqueda
void busquedaArchivo(FILE *fp, TablaHash t, unsigned int tipo, unsigned int K, unsigned* nPasosExtraB);

int main(int argc, char** argv) {
    unsigned int tipoFH; //tipo de función hash: 1-2-3
    unsigned int K=256; //factor de ponderación para hash por suma ponderada

    TablaHash t; //tabla hash
    
    //Definir las variables nColisionesI y nPasosExtraB e inicializarlas a 0
    unsigned nColisionesI = 0;
    unsigned nPasosExtraB = 0;

    //Abrimos el fichero de datos de ejemplo, con 10000 jugadores
    FILE *fp = fopen("pacientes_vacunodromo.txt", "rt");

    //Informo del tamaño de la tabla actual
    printf("Tamaño de la tabla hash: %d\n",N);
    
    //Pregunto al usuario que función hash quiere utilizar
    printf("Función hash a utilizar:"
            "\n\t1: método división (suma ascii módulo N)"
            "\n\t2: suma ponderada con K=256"
            "\n\t3: suma ponderada con otro valor de K ");
    printf("\nTipo función hash: ");scanf("%d", &tipoFH);
    if(tipoFH==3){
        printf("\tValor de ponderación K (256): ");scanf("%d",&K);
        tipoFH = 2;
    }
    printf("\nFUNCIÓN HASH %u", tipoFH);
    if (tipoFH==2 || tipoFH==3)
        printf(" con K=%u\n",K);

    //Inicializo la tabla hash por encadenamiento
    InicializarTablaHash(t);

    printf("\n\t----INSERCIÓN ENCADENAMIENTO----");
    //llamo a la función de inserción en t a partir del archivo y el tipo de función hash a utilizar
    insercionArchivo(fp, &t, tipoFH, K, &nColisionesI);

    rewind(fp); //rebobino

    printf("\n\n\t----BÚSQUEDA ENCADENAMIENTO----");
    //Llamo a la función de búsqueda en t a partir del archivo y el tipo de función hash a utilizar
    busquedaArchivo(fp, t, tipoFH, K, &nPasosExtraB);

    //Salida: imprimo los valores de nColisionesI y nPasosExtraB
    
    DestruirTablaHash(t); //Destruyo la tabla
    fclose(fp); //Cierro el archivo   
    
    printf("\n\nNumero total de colisiones: %u", nColisionesI);
    printf("\nNumero total de pasos extra en busqueda: %u", nPasosExtraB);

    return (EXIT_SUCCESS);
}

//Función para insertar usuarios en tabla hash, usando la función hash "tipo"
///////////////////////////////////////Añadir la variable nColisionesI
void insercionArchivo(FILE *fp, TablaHash *t, unsigned int tipoFH, unsigned int K, unsigned* nColisionesI) {
    TIPOELEMENTO paciente;
    char nombre[3*L]; //Variable basura, no me cabia en memoria guardando todo
    if (fp) {
        fscanf(fp, " %[^-] - %s - %s", nombre, paciente.alias, paciente.correo);
        while (!feof(fp)) {
            //Modificar la función InsertarHash para que devuelva: 1 si hubo colisión,
            //0 en caso contrario e ir acumulando los valores en un contador nColisionesI
            *nColisionesI += InsertarHash(t, paciente, tipoFH, K); 
            fscanf(fp, " %[^-] - %s - %s", nombre, paciente.alias, paciente.correo);
        }
    } else {
        printf("El archivo no ha podido abrirse\n");
    }
}

//Función para buscar un elemento leído del archivo en la tabla t, usando la función hash "tipo"
//Añadir la variable nPasosExtra B: número de pasos adicionales en la búsqueda, que suceden cuando
//el elemento buscado no está en la primera posición de la lista encadenada
void busquedaArchivo(FILE *fp, TablaHash t, unsigned int tipoFH, unsigned int K, unsigned* nPasosExtraB) {
    TIPOELEMENTO paciente;
    char nombre[3*L]; //Variable basura, no me cabia en memoria guardando todo
    if (fp) {
        fscanf(fp, " %[^-] - %s - %s", nombre, paciente.alias, paciente.correo);
        while (!feof(fp)) {
            //Modificar la función BuscarHash() para que devuelva el número de pasos adicionales en la búsqueda
            *nPasosExtraB += BuscarHash(t, paciente.correo, &paciente, tipoFH, K);
            fscanf(fp, " %[^-] - %s - %s", nombre, paciente.alias, paciente.correo);
        }
    } else {
        printf("El archivo no ha podido abrirse\n");
    }
}
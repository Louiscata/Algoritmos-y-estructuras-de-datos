#ifndef VACUNODROMO_H
#define VACUNODROMO_H
#include "lista.h"
#include "abb.h"
#include "cola.h"

#ifndef MAX
#define MAX 50
#endif

typedef struct{
    char nombreVacunodromo[MAX];
    int npacientes;
    TCOLA pacientes;
}VACUNODROMO;

typedef VACUNODROMO *TVACUNODROMO;

/* Reserva memoria para <vacunodromo> y crea un vacunódromo con el nombre de la vacuna y los pacientes que la tienen.
 * @param A - abb de la base de datos
 * @param vacunodromo - el vacunodromo que se quiere crear
 */
void crearVacunodromo(TABB A, TVACUNODROMO* vacunodromo);

/* Crea y anade un paciente al abb de la base de datos.
 * @param A - abb de la base de datos
 */
void crearPaciente(TABB* A);

/* Elimina la raiz (primer paciente) del abb de la base de datos.
 * @param A - abb de la base de datos
 */
void eliminarPaciente(TABB* A);

/* Imprime la información contenida en el abb de la base de datos.
 * @param A - abb de la base de datos
 */
void imprimirAbb(TABB A);

/* Aumenta en 1 el número de dosis administradas de la vacuna que se administra en el vacunodromo <vacunodromo> del paciente
 * a la cabeza de la cola de <vacunodromo>. Si el paciente completa el número de dosis totales de cada vacuna, es eliminado
 * del vacunódromo. Si no, vuelve a ser anhadido al final de la cola.
 * @param vacunodromo - vacunodromo con la cola de pacientes
 * @param A - arbol del vacunodromo
 */
void vacunarPaciente(TVACUNODROMO* vacunodromo, TABB* A);

/* Elimina toda la información del vacunódromo <vacunodromo> y libera su memoria y la de su contenido.
 * @param A - abb de la base de datos
 */
void destruirVacunodromo(TVACUNODROMO* vacunodromo);

/* Si se pasa un archivo por linea de comandos de la siguiente forma: ./<ejecutable> "-f" <nombreArchivo>, guarda en el
 * archivo <nombreArchivo> todos los datos almacenados en el abb de la base de datos. Si no, los guarda en <fnombre>.
 * @param A - abb de la base de datos
 * @param fnombre - nombre del archivo en el que se guardan los datos si no se pasa uno por linea de comandos
 * @param argc - numero de argumentos pasados por linea de comandos
 * @param argv - vector de argumentos pasados por linea de comandos
 */
void actualizarArchivo(TABB* A, char* fnombre, int argc, char** argv);

/* Si se pasa un archivo por linea de comandos de la siguiente forma: ./<ejecutable> "-f" <nombreArchivo>, carga los datos
 * almacenados en el archivo <nombreArchivo> en el abb de la base de datos.
 * @param A - abb de la base de datos
 * @param argc - numero de argumentos pasados por linea de comandos
 * @param argv - vector de argumentos pasados por linea de comandos
 */
void cargarArchivo(TABB* A, int argc, char** args);

#endif /* VACUNODROMO_H */


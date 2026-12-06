/* =============================================================================
 *  centinela.h  -  Contratos del proyecto CENTINELA
 *
 *  ESTE ARCHIVO NO SE MODIFICA.
 *  Es el contrato entre los modulos. Si usted cambia una firma, su programa
 *  deja de ser verificable y la nota del modulo queda en cero. Si cree que
 *  una firma esta mal, escribalo en BITACORA.md y sustentelo en la defensa.
 * ============================================================================= */
#ifndef CENTINELA_H
#define CENTINELA_H

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <signal.h>

#define CNT_MAX_TAREAS      8
#define CNT_MAX_REF        32
#define CNT_MAX_DISCO      16
#define CNT_MAX_MARCOS      8
#define CNT_ENVEJECIMIENTO  5   /* unidades de espera por nivel de prioridad */

/* --- codigos de salida: el verificador del docente los revisa uno por uno --- */
#define CNT_OK              0
#define CNT_ERR_ARCHIVO     2   /* no existe o no se puede abrir centinela.dat */
#define CNT_ERR_MAGIC       3   /* los primeros 4 bytes no son CNTL           */
#define CNT_ERR_VERSION     4   /* version distinta de 1                      */
#define CNT_ERR_CHECKSUM    5   /* el FNV-1a no corresponde                   */
#define CNT_ERR_TRUNCADA    6   /* el archivo termina antes de lo que declara */
#define CNT_ERR_RECURSO     7   /* fallo shmget/semget/fork                   */

/* --------------------------------------------------------------------------
 *  Una tarea del planificador.
 *  OJO: 'prioridad' es la BASE, la que trae la semilla. La prioridad efectiva
 *  se calcula, no se guarda.
 * -------------------------------------------------------------------------- */
typedef struct Tarea {
    uint8_t  id;
    uint16_t llegada;
    uint16_t rafaga;          /* rafaga original, NO se modifica nunca        */
    uint8_t  prioridad;       /* 1 = la mas alta                              */
    uint8_t  afinidad;        /* mascara de nucleos                           */

    /* estado de la simulacion */
    int      restante;        /* lo que le falta de rafaga                    */
    int      espera;          /* unidades acumuladas esperando EN LA COLA     */
    int      fin;             /* instante en que termino, -1 si no ha terminado */

    struct Tarea *sig_tabla;  /* enlace de la TABLA de procesos               */
    struct Tarea *sig_cola;   /* enlace de la COLA DE LISTOS                  */
} Tarea;

/* --------------------------------------------------------------------------
 *  La semilla, ya interpretada.
 * -------------------------------------------------------------------------- */
typedef struct {
    uint64_t documento;
    uint16_t n_tareas;
    uint16_t quantum;
    uint16_t marcos;
    uint16_t n_ref;
    uint16_t n_disco;
    uint16_t cabeza;
    uint16_t cilindros;
    uint32_t cuota_kb;
    uint8_t  minutos_cron;
    uint8_t  n_sensores;
    uint8_t  capacidad;
    uint8_t  mutacion;
    uint32_t lecturas;

    uint8_t  referencias[CNT_MAX_REF];
    uint16_t peticiones[CNT_MAX_DISCO];

    Tarea   *tabla;           /* cabeza de la tabla de procesos (lista enlazada) */
} Semilla;

/* =============================================================================
 *  MODULO 1  -  semilla.c
 * ============================================================================= */

/* Lee centinela.dat y arma la tabla de procesos.
 * Devuelve CNT_OK o uno de los CNT_ERR_*. NO imprime nada: solo devuelve.    */
int cargar_semilla(const char *ruta, Semilla *s);

/* Libera la tabla de procesos. Despues de esto s->tabla debe quedar en NULL. */
void liberar_semilla(Semilla *s);

/* FNV-1a de 32 bits sobre n bytes. Es el checksum de la semilla.            */
uint32_t fnv1a32(const uint8_t *datos, size_t n);

/* =============================================================================
 *  MODULO 2  -  planificador.c
 *  Las tres funciones reciben la tabla y NO la destruyen: el llamador las
 *  invoca una tras otra sobre la misma tabla. Si su SJF deja la tabla sucia,
 *  su Round Robin da mal. Esa dependencia es parte del ejercicio.
 * ============================================================================= */
void plan_sjf(Semilla *s);           /* no preventivo                         */
void plan_round_robin(Semilla *s);   /* quantum = s->quantum                  */
void plan_prioridades(Semilla *s);   /* preventivo, con envejecimiento        */

/* Deja cada tarea como estaba al cargar la semilla. La llama el principal
 * ENTRE algoritmo y algoritmo.                                              */
void reiniciar_tareas(Semilla *s);

/* La cola de listos. Enlaza los MISMOS Tarea de la tabla, nunca copias.     */
void cola_encolar(Tarea **cabeza, Tarea **ultimo, Tarea *t);
Tarea *cola_desencolar(Tarea **cabeza, Tarea **ultimo);

/* =============================================================================
 *  MODULO 3  -  memoria.c
 * ============================================================================= */
typedef enum { POL_FIFO, POL_LRU, POL_OPTIMO } Politica;

/* Numero de fallos de pagina. 'marcos' viene de la semilla.                 */
int mem_reemplazo(const uint8_t *ref, int n, int marcos, Politica p);

/* Llena fallos_m y fallos_m1 con FIFO para marcos y marcos+1.
 * Devuelve 1 si aparece la anomalia de Belady, 0 si no.                     */
int mem_belady(const uint8_t *ref, int n, int marcos, int *fallos_m, int *fallos_m1);

/* =============================================================================
 *  MODULO 4  -  disco.c
 * ============================================================================= */
int disco_fcfs(const uint16_t *pet, int n, int cabeza);
int disco_sstf(const uint16_t *pet, int n, int cabeza);
int disco_scan(const uint16_t *pet, int n, int cabeza, int cilindros);

/* =============================================================================
 *  MODULO 5  -  telemetria.c   (procesos reales, no simulacion)
 * ============================================================================= */
/* Lanza s->n_sensores hijos con fork(), cada uno produce s->lecturas valores
 * en memoria compartida; el padre los consume. Escribe en *suma la suma de
 * todo lo consumido y en *consumidas cuantos elementos consumio.
 * Al volver, NO debe quedar ningun objeto IPC vivo.                          */
int telemetria_ejecutar(const Semilla *s, long *consumidas, long *suma);

/* =============================================================================
 *  TRAZA  -  traza.c
 *  TODO lo que su programa reporta sale por aqui. El verificador del docente
 *  lee EXACTAMENTE estas lineas. Si usted imprime con printf por su cuenta,
 *  su modulo no se califica aunque el calculo este bien.
 *
 *  Formato de cada linea:   CNT|<documento>|<modulo>|<clave>|<valor>
 * ============================================================================= */
int  traza_abrir(uint64_t documento, const char *ruta);
void traza_emitir(const char *modulo, const char *clave, const char *valor);
void traza_emitir_num(const char *modulo, const char *clave, long valor);
void traza_emitir_real(const char *modulo, const char *clave, double valor);
void traza_cerrar(void);

/* =============================================================================
 *  SENALES  -  principal.c
 * ============================================================================= */
extern volatile sig_atomic_t cnt_recargar;   /* SIGHUP  */
extern volatile sig_atomic_t cnt_volcar;     /* SIGUSR1 */
extern volatile sig_atomic_t cnt_terminar;   /* SIGTERM */

#endif /* CENTINELA_H */

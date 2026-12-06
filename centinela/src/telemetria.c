/* =============================================================================
 *  telemetria.c  -  MODULO 5: procesos reales, memoria compartida y semaforos
 *
 *  AVISO IMPORTANTE
 *  ----------------
 *  Este modulo YA ESTA ESCRITO y compila. Y esta MAL.
 *
 *  Tiene sembrada exactamente UNA condicion de carrera. No es un error de
 *  sintaxis ni un olvido: es un error de razonamiento sobre que tiene que
 *  estar dentro de la seccion critica y que puede quedar fuera.
 *
 *  El sintoma no es un cuelgue ni un fallo de segmento. Es peor: el programa
 *  termina bien, el CONTEO cuadra siempre, y la SUMA no. Y da distinta cada
 *  vez que lo corre.
 *
 *  Su trabajo:
 *    1. Reproducir el fallo y dejar constancia (BITACORA.md, seccion 5):
 *       corra el modulo al menos 10 veces y pegue las sumas.
 *    2. Encontrar la carrera. Use gdb, o trazas con write(), o razonando
 *       sobre el entrelazado de dos productores. Explique en la bitacora
 *       QUE DOS INSTRUCCIONES de que dos procesos se intercalan, y en que
 *       orden, para que se pierda una lectura.
 *    3. Arreglarla SIN:
 *         - espera activa (ningun while que gire consultando un valor),
 *         - sleep() ni usleep() ni nanosleep() de ninguna clase,
 *         - ampliar la seccion critica mas de lo necesario,
 *         - serializar a los productores con un solo semaforo global.
 *       El arreglo correcto son 2 lineas movidas de sitio. Si su solucion
 *       tiene mas de 5 lineas nuevas, probablemente esta tapando el sintoma.
 *
 *  Como se comprueba que quedo bien:  10 corridas seguidas, las 10 con la
 *  suma exacta que dice MI_SEMILLA.txt. Una sola corrida buena no prueba
 *  nada: la version rota acierta de vez en cuando.
 * ============================================================================= */
#include "centinela.h"
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/wait.h>

#define MUTEX  0
#define VACIOS 1
#define LLENOS 2
#define MAX_CAP 16

typedef struct {
    long datos[MAX_CAP];
    int  escritura;
    int  lectura;
    long consumidas;
    long suma;
} Buffer;

static int g_semid = -1;

/* Una operacion sobre un semaforo. Reintenta si una senal la interrumpe:
 * sin ese reintento, un SIGUSR1 en el momento justo rompe el programa. */
static int op(int s, int delta) {
    struct sembuf sb = { (unsigned short)s, (short)delta, 0 };
    while (semop(g_semid, &sb, 1) == -1) {
        if (errno != EINTR) return -1;
    }
    return 0;
}

int telemetria_ejecutar(const Semilla *s, long *consumidas, long *suma) {
    int cap = s->capacidad;
    if (cap > MAX_CAP) cap = MAX_CAP;

    int shmid = shmget(IPC_PRIVATE, sizeof(Buffer), IPC_CREAT | 0600);
    if (shmid == -1) return CNT_ERR_RECURSO;

    Buffer *b = shmat(shmid, NULL, 0);
    if (b == (void *)-1) { shmctl(shmid, IPC_RMID, NULL); return CNT_ERR_RECURSO; }
    memset(b, 0, sizeof(Buffer));

    g_semid = semget(IPC_PRIVATE, 3, IPC_CREAT | 0600);
    if (g_semid == -1) {
        shmdt(b); shmctl(shmid, IPC_RMID, NULL);
        return CNT_ERR_RECURSO;
    }
    semctl(g_semid, MUTEX,  SETVAL, 1);
    semctl(g_semid, VACIOS, SETVAL, cap);
    semctl(g_semid, LLENOS, SETVAL, 0);

    /* ---- los sensores ---------------------------------------------------- */
    for (int sensor = 0; sensor < s->n_sensores; sensor++) {
        pid_t h = fork();
        if (h == -1) {
            shmdt(b); shmctl(shmid, IPC_RMID, NULL);
            semctl(g_semid, 0, IPC_RMID);
            return CNT_ERR_RECURSO;
        }
        if (h == 0) {
            for (uint32_t k = 0; k < s->lecturas; k++) {
                long valor = (long)(sensor + 1) * 1000000L + (long)k;

                op(VACIOS, -1);
                int pos = b->escritura;
                op(MUTEX, -1);
                b->datos[pos] = valor;
                b->escritura = (pos + 1) % cap;
                op(MUTEX, +1);
                op(LLENOS, +1);
            }
            shmdt(b);
            _exit(0);
        }
    }

    /* ---- el agregador: consume exactamente lo que se produjo -------------- */
    long total = (long)s->n_sensores * (long)s->lecturas;
    for (long i = 0; i < total; i++) {
        op(LLENOS, -1);
        op(MUTEX, -1);
        long v = b->datos[b->lectura];
        b->lectura = (b->lectura + 1) % cap;
        b->consumidas++;
        b->suma += v;
        op(MUTEX, +1);
        op(VACIOS, +1);
    }
    while (wait(NULL) > 0) ;

    if (consumidas) *consumidas = b->consumidas;
    if (suma) *suma = b->suma;

    shmdt(b);
    shmctl(shmid, IPC_RMID, NULL);
    semctl(g_semid, 0, IPC_RMID);
    g_semid = -1;
    return CNT_OK;
}

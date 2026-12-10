/* =============================================================================
 *  principal.c  -  El cableado del sistema
 *
 *  Aqui se ve el flujo global, que es lo que hay que entender para que los
 *  cinco modulos den lo mismo que la traza del docente. Lea este archivo
 *  COMPLETO antes de tocar cualquier otro.
 *
 *  USO
 *     ./centinela centinela.dat            -> corre todo y escribe traza.txt
 *     ./centinela centinela.dat --solo-cpu
 *     ./centinela centinela.dat --solo-mem
 *     ./centinela centinela.dat --solo-disco
 *     ./centinela centinela.dat --solo-ipc
 *     ./centinela centinela.dat --residente -> se queda vivo esperando senales
 * ============================================================================= */
#define _POSIX_C_SOURCE 200809L
#include "centinela.h"
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

volatile sig_atomic_t cnt_recargar = 0;
volatile sig_atomic_t cnt_volcar   = 0;
volatile sig_atomic_t cnt_terminar = 0;

/* =============================================================================
 *  TODO-8  -  MANEJO DE SENALES
 *
 *  El modo --residente simula el demonio que vigila el servidor: se queda
 *  vivo y reacciona a tres senales.
 *
 *     SIGHUP   -> recargar centinela.dat SIN reiniciar el proceso
 *     SIGUSR1  -> volcar las estadisticas al log
 *     SIGTERM  -> terminar limpio: liberar la tabla, cerrar la traza y
 *                 NO DEJAR NINGUN OBJETO IPC VIVO
 *
 *  Reglas que se verifican:
 *
 *   a) Un manejador de senal solo puede llamar funciones async-signal-safe.
 *      printf() NO lo es. shmctl() NO se llama desde un manejador. Lo unico
 *      que debe hacer el manejador es poner la bandera en 1 (y, como mucho,
 *      un write() a descriptor abierto). El trabajo de verdad lo hace el
 *      bucle principal cuando ve la bandera.
 *      Si usted pone un printf dentro del manejador el programa "funciona"
 *      en su maquina y se cuelga en la demostracion. Pregunta de defensa
 *      garantizada: por que.
 *
 *   b) Use sigaction(), no signal(). En la defensa se le va a preguntar la
 *      diferencia y por que importa aqui.
 *
 *   c) Despues de un SIGTERM, 'ipcs -m' e 'ipcs -s' no deben mostrar ningun
 *      objeto suyo. Esto se comprueba en la demostracion, delante de usted.
 * ============================================================================= */
static void al_recibir_hup(int s)  { (void)s; cnt_recargar = 1; }
static void al_recibir_usr1(int s) { (void)s; cnt_volcar = 1; }
static void al_recibir_term(int s) { (void)s; cnt_terminar = 1; }

static void instalar_senales(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sigemptyset(&sa.sa_mask);

    sa.sa_handler = al_recibir_hup;
    sigaction(SIGHUP, &sa, NULL);
    sa.sa_handler = al_recibir_usr1;
    sigaction(SIGUSR1, &sa, NULL);
    sa.sa_handler = al_recibir_term;
    sigaction(SIGTERM, &sa, NULL);
}

/* El bucle del modo residente. */
static void bucle_residente(Semilla *s, const char *ruta) {
    fprintf(stderr, "centinela: listo\n");
    while (!cnt_terminar) {
        if (cnt_recargar) {
            const char *log = getenv("CENTINELA_LOG");
            if (log && !freopen(log,"a", stderr)) {
                cnt_terminar = 1;
            }
            Semilla nueva;
            if (cargar_semilla(ruta, &nueva) == CNT_OK) {
                liberar_semilla(s);
                *s = nueva;
                fprintf(stderr, "centinela: semilla recargada\n");
            } else {
                fprintf(stderr, "centinela: recarga fallida, sigo con la anterior\n");
            }
            cnt_recargar = 0;
        }
        if (cnt_volcar) {
            fprintf(stderr, "centinela: tareas=%u marcos=%u sensores=%u cuota_kb=%u\n",
                    (unsigned)s->n_tareas, (unsigned)s->marcos,
                    (unsigned)s->n_sensores, (unsigned)s->cuota_kb);
            cnt_volcar = 0;
        }
        pause();
    }
    fprintf(stderr, "centinela: terminando\n");
}

/* -------------------------------------------------------------------------- */
static void reportar_error(int codigo, const char *ruta) {
    const char *m;
    switch (codigo) {
        case CNT_ERR_ARCHIVO:  m = "no se puede abrir"; break;
        case CNT_ERR_MAGIC:    m = "no es un archivo CENTINELA (magic)"; break;
        case CNT_ERR_VERSION:  m = "version no soportada"; break;
        case CNT_ERR_CHECKSUM: m = "checksum invalido: la semilla esta corrupta"; break;
        case CNT_ERR_TRUNCADA: m = "el archivo termina antes de lo que declara"; break;
        default:               m = "error desconocido"; break;
    }
    fprintf(stderr, "centinela: %s: %s\n", ruta, m);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "uso: %s <centinela.dat> [--solo-cpu|--solo-mem|"
                        "--solo-disco|--solo-ipc|--residente]\n", argv[0]);
        return 1;
    }
    const char *ruta = argv[1];
    const char *modo = (argc > 2) ? argv[2] : "--todo";

    Semilla s;
    int r = cargar_semilla(ruta, &s);
    if (r != CNT_OK) { reportar_error(r, ruta); return r; }

    if (traza_abrir(s.documento, "traza.txt") != CNT_OK) {
        fprintf(stderr, "centinela: no puedo escribir traza.txt\n");
        liberar_semilla(&s);
        return CNT_ERR_ARCHIVO;
    }

    int todo = (strcmp(modo, "--todo") == 0);

    /* ---- planificacion de CPU ------------------------------------------- */
    if (todo || strcmp(modo, "--solo-cpu") == 0) {
        reiniciar_tareas(&s); plan_sjf(&s);
        reiniciar_tareas(&s); plan_round_robin(&s);
        reiniciar_tareas(&s); plan_prioridades(&s);
    }

    /* ---- memoria --------------------------------------------------------- */
    if (todo || strcmp(modo, "--solo-mem") == 0) {
        traza_emitir_num("FIFO", "fallos",
            mem_reemplazo(s.referencias, s.n_ref, s.marcos, POL_FIFO));
        traza_emitir_num("LRU", "fallos",
            mem_reemplazo(s.referencias, s.n_ref, s.marcos, POL_LRU));
        traza_emitir_num("OPT", "fallos",
            mem_reemplazo(s.referencias, s.n_ref, s.marcos, POL_OPTIMO));
        int fm = -1, fm1 = -1;
        int hay = mem_belady(s.referencias, s.n_ref, s.marcos, &fm, &fm1);
        traza_emitir_num("BELADY", "fallos_m", fm);
        traza_emitir_num("BELADY", "fallos_m1", fm1);
        traza_emitir("BELADY", "anomalia", hay ? "Si" : "No");
    }

    /* ---- disco ----------------------------------------------------------- */
    if (todo || strcmp(modo, "--solo-disco") == 0) {
        traza_emitir_num("FCFS", "movimiento",
            disco_fcfs(s.peticiones, s.n_disco, s.cabeza));
        traza_emitir_num("SSTF", "movimiento",
            disco_sstf(s.peticiones, s.n_disco, s.cabeza));
        traza_emitir_num("SCAN", "movimiento",
            disco_scan(s.peticiones, s.n_disco, s.cabeza, s.cilindros));
    }

    /* ---- telemetria: procesos de verdad ----------------------------------- */
    if (todo || strcmp(modo, "--solo-ipc") == 0) {
        long consumidas = 0, suma = 0;
        int e = telemetria_ejecutar(&s, &consumidas, &suma);
        if (e != CNT_OK) {
            fprintf(stderr, "centinela: la telemetria fallo (%d)\n", e);
        } else {
            traza_emitir_num("IPC", "consumidas", consumidas);
            traza_emitir_num("IPC", "suma", suma);
            traza_emitir_num("IPC", "esperado",
                             (long)s.n_sensores * (long)s.lecturas);
        }
    }

    /* ---- modo demonio ------------------------------------------------------ */
    if (strcmp(modo, "--residente") == 0) {
        instalar_senales();
        bucle_residente(&s, ruta);
    }

    traza_cerrar();
    liberar_semilla(&s);
    return CNT_OK;
}

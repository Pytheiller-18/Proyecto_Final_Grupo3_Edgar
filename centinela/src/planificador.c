/* =============================================================================
 *  planificador.c  -  MODULO 2: planificacion de CPU
 *
 *  Tres algoritmos sobre la MISMA tabla de procesos. El principal los llama
 *  uno tras otro llamando reiniciar_tareas() entre medias. Si su SJF deja
 *  'restante' en cero y su reiniciar_tareas() no lo arregla, el Round Robin
 *  reporta que todas las tareas duran cero. Ese encadenamiento es deliberado.
 *
 *  REGLA ESTRUCTURAL (se revisa en la defensa y con prueba_invariante):
 *  la cola de listos enlaza los MISMOS Tarea de la tabla por sig_cola.
 *  Esta PROHIBIDO copiar las tareas a un arreglo auxiliar. Si usted copia,
 *  el envejecimiento que acumula en la copia no se ve en la tabla y las
 *  metricas salen mal sin que se note por que.
 * ============================================================================= */
#include "centinela.h"
#include <stdlib.h>

/* --------------------------------------------------------------------------
 *  La cola de listos: FIFO por sig_cola.
 * -------------------------------------------------------------------------- 
void cola_encolar(Tarea **cabeza, Tarea **ultimo, Tarea *t) {
     * ===================== TODO-3a ===========================================
     * Encole t al final. Mantenga *ultimo al dia: una cola que recorre toda
     * la lista en cada encolado funciona, pero con 7 tareas y quantum 2 hace
     * cientos de recorridos inutiles y en la defensa se lo van a preguntar.
     * ======================================================================== 
    (void)cabeza; (void)ultimo; (void)t;
}

Tarea *cola_desencolar(Tarea **cabeza, Tarea **ultimo) {
     * ===================== TODO-3b ===========================================
     * Saque el primero. Si la cola queda vacia, *ultimo tambien debe quedar
     * en NULL. Devuelva NULL si no hay nada.
     * ======================================================================== 
    (void)cabeza; (void)ultimo;
    return NULL;
}

void reiniciar_tareas(Semilla *s) {
     * ===================== TODO-3c ===========================================
     * Deje cada tarea como recien cargada: restante = rafaga, espera = 0,
     * fin = -1, sig_cola = NULL. No toque sig_tabla.
     * ======================================================================== 
    (void)s;
}*/


void cola_encolar(Tarea **cabeza, Tarea **ultimo, Tarea *t) {
    if (!cabeza || !ultimo || !t) {
        return;
    }

    t->sig_cola = NULL;
    if (*cabeza == NULL) {
        *cabeza = t;
        *ultimo = t;
    } else {
        (*ultimo)->sig_cola = t;
        *ultimo = t;
    }
}

Tarea *cola_desencolar(Tarea **cabeza, Tarea **ultimo) {
    if (!cabeza || !ultimo || *cabeza == NULL) {
        return NULL;
    }

    Tarea *primero = *cabeza;
    *cabeza = primero->sig_cola;
    if (*cabeza == NULL) {
        *ultimo = NULL;
    }
    primero->sig_cola = NULL;
    return primero;
}

void reiniciar_tareas(Semilla *s) {
    if (!s) {
        return;
    }

    for (Tarea *t = s->tabla; t != NULL; t = t->sig_tabla) {
        t->restante = (int)t->rafaga;
        t->espera   = 0;
        t->fin      = -1;
        t->sig_cola = NULL;
    }
}





/* =============================================================================
 *  SJF  -  no preventivo
 *  Desempate: rafaga menor; si empatan, id menor.
 *  Si en el instante t no hay ninguna tarea llegada y sin terminar, la CPU
 *  queda OCIOSA: el reloj salta a la siguiente llegada. No lo olvide: casi
 *  todas las semillas tienen al menos un hueco de CPU ociosa.
 *
 *  Debe emitir:
 *     SJF|orden          -> T3,T1,T2,...   (en el orden en que se ejecutaron)
 *     SJF|espera_prom    -> con 2 decimales
 *     SJF|retorno_prom   -> con 2 decimales
 * ============================================================================= */
void plan_sjf(Semilla *s) {
    /* ===================== TODO-4a ======================================== */
    (void)s;
}

/* =============================================================================
 *  ROUND ROBIN  -  quantum = s->quantum
 *
 *  LA REGLA QUE MAS SE EQUIVOCA, y la unica que hace que su traza coincida
 *  con la del docente: en el instante t, primero entran a la cola las tareas
 *  que LLEGAN en t, y DESPUES la que se acaba de expropiar en t.
 *  Entre varias llegadas en el mismo instante, id menor primero.
 *
 *  Piense por que importa: si la invierte, el numero de cambios de contexto
 *  sale igual y la espera promedio sale distinta. Por eso se verifica la
 *  espera, no solo los cambios.
 *
 *  Debe emitir:
 *     RR|cambios_ctx     -> cuantas veces se le entrego la CPU a una tarea
 *     RR|espera_prom     -> con 2 decimales
 * ============================================================================= */
void plan_round_robin(Semilla *s) {
    /* ===================== TODO-4b ======================================== */
    (void)s;
}

/* =============================================================================
 *  PRIORIDADES  -  preventivo, con envejecimiento
 *
 *  prioridad 1 = la mas alta.
 *  prioridad efectiva = max(1, prioridad_base - espera / CNT_ENVEJECIMIENTO)
 *                                               ^^^^^^ division ENTERA
 *  'espera' son las unidades de tiempo que la tarea lleva en la cola de
 *  listos (llegada, sin terminar, sin la CPU). Se decide en cada unidad de
 *  tiempo entera. Expropia solo si la aspirante tiene prioridad efectiva
 *  ESTRICTAMENTE mejor que la que esta corriendo. Desempate: id menor.
 *
 *  La prioridad efectiva NO se guarda en la tarea: se calcula cada vez. Si
 *  usted la guarda y la va bajando, el envejecimiento se vuelve permanente y
 *  la inanicion desaparece por el motivo equivocado.
 *
 *  Debe emitir:
 *     PRIO|cambios_ctx   PRIO|espera_prom   PRIO|espera_max
 * ============================================================================= */
void plan_prioridades(Semilla *s) {
    /* ===================== TODO-4c ======================================== */
    (void)s;
}

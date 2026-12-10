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





/*A PARTIR DE AQUI CAMBIO LAS FUNCIONES plan_sjf, Plan_round_robin, Plan_prioridades
  =============================================================================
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
 * ============================================================================= 
void plan_sjf(Semilla *s) {
     ===================== TODO-4a ======================================== 
    (void)s;
}

 =============================================================================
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
 * ============================================================================= 
void plan_round_robin(Semilla *s) {
     ===================== TODO-4b ======================================== 
    (void)s;
}

 =============================================================================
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
 * ============================================================================= 
void plan_prioridades(Semilla *s) {
     ===================== TODO-4c ======================================== 
    (void)s;
}*/

/* --- Helpers internos del modulo 2 (no salen en centinela.h) -------------- */

static void encolar_llegadas(Semilla *s, int *encolada, int t,
                             Tarea **cab, Tarea **ult) {
    while (1) {
        Tarea *sig = NULL;
        int sig_idx = -1;
        int idx = 0;
        for (Tarea *x = s->tabla; x != NULL; x = x->sig_tabla, idx++) {
            if (encolada[idx] || (int)x->llegada > t) {
                continue;
            }
            if (!sig || x->llegada < sig->llegada ||
                (x->llegada == sig->llegada && x->id < sig->id)) {
                sig = x;
                sig_idx = idx;
            }
        }
        if (!sig) {
            break;
        }
        encolada[sig_idx] = 1;
        cola_encolar(cab, ult, sig);
    }
}

static int proxima_llegada(Semilla *s, const int *encolada) {
    int prox = -1;
    int idx = 0;
    for (Tarea *x = s->tabla; x != NULL; x = x->sig_tabla, idx++) {
        if (encolada[idx]) {
            continue;
        }
        if (prox == -1 || (int)x->llegada < prox) {
            prox = (int)x->llegada;
        }
    }
    return prox;
}

static int prioridad_efectiva(const Tarea *t) {
    int p = (int)t->prioridad - (t->espera / CNT_ENVEJECIMIENTO);
    return (p < 1) ? 1 : p;
}

static void cola_sacar(Tarea **cabeza, Tarea **ultimo, Tarea *objetivo) {
    if (!cabeza || !ultimo || !*cabeza || !objetivo) {
        return;
    }
    Tarea *ant = NULL;
    Tarea *cur = *cabeza;
    while (cur && cur != objetivo) {
        ant = cur;
        cur = cur->sig_cola;
    }
    if (!cur) {
        return;
    }
    if (ant == NULL) {
        *cabeza = cur->sig_cola;
    } else {
        ant->sig_cola = cur->sig_cola;
    }
    if (*ultimo == cur) {
        *ultimo = ant;
    }
    cur->sig_cola = NULL;
}

/* --- TAREA 5.2: SJF no preventivo (TODO-4a) ------------------------------- */
void plan_sjf(Semilla *s) {
    if (!s || s->n_tareas == 0 || !s->tabla) {
        return;
    }

    int t = 0;
    int terminadas = 0;
    int n = (int)s->n_tareas;
    double suma_espera = 0.0;
    double suma_retorno = 0.0;
    char orden[128];
    size_t pos = 0;
    orden[0] = '\0';

    while (terminadas < n) {
        Tarea *mejor = NULL;
        for (Tarea *x = s->tabla; x != NULL; x = x->sig_tabla) {
            if (x->fin != -1 || (int)x->llegada > t) {
                continue;
            }
            if (!mejor || x->rafaga < mejor->rafaga ||
                (x->rafaga == mejor->rafaga && x->id < mejor->id)) {
                mejor = x;
            }
        }

        if (!mejor) {
            int prox = -1;
            for (Tarea *x = s->tabla; x != NULL; x = x->sig_tabla) {
                if (x->fin != -1) {
                    continue;
                }
                if (prox == -1 || (int)x->llegada < prox) {
                    prox = (int)x->llegada;
                }
            }
            t = prox;
            continue;
        }

        mejor->espera = t - (int)mejor->llegada;
        t += (int)mejor->rafaga;
        mejor->restante = 0;
        mejor->fin = t;

        int retorno = mejor->fin - (int)mejor->llegada;
        suma_espera += (double)mejor->espera;
        suma_retorno += (double)retorno;

        if (terminadas > 0 && pos < sizeof(orden) - 1) {
            orden[pos++] = ',';
        }
        int escritos = snprintf(orden + pos, sizeof(orden) - pos,
                                "T%u", (unsigned)mejor->id);
        if (escritos > 0) {
            size_t disp = sizeof(orden) - 1 - pos;
            pos += ((size_t)escritos < disp) ? (size_t)escritos : disp;
        }

        terminadas++;
    }

    traza_emitir("SJF", "orden", orden);
    traza_emitir_real("SJF", "espera_prom", suma_espera / (double)n);
    traza_emitir_real("SJF", "retorno_prom", suma_retorno / (double)n);
}

/* --- TAREA 5.4: Round Robin (TODO-4b) ------------------------------------- */
void plan_round_robin(Semilla *s) {
    if (!s || s->n_tareas == 0 || !s->tabla) {
        return;
    }

    int n = (int)s->n_tareas;
    if (n > 64) {
        return;
    }
    int q = (s->quantum > 0) ? (int)s->quantum : 1;
    int encolada[64] = {0};
    Tarea *cab = NULL;
    Tarea *ult = NULL;
    int t = 0;
    int terminadas = 0;
    long cambios_ctx = 0;

    encolar_llegadas(s, encolada, t, &cab, &ult);

    while (terminadas < n) {
        if (!cab) {
            int prox = proxima_llegada(s, encolada);
            if (prox > t) {
                t = prox;
            }
            encolar_llegadas(s, encolada, t, &cab, &ult);
        }

        Tarea *actual = cola_desencolar(&cab, &ult);
        cambios_ctx++;

        int rodaja = (actual->restante < q) ? actual->restante : q;
        t += rodaja;
        actual->restante -= rodaja;

        /* 1ro: llegadas durante la rodaja (incluyendo el instante t) */
        encolar_llegadas(s, encolada, t, &cab, &ult);

        /* 2do: solo despues, re-encolar actual si aun le queda rafaga */
        if (actual->restante > 0) {
            cola_encolar(&cab, &ult, actual);
        } else {
            actual->fin = t;
            actual->espera = actual->fin - (int)actual->llegada - (int)actual->rafaga;
            terminadas++;
        }
    }

    double suma_espera = 0.0;
    for (Tarea *x = s->tabla; x != NULL; x = x->sig_tabla) {
        suma_espera += (double)x->espera;
    }

    traza_emitir_num("RR", "cambios_ctx", cambios_ctx);
    traza_emitir_real("RR", "espera_prom", suma_espera / (double)n);
}

/* --- TAREA 5.5: Prioridades preventivas con envejecimiento (TODO-4c) ------ */
void plan_prioridades(Semilla *s) {
    if (!s || s->n_tareas == 0 || !s->tabla) {
        return;
    }

    int n = (int)s->n_tareas;
    if (n > 64) {
        return;
    }
    int encolada[64] = {0};
    Tarea *cab = NULL;
    Tarea *ult = NULL;
    Tarea *actual = NULL;
    int t = 0;
    int terminadas = 0;
    long cambios_ctx = 0;

    while (terminadas < n) {
        encolar_llegadas(s, encolada, t, &cab, &ult);

        if (!actual && !cab) {
            int prox = proxima_llegada(s, encolada);
            if (prox > t) {
                t = prox;
            }
            encolar_llegadas(s, encolada, t, &cab, &ult);
        }

        /* Mejor aspirante en cola de listos: menor prio_ef, desempate menor id */
        Tarea *mejor = NULL;
        int mejor_prio = 0;
        for (Tarea *x = cab; x != NULL; x = x->sig_cola) {
            int px = prioridad_efectiva(x);
            if (!mejor || px < mejor_prio ||
                (px == mejor_prio && x->id < mejor->id)) {
                mejor = x;
                mejor_prio = px;
            }
        }

        if (!actual && mejor) {
            cola_sacar(&cab, &ult, mejor);
            actual = mejor;
            cambios_ctx++;
        } else if (actual && mejor) {
            int prio_actual = prioridad_efectiva(actual);
            if (mejor_prio < prio_actual) {
                cola_sacar(&cab, &ult, mejor);
                cola_encolar(&cab, &ult, actual);
                actual = mejor;
                cambios_ctx++;
            }
        }

        t++;
        if (actual) {
            actual->restante--;
        }
        for (Tarea *x = cab; x != NULL; x = x->sig_cola) {
            x->espera++;
        }
        if (actual && actual->restante == 0) {
            actual->fin = t;
            actual = NULL;
            terminadas++;
        }
    }

    double suma_espera = 0.0;
    long espera_max = 0;
    for (Tarea *x = s->tabla; x != NULL; x = x->sig_tabla) {
        suma_espera += (double)x->espera;
        if ((long)x->espera > espera_max) {
            espera_max = (long)x->espera;
        }
    }

    traza_emitir_num("PRIO", "cambios_ctx", cambios_ctx);
    traza_emitir_real("PRIO", "espera_prom", suma_espera / (double)n);
    traza_emitir_num("PRIO", "espera_max", espera_max);
}

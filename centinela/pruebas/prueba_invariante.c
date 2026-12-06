/* =============================================================================
 *  prueba_invariante.c  -  PRUEBA DE CAJA BLANCA del modulo 2
 *
 *  Esta prueba no mira resultados: mira la ESTRUCTURA. Comprueba que su cola
 *  de listos enlaza los mismos Tarea de la tabla y no copias.
 *
 *  Por que importa: si usted copia las tareas a un arreglo auxiliar, el
 *  'espera' que acumula el envejecimiento se queda en la copia, la tabla no se
 *  entera, y PRIO|espera_prom sale mal sin que haya ni un solo error visible
 *  en su codigo. Es el fallo mas caro de depurar de todo el proyecto, y por
 *  eso se comprueba aparte.
 *
 *  Se compila sola:   make pruebas
 *  Debe imprimir 5 OK. Un solo MAL y el modulo 2 se revisa a mano.
 * ============================================================================= */
#include "centinela.h"
#include <stdlib.h>
#include <string.h>

static int fallos = 0;

static void revisar(int condicion, const char *que) {
    printf("  %-4s %s\n", condicion ? "OK" : "MAL", que);
    if (!condicion) fallos++;
}

int main(void) {
    Tarea a, b, c;
    memset(&a, 0, sizeof a); memset(&b, 0, sizeof b); memset(&c, 0, sizeof c);
    a.id = 1; a.rafaga = 5; a.restante = 5;
    b.id = 2; b.rafaga = 7; b.restante = 7;
    c.id = 3; c.rafaga = 3; c.restante = 3;
    a.sig_tabla = &b; b.sig_tabla = &c; c.sig_tabla = NULL;

    Tarea *cab = NULL, *ult = NULL;

    /* 1. FIFO: sale en el orden en que entro */
    cola_encolar(&cab, &ult, &a);
    cola_encolar(&cab, &ult, &b);
    cola_encolar(&cab, &ult, &c);
    revisar(cab == &a && ult == &c, "1. encolar deja cabeza=T1 y ultimo=T3");

    /* 2. LA PRUEBA DE FONDO: la cola enlaza el MISMO objeto, no una copia.
     *    Modificamos b a traves de la TABLA y lo leemos por la COLA. */
    b.restante = 99;
    Tarea *x = cab;
    while (x && x->id != 2) x = x->sig_cola;
    revisar(x != NULL && x->restante == 99,
            "2. la cola ve los cambios hechos por la tabla (no son copias)");

    /* 3. ... y al reves: modificamos por la cola y lo leemos por la tabla */
    if (x) x->espera = 42;
    revisar(b.espera == 42,
            "3. la tabla ve los cambios hechos por la cola");

    /* 4. desencolar respeta el orden */
    Tarea *p1 = cola_desencolar(&cab, &ult);
    Tarea *p2 = cola_desencolar(&cab, &ult);
    Tarea *p3 = cola_desencolar(&cab, &ult);
    revisar(p1 == &a && p2 == &b && p3 == &c,
            "4. desencolar devuelve T1, T2, T3 en ese orden");

    /* 5. cola vacia: cabeza Y ultimo en NULL, y devuelve NULL */
    revisar(cab == NULL && ult == NULL && cola_desencolar(&cab, &ult) == NULL,
            "5. al vaciarse, cabeza y ultimo quedan en NULL");

    printf("\n  %d fallo(s)\n", fallos);
    return fallos ? 1 : 0;
}

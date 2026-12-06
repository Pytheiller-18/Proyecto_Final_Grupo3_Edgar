/* =============================================================================
 *  memoria.c  -  MODULO 3: reemplazo de paginas
 *
 *  Los marcos se llenan por indice creciente mientras haya alguno vacio.
 *  Desempate en OPTIMO: si varias paginas residentes no se vuelven a usar,
 *  se expulsa la que este en el marco de MENOR indice. Sin esa regla, dos
 *  implementaciones igual de correctas dan numeros distintos y la traza no
 *  coincide con la del docente.
 * ============================================================================= */
#include "centinela.h"
#include <string.h>

int mem_reemplazo(const uint8_t *ref, int n, int marcos, Politica p) {
    /* ===================== TODO-5a ===========================================
     * Un solo recorrido de la cadena, tres criterios de victima:
     *   POL_FIFO    -> la que entro hace mas tiempo (ojo: entrar NO es usar;
     *                  un acierto de pagina no renueva nada en FIFO)
     *   POL_LRU     -> la usada hace mas tiempo (aqui el acierto SI renueva)
     *   POL_OPTIMO  -> la de proximo uso mas lejano, mirando ref[i+1..n-1]
     *
     * La diferencia entre FIFO y LRU son dos lineas, y es la diferencia que
     * le van a pedir que explique en la defensa.
     * ======================================================================== */
    (void)ref; (void)n; (void)marcos; (void)p;
    return -1;
}

int mem_belady(const uint8_t *ref, int n, int marcos, int *fallos_m, int *fallos_m1) {
    /* ===================== TODO-5b ===========================================
     * Corra FIFO con 'marcos' y con 'marcos+1'. Devuelva 1 si con MAS marcos
     * hay MAS fallos (la anomalia de Belady), 0 si no.
     *
     * Con muchas semillas la anomalia NO aparece. Si la suya no la tiene,
     * reportar "No" es la respuesta correcta: no fuerce el resultado.
     * ======================================================================== */
    (void)ref; (void)n; (void)marcos;
    if (fallos_m) *fallos_m = -1;
    if (fallos_m1) *fallos_m1 = -1;
    return 0;
}

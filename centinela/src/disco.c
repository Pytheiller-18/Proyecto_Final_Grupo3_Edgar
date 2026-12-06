/* =============================================================================
 *  disco.c  -  MODULO 4: planificacion de disco
 *  Todas devuelven el MOVIMIENTO TOTAL del cabezal, en cilindros.
 * ============================================================================= */
#include "centinela.h"
#include <stdlib.h>

int disco_fcfs(const uint16_t *pet, int n, int cabeza) {
    /* ===================== TODO-6a  (el mas facil: empiece por aqui) ======= */
    (void)pet; (void)n; (void)cabeza;
    return -1;
}

int disco_sstf(const uint16_t *pet, int n, int cabeza) {
    /* ===================== TODO-6b ===========================================
     * Siempre la peticion mas cercana entre las pendientes.
     * Desempate: a igual distancia, el cilindro MENOR.
     * No modifique el arreglo pet: es const. Lleve usted el control de cuales
     * ya atendio.
     * ======================================================================== */
    (void)pet; (void)n; (void)cabeza;
    return -1;
}

int disco_scan(const uint16_t *pet, int n, int cabeza, int cilindros) {
    /* ===================== TODO-6c ===========================================
     * SCAN en la variante que se evalua:
     *   - el cabezal se mueve PRIMERO hacia cilindros menores;
     *   - llega hasta el cilindro 0 AUNQUE no haya peticiones alli;
     *   - alli invierte y atiende el resto subiendo.
     * Hay otras variantes de SCAN igual de validas en la literatura. Esta es
     * la que se verifica. Si usted implementa otra, su numero no va a
     * coincidir aunque su codigo este bien: por eso la especificacion la fija.
     * ======================================================================== */
    (void)pet; (void)n; (void)cabeza; (void)cilindros;
    return -1;
}

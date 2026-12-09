/* =============================================================================
 *  disco.c  -  MODULO 4: planificacion de disco
 *  Todas devuelven el MOVIMIENTO TOTAL del cabezal, en cilindros.
 * ============================================================================= */
#include "centinela.h"
#include <stdlib.h>

int disco_fcfs(const uint16_t *pet, int n, int cabeza) {
    /* ===================== TODO-6a  (el mas facil: empiece por aqui) ======= */
    int total = 0;
    int actual = cabeza;

for (int i = 0; i < n; i++) {
    total += abs((int)pet[i] - actual);     /* distancia entre 'actual' y pet[i], siempre positiva */
    actual = pet[i];     /* el cabezal queda donde atendio la peticion */
     
} 
    return total;
}

int disco_sstf(const uint16_t *pet, int n, int cabeza) {
    /* ===================== TODO-6b ===========================================
     * Siempre la peticion mas cercana entre las pendientes.
     * Desempate: a igual distancia, el cilindro MENOR.
     * No modifique el arreglo pet: es const. Lleve usted el control de cuales
     * ya atendio.
     * ======================================================================== */
   int total = 0;
   int pos = cabeza;
   int atendida[CNT_MAX_DISCO] = {0};

    for (int paso = 0; paso < n; paso++) {
     int mejor_idx = -1;
     int mejor_dist = 0;

    for (int j = 0; j < n; j++) {
        if (atendida[j]) continue;
        int dist = abs((int)pet[j] - pos);
        if (mejor_idx == -1 || dist < mejor_dist ||
            (dist == mejor_dist && pet[j] < pet[mejor_idx])) {
            mejor_idx = j;
            mejor_dist = dist;
        }
    }
    total += mejor_dist;        /* sumar la distancia de la elegida */
    pos = pet[mejor_idx];           /* el cabezal queda en la elegida */
    atendida[mejor_idx] = 1;   /* marcarla como atendida */
}
return total;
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
   (void)cilindros;    /* esta variante no usa el tamano del disco */

int mayor = -1;     /* mayor peticion pendiente por encima del cabezal */
for (int j = 0; j < n; j++)
    if (pet[j] > cabeza && (int)pet[j] > mayor)
        mayor = pet[j];

int total = cabeza;               /* bajar de cabeza hasta el cilindro 0 */
if (mayor != -1) total += mayor; /* subir de 0 hasta la peticion mas alta */
return total;
}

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

/*int mem_reemplazo(const uint8_t *ref, int n, int marcos, Politica p) {
     * ===================== TODO-5a ===========================================
     * Un solo recorrido de la cadena, tres criterios de victima:
     *   POL_FIFO    -> la que entro hace mas tiempo (ojo: entrar NO es usar;
     *                  un acierto de pagina no renueva nada en FIFO)
     *   POL_LRU     -> la usada hace mas tiempo (aqui el acierto SI renueva)
     *   POL_OPTIMO  -> la de proximo uso mas lejano, mirando ref[i+1..n-1]
     *
     * La diferencia entre FIFO y LRU son dos lineas, y es la diferencia que
     * le van a pedir que explique en la defensa.
     * ======================================================================== 
    (void)ref; (void)n; (void)marcos; (void)p;
    return -1;
}*/

int mem_reemplazo(const uint8_t *ref, int n, int marcos, Politica p) {
    if (!ref || n <= 0 || marcos <= 0 || marcos > 16) {
        return 0;
    }
    int marco[16];
    int instante[16];
    for (int k = 0; k < marcos; k++) {
        marco[k] = -1;
        instante[k] = -1;
    }
    int fallos = 0;
    for (int i = 0; i < n; i++) {
        int pagina = (int)ref[i];
        /* 1. Verificar si la pagina ya esta en algun marco (acierto) */
        int pos = -1;
        for (int k = 0; k < marcos; k++) {
            if (marco[k] == pagina) {
                pos = k;
                break;
            }
        }
        /*if (pos != -1) {
             En POL_FIFO un acierto NO renueva instante[pos]
            (void)p;
            continue;
        }*/
        if (pos != -1) {
            if (p == POL_LRU) {

                instante[pos] = i;
            }

            continue;
        }

        /* 2. Fallo de pagina */
        fallos++;

        /* Buscar primer marco vacio por indice creciente (0, 1, 2...) */
        int libre = -1;
        for (int k = 0; k < marcos; k++) {
            if (marco[k] == -1) {
                libre = k;
                break;
            }
        }
        if (libre != -1) {
            marco[libre] = pagina;
            instante[libre] = i;
        /*} else {
            Marcos llenos: en FIFO sale el que tenga MENOR instante[k]
            int victima = 0;
            for (int k = 1; k < marcos; k++) {
                if (instante[k] < instante[victima]) {
                    victima = k;
                }
            }
            marco[victima] = pagina;
            instante[victima] = i;
        }*/
        } else {
            int victima = 0;
            if (p == POL_OPTIMO) {
                /* Buscar la pagina cuyo proximo uso en ref[i+1..n-1] este mas lejos */
                int mas_lejano = -1;
                for (int k = 0; k < marcos; k++) {
                    int proximo = n; /* n = no vuelve a aparecer (infinito) */
            	    for (int j = i + 1; j < n; j++) {
                        if ((int)ref[j] == marco[k]) {
                            proximo = j;
                            break;
                        }
                    }
                    /* Estricto (>): si empatan en infinito, gana el menor indice k */
                    if (proximo > mas_lejano) {
                        mas_lejano = proximo;
                        victima = k;
                    }
                }
            } else {
                /* POL_FIFO y POL_LRU: sale el de menor instante[k] */
                for (int k = 1; k < marcos; k++) {
                    if (instante[k] < instante[victima]) {
			victima = k;
                    }

                }

            }

            marco[victima] = pagina;

            instante[victima] = i;

        }
    }

    return fallos;

}




/*int mem_belady(const uint8_t *ref, int n, int marcos, int *fallos_m, int *fallos_m1) {
     * ===================== TODO-5b ===========================================
     * Corra FIFO con 'marcos' y con 'marcos+1'. Devuelva 1 si con MAS marcos
     * hay MAS fallos (la anomalia de Belady), 0 si no.
     *
     * Con muchas semillas la anomalia NO aparece. Si la suya no la tiene,
     * reportar "No" es la respuesta correcta: no fuerce el resultado.
     * ======================================================================== 
    (void)ref; (void)n; (void)marcos;
    if (fallos_m) *fallos_m = -1;
    if (fallos_m1) *fallos_m1 = -1;
    return 0;
}*/
int mem_belady(const uint8_t *ref, int n, int marcos, int *fallos_m, int *fallos_m1) {
    int fm  = mem_reemplazo(ref, n, marcos, POL_FIFO);
    int fm1 = mem_reemplazo(ref, n, marcos + 1, POL_FIFO);

    if (fallos_m)  *fallos_m  = fm;
    if (fallos_m1) *fallos_m1 = fm1;

    return (fm1 > fm) ? 1 : 0;
}

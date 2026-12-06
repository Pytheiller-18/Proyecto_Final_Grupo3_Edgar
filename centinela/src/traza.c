/* =============================================================================
 *  traza.c  -  La salida verificable
 *  ESTE ARCHIVO ESTA COMPLETO. No lo modifique. Uselo.
 *
 *  Todo lo que su programa reporta sale por aqui, a la vez por pantalla y por
 *  traza.txt. Si usted imprime resultados con printf por su cuenta, el
 *  verificador no los ve y el modulo no se califica aunque el calculo este
 *  bien. Esa es la razon de que exista este modulo.
 * ============================================================================= */
#include "centinela.h"
#include <stdlib.h>

static FILE *g_traza = NULL;
static uint64_t g_doc = 0;

int traza_abrir(uint64_t documento, const char *ruta) {
    g_doc = documento;
    g_traza = fopen(ruta, "w");
    return g_traza ? CNT_OK : CNT_ERR_ARCHIVO;
}

void traza_emitir(const char *modulo, const char *clave, const char *valor) {
    printf("CNT|%llu|%s|%s|%s\n", (unsigned long long)g_doc, modulo, clave, valor);
    if (g_traza) {
        fprintf(g_traza, "CNT|%llu|%s|%s|%s\n",
                (unsigned long long)g_doc, modulo, clave, valor);
        fflush(g_traza);
    }
}

void traza_emitir_num(const char *modulo, const char *clave, long valor) {
    char buf[32];
    snprintf(buf, sizeof buf, "%ld", valor);
    traza_emitir(modulo, clave, buf);
}

void traza_emitir_real(const char *modulo, const char *clave, double valor) {
    char buf[32];
    snprintf(buf, sizeof buf, "%.2f", valor);
    traza_emitir(modulo, clave, buf);
}

void traza_cerrar(void) {
    if (g_traza) { fclose(g_traza); g_traza = NULL; }
}

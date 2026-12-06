/* =============================================================================
 *  semilla.c  -  MODULO 1: cargar y validar centinela.dat
 *
 *  Lo que ya esta hecho:  la apertura del archivo y los lectores de enteros.
 *  Lo que falta (TODO-1 y TODO-2): leer la cabecera en el orden correcto,
 *  validar el checksum y armar la tabla de procesos.
 *
 *  La disposicion exacta de los bytes esta en la ESPECIFICACION, tabla 2.
 *  No la adivine: leala. Y no use fread() sobre una struct completa: el
 *  compilador mete relleno entre los campos y los desplazamientos no van a
 *  coincidir. Esa es justamente la trampa.
 * ============================================================================= */
#include "centinela.h"
#include <stdlib.h>
#include <string.h>

/* --- lectores de enteros little-endian, byte a byte ----------------------- */
static int leer_u8(FILE *f, uint8_t *v) {
    int c = fgetc(f);
    if (c == EOF) return -1;
    *v = (uint8_t)c;
    return 0;
}

static int leer_u16(FILE *f, uint16_t *v) {
    uint8_t a, b;
    if (leer_u8(f, &a) || leer_u8(f, &b)) return -1;
    *v = (uint16_t)a | ((uint16_t)b << 8);
    return 0;
}

static int leer_u32(FILE *f, uint32_t *v) {
    uint16_t a, b;
    if (leer_u16(f, &a) || leer_u16(f, &b)) return -1;
    *v = (uint32_t)a | ((uint32_t)b << 16);
    return 0;
}

static int leer_u64(FILE *f, uint64_t *v) {
    uint32_t a, b;
    if (leer_u32(f, &a) || leer_u32(f, &b)) return -1;
    *v = (uint64_t)a | ((uint64_t)b << 32);
    return 0;
}

/* --------------------------------------------------------------------------
 *  FNV-1a de 32 bits.
 *  La especificacion (seccion 4.2) da las dos constantes y el orden de las
 *  operaciones. Son cuatro lineas; el problema no es escribirlas sino saber
 *  SOBRE QUE BYTES se calculan.
 * -------------------------------------------------------------------------- */
uint32_t fnv1a32(const uint8_t *datos, size_t n) {
    /* ===================== TODO-2a ===========================================
     * Implemente FNV-1a de 32 bits.
     * Pista: el valor inicial y el multiplicador estan en la especificacion.
     * ======================================================================== */
    (void)datos; (void)n;
    return 0;
}

/* -------------------------------------------------------------------------- */
int cargar_semilla(const char *ruta, Semilla *s) {
    FILE *f = fopen(ruta, "rb");
    if (!f) return CNT_ERR_ARCHIVO;

    memset(s, 0, sizeof(*s));

    char magic[4];
    if (fread(magic, 1, 4, f) != 4) { fclose(f); return CNT_ERR_TRUNCADA; }
    if (memcmp(magic, "CNTL", 4) != 0) { fclose(f); return CNT_ERR_MAGIC; }

    uint16_t version;
    if (leer_u16(f, &version)) { fclose(f); return CNT_ERR_TRUNCADA; }
    if (version != 1) { fclose(f); return CNT_ERR_VERSION; }

    /* n_tareas y documento van resueltos, como ejemplo del patron que debe
     * seguir con los demas campos. Fijese en que se lee EN EL ORDEN del
     * archivo: si se salta uno, todo lo que sigue sale corrido. */
    if (leer_u16(f, &s->n_tareas))  { fclose(f); return CNT_ERR_TRUNCADA; }
    if (leer_u64(f, &s->documento)) { fclose(f); return CNT_ERR_TRUNCADA; }

    /* ===================== TODO-1 ============================================
     * Lea el resto de la cabecera EN EL ORDEN de la tabla 2 de la
     * especificacion y guardelo en los campos de *s.
     *
     * Quedan 9 campos. Ojo con dos cosas:
     *   - el checksum que trae el archivo hay que guardarlo aparte: NO es un
     *     campo de Semilla, es lo que se va a comparar en el TODO-2b;
     *   - hay 4 bytes en la cabecera que son cuatro campos de 1 byte, no un
     *     entero de 32 bits.
     *
     * Si al terminar la cabecera ftell(f) no vale exactamente 44, algo quedo
     * mal leido y TODO lo demas va a salir corrido.
     * ======================================================================== */

    /* ===================== TODO-2b ===========================================
     * Valide el checksum.
     *   1. Averigue el tamano del cuerpo (desde el byte 44 hasta el final).
     *   2. Lealo a un buffer.
     *   3. Calculelo con fnv1a32() y comparelo con el que trae la cabecera.
     *   4. Si no coincide: fclose y return CNT_ERR_CHECKSUM.
     * Hagalo ANTES de interpretar el cuerpo: un archivo corrupto no se
     * interpreta, se rechaza.
     * ======================================================================== */

    /* ===================== TODO-1b ===========================================
     * Interprete el cuerpo y arme la TABLA DE PROCESOS como lista enlazada:
     *   - n_tareas registros de 8 bytes: id u8, llegada u16, rafaga u16,
     *     prioridad u8, afinidad u8, relleno u8;
     *   - n_ref bytes con la cadena de referencia;
     *   - n_disco enteros u16 con las peticiones de disco.
     *
     * Cada Tarea se reserva con malloc() y se enlaza por sig_tabla, EN EL
     * MISMO ORDEN en que aparece en el archivo. Inicialice restante, espera
     * y fin. sig_cola arranca en NULL.
     *
     * Si malloc() falla, libere lo que ya reservo antes de devolver el error.
     * ======================================================================== */

    fclose(f);
    return CNT_OK;
}

/* -------------------------------------------------------------------------- */
void liberar_semilla(Semilla *s) {
    /* ===================== TODO-1c ===========================================
     * Recorra la tabla liberando cada nodo. Cuidado con el error clasico:
     * si hace free(t) y despues lee t->sig_tabla, esta leyendo memoria
     * liberada. Compruebelo con valgrind.
     * ======================================================================== */
    (void)s;
}

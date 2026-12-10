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
      
     //Cambiamos por la funcion previamente probada en la tarea 1.3
     uint32_t h = 0x811C9DC5u;
    for (size_t i = 0; i < n; i++) {
        h ^= datos[i];
        h *= 0x01000193u;
    }
    return h;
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
/*-----------------------Nuevas Lineas ----------------------------------------*/
    if (leer_u16(f, &s->quantum)) { fclose(f); return CNT_ERR_TRUNCADA; } //quantum
    if (leer_u16(f, &s->marcos))  { fclose(f); return CNT_ERR_TRUNCADA; }  //marcos

    if (leer_u16(f, &s->n_ref)) { fclose(f); return CNT_ERR_TRUNCADA; }   // n_ref
    if (leer_u16(f, &s->n_disco)) { fclose(f); return CNT_ERR_TRUNCADA; }   // n_disco

    if (leer_u16(f, &s->cabeza)) { fclose(f); return CNT_ERR_TRUNCADA; }   // cabeza
    if (leer_u16(f, &s->cilindros)) { fclose(f); return CNT_ERR_TRUNCADA; }   // cilindros

    if (leer_u32(f, &s->cuota_kb)) { fclose(f); return CNT_ERR_TRUNCADA; }   // cuota_kb
    uint32_t checksum_cab;
    if (leer_u32(f, &checksum_cab)) { fclose(f); return CNT_ERR_TRUNCADA; }  //

    if (leer_u8(f, &s->minutos_cron)) { fclose(f); return CNT_ERR_TRUNCADA; }   // minutos_cron
    if (leer_u8(f, &s->n_sensores)) { fclose(f); return CNT_ERR_TRUNCADA; }   // n_sensores

    if (leer_u8(f, &s->capacidad)) { fclose(f); return CNT_ERR_TRUNCADA; }   // Capacidad 
    if (leer_u8(f, &s->mutacion)) { fclose(f); return CNT_ERR_TRUNCADA; }   // mutacion

    if (leer_u32(f, &s->lecturas)) { fclose(f); return CNT_ERR_TRUNCADA; }   // lecturas

    if (ftell(f) != 44L) { fclose(f); return CNT_ERR_TRUNCADA; }

    /*----------------------------------------------------------------------------------------------------*/
    
 /* ---- Validacion del cuerpo (TODO-2b) ------------------------------------
     * Se hace ANTES de interpretar el cuerpo: un archivo corrupto se rechaza,
     * no se interpreta. Asi no se reserva memoria sobre datos en los que no
     * se confia (p. ej. un n_tareas corrupto de 60000). */

    /* Cuantos bytes DEBE tener el cuerpo segun la cabecera:
     * n_tareas registros de 8 bytes + n_ref bytes + n_disco enteros de 2 bytes. */
    size_t esperado = (size_t)s->n_tareas * 8u
                    + (size_t)s->n_ref
                    + (size_t)s->n_disco * 2u;

    /* Tamano real del archivo: ir al final y preguntar en que posicion estoy. */
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return CNT_ERR_TRUNCADA; }
    long total = ftell(f);

    /* Si el archivo es mas corto que cabecera (44) + cuerpo esperado,
     * la semilla esta truncada (codigo 6). */
    if (total < 0 || (size_t)total < 44 + esperado) { fclose(f); return CNT_ERR_TRUNCADA; }

     /* El cuerpo real va del byte 44 hasta el final del archivo.
     * Se vuelve al byte 44 para leerlo desde ahi. */
    size_t tam_cuerpo = (size_t)total - 44;
    if (fseek(f, 44L, SEEK_SET) != 0) { fclose(f); return CNT_ERR_TRUNCADA; }

    /* Buffer temporal con todo el cuerpo: el checksum se calcula sobre estos bytes. */
    uint8_t *buf = malloc(tam_cuerpo);
    if (!buf) { fclose(f); return CNT_ERR_RECURSO; }

    /* Si fread trae menos bytes de los pedidos, el archivo esta truncado.
     * En cada salida de error se libera el buffer y se cierra el archivo. */
    if (fread(buf, 1, tam_cuerpo, f) != tam_cuerpo) {
        free(buf); fclose(f); return CNT_ERR_TRUNCADA;
    }

    /* Se calcula el FNV-1a del cuerpo y se compara con el que trae la cabecera.
     * Si no coinciden, el archivo fue alterado: codigo 5. */
    if (fnv1a32(buf, tam_cuerpo) != checksum_cab) {
        free(buf); fclose(f); return CNT_ERR_CHECKSUM;
    }

    /* El buffer ya cumplio su funcion: la tabla se arma leyendo de f, no de buf. */
    free(buf);

    /* Limites maximos: los arreglos de Semilla (referencias, peticiones) tienen
     * tamano fijo. Si la cabecera declara mas, se rechaza para no escribir
     * fuera de ellos al leer el cuerpo. */
    if (s->n_tareas > CNT_MAX_TAREAS || s->n_ref > CNT_MAX_REF ||
        s->n_disco > CNT_MAX_DISCO || s->marcos > CNT_MAX_MARCOS) {
        fclose(f); return CNT_ERR_TRUNCADA;
    }

    /* Reposicionar en el byte 44 para que la lectura del cuerpo (Tarea 1.6)
     * empiece desde el principio. */
    if (fseek(f, 44L, SEEK_SET) != 0) { fclose(f); return CNT_ERR_TRUNCADA; }
    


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




    /* ---- Cuerpo, parte 1: tabla de procesos (TODO-1b) ----------------------
     * La tabla es una lista enlazada: cada tarea es un nodo reservado con
     * malloc y se enlaza por sig_tabla, en el MISMO orden del archivo.
     * 'ultimo_tabla' recuerda el ultimo nodo para poder enganchar el siguiente
     * sin recorrer la lista desde el principio cada vez. */
        Tarea *ultimo_tabla = NULL;

    for (uint16_t i = 0; i < s->n_tareas; i++) {
        uint8_t  id, prioridad, afinidad, relleno;
        uint16_t llegada, rafaga;

         /* Cada tarea ocupa 8 bytes en el archivo. Se lee campo por campo (no con
         * un solo fread sobre la struct) porque el compilador mete relleno y
         * los desplazamientos no coincidirian (Tarea 1.2). El ultimo byte
         * (relleno) se lee y se descarta, pero hay que leerlo para avanzar. */

        if (leer_u8(f, &id)         || leer_u16(f, &llegada) ||
            leer_u16(f, &rafaga)    || leer_u8(f, &prioridad) ||
            leer_u8(f, &afinidad)   || leer_u8(f, &relleno)) {
            /* Si falta un byte: liberar los nodos ya creados y rechazar. */    
            liberar_semilla(s); fclose(f); return CNT_ERR_TRUNCADA;
        }

        /* Un nodo nuevo por cada tarea. Si malloc falla, se libera lo que ya
         * se reservo antes de devolver el error (sin dejar fugas). */
        Tarea *t = malloc(sizeof(Tarea));
        if (!t) { liberar_semilla(s); fclose(f); return CNT_ERR_RECURSO; }

         /* Campos que vienen del archivo. */
        t->id        = id;
        t->llegada   = llegada;
        t->rafaga    = rafaga;
        t->prioridad = prioridad;
        t->afinidad  = afinidad;
        /* Estado inicial de la simulacion: aun no se ha ejecutado nada.
         * restante = lo que falta de rafaga (arranca igual a la rafaga),
         * espera   = tiempo acumulado en la cola (arranca en 0),
         * fin      = instante en que termino (-1 mientras no ha terminado). */
        t->restante  = (int)rafaga;
        t->espera    = 0;
        t->fin       = -1;

        /* Los enlaces arrancan en NULL: el nodo todavia no apunta a nadie. */
        t->sig_tabla = NULL;
        t->sig_cola  = NULL;

        /* Enganchar al final de la tabla: si ya hay un ultimo nodo, el nuevo
         * va despues de el; si no, es la primera tarea y queda en s->tabla. */
        if (ultimo_tabla) ultimo_tabla->sig_tabla = t;
        else              s->tabla = t;
        ultimo_tabla = t;
    }

     /* ---- Cuerpo, parte 2: cadena de referencia de paginas --------------------
     * n_ref bytes, uno por referencia. Caben en el arreglo porque ya se
     * valido que n_ref <= CNT_MAX_REF. */
    for (uint16_t i = 0; i < s->n_ref; i++) {
        if (leer_u8(f, &s->referencias[i])) {
            liberar_semilla(s); fclose(f); return CNT_ERR_TRUNCADA;
        }
    }

    /* ---- Cuerpo, parte 3: peticiones de disco --------------------------------
     * n_disco enteros de 2 bytes (numeros de cilindro). Tambien caben porque
     * n_disco <= CNT_MAX_DISCO. */
    for (uint16_t i = 0; i < s->n_disco; i++) {
        if (leer_u16(f, &s->peticiones[i])) {
            liberar_semilla(s); fclose(f); return CNT_ERR_TRUNCADA;
        }
    }
    //-----For temporal para pruebas (Se conserva con fines documentativos y referenciales) -----------_--------------------------------------
    //for (Tarea *t = s->tabla; t; t = t->sig_tabla)
     //fprintf(stderr, "T%u lleg=%u raf=%u pri=%u\n",
        //t->id, t->llegada, t->rafaga, t->prioridad);
           // fprintf(stderr, "REF:");   for (int i = 0; i < s->n_ref; i++)   fprintf(stderr, " %u", s->referencias[i]);
           // fprintf(stderr, "\nDISCO:"); for (int i = 0; i < s->n_disco; i++) fprintf(stderr, " %u", s->peticiones[i]);
           // fprintf(stderr, "\n");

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
    //(void)s;
    // Modulo
        if (!s) return;
    Tarea *t = s->tabla;
    while (t != NULL) {
        Tarea *sig = t->sig_tabla;
        free(t);
        t = sig;
    }
    s->tabla = NULL;
}

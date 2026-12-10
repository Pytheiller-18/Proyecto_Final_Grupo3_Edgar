#!/bin/bash
# =============================================================================
#  cuota.sh  -  Gestion de espacio y estructura de directorios  (MODULO 6, RA3+RA4)
#
#  El servidor industrial tiene un disco pequeno. Este guion vigila que el
#  arbol de datos del CENTINELA no pase de la cuota que trae SU semilla.
#
#  USO
#     ./cuota.sh informe        -> cuanto ocupa cada subdirectorio, ordenado
#     ./cuota.sh revisar        -> sale con 0 si cabe en la cuota, 1 si no
#     ./cuota.sh podar          -> borra lo mas viejo hasta volver a caber
#
#  LO QUE DEBE CUMPLIR
#     - La cuota en KB se LEE DE centinela.dat (bytes 28..31, little-endian).
#       Sugerencia: od -An -tu4 -j28 -N4 centinela.dat
#       No la escriba a mano en el guion: con la mutacion de la defensa cambia.
#     - 'informe' usa du y ordena de mayor a menor, con los tamanos legibles.
#     - 'podar' borra por fecha de modificacion, del mas viejo al mas nuevo,
#       y PARA en cuanto vuelve a caber. Nunca borra el directorio raiz ni
#       archivos que esten abiertos por el proceso (compruebelo con lsof o
#       con /proc/<pid>/fd).
#     - Antes de borrar nada, imprime que va a borrar y cuanto libera. Con
#       --forzar no pregunta; sin --forzar, pregunta.
#
#  PREGUNTA DE DEFENSA: por que 'du' y 'df' no dan lo mismo, y cual de los dos
#  es el que hay que mirar para una cuota.
# =============================================================================
set -euo pipefail

RAIZ="${RAIZ:-./datos}"
SEMILLA="${SEMILLA:-centinela.dat}"

uso() { echo "uso: $0 {informe|revisar|podar} [--forzar]" >&2; exit 2; }
[ $# -ge 1 ] || uso

# la cuota sale del binario: 4 bytes a partir del byte 28
CUOTA_KB="$(od -An -tu4 -j28 -N4 "$SEMILLA" | tr -d ' ')"

# KB que ocupa en disco todo el arbol de datos
uso_kb() { du -sk "$RAIZ" | cut -f1; }

# exito si algun proceso tiene abierto el archivo
abierto() {
    local ruta fd
    ruta="$(readlink -f "$1")"
    for fd in /proc/[0-9]*/fd/*; do
        if [ "$(readlink "$fd" 2>/dev/null)" = "$ruta" ]; then
            return 0
        fi
    done
    return 1
}

informe() {
    du -h "$RAIZ" | sort -hr
}

revisar() {
    local usado
    usado="$(uso_kb)"
    echo "$(date '+%F %T') usado=${usado}KB cuota=${CUOTA_KB}KB"
    [ "$usado" -le "$CUOTA_KB" ]
}

podar() {
    local forzar="$1" archivo kb resp
    # la lista va por el descriptor 3 para dejar libre el teclado
    while IFS= read -r -d '' archivo <&3; do
        [ "$(uso_kb)" -gt "$CUOTA_KB" ] || break
        archivo="${archivo#* }"
        if abierto "$archivo"; then
            echo "se omite (abierto): $archivo"
            continue
        fi
        kb="$(du -k "$archivo" | cut -f1)"
        echo "voy a borrar $archivo y libero ${kb}KB"
        if [ "$forzar" != "--forzar" ]; then
            resp=""
            read -r -p "confirma? [s/N] " resp || true
            [ "$resp" = "s" ] || continue
        fi
        rm -- "$archivo"
    done 3< <(find "$RAIZ" -type f -printf '%T@ %p\0' | sort -zn)
    revisar
}

if [ ! -d "$RAIZ" ]; then
    echo "no existe el directorio $RAIZ" >&2
    exit 2
fi

case "$1" in
    informe) informe ;;
    revisar) revisar ;;
    podar)   podar "${2:-}" ;;
    *)       uso ;;
esac

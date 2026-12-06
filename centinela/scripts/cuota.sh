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

# ===================== TODO-10 ===============================================
uso() { echo "uso: $0 {informe|revisar|podar} [--forzar]" >&2; exit 2; }
[ $# -ge 1 ] || uso
case "$1" in
    informe) echo "TODO-10a" ;;
    revisar) echo "TODO-10b" ;;
    podar)   echo "TODO-10c" ;;
    *)       uso ;;
esac

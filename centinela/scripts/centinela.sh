#!/bin/bash
# =============================================================================
#  centinela.sh  -  El guion de operacion del servicio   (MODULO 6, RA4)
#
#  Esto es lo que un administrador escribe de verdad: el programa en C sabe
#  calcular, pero no sabe arrancarse, ni rotar su propio log, ni avisar cuando
#  se muere. Eso es lo que hace este guion.
#
#  USO
#     ./centinela.sh arrancar | parar | estado | recargar | volcar | rotar
#
#  LO QUE DEBE CUMPLIR  (se revisa en la demostracion)
#     - arrancar:  lanza ./centinela <semilla> --residente en segundo plano y
#                  guarda el PID en centinela.pid. Si ya hay uno vivo, NO
#                  lanza otro: avisa y sale con codigo 1.
#     - parar:     manda SIGTERM, ESPERA a que muera (no mas de 10 s) y
#                  comprueba con 'ipcs' que no quedo ningun objeto IPC.
#                  Si a los 10 s sigue vivo, SIGKILL y lo reporta como
#                  apagado sucio.
#     - estado:    dice si esta vivo, desde cuando, y cuanta CPU y memoria
#                  lleva consumida (ps).
#     - recargar:  SIGHUP.      - volcar: SIGUSR1.
#     - rotar:     mueve centinela.log a centinela.log.1 (y .1 a .2, hasta .5)
#                  SIN perder las lineas que el proceso escriba durante la
#                  rotacion. Piense como: un simple 'mv' las pierde.
#
#  REGLAS
#     - set -euo pipefail arriba del todo, y un trap que limpie el archivo de
#       PID si el guion se interrumpe.
#     - Ni un solo 'sleep 1' repartido al azar: si hay que esperar a algo, se
#       espera COMPROBANDO ese algo, con un tope.
#     - Comillas en todas las expansiones. Se revisa con shellcheck.
# =============================================================================
set -euo pipefail

SEMILLA="${SEMILLA:-centinela.dat}"
BIN="${BIN:-./centinela}"
PIDF="${PIDF:-centinela.pid}"
LOG="${LOG:-centinela.log}"

# ===================== TODO-9 ================================================
#  Implemente las seis acciones. Empiece por 'estado', que es la mas facil, y
#  por 'arrancar'. 'rotar' dejela de ultima: es la que tiene la trampa.
# =============================================================================

uso() { echo "uso: $0 {arrancar|parar|estado|recargar|volcar|rotar}" >&2; exit 2; }
[ $# -ge 1 ] || uso

case "$1" in
    arrancar) echo "TODO-9a" ;;
    parar)    echo "TODO-9b" ;;
    estado)   echo "TODO-9c" ;;
    recargar) echo "TODO-9d" ;;
    volcar)   echo "TODO-9e" ;;
    rotar)    echo "TODO-9f" ;;
    *)        uso ;;
esac

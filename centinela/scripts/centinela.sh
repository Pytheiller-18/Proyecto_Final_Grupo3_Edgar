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

# --- funciones de apoyo ----------------------------------------------------

# Exito si el PID guardado es un centinela vivo (no un PID viejo reutilizado).
vivo() {
    [ -f "$PIDF" ] || return 1
    PID="$(cat "$PIDF")"
    [ "$(ps -p "$PID" -o comm= 2>/dev/null)" = "centinela" ]
}

exigir_vivo() {
    if ! vivo; then
        echo "centinela no esta corriendo" >&2
        exit 1
    fi
}

arrancar() {
    if vivo; then
        echo "ya esta corriendo (PID $PID)" >&2
        exit 1
    fi
    local antes
    touch "$LOG"
    antes="$(wc -l < "$LOG")"

    CENTINELA_LOG="$LOG" "$BIN" "$SEMILLA" --residente >/dev/null 2>>"$LOG" &
    PID=$!
    echo "$PID" > "$PIDF"
    trap 'kill "$PID" 2>/dev/null || true; rm -f "$PIDF"; exit 130' INT TERM

    # esperar a que avise que ya instalo las senales (tope: 5 s)
    for _ in $(seq 50); do
        if tail -n +"$((antes + 1))" "$LOG" | grep -q 'centinela: listo'; then
            trap - INT TERM
            echo "arrancado (PID $PID)"
            return 0
        fi
        kill -0 "$PID" 2>/dev/null || break
        sleep 0.1
    done
    kill "$PID" 2>/dev/null || true
    rm -f "$PIDF"
    echo "no arranco; revise $LOG" >&2
    exit 1
}

parar() {
    exigir_vivo
    kill -TERM "$PID"
    for _ in $(seq 100); do
        kill -0 "$PID" 2>/dev/null || break
        sleep 0.1
    done
    if kill -0 "$PID" 2>/dev/null; then
        kill -KILL "$PID"
        rm -f "$PIDF"
        echo "apagado sucio: hubo que usar SIGKILL" >&2
        exit 1
    fi
    rm -f "$PIDF"

    local mem sem
    mem="$(ipcs -m | grep -c '^0x00000000' || true)"
    sem="$(ipcs -s | grep -c '^0x00000000' || true)"
    echo "detenido. IPC vivos: memoria=$mem semaforos=$sem"
    [ "$mem" -eq 0 ] && [ "$sem" -eq 0 ]
}

estado() {
    if vivo; then
        ps -p "$PID" -o pid,etime,pcpu,pmem,comm
    else
        echo "centinela no esta corriendo"
    fi
}

# Renombra los logs y pide al proceso (SIGHUP) que reabra el suyo. Hasta que lo
# reabre sigue escribiendo en el renombrado, asi que no se pierde ninguna linea.
rotar() {
    if [ ! -f "$LOG" ]; then
        echo "no hay $LOG que rotar" >&2
        exit 1
    fi
    local i
    for i in 4 3 2 1; do
        if [ -f "$LOG.$i" ]; then
            mv "$LOG.$i" "$LOG.$((i + 1))"
        fi
    done
    mv "$LOG" "$LOG.1"
    touch "$LOG"
    if vivo; then
        kill -HUP "$PID"
    fi
    echo "log rotado"
}

uso() { echo "uso: $0 {arrancar|parar|estado|recargar|volcar|rotar}" >&2; exit 2; }
[ $# -ge 1 ] || uso

case "$1" in
    arrancar) arrancar ;;
    parar)    parar ;;
    estado)   estado ;;
    recargar) exigir_vivo; kill -HUP "$PID";  echo "SIGHUP enviado" ;;
    volcar)   exigir_vivo; kill -USR1 "$PID"; echo "SIGUSR1 enviado" ;;
    rotar)    rotar ;;
    *)        uso ;;
esac

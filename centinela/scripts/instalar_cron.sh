#!/bin/bash
# =============================================================================
#  instalar_cron.sh  -  Automatizacion periodica  (MODULO 6, RA4)
#
#  LO QUE DEBE HACER
#     Instalar en el crontab del usuario UNA entrada que corra
#     'cuota.sh revisar' cada N minutos, donde N es el campo minutos_cron de
#     SU semilla (byte 36 de centinela.dat).
#
#  LO QUE SE REVISA
#     - La entrada se instala SIN borrar las demas entradas del crontab.
#       ('crontab -' sobre un archivo nuevo las borra todas. Esa es la trampa.)
#     - Es idempotente: correrlo tres veces deja UNA sola entrada, no tres.
#       Use una marca de comentario para reconocer la suya.
#     - Redirige la salida a un log con fecha, no a /dev/null: un cron mudo es
#       un cron que nadie sabe si corrio.
#     - './instalar_cron.sh --quitar' deja el crontab como estaba.
#     - La expresion de cron debe ser correcta para N que NO divide a 60
#       (por ejemplo N=7). Piense que significa '*/7' en el campo de minutos
#       y si de verdad es "cada 7 minutos". Esa discusion va en BITACORA.md.
# =============================================================================
set -euo pipefail

MARCA="# CENTINELA"
# cron no arranca en esta carpeta: se guarda la ruta completa del proyecto
DIR="$(cd "$(dirname "$0")/.." && pwd)"
SEMILLA="${SEMILLA:-$DIR/centinela.dat}"

TMP="$(mktemp)"
trap 'rm -f "$TMP"' EXIT

# copia del crontab actual sin nuestra linea (las demas se conservan)
crontab -l 2>/dev/null | grep -vF "$MARCA" > "$TMP" || true

if [ "${1:-}" = "--quitar" ]; then
    crontab "$TMP"
    echo "entrada de CENTINELA quitada"
    exit 0
fi

# minutos_cron es el byte 36 de la semilla
N="$(od -An -tu1 -j36 -N1 "$SEMILLA" | tr -d ' ')"
if [ -z "$N" ] || [ "$N" -eq 0 ]; then
    echo "minutos_cron invalido" >&2
    exit 1
fi

ORDEN="cd '$DIR' && SEMILLA='$SEMILLA' ./scripts/cuota.sh revisar >> cuota_cron.log 2>&1"

if [ "$N" -lt 60 ] && [ $((60 % N)) -eq 0 ]; then
    LINEA="*/$N * * * * $ORDEN $MARCA"
else
    # N no divide a 60: se despierta cada minuto y corre solo cada N minutos
    # (en crontab el signo % se escribe \%)
    LINEA="* * * * * [ \$((\$(date +\\%s) / 60 \\% $N)) -eq 0 ] && $ORDEN $MARCA"
fi

mkdir -p "$DIR/datos"
printf '%s\n' "$LINEA" >> "$TMP"
crontab "$TMP"
echo "instalado: $LINEA"

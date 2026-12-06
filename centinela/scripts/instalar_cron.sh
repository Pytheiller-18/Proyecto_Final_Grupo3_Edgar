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
# ===================== TODO-11 ===============================================
echo "TODO-11"

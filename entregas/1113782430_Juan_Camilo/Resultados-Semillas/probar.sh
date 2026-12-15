#!/bin/bash

# Usa el argumento que le pases; si no pasas ninguno, usa la semilla de Juan
# Otras semillas: 1026158102 (Ana) y 1113781750 (Heiller)
S="${1:-1113782430}"
ARCHIVO="resultados_${S}.txt"

{
    echo "=========================================="
    echo "  REPORTE DE PRUEBAS"
    echo "  ID / Semilla : $S"
    echo "  Fecha        : $(date '+%Y-%m-%d %H:%M:%S')"
    echo "=========================================="
    echo ""

    echo ">>> Copiando archivos de semilla_$S y compilando..."
    cp ../semillas/semilla_"$S"/* .
    make limpiar && make || exit 1

    echo -e "\n--- [1] ./centinela centinela.dat ---"
    ./centinela centinela.dat ; echo "-> $?"

    echo -e "\n--- [2] make pruebas ---"
    make pruebas

    echo -e "\n--- [3] make fugas ---"
    make fugas

    echo -e "\n--- [4] make carrera ---"
    make carrera

    echo -e "\n--- [5] make ipc-limpio ---"
    make ipc-limpio

    echo -e "\n--- [6] ./centinela centinela_CORRUPTA.dat ---"
    ./centinela centinela_CORRUPTA.dat ; echo "-> $?"

} 2>&1 | tee "$ARCHIVO"

echo -e "\nResultados guardados en: $ARCHIVO"

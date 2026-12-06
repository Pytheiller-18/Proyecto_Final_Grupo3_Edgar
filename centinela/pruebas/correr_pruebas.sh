#!/bin/bash
# =============================================================================
#  correr_pruebas.sh  -  Las pruebas de caja blanca que usted puede correr solo
#
#  Son las MISMAS que corre el docente. Si estas pasan, la parte automatica
#  de su nota esta practicamente asegurada; si alguna falla, sabe exactamente
#  donde mirar. Corralas a menudo, no al final.
#
#     make pruebas
# =============================================================================
set -uo pipefail
cd "$(dirname "$0")/.."

V=$'\033[32m'; R=$'\033[31m'; A=$'\033[33m'; G=$'\033[0m'
ok(){   printf '  %sOK %s %s\n' "$V" "$G" "$1"; }
mal(){  printf '  %sMAL%s %s\n' "$R" "$G" "$1"; FALLOS=$((FALLOS+1)); }
avis(){ printf '  %sOJO%s %s\n' "$A" "$G" "$1"; }
FALLOS=0

echo "=============================================================="
echo " PRUEBAS DE CAJA BLANCA  -  proyecto CENTINELA"
echo "=============================================================="

# --- 1. invariante estructural de la cola de listos ------------------------
echo
echo "[1] Modulo 2: la cola de listos no son copias"
if [ -x pruebas/prueba_invariante ]; then
    ./pruebas/prueba_invariante && ok "invariante estructural" || mal "invariante estructural"
else
    avis "pruebas/prueba_invariante no esta compilado (make pruebas)"
fi

# --- 2. codigos de salida ante semillas malas ------------------------------
echo
echo "[2] Modulo 1: codigos de salida ante semillas invalidas"
T=$(mktemp -d)
trap 'rm -rf "$T"' EXIT
if [ ! -f centinela.dat ]; then
    avis "no hay centinela.dat en este directorio: saltando el grupo 2"
else
    cp centinela.dat "$T/buena.dat"
    head -c $(( $(stat -c%s centinela.dat) / 2 )) centinela.dat > "$T/truncada.dat"
    { printf 'XXXX'; tail -c +5 centinela.dat; } > "$T/magic.dat"
    # checksum roto: le cambiamos un byte al cuerpo, no a la cabecera
    cp centinela.dat "$T/chk.dat"
    printf '\xFF' | dd of="$T/chk.dat" bs=1 seek=50 count=1 conv=notrunc status=none

    probar() {  # probar <archivo> <codigo esperado> <descripcion>
        ./centinela "$1" >/dev/null 2>&1
        local c=$?
        if [ "$c" -eq "$2" ]; then ok "$3 -> sale con $2"
        else mal "$3 -> salio con $c, esperaba $2"; fi
    }
    probar "$T/no_existe.dat" 2 "archivo que no existe"
    probar "$T/magic.dat"     3 "magic invalido"
    probar "$T/chk.dat"       5 "checksum invalido"
    probar "$T/truncada.dat"  6 "archivo truncado"
    ./centinela "$T/buena.dat" --solo-mem >/dev/null 2>&1
    [ $? -eq 0 ] && ok "semilla valida -> sale con 0" || mal "semilla valida -> no salio con 0"
fi

# --- 3. la traza existe y tiene el formato --------------------------------
echo
echo "[3] Traza: formato CNT|documento|modulo|clave|valor"
if [ -f traza.txt ]; then
    n=$(grep -cE '^CNT\|[0-9]+\|[A-Z]+\|[a-z_0-9]+\|' traza.txt || true)
    if [ "$n" -ge 1 ]; then ok "$n lineas con el formato correcto"
    else mal "traza.txt existe pero ninguna linea cumple el formato"; fi
    sucias=$(grep -cvE '^CNT\|' traza.txt || true)
    [ "$sucias" -gt 0 ] && avis "$sucias linea(s) que no son CNT|... en traza.txt"
else
    avis "todavia no hay traza.txt (corra ./centinela centinela.dat)"
fi

# --- 4. determinismo: dos corridas, la misma traza -------------------------
echo
echo "[4] Determinismo de los modulos de simulacion"
if [ -f centinela.dat ]; then
    ./centinela centinela.dat --solo-cpu  >/dev/null 2>&1; cp traza.txt "$T/t1" 2>/dev/null
    ./centinela centinela.dat --solo-cpu  >/dev/null 2>&1; cp traza.txt "$T/t2" 2>/dev/null
    if [ -f "$T/t1" ] && cmp -s "$T/t1" "$T/t2"; then
        ok "CPU: dos corridas dan exactamente lo mismo"
    else
        mal "CPU: dos corridas dan distinto -> hay estado sin reiniciar"
    fi
fi

# --- 5. la condicion de carrera del modulo 5 -------------------------------
echo
echo "[5] Modulo 5: 10 corridas de la telemetria"
if [ -f centinela.dat ]; then
    # la suma correcta se calcula DEL BINARIO, no se escribe a mano:
    #   cada sensor s (1..N) produce los valores s*1000000 + k, con k en 0..L-1
    N=$(od -An -tu1 -j37 -N1 centinela.dat | tr -d ' ')
    L=$(od -An -tu4 -j40 -N4 centinela.dat | tr -d ' ')
    CORRECTA=$(awk -v n="$N" -v l="$L" 'BEGIN{
        printf "%d", l*1000000*(n*(n+1)/2) + n*(l*(l-1)/2) }')
    ESPERADAS=$(( N * L ))
    echo "       su semilla: $N sensores x $L lecturas"
    echo "       suma correcta: $CORRECTA   elementos: $ESPERADAS"

    sumas=$(for i in $(seq 10); do
                ./centinela centinela.dat --solo-ipc 2>/dev/null \
                | awk -F'|' '$3=="IPC" && $4=="suma"{print $5}'
            done)
    distintas=$(echo "$sumas" | sort -u | wc -l)
    cuenta=$(echo "$sumas" | grep -c . || true)
    primera=$(echo "$sumas" | head -1)

    if [ "$cuenta" -eq 0 ]; then
        avis "el modulo 5 todavia no emite IPC|suma"
    elif [ "$primera" = "0" ] && [ "$distintas" -eq 1 ]; then
        mal "la suma da 0 en las 10 corridas: el modulo 5 no esta lanzando nada"
        echo "         (lo mas probable: el modulo 1 todavia no lee n_sensores)"
    elif [ "$distintas" -ne 1 ]; then
        mal "$distintas sumas distintas en 10 corridas -> la carrera sigue viva"
        echo "$sumas" | sort -u | sed 's/^/         /'
    elif [ "$primera" != "$CORRECTA" ]; then
        mal "las 10 corridas coinciden entre si ($primera) pero NO con la correcta"
        echo "         esperaba $CORRECTA: la carrera esta tapada, no arreglada"
    else
        ok "las 10 corridas dan la suma correcta ($CORRECTA)"
    fi
fi

# --- 6. objetos IPC huerfanos ---------------------------------------------
echo
echo "[6] Modulo 5: limpieza de objetos IPC"
m=$(ipcs -m 2>/dev/null | grep -c '^0x00000000' || true)
s=$(ipcs -s 2>/dev/null | grep -c '^0x00000000' || true)
if [ "$m" -eq 0 ] && [ "$s" -eq 0 ]; then
    ok "no quedan segmentos ni semaforos huerfanos"
else
    mal "quedaron $m segmento(s) y $s arreglo(s) de semaforos sin liberar"
    echo "         limpielos con: ipcs -m | awk '\$1==\"0x00000000\"{print \$2}' | xargs -r -n1 ipcrm -m"
fi

# --- 7. shellcheck ---------------------------------------------------------
echo
echo "[7] Guiones de shell"
if command -v shellcheck >/dev/null 2>&1; then
    if shellcheck -S warning scripts/*.sh >/dev/null 2>&1; then
        ok "shellcheck sin avisos de nivel warning o superior"
    else
        mal "shellcheck encontro problemas:"
        shellcheck -S warning scripts/*.sh 2>&1 | head -20 | sed 's/^/         /'
    fi
else
    avis "shellcheck no esta instalado (sudo apt install shellcheck)"
fi

echo
echo "=============================================================="
if [ "$FALLOS" -eq 0 ]; then
    printf ' %sTODAS LAS PRUEBAS PASARON%s\n' "$V" "$G"
else
    printf ' %s%d PRUEBA(S) FALLARON%s\n' "$R" "$FALLOS" "$G"
fi
echo "=============================================================="
exit $(( FALLOS > 0 ? 1 : 0 ))

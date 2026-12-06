# =============================================================================
#  Makefile del proyecto CENTINELA
#  No lo modifique salvo para agregar archivos fuente suyos a OBJS.
# =============================================================================
CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -Wpedantic -Iinclude -g -O0
# -O0 a proposito: con optimizacion el compilador puede reordenar y la
# condicion de carrera del modulo 5 se comporta distinto. Se evalua con -O0.
LDFLAGS =

OBJS = src/semilla.o src/planificador.o src/memoria.o src/disco.o \
       src/telemetria.o src/traza.o src/principal.o

all: centinela

centinela: $(OBJS)
	@$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDFLAGS)
	@echo
	@echo "  ============================================================"
	@echo "   Compilado sin errores."
	@echo
	@if [ -f centinela.dat ]; then \
	   echo "   Ahora:   ./centinela centinela.dat"; \
	   echo "            make pruebas"; \
	 else \
	   echo "   FALTA SU SEMILLA: copie centinela.dat y MI_SEMILLA.txt"; \
	   echo "   desde la carpeta que le entrego el docente, a este"; \
	   echo "   directorio. Lea 00_EMPIECE_AQUI.txt, paso 1."; \
	 fi
	@echo
	@echo "   Y siga la guia:  CENTINELA_Guia_Desarrollo.pdf"
	@echo "   Va por la TAREA 0.1. No improvise el orden."
	@echo "  ============================================================"
	@echo

src/%.o: src/%.c include/centinela.h
	$(CC) $(CFLAGS) -c $< -o $@

# --- pruebas de caja blanca ------------------------------------------------
pruebas: centinela pruebas/prueba_invariante
	@bash pruebas/correr_pruebas.sh

pruebas/prueba_invariante: pruebas/prueba_invariante.c src/planificador.o src/semilla.o src/traza.o
	$(CC) $(CFLAGS) -o $@ pruebas/prueba_invariante.c src/planificador.o src/semilla.o src/traza.o

# --- herramientas de depuracion --------------------------------------------
fugas: centinela
	valgrind --leak-check=full --error-exitcode=9 ./centinela centinela.dat --solo-cpu

carrera: centinela
	@echo "10 corridas del modulo de telemetria. Las 10 sumas deben ser iguales:"
	@for i in 1 2 3 4 5 6 7 8 9 10; do \
	   ./centinela centinela.dat --solo-ipc 2>/dev/null | grep 'IPC|suma'; \
	 done

ipc-limpio:
	@echo "objetos IPC vivos de su usuario (debe salir 0 y 0):"
	@echo "  memoria compartida: $$(ipcs -m | grep -c '^0x00000000')"
	@echo "  semaforos:          $$(ipcs -s | grep -c '^0x00000000')"

limpiar:
	rm -f $(OBJS) centinela pruebas/prueba_invariante traza.txt

# --- por donde empiezo? -----------------------------------------------------
ayuda:
	@echo
	@echo "  PROYECTO CENTINELA  -  por donde empiezo"
	@echo "  ========================================================="
	@echo
	@echo "   1. Copie SU semilla a este directorio:"
	@echo "        centinela.dat  MI_SEMILLA.txt  centinela_CORRUPTA.dat"
	@echo "   2. make                 (sin un solo aviso)"
	@echo "   3. ./centinela centinela.dat"
	@echo "   4. make pruebas         (hoy fallan casi todas: es normal)"
	@echo "   5. Abra CENTINELA_Guia_Desarrollo.pdf y siga la TAREA 0.1"
	@echo
	@echo "   Todo esto esta explicado en  00_EMPIECE_AQUI.txt"
	@echo
	@echo "  ORDEN DE LAS ETAPAS (no lo improvise)"
	@echo "  ---------------------------------------------------------"
	@echo "   0 entorno      3 tareas    hoy, en clase"
	@echo "   1 semilla      7 tareas    M1  <- sin esto no hay nada"
	@echo "   2 disco        4 tareas    M4"
	@echo "   3 memoria      5 tareas    M3"
	@echo "   4 cola listos  2 tareas    estructura <- no la salte"
	@echo "   5 planificador 5 tareas    M2"
	@echo "   6 la carrera   5 tareas    M5"
	@echo "   7 senales      4 tareas"
	@echo "   8 shell y cron 5 tareas    M6"
	@echo "   9 cierre       3 tareas    bitacora + ensayo"
	@echo
	@echo "  COMANDOS"
	@echo "  ---------------------------------------------------------"
	@echo "   make pruebas      las siete baterias de caja blanca"
	@echo "   make fugas        valgrind"
	@echo "   make carrera      10 corridas del modulo 5"
	@echo "   make ipc-limpio   objetos IPC huerfanos"
	@echo "   make limpiar"
	@echo
	@echo "  Sustentacion: miercoles 16 de diciembre. Vale la mitad."
	@echo

.PHONY: all pruebas fugas carrera ipc-limpio limpiar ayuda

# Proyecto Final CENTINELA — Grupo 3

**Curso:** Gestión y Administración de Sistemas Operativos · INTEP Roldanillo  
**Proyecto:** Monitor de recursos y gestor de tareas concurrente para un servidor industrial (`CENTINELA`)  
**Modalidad:** Desarrollo colaborativo remoto en Linux sincronizado por Git y Github.

El sistema lee un archivo binario individual (`centinela.dat`), simula políticas de planificación de CPU, reemplazo de memoria y movimiento de disco, ejecuta telemetría real con procesos e IPC System V (`fork`, `shmget`, `semop`), opera como servicio residente mediante señales UNIX y se administra con guiones Bash y `crontab`.

---

## Integrantes del Grupo 3 y Asignación de Etapas

El código en C y Bash es **100% genérico y único** para todo el grupo (lee los datos dinámicamente del archivo `centinela.dat`), mientras que las pruebas finales, `BITACORA.md`, `traza.txt` y la sustentación se realizan con la semilla propia de cada integrante.

| Orden | Integrante | Documento (C.C.) | Rama Git Asignada | Etapas_de_Código_Asignadas | Archivos Exclusivos que Modifica | Guía Individual |
| :---: | :--- | :---: | :--- | :--- | :--- | :--- |
| **1** | **Juan Camilo Echavarría** | `1113782430` | `rama-juan` | **Etapa 1** (Semilla - M1)<br>**Etapa 2** (Disco - M4) | `centinela/src/semilla.c`<br>`centinela/src/disco.c` | `GUIA_Juan_Camilo_Echavarria_1113782430.txt` |
| **2** | **Heiller Stiven Tamayo** | `1113781750` | `rama-heiller` | **Etapa 3** (Memoria - M3)<br>**Etapas 4 y 5** (Cola y CPU - M2) | `centinela/src/memoria.c`<br>`centinela/src/planificador.c` | `GUIA_Heiller_Stiven_Tamayo_1113781750.txt` |
| **3** | **Ana Catalina Salazar Romero** | `1026158102` | `rama-catalina` | **Etapa 6** (Carrera IPC - M5)<br>**Etapa 7** (Señales)<br>**Etapa 8** (Shell y Cron - M6) | `centinela/src/telemetria.c`<br>`centinela/src/principal.c`<br>`centinela/scripts/*.sh` | `GUIA_Ana_Catalina_Salazar_1026158102.txt` |
| **Todos** | **Trabajo individual en su Linux** | Su propia C.C. | Su rama / `main` | **Etapa 0** (Entorno local)<br>**Etapa 9** (Cierre y defensa) | `entregas/<CEDULA>_<Nombre>/` (`BITACORA.md`, `traza.txt`, `PRUEBAS.txt`) | `INTEGRACION_Y_APLICACION_FINAL.txt` |

---

## Estructura del Repositorio

```text
Proyecto_Final_Grupo3_Edgar/
├── README.md                                       <- Resumen ejecutivo y reglas del equipo
├── GUIA_Juan_Camilo_Echavarria_1113782430.txt      <- Paso a paso detallado para Juan Camilo
├── GUIA_Heiller_Stiven_Tamayo_1113781750.txt       <- Paso a paso detallado para Heiller Stiven
├── GUIA_Ana_Catalina_Salazar_1026158102.txt        <- Paso a paso detallado para Ana Catalina
├── INTEGRACION_Y_APLICACION_FINAL.txt              <- Cómo encaja todo y cómo preparar la entrega final
├── semillas/                                       <- Semillas oficiales de los 3 integrantes (solo lectura)
│   ├── semilla_1113782430/                         <- Semilla de Juan Camilo
│   ├── semilla_1113781750/                         <- Semilla de Heiller Stiven
│   └── semilla_1026158102/                         <- Semilla de Ana Catalina
├── entregas/                                       <- Carpeta personal para BITACORA.md, traza.txt y PRUEBAS.txt
│   ├── 1113782430_Juan_Camilo/
│   ├── 1113781750_Heiller_Stiven/
│   └── 1026158102_Ana_Catalina/
└── centinela/                                      <- Esqueleto oficial del docente (código, scripts y PDFs)
```

---

## Orden Exacto de Lectura y Ejecución

1. **Leer este `README.md`** completo para conocer las reglas comunes.
2. **Abrir únicamente tu guía individual `.txt`** (`GUIA_<Tu_Nombre>_<Tu_Cedula>.txt`) y seguirla en orden desde el Paso 1.
3. **Consultar los documentos del profesor dentro de `centinela/` mientras avanzas:**
   - `centinela/00_EMPIECE_AQUI.txt` (arranque rápido).
   - `centinela/CENTINELA_Guia_Desarrollo.pdf` (explicación de las 45 tareas).
   - `centinela/CENTINELA_Especificacion.pdf` (tablas de bytes, algoritmos, desempates y preguntas de defensa).
4. **Al terminar las etapas individuales, leer `INTEGRACION_Y_APLICACION_FINAL.txt`** para unir todo en `main`, correr las pruebas finales con tu semilla y alistar la carpeta limpia de sustentación.

---

## Reglas de Colaboración (Qué SÍ hacer y Qué NO hacer)

### Qué SÍ debes hacer
- **Trabajar siempre en tu propia rama** (`rama-juan`, `rama-heiller` o `rama-catalina`) antes de unir cambios a `main`.
- **Copiar tu propia semilla** desde `semillas/semilla_<TU_CEDULA>/*` hacia `centinela/` para probar localmente (`.gitignore` evita que se mezcle con la de tus compañeros).
- **Modificar únicamente los archivos asignados a tu etapa** en la tabla superior y llenar **tu propia** `BITACORA.md` dentro de `entregas/<TU_CEDULA>_<Tu_Nombre>/`.
- **Compilar sin un solo aviso (`warning`)** con `make`, emitir resultados solo con `traza_emitir*()` y verificar tus cambios con `make pruebas`.
- **Estudiar también el código de tus compañeros** al integrar en `main`: en la sustentación individual (50% de la nota) el docente pregunta al azar sobre cualquier módulo.

### Qué NO debes hacer (Prohibido)
- **NO modificar jamás** `centinela/include/centinela.h` ni `centinela/src/traza.c` (deja la nota del módulo en cero).
- **NO modificar** `centinela/Makefile` ni borrar archivos en `semillas/`.
- **NO editar archivos `.c` o `.sh` asignados a otro integrante** sin coordinarlo primero con el equipo.
- **NO escribir números fijos de tu semilla en el código** (ni quantum, ni marcos, ni cuota, ni minutos del cron). Todo debe leerse de `centinela.dat` porque el profesor muta la semilla en vivo durante la defensa.
- **NO hacer `git push --force` sobre `main`**.

---

## Flujo Rápido de Git en Linux

```bash
# 1. Clonar el repositorio (solo la primera vez)
git clone https://github.com/Pytheiller-18/Proyecto_Final_Grupo3_Edgar.git
cd Proyecto_Final_Grupo3_Edgar

# 2. Copiar TU semilla personal a la carpeta de trabajo centinela/ (no afecta a Git)
cp semillas/semilla_<TU_CEDULA>/* centinela/

# 3. Crear o entrar a tu rama de trabajo y traer lo último de main
git checkout -b <tu-rama>        # si ya existe, usa: git checkout <tu-rama>
git pull origin main

# 4. Programar y probar dentro de centinela/
cd centinela
make
make pruebas
cd ..

# 5. Revisar qué archivos tocaste, guardar commit y subir tu rama a GitHub
git status
git add <rutas-de-tus-archivos>
git commit -m "Avance etapa X: descripcion corta"
git push -u origin <tu-rama>
```

Para ver los comandos exactos con tu nombre de rama y tu cédula ya listos para copiar y pegar, abre tu archivo `GUIA_<Tu_Nombre>_<Tu_Cedula>.txt`.

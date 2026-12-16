# Bitácora de ingeniería — Proyecto CENTINELA

**Estudiante:** Heiller Stiven Tamayo
**Documento:** 1113781750
**Fecha de entrega:** 16 de diciembre de 2026

> Esta bitácora es requisito para presentarse a la sustentación. No es un
> informe de actividades: es donde usted demuestra que entendió el sistema,
> no solo que funciona. Escríbala **sobre la marcha**, no al final.
>
> Si usó inteligencia artificial, dígalo: para qué, y qué tuvo que corregirle.
> Eso no resta un punto.


---
## 0. Línea base y datos de semilla Heiller 

heiller@debian-VM:~/Proyecto_Final_Grupo3_Edgar$ cd centinela/
heiller@debian-VM:~/Proyecto_Final_Grupo3_Edgar/centinela$ make
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude -g -O0 -c src/semilla.c -o src/semilla.o
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude -g -O0 -c src/planificador.c -o src/planificador.o
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude -g -O0 -c src/memoria.c -o src/memoria.o
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude -g -O0 -c src/disco.c -o src/disco.o
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude -g -O0 -c src/telemetria.c -o src/telemetria.o
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude -g -O0 -c src/traza.c -o src/traza.o
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude -g -O0 -c src/principal.c -o src/principal.o

  ============================================================
   Compilado sin errores.

   Ahora:   ./centinela centinela.dat
            make pruebas

   Y siga la guia:  CENTINELA_Guia_Desarrollo.pdf
   Va por la TAREA 0.1. No improvise el orden.
  ============================================================

heiller@debian-VM:~/Proyecto_Final_Grupo3_Edgar/centinela$ ./centinela centinela.dat
CNT|1113781750|FIFO|fallos|-1
CNT|1113781750|LRU|fallos|-1
CNT|1113781750|OPT|fallos|-1
CNT|1113781750|BELADY|fallos_m|-1
CNT|1113781750|BELADY|fallos_m1|-1
CNT|1113781750|BELADY|anomalia|No
CNT|1113781750|FCFS|movimiento|-1
CNT|1113781750|SSTF|movimiento|-1
CNT|1113781750|SCAN|movimiento|-1
CNT|1113781750|IPC|consumidas|0
CNT|1113781750|IPC|suma|0
CNT|1113781750|IPC|esperado|0
heiller@debian-VM:~/Proyecto_Final_Grupo3_Edgar/centinela$ make pruebas
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude -g -O0 -o pruebas/prueba_invariante pruebas/prueba_invariante.c src/planificador.o src/semilla.o src/traza.o
==============================================================
 PRUEBAS DE CAJA BLANCA  -  proyecto CENTINELA
==============================================================

[1] Modulo 2: la cola de listos no son copias
  MAL  1. encolar deja cabeza=T1 y ultimo=T3
  MAL  2. la cola ve los cambios hechos por la tabla (no son copias)
  MAL  3. la tabla ve los cambios hechos por la cola
  MAL  4. desencolar devuelve T1, T2, T3 en ese orden
  OK   5. al vaciarse, cabeza y ultimo quedan en NULL

  4 fallo(s)
  MAL invariante estructural

[2] Modulo 1: codigos de salida ante semillas invalidas
  OK  archivo que no existe -> sale con 2
  OK  magic invalido -> sale con 3
  MAL checksum invalido -> salio con 0, esperaba 5
  MAL archivo truncado -> salio con 0, esperaba 6
  OK  semilla valida -> sale con 0

[3] Traza: formato CNT|documento|modulo|clave|valor
  OK  6 lineas con el formato correcto

[4] Determinismo de los modulos de simulacion
  OK  CPU: dos corridas dan exactamente lo mismo

[5] Modulo 5: 10 corridas de la telemetria
       su semilla: 4 sensores x 813 lecturas
       suma correcta: 8131320312   elementos: 3252
  MAL la suma da 0 en las 10 corridas: el modulo 5 no esta lanzando nada
         (lo mas probable: el modulo 1 todavia no lee n_sensores)

[6] Modulo 5: limpieza de objetos IPC
  MAL quedaron 16 segmento(s) y 0 arreglo(s) de semaforos sin liberar
         limpielos con: ipcs -m | awk '$1=="0x00000000"{print $2}' | xargs -r -n1 ipcrm -m

[7] Guiones de shell
  OK  shellcheck sin avisos de nivel warning o superior

==============================================================
 5 PRUEBA(S) FALLARON
==============================================================
make: *** [Makefile:41: pruebas] Error 1


- Disco (mi semilla 1113781750, cabezal 157): FCFS = 450, SSTF = 153, SCAN = 316.
- Cuota y cron: cuota = 2752 KB, periodo cron = cada 9 minutos (9 no divide a 60).
---

## 1. Decisiones de diseño

Tres decisiones que usted tomó, con la alternativa que descartó y el motivo.
No sirve "usé una lista enlazada": sirve "usé X en vez de Y porque Z".

### 1.1
**Decisión:** Usar arreglos de tamaño 16 en mem_reemplazo en memoria.c en vez de tamaño fijo,
porque mem_belady llama a marcos + 1 y así nunca hay desbordamiento.
**Alternativa descartada:**
Usar arreglos de tamaño fijo 8 (CNT_MAX_MARCOS) o usar malloc.
**Por qué:**
Porque en Belady se prueba con marcos + 1 y con tamaño 8 se podía desbordar, mientras que 
con 16 alcanza seguro sin complicarse con memoria dinámica.

### 1.2
**Decisión:** 
Implementar la cola de listos enlazando los mismos nodos Tarea mediante sig_cola y manteniendo 
un puntero *ultimo para insertar en 𝑂(1)
**Alternativa descartada:** 
Copiar las estructuras Tarea a un arreglo auxiliar o recorrer la lista desde *cabeza en cada cola_encolar (O(n))
**Por qué:**
Porque copiar rompe el invariante estructural y recorrer desde cabeza desperdicia cientos de recorridos innecesarios
con quantum 2

### 1.3
**Decisión:** Calcular la prioridad efectiva al momento en una función aparte, sin cambiar el campo original `t->prioridad`.
**Alternativa descartada:** Restarle directamente al valor `t->prioridad` guardado en cada tarea.
**Por qué:** Porque si modifico `t->prioridad` el cambio se queda fijo para siempre, dañando 
el cálculo real del envejecimiento y dejando sucia la tarea.



---

## 2. El orden del Round Robin

Por qué las llegadas entran a la cola antes que la tarea expropiada, y qué
pasa con los números si se invierte. **Con el ejemplo de su propia semilla**:
señale las dos tareas concretas cuyo orden cambia.

- Valor que cambia si se invierte: Cambia `RR|espera_prom` (en mi semilla da `32.00`), 
porque cambia el orden de la fila cuando una tarea llega al mismo tiempo que otra sale.

- Valor que **no** cambia, y por qué: No cambia `RR|cambios_ctx` (`37`), porque cada tarea 
igual necesita la misma cantidad de turnos de quantum 2 para acabar su ráfaga, sin importar quién pase antes.

- El caso concreto en mi semilla: En `t = 2` llega `T2` justo cuando a `T1` se le acaba su primer 
quantum (`0` a `2`). Como entran primero las llegadas, la cola queda `[T2, T1]` y pasa `T2`; 
si se invirtiera quedaría `[T1, T2]` y repetiría `T1`.

- TAREA 5.1 y 5.2 (SJF)
Orden: T1,T3,T4,T6,T5,T7,T2
Espera promedio: 114 / 7 = 16.29 | Retorno promedio: 185 / 7 = 26.43
¿Hubo CPU ociosa en mi semilla?
R//- No, porque T1 llega en t = 0 y las demás llegan antes de t = 17 
(igual en el código sí dejé el salto de reloj por si otra semilla empieza después de 0).

- TAREA 5.3 (Round Robin a mano)
¿Hay un instante con llegada y expropiación a la vez? ¿Cuál?
R//- Sí, pasa por primera vez en t = 2 cuando llega T2 y expropian a T1 (y vuelve a pasar en t = 6, t = 10 y t = 16).

- TAREA 5.4 (Comprobación de Round Robin)
Con quantum 1: 71 cambios. Con quantum 999: 7 cambios. ¿Tiene sentido?
R//- Sí tiene sentido, con quantum 1 cambia en cada unidad de tiempo 
(la suma de todas las ráfagas es 71) y con quantum 999 ninguna tarea se corta, así que pasan las 7 completas como en FCFS.

TAREA 5.5 (Prioridades y envejecimiento)
Con envejecimiento cada 5: espera_max = 42 (espera_prom = 21.57)
Sin envejecimiento (1000000): espera_max = 42 (espera_prom = 21.43)
¿Qué tarea se benefició?
R//- Se beneficiaron las tareas de prioridad baja como T3 (su espera bajó de 38 a 16) 
y T5 (bajó de 34 a 25) porque al esperar subieron de prioridad. El espera_max siguió en 42 
porque T7 llega de última en t = 17 con id 7 y igual termina al final en t = 71.

---

## 3. FIFO contra LRU
Los 8 números de referencia de mi semilla fueron:
2, 1, 5, 2, 7, 2, 1, 2
tabla_fifo.txt
Acceso  Referencia  Marco 0  Marco 1  Marco 2  Marco 3  Marco 4  ¿Fallo?
1       2           2        -        -        -        -        Sí (1)
2       1           2        1        -        -        -        Sí (2)
3       5           2        1        5        -        -        Sí (3)
4       2           2        1        5        -        -        No
5       7           2        1        5        7        -        Sí (4)
6       2           2        1        5        7        -        No
7       1           2        1        5        7        -        No
8       2           2        1        5        7        -        No
TOTAL DE FALLOS: 4

Las dos líneas de **su** código en que se diferencian:

```c
if (p == POL_LRU) {
    instante[pos] = i;
}

```

El acceso concreto de **su** cadena de referencia en que empiezan a divergir:

Los marcos divergen en el acceso 14 (i=13, página 4) con los marcos llenos, [2,1,5,7,6]
FIFO expulsa primero a 2, mientras que LRU expulsa a 5 porque fue la usada hace más tiempo en i = 2.

TOTALES tarea 3.4
Luego de ejecutar el código sin errores tenemos que:
Mis primeros 8 (5 marcos) -> FIFO = 4 (esperado: 4)
Libro (3 marcos) -> FIFO = 15 (esperado: 15)
Libro (3 marcos) -> LRU  = 12 (esperado: 12)
Libro (3 marcos) -> OPT  = 9 (esperado: 9)

Con 5 y 6 marcos: 11 fallos
¿Anomalía? No, porque mi semilla 1113781750 no presenta anomalía de Belady.


---

## 4. Su anomalía de Belady

- Fallos con mis marcos (FIFO): 11 con 5 marcos
- Fallos con un marco más (FIFO): 11 con 6 marcos
- ¿Apareció la anomalía? = No (11 no es mayor a 11)
- Por qué FIFO puede empeorar con más marcos y LRU no:
FIFO puede empeorar con más marcos porque FIFO es un algoritmo no apiladizo (non-stack algorithm).
Al basarse estrictamente en el orden cronológico de llegada, un aumento en la cantidad de marcos puede provocar
que se desaloje una página de uso frecuente simplemente por haber ingresado antes,
incrementando los fallos de página (Anomalía de Belady).

Por el contrario, LRU pertenece a los algoritmos apiladizos (stack algorithms),
donde el conjunto de páginas residentes con $m$ marcos siempre está contenido
dentro del conjunto con $m+1$ marcos para cualquier referencia. En consecuencia,
al disponer de mayor memoria, los fallos de página en LRU nunca aumentan.

TAREA 4.1
¿Su cola_encolar es O(1) u O(n)? ¿Por qué?
R//- Es O(1), o sea que es tiempo constante, porque mantenemos un puntero *ultimo al final de la cola y
encolamos directamente en (*ultimo)->sig_cola en un número fijo de pasos sin recorrer la lista desde cabeza.

¿Qué pasaría con 10.000 tareas?
R//- Con nuestra cola O(1) sigue tomando el mismo tiempo constante, si fuera O(n) recorriendo desde el inicio,
encolar 10.000 tareas requeriría decenas de millones de iteraciones y empeoraría el Round Robin al re-encolar
en cada quantum.

TAREA 4.2 
reiniciar_tareas() se llama en src/principal.c entre cada algoritmo para devolver restante, espera, fin y sig_cola
a su estado inicial sin alterar sig_tabla

---

## 5. La condición de carrera del módulo 5

### 5.1 Reproducción — las 10 sumas ANTES de arreglar

```
corrida  1:
Modulo 5: 10 corridas de la telemetria
       su semilla: 4 sensores x 813 lecturas
       suma correcta: 8131320312   elementos: 3252
.  MAL 10 sumas distintas en 10 corridas -> la carrera sigue viva
         8086319761
         8104319986
         8123320751
         8126320167
         8129320092
         8145320490
         8147320053
         8169320179
         8172320289
         8178320102

corrida 10:
suma correcta según MI_SEMILLA.txt: 8131320312
```

### 5.2 El diagnóstico

Qué dos instrucciones, de qué dos procesos, en qué orden se intercalan para
que se pierda una lectura. Un diagrama o una tabla de entrelazado.
*"Faltaba un mutex" no es un diagnóstico.*

```
Sensor 1 lee pos = b->escritura (ej. pos 2) fuera del mutex
Sensor 2 también lee pos = b->escritura (lee el mismo pos 2) antes de que Sensor 1 actualice
Sensor 1 entra al mutex y escribe su dato en datos[2]
Sensor 2 entra después y sobrescribe datos[2], perdiendo el dato del Sensor 1


```

Por qué el **conteo** cuadraba mientras la **suma** no:
Porque cada sensor igual sumaba +1 al semáforo LLENOS en todas sus vueltas (3252 veces), 
entonces el consumidor leía la cantidad completa pero con datos pisados y repetidos.


### 5.3 El arreglo

```c
op(VACIOS, -1);
op(MUTEX, -1);
int pos = b->escritura;
b->datos[pos] = valor;
b->escritura = (pos + 1) % cap;
op(MUTEX, +1);
op(LLENOS, +1);
```

Qué descarté y por qué (espera activa, sleep, ampliar la sección crítica,
serializar los productores):

Descarté sleep porque solo esconde el fallo a veces, espera activa porque gasta CPU sin ser atómica, 
y encerrar todo el bucle en un mutex porque quita el trabajo en paralelo de los sensores.

### 5.4 Las 10 sumas DESPUÉS

```
CNT|1113781750|IPC|suma|8131320312
CNT|1113781750|IPC|suma|8131320312
CNT|1113781750|IPC|suma|8131320312
CNT|1113781750|IPC|suma|8131320312
CNT|1113781750|IPC|suma|8131320312
CNT|1113781750|IPC|suma|8131320312
CNT|1113781750|IPC|suma|8131320312
CNT|1113781750|IPC|suma|8131320312
CNT|1113781750|IPC|suma|8131320312
CNT|1113781750|IPC|suma|8131320312

```

---

## 6. Señales

- Por qué `printf` no es async-signal-safe: 
Porque maneja buffers internos con bloqueos; si llega una señal a mitad de otro printf, 
se puede trabar el proceso o dañar el texto.

- Diferencia entre `signal` y `sigaction`, y por qué importa aquí:
sigaction es el estándar confiable en Linux y mantiene el manejador activo siempre, 
mientras signal cambia de comportamiento según el sistema.

- La carrera entre comprobar la bandera y llamar a `pause()`: cuál es, y cómo
  la cerré:
Si la señal llega justo después de revisar la bandera en el while y justo antes de pause(), 
el programa no se entera y se queda dormido esperando otra señal. En el código (src/principal.c) 
no la cerramos (se dejó pause()), pero la forma de cerrarla es bloqueando la señal 
con sigprocmask y durmiendo de forma atómica con sigsuspend.


---

## 7. Uso de inteligencia artificial *(opcional, no resta puntos)*

| Para qué la usé | Qué me dio | Qué tuve que corregirle |
|---|---|---|
| Orquestar el trabajo del grupo en Git | Distribución de ejercicios por integrante, orden de lectura de documentos, carpetas y guías para no interferir con el proceso de otro compañero | Revisar que cada quien editara solo sus archivos y sacar el archivo de semilla activa con .gitignore |
| Resolver dudas y errores con Gemini en memoria.c y planificador.c | Explicación de ejercicios, ayuda con errores de compilación y revisión para evitar fugas de memoria | Quitar comentarios `/*` anidados que daban warning, comprobar los resultados contra mis cuentas a mano/Valgrind y aislar la prueba de los 17 segmentos gráficos de XFCE |

---

## 8. Lo que no alcancé a hacer

Todos los módulos del proyecto (M1 a M6) están implementados, integrados y verificados sin errores ni fugas de memoria. Lo único que no se cambió en el código fue reemplazar `pause()` por `sigprocmask` y `sigsuspend` en `principal.c` (explicado en la sección 6).

>Nota de entorno: 
Al correr make pruebas dentro de una sesión con escritorio gráfico abierto en Debian VM, 
la batería [6] cuenta 17 segmentos 0x00000000 creados por el servidor gráfico del escritorio 
(MIT-SHM, nattch=2), no por centinela

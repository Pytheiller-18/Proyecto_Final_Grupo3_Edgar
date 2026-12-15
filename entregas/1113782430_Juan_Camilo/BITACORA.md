# Bitácora de ingeniería — Proyecto CENTINELA

**Estudiante:Juan Camilo Echavarria Tabares**
**Documento:1113782430**
**Fecha de entrega:** 16/12/2026

> Esta bitácora es requisito para presentarse a la sustentación. No es un
> informe de actividades: es donde usted demuestra que entendió el sistema,
> no solo que funciona. Escríbala **sobre la marcha**, no al final.
>
> Si usó inteligencia artificial, dígalo: para qué, y qué tuvo que corregirle.
> Eso no resta un punto.

---
**Tarea 0.1**
¿Cuántos avisos dio make ? :0, Compilo sin errores
¿Qué tuvo que instalar?: No fue necesario realizar una instalación de paquetes 
****

![Make Inicial](img/1-make-inicial.png)

**Tarea 0.2**
Baterías que fallan hoy: 4
de 7. ¿Cuáles? :
La batería [1] : 
- 4 fallo(s) MAL invariante estructural
La Batería [2] :  
- MAL checksum invalido -> salio con 0, esperaba 5
- MAL archivo truncado -> salio con 0, esperaba 6
La Batería [5] : 
-  MAL la suma da 0 en las 10 corridas: el modulo 5 no esta lanzando nada (lo mas probable: el  modulo 1 todavía no lee n_sensores)
La Batería [6]
-  MAL quedaron 10 segmento(s) y 0 arreglo(s) de semáforos sin liberar
limpielos con: `ipcs -m | awk '$1=="0x00000000"{print $2}' | xargs -r -n1 ipcrm -m`
 
Como tal no se cuenta pero 
La Bateria [7] : Advertencia de paquetes requeridos

![Make Prueba Inicial]( img/2-make-pruebas1.png)

****
****
se procede con la instalación de shellcheck a petición del sistema, esta instalación se hace posterior a la compilación a causa de que en esta no se detectaron errores, pero se tiene en cuenta la alerta del modulo [7] guiones de shellcheck

```sudo apt install build-essential valgrind gdb shellcheck```

![Prueba con correcion ](img/2-make-pruebas2.png)

**Tarea 0.3**
**Reconocimiento de Semilla**

| Tareas | Id  | Rafaga | Prioridad |
| ------ | :-: | :----: | :-------: |
|        | T1  |   13   |     5     |
|        | T2  |   9    |     5     |
|        | T3  |   2    |     2     |
|        | T4  |   12   |     5     |
|        | T5  |   4    |     5     |

| **Quantum del Round Robin<br>**                 |    5    |                                            |      |
| ----------------------------------------------- | :-----: | :----------------------------------------: | ---- |
| **Marcos de página y cadena de referencia<br>** |    4    |   6 7 1 1 5 4 6 1 7 0 3 6 7 5 0 3 1 4 0    |      |
| **Cabezal inicial y cola de peticiones<br>**    |   190   | 27 104 132 65 154 55 36 201 141 210 36<br> |      |
| **Sensores × lecturas = total esperado<br>**    |    5    |                    478                     | 2390 |
| **Cuota de disco y periodo del cron**           | 2336 kb |                 7 minutos                  |      |


## Tareas Fase 1

**Tarea 1.1 - Lectura Binaria**
El análisis de los meta datos se realizo usando modelos de inteligencia artificial, para agilizar esta labor
![Datos Binarios -Previa a la Programacion ](img/T1.1-Pre-Prog.png)

- Los primeros 4 bytes en hexadecimal: **43 4e 54 4c**
 - Tamaño del archivo: **125 bytes**
- Cuadra con **44 + n_tareas×8 + n_ref + n_disco×2**?  Si ya que 44 + 5×8 + 19 + 11×2=125
   Estos valores se obtienen de la segunda fila 

| 05 00   | 04 00  | 13 00 | 0b 00  | be 00   | d9 00    | 20 09  00 00 |
| ------- | ------ | ----- | ------ | ------- | -------- | ------------ |
| quantum | marcos | n_ref | n_dico | cabezal | cilindro | cuota        |
| 5       | 4      | 19    | 11     | 190     | 217      | 2336         |

¿Qué dicen como caracteres?
Los 4 caracteres. 43, 4e, 54 y 4c son los códigos ASCII de C, N, T y L (**CNTL**) Esa es la firma del archivo.

**Tarea 1.2 - Prueba **
![Prueba de Tamaño y Llegada ](img/T1.2-Codigo.png)

Los campos suman 8 bytes, pero sizeof da 10 
. ¿Por qué?
El compilador tiene la tarea de alinear cada  campo  a un múltiplo de su tamaño  como id ocupa la posición 0,  este tiene que insertar un byte adicional para garantizar su lectura,  posterior 
esto también se define en base a la arquitectura ya que  uint16_t (2 bytes) debe empezar en posición par, y un uint8_t puede empezar en cualquier posición.

**Tarea 1.3 - FNV**
![Algoritmo FNV ](img/T1.3-Pruebafnv.png)


Implementación de  fnv1a32() (especificación §4.2) y la prueba con los  tres vectores, oficiales del algoritmo, Los tres resultados coinciden con los valores oficiales del algoritmo, con lo que se define el correcto funcionamiento de esta función.

| Entrada    | Longitud | Resultado esperado | Resultado Obtenido |
| ---------- | -------- | ------------------ | ------------------ |
| "" (vacío) | 0        | 0x811c9dc5         | 0x811c9dc5         |
| "a"        | 1        | 0xe40c292c         | 0xe40c292c         |
| "foobar"   | 6        | 0xbf9cf968         | 0xbf9cf968         |

**Tarea 1.4 - Cabecera**

![Cabecera ](img/T1.4-CodigoCabecera.png)
 
 Integramos las cabeceras faltantes del servicio, estos datos obtenidos del volcado inicial , el orden es importante debido a que otro campo puede caer en la variable equivocada.
 Cada campo se lee con la función que corresponde a su tamaño en el archivo, **leer_u16** para los campos de 2 bytes, **leer_u32** para los de 4 y **leer_u8** para los cuatro campos de 1 byte (bytes 36 a 39). El tamaño no es una elección  propia, sino que lo fija el formato del archivo. Leer un campo con el tamaño equivocado deja el puntero de lectura a mitad de otro campo y corre todo lo que sigue, por eso el orden y el tamaño importan tanto.
 El checksum (bytes 32 a 35) es un caso especial. Aunque forma parte de la cabecera, Semilla no tiene un campo para él. Primero intenté leerlo con &s->checksum_cab y el compilador marcó error, así que lo guardé en una variable local checksum_cab. Hay que leerlo para que los campos siguientes queden bien alineados, y su valor se necesita en la Tarea 1.5 para compararlo con el FNV-1a calculado sobre el cuerpo.

**Tarea 1.5 -  Validación**
![Validacion Semillas ](img/T1.5-PruebaValidacion.png)

Antes de interpretar el cuerpo, **cargar_semilla** lo valida. Primero calcula cuántos bytes debería tener el cuerpo según la cabecera **(n_tareas×8 + n_ref + n_disco×2)** y lo compara con el tamaño real del archivo; si falta contenido devuelve el código 6. Luego lee el cuerpo (del byte 44 al final) a un buffer, calcula su FNV-1a con fnv1a32() y lo compara con el checksum de la cabecera; si no coinciden devuelve el código 5. La validación se hace antes de armar la tabla porque un archivo corrupto no debe interpretarse, y así no se reserva memoria sobre datos en los que no se confía. En cada salida de error el código libera el buffer y cierra el archivo.

**Tarea 1.6 Tabla de Procesos**
cuerpo del archivo y armé la tabla de procesos como una **lista enlazada**: cada tarea es un nodo reservado con `malloc` y enlazado por`sig_tabla`, en el mismo orden en que aparece en el archivo (T1 a T5). Cada tarea se lee campo por campo (id, llegada, ráfaga, prioridad, afinidad y el byte de relleno) y no con un solo `fread` sobre la struct, por el relleno que inserta el compilador (Tarea 1.2). Al crear cada nodo inicializo `restante` con la ráfaga, `espera` en 0, `fin` en -1 y los dos enlaces en `NULL`.Después leo la cadena de referencia (19 valores) y las peticiones de disco
(11 valores) en sus arreglos.

Para verificarlo se imprimio temporalmente el recorrido de la tabla por `stderr` y se comparo con `MI_SEMILLA.txt`: las 5 tareas, la cadena y las peticiones coinciden. Después se borró ese código, ya que la salida oficial debe ir por`traza_emitir`.

![Tablas Procesos Error](img/T1.6-VerificarTabla.png)



**Tarea 1.7 Liberar Semilla**
Cada nodo de la tabla reservado con `malloc` necesita su `free`. Siguiendo la guía, primero se escribe la versión **equivocada** a propósito:

    for (Tarea *t = s->tabla; t; t = t->sig_tabla) free(t);

**¿Qué dijo valgrind con la versión equivocada?** Reportó
`Invalid read of size 8` en `liberar_semilla (semilla.c:248)`: el bloque era un nodo de 40 bytes que ya había liberado en la línea 249, y yo leía su campo `sig_tabla` (a 24 bytes del inicio) después de liberarlo. El resumen decía `ERROR SUMMARY: 5 errors from 1 contexts`, uno por cada tarea. No había fugas (9 allocs y 9 frees), pero sí lecturas de memoria ya liberada.

![Tablas Procesos Error](img/T1.7-Fugas1Error.png)

Se corrigió guardando el siguiente nodo **antes** de liberar el actual:

    Tarea *t = s->tabla;
    while (t != NULL) { Tarea *sig = t->sig_tabla; free(t); t = sig; }
    s->tabla = NULL;

Con esta versión valgrind reporta `All heap blocks were freed -- no leaks are
possible` y `ERROR SUMMARY: 0 errors from 0 contexts`.

![Tablas Procesos Error](img/T1.7-Fugas2Correcto.png)


## 1. Decisiones de diseño

### 1.1
**Decisión:** Leer cada campo de la cabecera y de cada tarea por separado, con `leer_u8`, `leer_u16` y `leer_u32`, en el orden de la tabla 2 de la especificación.

**Alternativa descartada:** Declarar una `struct` con los campos de la tarea y leerla de un solo golpe con `fread`.

**Por qué:** En el archivo cada tarea ocupa 8 bytes (1+2+2+1+1+1), pero en la prueba realizada en la Tarea 1.2 `sizeof(struct Prueba)` dio 10 y el desplazamiento de `llegada` dio 2 y no 1. El compilador alinea los campos de 2 bytes en posiciones pares e inserta relleno, así que con un solo `fread` la primera tarea saldría con `llegada` corrida y las siguientes avanzarían de a 10 bytes en lugar de 8. se planteo con un modelo de IA forzar la struct con `__attribute__((packed))`,  pero se descarto a causa  de que es una extensión de GCC, no estándar, y además asume que la máquina guarda los números, en el mismo orden de bytes (little-endian) que el archivo. Leyendo byte a byte,el código no depende ni del relleno ni del orden de bytes de la máquina.

### 1.2
**Decisión:** Validar el tamaño y el checksum del cuerpo antes de interpretarlo y de armar la tabla de procesos, leyendo todo el cuerpo a un buffer temporal.

**Alternativa descartada:** Armar la tabla mientras se lee el archivo y validar al final (o calcular el checksum sobre la marcha).

**Por qué:** Un archivo corrupto no debe interpretarse, debe rechazarse. Si  se arma la tabla primero,  se haria una reserva de  memoria a partir de datos que no son confiables (por ejemplo, un `n_tareas` corrupto de 60000 son unos 480000 bytes de `malloc` para nada). Con esta  orden, primero se  compara el tamaño real contra el que declara la cabecera (código 6), después se compara el FNV-1a del cuerpo con el de la cabecera (código 5), y solo entonces reservo los nodos. El costo es un buffer temporal del tamaño del cuerpo, que en esta semilla son 81 bytes y libero apenas termino.

### 1.3
**Decisión:** Guardar el checksum de la cabecera en una variable local (`checksum_cab`) dentro de `cargar_semilla`.

**Alternativa descartada:** Agregar un campo `checksum_cab` a la struct `Semilla`.

**Por qué:** Primero se intento leer con `&s->checksum_cab` y el compilador dio error, porque ese campo no existe. Pude haber agregado el campo, pero la struct esta alojada en `centinela.h`, que el proyecto indica que este es un archivo que no puede ser modificado, y además el valor solo sirve durante la validación, no para el resto del programa. Por lo que es necesario hacer una lectura de esos 4 bytes igualmente, para que los cuatro campos de 1 byte y`lecturas` caigan en su posición; con la variable local se leen y son usados en la comparación sin ensuciar la estructura que usan los demás módulos.

---


## Tareas Fase 2

**Tarea 2.1 Calcular el Orden de llegada**
FCFS atiende las peticiones en el orden de llegada, sin re ordenarlas. Con el cabezal en 190 y la cola 27, 104, 132, 65, 154, 55, 36, 201, 141, 210, 36, el recorrido total calculado a mano es de 1010 cilindros.

| Paso       | Desde | Hasta | Recorrido | Acumulado |
| ---------- | ----- | ----- | --------- | --------- |
| 1          | 190   | 27    | 163       | 163       |
| 2          | 27    | 104   | 77        | 240       |
| 3          | 104   | 132   | 28        | 268       |
| 4          | 132   | 65    | 67        | 335       |
| 5          | 65    | 154   | 89        | 424       |
| 6          | 154   | 55    | 99        | 523       |
| 7          | 55    | 36    | 19        | 542       |
| 8          | 36    | 201   | 165       | 707       |
| 9          | 201   | 141   | 60        | 767       |
| 10         | 141   | 210   | 69        | 836       |
| 11         | 210   | 36    | 174       | 1010      |
| Total FCFS |       |       |           | 1010      |


**Tarea 2.2  Comprobar si el Calculo es Correcto**
![Tablas Procesos Error](img/T2.2-EscaneoFCFS.png)
La prueba resulto con 1010 , el resultado planteado en la tarea 1.1


**Tarea 2.3 - SSTF y el desempate**

SSTF atiende siempre la petición pendiente más cercana al cabezal. Como `pet`
es `const`, no la re ordeno: llevo un arreglo local `atendida[]` y, en cada uno
de los `n` pasos, busco entre las no atendidas la de menor distancia. El
desempate va **dentro** de la comparación: a igual distancia gana el cilindro
menor (`dist == mejor_dist && pet[j] < pet[mejor_idx]`), tal como fija la
especificación para que el resultado sea único.

**Resultados**
-  SSTF: 203
-  FCFS: 1010
- Ahorro: 1010 − 203 = 807 cilindros (cerca del 80 %).

**Verificación.** En la semilla no hay empates entre cilindros distintos, así
que su resultado no prueba el desempate. Por lo que se escribió un `main` de prueba aparte
con dos casos:

```c
uint16_t libro[]  = {98, 183, 37, 122, 14, 124, 65, 67};
uint16_t empate[] = {40, 60, 30};
printf("SSTF libro : %d\n", disco_sstf(libro, 8, 53));   /* 236 */
printf("SSTF empate: %d\n", disco_sstf(empate, 3, 50));   /* 50  */
```

El caso del libro da 236. El caso del empate (cabezal 50, dos peticiones a
distancia 10) da 50 porque el desempate elige 40 antes que 60; si eligiera el
mayor daría 40. Así comprobé que la regla realmente se aplica.

![](img/T2.3-PruebaSSTF.png)

 **Tarea 2.4 - SCAN y comparación**

**Mis tres totales:** FCFS = 1010, SSTF = 203, SCAN = 400.

SCAN implementa la variante de la especificación: el cabezal baja primero hasta el cilindro 0 (aunque no haya petición allí), invierte y sube hasta la petición pendiente más alta. Por eso el total es `cabeza` más la mayor petición por encima del cabezal: 190 + 210 = 400. Lo verifiqué con el caso del libro (236) y con dos bordes: sin peticiones por encima (50) y sin peticiones
por debajo (40).

**¿Cuál ganó en mi semilla?** 
SSTF (203), seguido de SCAN (400) y por último FCFS (1010). En este caso se esperaba que FCFS tuviera el peor rendimiento, pero no una diferencia tan grande entre SSTF y SCAN. SSTF gana en movimiento total, ya que en la cola hay un grupo de peticiones agrupado (201 y 210 arriba, y el resto abajo) y lo recorre sin volver atrás. 
SCAN se encarga de realizar un descenso hasta 0, aunque la petición más baja sea 27. Por lo cual SCAN garantiza que ninguna petición espere indefinidamente, mientras que SSTF puede dejar sin atender (inanición) a una petición lejana si siguen llegando otras más cercanas.

## 2. El orden del Round Robin

Por qué las llegadas entran a la cola antes que la tarea expropiada, y qué
pasa con los números si se invierte. **Con el ejemplo de su propia semilla**:
señale las dos tareas concretas cuyo orden cambia.

- Valor que cambia si se invierte: (espera_prom ).en una ejecución normal el resultado es  17.20,
  con el orden invertido cambia a 16.80.

- Valor que **no** cambia, y por qué:  (cambios_ctx) (10 en ambos casos). Cada tarea recibe la CPU tantas veces como turnos necesita (ráfaga  dividida entre el quantum, redondeada hacia arriba: 3+2+1+3+1 = 10).  Eso no depende del orden de la cola.

- El caso concreto en mi semilla: T1 y T4. En t=7 se acaba el turno de T1 y justo en ese instante llega T4. Mi código mete primero a T4 (cola: T2, T3, T4, T1). Al invertir, T1 pasa por delante de T4, y también por delante de T2 y T3, que ya estaban esperando. Por eso la espera de T1
  baja de 25 a 12, mientras que las de T2, T3 y T5 suben, y el promedio queda en 16.80.


![Mi código: cambios_ctx 10, espera_prom 17.20](img/RR-correcto.png)
![Orden invertido (copia en /tmp/inversion): cambios_ctx 10, espera_prom 16.80](img/RR-invertido.png)

---
## 3. FIFO contra LRU

Las dos líneas de **su** código en que se diferencian:

```c
if (p == POL_LRU) {
    instante[pos] = i;
```
El acceso concreto de **su** cadena de referencia en que empiezan a divergir:

El acceso concreto en que empiezan a divergir: el acceso 9 de mi cadena (página 7). En el acceso 8 la página 1 fue un acierto; LRU la renovó y FIFO no. En el acceso 9 hay fallo con los marcos llenos: FIFO expulsa la página 1 (la que entró primero) y LRU expulsa la página 5 (la que lleva más tiempo sin usarse).


---
## 4. Su anomalía de Belady

- Fallos con mis marcos (FIFO): 13 (4 marcos)
- Fallos con un marco más (FIFO): 13 (4 marcos)
- ¿Apareció la anomalía? : No
- Por qué FIFO puede empeorar con más marcos y LRU no: FIFO siempre descarta el registro mas antiguo en memoria, al agregar un marco cambia el orden de  salida, y puede descartar una que iba a ser requerida, por lo cual en ciertas cadenas de eventos mas marcos  generan mas fallas. LRU elimina la pagina que tiene mas tiempo sin ser usada,con un marco más guarda las mismas páginas que con un marco menos, y una más, así que lo que antes cabía
  sigue cabiendo y los fallos nunca aumentan 

---

## 5. La condición de carrera del módulo 5

### 5.1 Reproducción — las 10 sumas ANTES de arreglar

```
CNT|1113782430|IPC|suma|7347570645
CNT|1113782430|IPC|suma|7039570860
CNT|1113782430|IPC|suma|7119570608
CNT|1113782430|IPC|suma|7110570769
CNT|1113782430|IPC|suma|7144570677
CNT|1113782430|IPC|suma|7257571009
CNT|1113782430|IPC|suma|7197570839
CNT|1113782430|IPC|suma|6813571128
CNT|1113782430|IPC|suma|7135570776
CNT|1113782430|IPC|suma|7051571710


suma correcta según MI_SEMILLA.txt: 7170570015
```

### 5.2 El diagnóstico


``` c

    op(VACIOS, -1);
    int pos = b->escritura;     /* línea 103: lee la posición ANTES del mutex */
    op(MUTEX, -1);
    b->datos[pos] = valor;
    b->escritura = (pos + 1) % cap;
    op(MUTEX, +1);

```

Cada proceso revisa primero la posición donde va a escribir (`b->escritura`). Como esta lectura se hace **antes** de entrar al mutex, dos procesos pueden leer el mismo índice antes de que alguno lo actualice. Por ejemplo, si el proceso A y el proceso B leen la posición 3 al mismo tiempo, A entra primero y escribe su dato, pero luego B entra y escribe en esa misma posición 3, sobrescribiendo el valor de A. Como resultado, el dato de A se pierde, queda solo el de B y el puntero de escritura avanza una sola vez en lugar de dos.

### 5.3 El arreglo
"Para solucionarlo, se limita el acceso moviendo la lectura de la posición dentro del mutex. Ahora el proceso debe pedir primero el mutex y solo cuando lo obtiene lee la posición, escribe su dato y la actualiza. Mientras tanto, el siguiente proceso queda obligado a esperar afuera; cuando el primero termina y libera el mutex, el siguiente entra, lee la nueva posición ya actualizada y así se evita sobrescribir un dato existente."
```c
op(VACIOS, -1);
op(MUTEX, -1);
int pos = b->escritura;      /* ahora se lee DENTRO de la sección crítica */
b->datos[pos] = valor;
b->escritura = (pos + 1) % cap;
op(MUTEX, +1);
op(LLENOS, +1);
```

Qué descarté y por qué (espera activa, sleep, ampliar la sección crítica,
serializar los productores):
- **Espera activa:** aumenta el consumo de CPU y no garantiza que los dos procesos no lean la misma posición
- **Usar (sleep) - pausa:** solo reduce la probabilidad de que dos procesos hagan la lectura 
- *`sleep`:* solo reduce la probabilidad y depende de la máquina; la carrera queda tapada, no arreglada.
- **Ampliar la sección crítica:** tomar el mutex antes de vacios produce interbloqueo, porque el productor retiene el mutex esperando un hueco y el agregador necesita ese mutex para liberarlo.
- **Serializar a los productores con un semáforo global**: es adecuado, pero elimina el paralelismo entre sensores; el mutex ya protege solo los pocos instantes que lo requieren.

### 5.4 Las 10 sumas DESPUÉS

```
CNT|1113782430|IPC|suma|7170570015
CNT|1113782430|IPC|suma|7170570015
CNT|1113782430|IPC|suma|7170570015
CNT|1113782430|IPC|suma|7170570015
CNT|1113782430|IPC|suma|7170570015
CNT|1113782430|IPC|suma|7170570015
CNT|1113782430|IPC|suma|7170570015
CNT|1113782430|IPC|suma|7170570015
CNT|1113782430|IPC|suma|7170570015
CNT|1113782430|IPC|suma|7170570015
```

---
## 6. Señales

- Por qué `printf` no es async-signal-safe: `printf` usa un búfer interno  y un candado. Si la señal llega justo cuando el programa está dentro de un `printf` (o un `malloc`) y el controlador vuelve a llamar a `printf`, la segunda llamada toca ese mismo búfer a medias, o espera un candado que nunca se libera porque el código interrumpido no puede continuar. Lo cual resulta texto corrupto o programa colgado. Por eso los controladores  solo ponen una bandera en 1 y el bucle principal hace el trabajo.

- Diferencia entre `signal` y `sigaction`, y por qué importa aquí:  con `signal` el comportamiento depende del sistema (en versiones antiguas el  controlador vuelve al valor por defecto tras la primera señal, y no se sabe si bloquea la misma señal durante el }controlador). Con `sigaction` todo el proceso es mas claro, el controlador queda instalado y se define manualmente qué señales se bloquean mientras corre. Aquí importa porque el servicio recibe SIGHUP muchas veces (cada `recargar`). Con la semántica antigua, el segundo SIGHUP encontraría el controlador desinstalado y mataría el proceso, porque la acción por defecto de SIGHUP es terminar.
- La carrera entre comprobar la bandera y llamar a `pause()`: cuál es, y cómo
  la cerré:  : **no fue cerrada** (revisar la sección 8). La carrera es esta: el bucle revisa las banderas (`cnt_recargar`, `cnt_volcar`, `cnt_terminar`) y después llama a `pause()`. Si una señal llega justo entre la revisión y el `pause()`, el controlador pone la bandera en 1, pero `pause()` queda
  esperando una señal que ya llegó. El proceso no atiende esa señal hasta que llegue otra. La forma correcta de cerrarla es bloquear las señales con `sigprocmask` antes de revisar las banderas y esperar con `sigsuspend` en lugar de `pause()`, porque `sigsuspend` desbloquea y duerme en un solo paso, sin hueco en medio.
---

## 7. Uso de inteligencia artificial *(opcional, no resta puntos)*

| Para qué la usé                                      | Qué me dio                                                                                                                                | Qué tuve que corregirle                                                                                |
| ---------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------ |
| Interpretacion de Valores Hexadecimales              | El codigo ASCII del registro, ademas de la posibilidad de encontrar informacion necesaria para la resolucion de la tarea 1.1              | No fue necesaria una correcion                                                                         |
| Explicacion del funcionamiento                       | En base a los resultados presentados, me genero una explicacion del proceso de compilacion y como es que llega a un resultado no esperado | Revisar a profundidad en la web si la informacion era verididca ademas de contextualizar a profundidad |
| Busqueda e Implementacion de Soluciones en el Codigo | Tras un analisis de requerimientos del sistema, este nos entrega soluciones o alternativas al codigo usado                                | Revisión de código, ademas de una petición de profundización en alternativas                           |

---

## 8. Lo que no alcancé a hacer

Ser honesto aquí vale más que dejarlo en blanco. Un módulo declarado
incompleto con el diagnóstico de por qué se califica mejor que un módulo
que finge funcionar.

Cerrar la carrera entre la revisión de banderas y `pause()` en `bucle_residente` (`principal.c`, módulo de señales). El código instala los controladores con `sigaction` y estos solo ponen una bandera, pero entre el `if` que revisa las banderas y el `pause()` queda una ventana en la que una señal puede perderse. Diagnóstico: `pause()` no es atómico con la revisión. Solución pendiente: `sigprocmask(SIG_BLOCK, ...)` antes del bucle y `sigsuspend(&vacia)` en lugar de `pause()` No se aplico a falta de tiempo antes de la entrega.
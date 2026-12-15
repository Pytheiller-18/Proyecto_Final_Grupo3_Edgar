# Bitácora de ingeniería — Proyecto CENTINELA

**Estudiante:** Ana Catalina Salazar Romero
**Documento:** 1026158102
**Fecha de entrega:*miércoles 16 de diciembre de 2026*

> Esta bitácora es requisito para presentarse a la sustentación. No es un
> informe de actividades: es donde usted demuestra que entendió el sistema,
> no solo que funciona. Escríbala **sobre la marcha**, no al final.
>
> Si usó inteligencia artificial, dígalo: para qué, y qué tuvo que corregirle.
> Eso no resta un punto.

---

## 1. Decisiones de diseño

Tres decisiones que usted tomó, con la alternativa que descartó y el motivo.
No sirve "usé una lista enlazada": sirve "usé X en vez de Y porque Z".

### 1.1
**Decisión:** Arreglar la carrera moviendo la lectura de `b->escritura` dentro del mutex.
**Alternativa descartada:** Un semáforo global que pusiera en fila a los productores.
**Por qué:** Da la suma correcta, pero se pierde la concurrencia y el buffer acotado deja de tener sentido.

### 1.2
**Decisión:** Al recibir SIGHUP, cargar la semilla en una variable nueva y reemplazar la anterior solo si cargó bien.
**Alternativa descartada:** Liberar la semilla actual y después cargar la nueva.
**Por qué:** Si el archivo nuevo está corrupto, el servicio quedaría sin datos. Así sigue con los anteriores.

### 1.3
**Decisión:** Para rotar el log, renombrarlo y mandar SIGHUP para que el programa abra uno nuevo.
**Alternativa descartada:** Copiar el log y vaciarlo (`copytruncate`).
**Por qué:** Lo que se escriba entre la copia y el vaciado se pierde.

---

## 2. El orden del Round Robin

Por qué las llegadas entran a la cola antes que la tarea expropiada, y qué
pasa con los números si se invierte. **Con el ejemplo de su propia semilla**:
señale las dos tareas concretas cuyo orden cambia.

- Valor que cambia si se invierte: en general, la espera promedio (`RR|espera_prom`),
  porque cambia quién queda adelante en la cola.
- Valor que **no** cambia, y por qué: los cambios de contexto (`RR|cambios_ctx`),
  porque cada tarea sigue necesitando la misma cantidad de rodajas.
- El caso concreto en mi semilla: **no ocurre**. Con quantum 5 las rodajas terminan
  en 7, 12, 17, 22, 27..., y las llegadas son en 2, 4, 8, 10, 10 y 14. Nunca coincide
  una llegada con una expropiación, así que al invertir el orden mi resultado sigue
  igual: 13 cambios y espera promedio 23.50.

---

## 3. FIFO contra LRU

Las dos líneas del código del grupo (`memoria.c`) en que se diferencian:

```c
if (p == POL_LRU) {
    instante[pos] = i;   /* en un acierto, LRU renueva; FIFO no */
}
```

El acceso concreto de mi cadena de referencia en que empiezan a divergir:
el **acceso 12** (página 4). FIFO expulsa la página 3, que fue la que entró primero;
LRU expulsa la 0, que lleva más tiempo sin usarse. La diferencia en fallos aparece
en el acceso 21 (página 0): en FIFO es acierto y en LRU es fallo.
Totales: FIFO 6, LRU 7, óptimo 6.

---

## 4. Su anomalía de Belady

- Fallos con mis marcos (FIFO): 6 (4 marcos)
- Fallos con un marco más (FIFO): 6 (5 marcos)
- ¿Apareció la anomalía? No
- Por qué FIFO puede empeorar con más marcos y LRU no: en LRU, las páginas que se
  tienen con N marcos siempre están incluidas en las que se tendrían con N+1. En FIFO
  no se cumple, porque más marcos cambian el orden en que se expulsan las páginas.

---

## 5. La condición de carrera del módulo 5

### 5.1 Reproducción — las 10 sumas ANTES de arreglar

```
CNT|1026158102|IPC|suma|8983596865
CNT|1026158102|IPC|suma|8840599279
CNT|1026158102|IPC|suma|8943596734
CNT|1026158102|IPC|suma|8948596513
CNT|1026158102|IPC|suma|8976601027
CNT|1026158102|IPC|suma|8967599703
CNT|1026158102|IPC|suma|9083596971
CNT|1026158102|IPC|suma|9014595308
CNT|1026158102|IPC|suma|8949590192
CNT|1026158102|IPC|suma|9031600395
suma correcta según MI_SEMILLA.txt: 8941596684
aciertos: 0 de 10
```

### 5.2 El diagnóstico

Cada productor ejecutaba `int pos = b->escritura;` **antes** de `op(MUTEX, -1)`.

Evidencia de mi traza:

```
sensor 2 -> pos 2
sensor 3 -> pos 2
---
sensor 3 -> pos 4
sensor 0 -> pos 4
```

Entrelazado:

```
tiempo      Sensor 2                 Sensor 3                 escritura
t1          lee pos = 2                                       2
t2                                   lee pos = 2              2
t3          datos[2] = su valor                               2
t4          escritura = 3                                     3
t5                                   datos[2] = su valor      3   <- borra el del sensor 2
t6                                   escritura = 3            3
```

Por qué el **conteo** cuadraba mientras la **suma** no: los dos sensores hacían
`op(LLENOS, +1)`, así que el agregador leía tantas veces como lecturas se
producían. Pero un dato quedaba borrado y en su lugar se leía una casilla con un
valor viejo. El índice seguía siendo una posición válida, pero avanzaba una sola
vez por dos escrituras.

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

Qué descarté y por qué:
- `sleep`: solo reduce la probabilidad del choque.
- Espera activa: gasta CPU y no es atómica.
- Mutex alrededor de todo el bucle o un semáforo global: se pierde la concurrencia.
- Poner `MUTEX` antes de `VACIOS`: puede causar interbloqueo.

### 5.4 Las 10 sumas DESPUÉS

```
CNT|1026158102|IPC|suma|8941596684
CNT|1026158102|IPC|suma|8941596684
CNT|1026158102|IPC|suma|8941596684
CNT|1026158102|IPC|suma|8941596684
CNT|1026158102|IPC|suma|8941596684
CNT|1026158102|IPC|suma|8941596684
CNT|1026158102|IPC|suma|8941596684
CNT|1026158102|IPC|suma|8941596684
CNT|1026158102|IPC|suma|8941596684
CNT|1026158102|IPC|suma|8941596684

```

---

## 6. Señales

- Por qué `printf` no es async-signal-safe: usa un buffer interno. Si la señal
  interrumpe un `printf` a medias y el manejador llama otro, la salida se puede
  dañar o el programa trabarse. Por eso el manejador solo levanta una bandera.
- Diferencia entre `signal` y `sigaction`, y por qué importa aquí: el
  comportamiento de `signal` cambia entre sistemas; `sigaction` es uniforme y deja
  controlar qué pasa mientras se atiende la señal.
- `volatile`: obliga a volver a leer la variable, porque puede cambiar en cualquier momento.
- `sig_atomic_t`: tipo que se escribe de una sola vez.
  
- La carrera entre comprobar la bandera y llamar a `pause()`: si la señal llega
  entre las dos cosas, el programa se duerme sin atenderla. **No la cerré.** La
  solución es bloquear las señales con `sigprocmask` y esperar con `sigsuspend`,
  que desbloquea y duerme en un solo paso.
  
- La carrera entre comprobar la bandera y llamar a `pause()`: Dónde está. En bucle_residente, el programa primero revisa las banderas       (cnt_recargar, cnt_volcar, cnt_terminar) y después llama a pause(). Son dos pasos separados, y entre ellos hay un hueco en el que puede   llegar una señal.

  Entrelazado concreto (el proceso principal frente al núcleo entregando SIGUSR1):
```
  tiempo   Proceso principal                    Señal
  t1       if (cnt_volcar) -> es 0, no hace nada
  t2                                            llega SIGUSR1: el manejador pone cnt_volcar = 1
  t3       pause()  -> se duerme
  t4       ...duerme esperando una señal que ya pasó
```
  La bandera quedó levantada, pero el proceso ya la había revisado y ahora duerme. El volcado no se atiende hasta que llegue otra señal     cualquiera.

  Qué consecuencia tendría en CENTINELA. Si la señal perdida es SIGTERM, el servicio no termina. centinela.sh parar espera 10 s, ve que     el proceso sigue vivo y manda SIGKILL, que no se puede capturar: queda un "apagado sucio", sin pasar por liberar_semilla ni por el       cierre de la traza. Es un fallo que casi nunca ocurre, porque la ventana es de microsegundos, pero ocurre.

  Por qué es la misma clase de error que la etapa 6. En la etapa 6, leer escritura y usarla eran dos pasos, y otro proceso se colaba en     medio. Aquí comprobar la bandera y dormirse son dos pasos, y la señal se cuela en medio. En ambos casos hay que hacer los dos pasos de    forma atómica.

  Cómo se cierra. Con sigprocmask y sigsuspend:

  Antes del bucle, sigprocmask(SIG_BLOCK, ...) bloquea HUP, USR1 y TERM.
  Con las señales bloqueadas, revisar las banderas es seguro: si llega una señal mientras tanto, queda pendiente y no corre el manejador.
  Si no hay nada que atender, sigsuspend(&vacia) instala una máscara vacía y duerme, en una sola operación atómica. Si había una señal      pendiente, se entrega en ese momento, el manejador corre y sigsuspend retorna.

  Por qué ninguna de las dos piezas sirve sola:

  pause() solo: no puede desbloquear y dormir a la vez, así que el hueco sigue ahí.
  sigprocmask más pause(): si las señales siguen bloqueadas, pause() nunca despertaría. Si las desbloqueas justo antes de pause(),          reabres el mismo hueco.
  sigsuspend hace justo lo que falta: desbloquear y dormir sin que haya un instante entre las dos cosas.

  Estado en mi código. No la cerré: mi bucle usa pause(). Es el hueco que identifiqué y expliqué. Cerrarlo es un cambio de pocas líneas     (bloquear las tres señales antes del while, reemplazar pause() por sigsuspend(&vacia) y desbloquear al salir), pero decidí no tocar el    código sin poder volver a pasar todas las pruebas.
  
- Prueba: sobrevivió a HUP y USR1 y terminó con TERM.

---

## 7. Uso de inteligencia artificial *(opcional, no resta puntos)*

| Para qué la usé | Qué me dio | Qué tuve que corregirle |
|---|---|---|
| Guiarme en la carrera (etapa 6) | Pasos para reproducirla, la traza, la explicación y el arreglo | Nada en el código |
| Señales y guiones (etapas 7 y 8) | El código de `principal.c` y de los tres guiones; yo lo instalé y lo probé | Nada en el código |
| Revisar objetos IPC | Primero supuso que los 9 segmentos eran restos míos | Con `ipcs -m` vimos que 8 eran de otras aplicaciones |
| Redactar esta bitácora | Un borrador con mis resultados | Nada |

---

## Registro de tareas (etapas 6 a 8)

- **6.5 IPC:** Durante las pruebas interrumpidas quedaron segmentos míos, que borré con ipcrm.
  Después de limpiar, los 8 segmentos restantes no eran 152 bytes.
- **8.1:** `set -e` termina el guion si una orden falla; `pipefail` hace que una
  tubería falle si falla cualquiera de sus partes.
- **8.3 Inodo:** líneas en `bitacora.log`: 0. En `bitacora.log.1`: 100.
  Pasa porque el proceso escribe en el mismo inodo aunque el archivo cambie de nombre.
  Lo resolví reabriendo el log al recibir SIGHUP.
- **8.4:** `du` mide lo que ocupan los archivos de una carpeta; `df` mide todo el
  sistema de archivos. Para la cuota sirve `du`.
- **8.5 Cron:** mi periodo es 5 minutos y 5 divide a 60, así que `*/5` es exacto.
  Si N no divide a 60, el guion corre cada minuto y solo actúa cuando toca.

---

## 8. Lo que no alcancé a hacer

- No cerré la carrera de `pause()` (sección 6).
---
9.3 Ensayo en máquina limpia: cloné el repositorio en una carpeta nueva y compilé sin avisos. Con las tres semillas del grupo la traza dio los valores esperados y pasaron las 7 pruebas (con unshare --ipc por los segmentos del escritorio). Las semillas corruptas salieron con código 5. No faltó ningún paquete.


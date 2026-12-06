# Bitácora de ingeniería — Proyecto CENTINELA

**Estudiante:Juan Camilo Echavarria Tabares**
**Documento:1113782430**
**Fecha de entrega:**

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
-  MAL la suma da 0 en las 10 corridas: el modulo 5 no esta lanzando nada (lo mas probable: el  modulo 1 todavia no lee n_sensores)
La Batería [6]
-  MAL quedaron 10 segmento(s) y 0 arreglo(s) de semaforos sin liberar
limpielos con: ipcs -m | awk '$1=="0x00000000"{print $2}' | xargs -r -n1 ipcrm -m
 
Como tal no se cuenta pero 
La Bateria [7] : Advertencia de paquetes requeridos

![Make Inicial]( img/2-make-pruebas1.png)

****
****
se procede con la instalación de shellcheck a petición del sistema, esta instalación se hace posterior a la compilación a causa de que en esta no se detectaron errores, pero se tiene en cuenta la alerta del modulo [7] guiones de shellcheck

`sudo apt install build-essential valgrind gdb shellcheck`

![Prueba con correcion ](img/2-make-pruebas2.png)



## 1. Decisiones de diseño

Tres decisiones que usted tomó, con la alternativa que descartó y el motivo.
No sirve "usé una lista enlazada": sirve "usé X en vez de Y porque Z".

### 1.1
**Decisión:**
**Alternativa descartada:**
**Por qué:**

### 1.2
**Decisión:**
**Alternativa descartada:**
**Por qué:**

### 1.3
**Decisión:**
**Alternativa descartada:**
**Por qué:**

---

## 2. El orden del Round Robin

Por qué las llegadas entran a la cola antes que la tarea expropiada, y qué
pasa con los números si se invierte. **Con el ejemplo de su propia semilla**:
señale las dos tareas concretas cuyo orden cambia.

- Valor que cambia si se invierte:
- Valor que **no** cambia, y por qué:
- El caso concreto en mi semilla:

---

## 3. FIFO contra LRU

Las dos líneas de **su** código en que se diferencian:

```c

```

El acceso concreto de **su** cadena de referencia en que empiezan a divergir:

---

## 4. Su anomalía de Belady

- Fallos con mis marcos (FIFO):
- Fallos con un marco más (FIFO):
- ¿Apareció la anomalía?
- Por qué FIFO puede empeorar con más marcos y LRU no:

---

## 5. La condición de carrera del módulo 5

### 5.1 Reproducción — las 10 sumas ANTES de arreglar

```
corrida  1:
corrida  2:
...
corrida 10:
suma correcta según MI_SEMILLA.txt:
```

### 5.2 El diagnóstico

Qué dos instrucciones, de qué dos procesos, en qué orden se intercalan para
que se pierda una lectura. Un diagrama o una tabla de entrelazado.
*"Faltaba un mutex" no es un diagnóstico.*

```




```

Por qué el **conteo** cuadraba mientras la **suma** no:

### 5.3 El arreglo

```c

```

Qué descarté y por qué (espera activa, sleep, ampliar la sección crítica,
serializar los productores):

### 5.4 Las 10 sumas DESPUÉS

```
corrida  1:
...
corrida 10:
```

---

## 6. Señales

- Por qué `printf` no es async-signal-safe:
- Diferencia entre `signal` y `sigaction`, y por qué importa aquí:
- La carrera entre comprobar la bandera y llamar a `pause()`: cuál es, y cómo
  la cerré:

---

## 7. Uso de inteligencia artificial *(opcional, no resta puntos)*

| Para qué la usé | Qué me dio | Qué tuve que corregirle |
|---|---|---|
|  |  |  |

---

## 8. Lo que no alcancé a hacer

Ser honesto aquí vale más que dejarlo en blanco. Un módulo declarado
incompleto con el diagnóstico de por qué se califica mejor que un módulo
que finge funcionar.

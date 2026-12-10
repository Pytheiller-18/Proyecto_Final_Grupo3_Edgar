# Bitácora de ingeniería — Proyecto CENTINELA

**Estudiante:** Ana Catalina Salazar Romero
**Documento:** 1026158102
**Fecha de entrega:**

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

Qué dos instrucciones, de qué dos procesos, en qué orden se intercalan para
que se pierda una lectura. Un diagrama o una tabla de entrelazado.
*"Faltaba un mutex" no es un diagnóstico.*

sensor 2 -> pos 2
sensor 3 -> pos 2
---
sensor 3 -> pos 4
sensor 0 -> pos 4
---
sensor 0 -> pos 5
sensor 3 -> pos 5
---
sensor 3 -> pos 5
sensor 1 -> pos 5
---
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

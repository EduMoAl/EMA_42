*Este proyecto ha sido creado como parte del currículo de 42 por emoraga.*

# get_next_line

## Descripción

`get_next_line` es una función en C que devuelve, en cada llamada, la
siguiente línea de un descriptor de archivo.
Llamarla repetidamente en un bucle permite leer todo el contenido línea a
línea hasta el final.

```c
char *get_next_line(int fd);
```

- **Valor devuelto:** la línea leída, incluyendo el `\n` final salvo que se
  haya llegado al final del archivo y este no termine en `\n`.
  Devuelve `NULL` cuando no queda nada por leer o si ocurre un error.
- **Funciones permitidas:** `read`, `malloc`, `free`.

### Archivos

| Archivo                  | Contenido                                                |
| ------------------------ | -------------------------------------------------------- |
| `get_next_line.c`        | `get_next_line` y sus funciones auxiliares de lectura    |
| `get_next_line_utils.c`  | Funciones auxiliares de cadenas                          |
| `get_next_line.h`        | Prototipos y valor por defecto de `BUFFER_SIZE`          |

## Instrucciones

### Compilación

El tamaño del buffer de `read` se define con `-D BUFFER_SIZE=n`. Si no se
indica, se usa el valor por defecto (42).

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

### Uso

El proyecto no entrega un `main`; un ejemplo mínimo de programa de prueba es:

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int main(int argc, char **argv)
{
	int		fd;
	char	*line;

	fd = open(argv[1], O_RDONLY);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

Cada línea devuelta está reservada con `malloc`: quien llama debe liberarla
con `free`.
Para leer de la entrada estándar se usa `fd = 0`.
Otro uso curioso se obtiene al definir `fd = 1` en el `main` propuesto.

## Algoritmo y justificación

### Idea general

El estado entre llamadas se guarda en **una única variable estática**,
`prev`, un array de `BUFFER_SIZE + 1` bytes. Contiene lo que se leyó de más
en la llamada anterior, es decir, los caracteres que había después del `\n`
de la línea ya devuelta. Así no se pierde nada entre llamadas y no hace falta
leer el archivo entero.

### Flujo de `get_next_line(fd)`

1. **Caso rápido:** si `prev` ya contiene un `\n`, la línea está completa en
   memoria. `str_split` copia a una cadena nueva el principio de `prev`
   (desde el inicio hasta el primer `\n`, incluido) y deja en `prev` solo lo
   que sobra. No se llama a `read`.
2. **Lectura:** si no, se reserva con `malloc` un buffer temporal de
   `BUFFER_SIZE + 1` bytes y `create_line` lee con `read` en bloques de
   `BUFFER_SIZE` bytes, concatenando cada bloque en una cadena acumulada, hasta
   que el último bloque leído contiene un `\n` o `read` devuelve 0 (fin de
   archivo). Se lee lo mínimo necesario: en cuanto aparece un salto de línea se
   deja de leer.
3. **Fin de archivo sin datos:** si no se leyó nada y `prev` está vacío, se
   devuelve `NULL`.
4. **Montaje de la línea (`prepare_return`):**
   - Si lo leído contiene `\n`, se corta en dos: la línea (hasta el `\n`
     incluido) y el sobrante, que se copia a `prev` para la siguiente llamada.
     El resultado es `prev` anterior + la línea.
   - Si no contiene `\n` (último tramo del archivo sin salto final), el
     resultado es `prev` + lo leído y `prev` queda vacío.
5. **Liberación:** el buffer temporal y las cadenas intermedias se liberan en
   todos los caminos de salida, incluidos los de error.

### Funciones

#### En `get_next_line.c`

- **`char *get_next_line(int fd)`**: función principal. Guarda el sobrante de
  lecturas anteriores en la variable estática `prev`. Si `prev` ya contiene
  una línea completa, la devuelve sin leer. Si no, reserva el buffer de
  lectura, llama a `create_line` y a `prepare_return`, libera el buffer y
  devuelve la línea (o `NULL`).
- **`char *create_line(int fd, char *prev, char *buff_read)`**: lee con
  `read_unit` y va concatenando cada bloque en una cadena nueva hasta que
  aparece un `\n` o se llega al final del archivo. Devuelve `NULL` (y vacía
  `prev`) si `read` falla, si falla un `malloc` o si no queda nada por leer
  y `prev` está vacío.
- **`int read_unit(int fd, char *buff)`**: envuelve `read`. Lee como máximo
  `BUFFER_SIZE` bytes, añade el `'\0'` al final del buffer y devuelve los
  bytes leídos, o -1 si `read` falla.
- **`char *prepare_return(char *retval, char *prev)`**: recibe todo lo leído
  hasta ahora y lo reparte. Si hay un `\n`, separa la línea y deja el sobrante
  en `prev`. Si no lo hay, no queda sobrante y `prev` se vacía. En ambos casos
  la línea devuelta es el contenido anterior de `prev` seguido de lo leído.
  Libera la cadena recibida.
- **`char *error(char *prev, char *to_free)`**: ruta común de error. Libera
  `to_free` (puede ser `NULL`), vacía `prev` y devuelve `NULL`.

#### En `get_next_line_utils.c`

- **`int str_len(char *str)`**: devuelve la longitud de una cadena.
- **`int is_in(char *str, char c)`**: devuelve la posición de la primera
  aparición de `c` en `str`, o -1 si no está.
- **`char *str_split(char *str)`**: divide `str` en el primer `\n`. Devuelve
  una cadena nueva con el principio (hasta el `\n` incluido) y deja en `str`
  el resto, desplazado al inicio. Se asume que `str` contiene un `\n`.
  Devuelve `NULL` si falla el `malloc`.
- **`char *str_append(char *fst, char *scd)`**: devuelve una cadena nueva,
  reservada con `malloc`, con `fst` seguido de `scd`. No modifica ni libera
  ninguna de las dos.
- **`void *ft_memcpy(void *dst, const void *src, size_t n)`**: copia `n`
  bytes de `src` a `dst` (las zonas no deben solaparse) y devuelve `dst`.
  Se usa para copiar el sobrante a `prev`.

### Por qué este diseño

- **Una sola variable estática y sin globales**, como exige el enunciado.
- **`prev` tiene tamaño fijo `BUFFER_SIZE + 1`:** el sobrante tras un `\n`
  siempre es menor que un bloque leído, porque el `\n` aparece en el último
  `read` y solo puede sobrar parte de ese bloque. Nunca se desborda.
- **El buffer de lectura va en el heap**, no en la pila, para que valores
  enormes de `BUFFER_SIZE` (por ejemplo 10000000) no provoquen un
  desbordamiento de pila. Con `BUFFER_SIZE = 1` funciona igual, solo con más
  llamadas a `read`.
- **Gestión de errores:** si `read` devuelve -1 o falla un `malloc`, se libera
  lo reservado, se vacía `prev` y se devuelve `NULL`, sin dejar estado
  inconsistente para llamadas posteriores.
- **Complejidad:** cada llamada copia la cadena acumulada al añadir un bloque,
  así que las líneas muy largas con `BUFFER_SIZE` pequeño cuestan más. Se
  prefirió esta solución por su sencillez y por cumplir la Norma de 42.

## Curiosidades

### Tiempo de ejecución según `BUFFER_SIZE`

Se midió cuánto tarda `get_next_line` en leer un documento completo con
distintos valores de `BUFFER_SIZE` (de 1 a 10000000). El documento tiene
1,14 MB y 20.041 líneas (casi todas de 0 a 120 caracteres, 41 de ellas de
5000 y la última sin `\n` final). Cada punto es la mediana de 5 ejecuciones,
compilando con `-Wall -Wextra -Werror` y sin optimizar.

*Para ver una gráfica muy guay de la evolución del tiempo de ejecución vs
`BUFFER_SIZE`, pregunta a emoraga.*

| `BUFFER_SIZE` | Tiempo |
| ------------- | ------ |
| 1             | 2,62 s |
| 8             | 341 ms |
| 64            | 58 ms  |
| **256 – 512** | **29 ms (mínimo)** |
| 4096          | 92 ms  |
| 65536         | 1,23 s |
| 1048576       | 18,3 s |
| 10000000      | 21,6 s |

La curva tiene forma de U:

- **A la izquierda (buffer pequeño)** manda el número de llamadas a `read`.
  Cada vez que se duplica `BUFFER_SIZE`, el tiempo se reduce casi a la mitad.
- **A la derecha (buffer grande)** manda la copia de memoria. Un solo `read`
  trae mucho más que una línea y el sobrante se guarda en `prev`; en cada
  llamada `str_split` desplaza todo ese sobrante al inicio, así que el coste
  crece con el tamaño del buffer. Cuando `BUFFER_SIZE` supera el tamaño del
  documento (1,14 MB) todo el archivo cabe en un solo bloque y el tiempo
  se estabiliza.
- **El óptimo** está en torno a 256–512 bytes para este documento, unas 740
  veces más rápido que con `BUFFER_SIZE=10000000` y unas 90 veces más rápido
  que con `BUFFER_SIZE=1`.

Los resultados dependen de la máquina y del documento (las líneas largas
desplazan el punto óptimo), pero la forma de la curva se mantiene. El
resultado es correcto con todos los valores: en cada medición se comprobó que
se devolvían las 20.041 líneas.

## Recursos

### Referencias

- Enunciado oficial de 42, *Get Next Line* (versión 14.0).
- `man 2 read`, `man 3 malloc`, `man 3 free`.
- Variables estáticas en C (duración de almacenamiento estática).

### Uso de IA

El código del proyecto lo ha escrito emoraga. Se ha utilizado IA
como apoyo en estas tareas:

- **Revisión y pruebas del código ya escrito:** localizar errores concretos
  y ejecutar baterías de pruebas con AddressSanitizer, UBSan y valgrind con
  distintos `BUFFER_SIZE`.
- **Explicaciones detalladas de conceptos varios de programación.**
- **Programa de prueba `main.c`**, que no forma parte de la entrega.
- **Redacción de este README**, a partir del código del proyecto, aunque lo he
  leído y revisado. ^_^

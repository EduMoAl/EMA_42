*Este proyecto ha sido creado como parte del currículo de 42 por emoraga*

# Descripción

Este proyecto consiste en crear una librería en C (`libft.a`) con funciones básicas que serán de utilidad en proyectos de 42 más avanzados.

Las funciones se dividen en 3 bloques:

1. **Funciones de libc:** reimplementación de funciones de la librería estándar (`ft_strlen`, `ft_memcpy`, `ft_atoi`, `ft_strnstr`...).
2. **Funciones adicionales:** funciones que no están en libc o que lo están de otra forma (`ft_substr`, `ft_strjoin`, `ft_split`, `ft_itoa`, `ft_putnbr_fd`...).
3. **Listas enlazadas:** funciones para manejar listas con la estructura `t_list` (`ft_lstnew`, `ft_lstadd_back`, `ft_lstclear`, `ft_lstmap`...).

# Instrucciones

## Compilación

Desde la carpeta del proyecto:

```
make          # compila y genera libft.a
make clean    # borra los archivos objeto (.o)
make fclean   # borra los .o y libft.a
make re       # fclean + make
```

Para usar la librería en otro programa, incluye `libft.h` y enlaza con `libft.a`:

```
cc -Wall -Wextra -Werror main.c -L. -lft
```

## Código de prueba

Cada archivo `.c` contiene código de prueba comentado, formado por dos partes:

1. **Al principio del archivo**, justo después de `#include "libft.h"`, las librerías extra que necesita la prueba, comentadas:
   ```c
   /* # include <stdio.h> */
   /* # include <string.h> */
   ```
2. **Al final del archivo**, un bloque `/* ... */` con un `main` (y, a veces, alguna función auxiliar `static`) para comprobar el funcionamiento de la función.

Este código no forma parte de la función original: su único objetivo es facilitar la corrección entre pares. Puede usar funciones no permitidas por el proyecto (`printf`, `strlen`, `toupper`...), por eso sus librerías están comentadas.

Para usarlo:

1. Descomenta los `# include` del principio del archivo (quita el `/*` y el `*/` de cada línea).
2. Descomenta el bloque del final (quita el `/*` y el `*/` que lo rodean).
3. Compila el archivo junto con la librería:

```
make
cc -Wall -Wextra -Werror ft_strlen.c libft.a
./a.out
```

**El código de prueba puede no cumplir la norma. No debe tenerse en cuenta, ya que no forma parte del código entregado: es solo un comentario.**

# Recursos

- Páginas del manual (`man 3 strlen`, `man 3 memmove`, `man 3 atoi`...) como referencia del comportamiento de las funciones de libc.
- Enunciado del proyecto Libft de 42.
- Documentación de GNU Make, para el `Makefile`.

## Uso de IA

Se ha usado Claude (Claude Code) como apoyo en este proyecto para:

- Revisar y corregir las funciones: tipos y firmas, lecturas fuera de rango, comprobaciones de `NULL` y de `malloc`, fugas de memoria y comportamiento indefinido.
- Escribir los `main` de prueba que están comentados al final de cada archivo.
- Escribir el `Makefile`.
- Ayudar a recuperar y corregir este README.

Las funciones fueron escritas por mí; la IA se usó para encontrar y corregir errores y para generar el código de prueba. Todo el código se ha revisado y probado, y puedo explicar cualquier parte de él.

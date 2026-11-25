*Este proyecto ha sido creado como parte del currículo de 42 por emoraga.*

# ft_printf

## Descripción

**ft_printf** reimplementa la función `printf()` de la libc. El objetivo es
aprender a trabajar con funciones de número variable de argumentos
(`<stdarg.h>`) y a estructurar un código sencillo de extender.

El proyecto genera la librería estática `libftprintf.a`, que expone:

```c
int	ft_printf(char const *, ...);
```

Devuelve el número de caracteres escritos, o `-1` si ocurre un error de
escritura o si el formato termina en un `%` suelto.

### Conversiones implementadas

| Conversión | Descripción |
|---|---|
| `%c` | Un único carácter |
| `%s` | Cadena de caracteres (`(null)` si el puntero es `NULL`) |
| `%p` | Puntero `void *` en hexadecimal (`(nil)` si es `NULL`, como glibc) |
| `%d` / `%i` | Entero con signo en base 10 |
| `%u` | Entero sin signo en base 10 |
| `%x` | Hexadecimal en minúsculas |
| `%X` | Hexadecimal en mayúsculas |
| `%%` | El símbolo de porcentaje |


### Estructura del código

| Archivo | Contenido |
|---|---|
| `ft_printf.c` | Bucle principal que recorre el formato y acumula la longitud escrita |
| `choose_mode.c` | Despachador: elige la función según el carácter tras `%` |
| `prtf_chars.c` | `%c`, `%s`, `%%` y conversiones desconocidas |
| `prtf_nums.c` | `%p`, `%d`, `%i`, `%u`, `%x`, `%X` |
| `prtf_utilities.c` | `prtf_strlen` y `prtf_putnbr_base` |
| `ft_printf.h` | Prototipos |

### Algoritmo y estructura de datos

**Recorrido del formato.** `ft_printf` avanza carácter a carácter por la cadena.
Si el carácter no es `%`, lo escribe directamente. Si lo es, lee el siguiente
carácter y se lo pasa a `choose_mode`. El valor devuelto por cada escritura
(número de caracteres, o `-1`) se suma a un contador total. Ante el primer `-1`
se corta, se llama a `va_end` y se devuelve `-1`.

**Despachador por `if/else`.** `choose_mode` asocia cada especificador a una
función `prtf_*` con la misma firma básica (recibe un `va_list *` y devuelve el
número de caracteres escritos). Se eligió esta forma porque es la más legible
con solo 9 conversiones y cumple la Norma. Para añadir una conversión basta con
escribir su función y añadir una línea, sin tocar el bucle principal. Esto es lo
que hace el diseño extensible.

**`va_list` por puntero.** El `va_list` se pasa como `va_list *` a todas las
funciones. Así cada conversión consume su argumento con `va_arg` y el bucle
principal ve el avance, sin copiar la lista.

**Conversión numérica recursiva.** Todas las conversiones numéricas comparten
una única función, `prtf_putnbr_base(unsigned long n, char *base)`. La base se
define por la longitud de la cadena `base`, de modo que decimal, hexadecimal en
minúsculas y hexadecimal en mayúsculas solo cambian la cadena que se pasa:

- La función se llama a sí misma con `n / base` hasta que `n` es menor que la base.
- Al volver, escribe `base[n % len]`.
- Recorrer así los dígitos de más a menos significativo evita usar un buffer
  intermedio y no necesita `malloc`.

Justificación: es el algoritmo más corto y reutilizable. Una sola función
cubre `%d`, `%i`, `%u`, `%x`, `%X` y `%p`, y la profundidad de recursión está
acotada (máximo 20 llamadas para un `unsigned long` en base 10, 16 en base 16).

**Signo y `INT_MIN`.** `%d` y `%i` leen el `int` en un `long`. Si es negativo,
escriben `-` y niegan el valor ya en `long`, lo que evita el desbordamiento de
`-INT_MIN`. Después usan `prtf_putnbr_base` con valor positivo.

**Punteros.** `%p` convierte el puntero a `unsigned long`. Si es `0` imprime
`(nil)`. En caso contrario imprime `0x` y el valor en hexadecimal.

**Gestión de errores.** Cada escritura con `write` comprueba su retorno, y los
errores se propagan hacia arriba como `-1`. No se reserva memoria dinámica, por
lo que no hay posibilidad de leaks.

## Instrucciones

### Compilación

```sh
make          # genera libftprintf.a en la raíz del repositorio
make clean    # borra los objetos
make fclean   # borra los objetos y la librería
make re       # recompila desde cero
```

El `Makefile` compila con `cc -Wall -Wextra -Werror`, usa `ar` para crear la
librería y no hace relink si no hay cambios.

### Uso

Incluye la cabecera y enlaza con la librería:

```c
#include "ft_printf.h"

int	main(void)
{
	int	n;

	n = ft_printf("Hola %s, tienes %d años (0x%x)\n", "mundo", 42, 255);
	ft_printf("Caracteres escritos: %d\n", n);
	return (0);
}
```

```sh
cc -Wall -Wextra -Werror main.c -L. -lftprintf -o ejemplo
./ejemplo
```

### Tester

El `main` de abajo es un tester de la parte obligatoria (136 casos). Ejecuta
cada caso con el `printf` real y con `ft_printf`, y compara la **salida** y el
**valor de retorno**. Para usarlo, copia el código en un archivo temporal
(por ejemplo `main_test.c`, fuera del repositorio) y compila:

```sh
make
cc -w main_test.c -L. -lftprintf -o tester
./tester                                 # imprime cada caso: [OK] o [KO]
valgrind --leak-check=full ./tester      # comprobación de leaks
```

Termina con `136/136 casos correctos - todo OK` y código de salida `0` si todo
coincide. Si no, muestra cada caso fallido con ambas salidas y sale con `1`.
Los avisos de formato se desactivan con `-w` porque algunos casos usan
argumentos a propósito, como `NULL` en `%s`.

Casos cubiertos: `%c` (`0`, `255`, `-1`, varios seguidos), `%s` (`NULL`, vacía,
`\0` incrustado, 10000 caracteres), `%p` (`NULL`, `LONG_MIN`, `ULONG_MAX`, `-1`,
direcciones de pila, función y literal), `%d`/`%i` (`INT_MIN`, `INT_MAX`),
`%u`, `%x`, `%X` (`-1`, `UINT_MAX`), `%%` en todas sus combinaciones, texto sin
conversiones, mezclas de hasta 14 argumentos y fallo de `write` (`/dev/full`,
debe devolver `-1`).

<details>
<summary>Código del tester (main_test.c)</summary>

```c
/*
** main_test.c - tester de ft_printf (solo parte obligatoria).
**
** Compara, para cada caso, la salida y el valor de retorno de ft_printf
** con los de printf. Uso:
**     make && cc -w main_test.c -L. -lftprintf -o tester && ./tester
** Opcional: valgrind --leak-check=full ./tester
*/
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <fcntl.h>
#include <unistd.h>
#include "ft_printf.h"

#define BUF 70000

static int	g_total;
static int	g_fail;
static int	g_saved;
static int	g_fd;

static void	cap_begin(void)
{
	fflush(stdout);
	g_fd = open("/tmp/ft_printf_tester.out", O_RDWR | O_CREAT | O_TRUNC, 0600);
	g_saved = dup(1);
	dup2(g_fd, 1);
}

static void	cap_end(char *out)
{
	int	n;

	fflush(stdout);
	dup2(g_saved, 1);
	close(g_saved);
	lseek(g_fd, 0, SEEK_SET);
	n = read(g_fd, out, BUF - 1);
	out[n < 0 ? 0 : n] = 0;
	close(g_fd);
}

static void	report(const char *fmt, int r_mine, char *mine, int r_ref, char *ref)
{
	g_total++;
	if (r_mine == r_ref && !strcmp(mine, ref))
	{
		printf("[OK] %3d  %s\n", g_total, fmt);
		return ;
	}
	g_fail++;
	printf("[KO] %3d  %s\n     ft_printf (%d): <%.200s>\n"
		"     printf    (%d): <%.200s>\n", g_total, fmt,
		r_mine, mine, r_ref, ref);
}

/* Cada caso se ejecuta con printf y con ft_printf y se comparan. */
#define CHECK(...) do { \
	static char	mine[BUF]; \
	static char	ref[BUF]; \
	int			r_mine; \
	int			r_ref; \
	cap_begin(); \
	r_ref = printf(__VA_ARGS__); \
	cap_end(ref); \
	cap_begin(); \
	r_mine = ft_printf(__VA_ARGS__); \
	cap_end(mine); \
	report(#__VA_ARGS__, r_mine, mine, r_ref, ref); \
} while (0)

static void	test_chars(void)
{
	CHECK("%c", 'a');
	CHECK("%c", '0');
	CHECK("%c", ' ');
	CHECK("%c", '\n');
	CHECK("%c", '\t');
	CHECK("%c", 0);
	CHECK("%c", 127);
	CHECK("%c", 255);
	CHECK("%c", -1);
	CHECK("%c", 256 + 'a');
	CHECK("[%c]", 'x');
	CHECK("%c%c", 'a', 'b');
	CHECK("a%cb%cc", 'x', 'y');
	CHECK("%c%c%c", 0, 'a', 0);
	CHECK("%%c%c", 'q');
}

static void	test_strings(void)
{
	CHECK("%s", "hola");
	CHECK("%s", "");
	CHECK("%s", (char *)NULL);
	CHECK("%s", " ");
	CHECK("%s", "\n");
	CHECK("%s", "con\ttab y\nsalto");
	CHECK("%s", "\0oculto");
	CHECK("%s", "acentos: ñ á é ü");
	CHECK("[%s]", "dentro");
	CHECK("%s%s", "uno", "dos");
	CHECK("%s-%s-%s", "a", "b", "c");
	CHECK("%s", "%s");
	CHECK("%s", "%d%%%x");
	CHECK("texto %s texto", "medio");
	CHECK("%s texto", (char *)NULL);
	CHECK("%s%s%s%s%s", "a", "b", "c", "d", "e");
	CHECK("%s %s", "x", (char *)NULL);
}

static void	test_pointers(void)
{
	int		x;
	char	c;

	CHECK("%p", (void *)&x);
	CHECK("%p", (void *)&c);
	CHECK("%p", (void *)NULL);
	CHECK("%p", (void *)1);
	CHECK("%p", (void *)15);
	CHECK("%p", (void *)16);
	CHECK("%p", (void *)255);
	CHECK("%p", (void *)0xdeadbeef);
	CHECK("%p", (void *)LONG_MAX);
	CHECK("%p", (void *)LONG_MIN);
	CHECK("%p", (void *)ULONG_MAX);
	CHECK("%p", (void *)-1);
	CHECK("%p", (void *)test_chars);
	CHECK("%p", (void *)"literal");
	CHECK("[%p]", (void *)&x);
	CHECK("%p %p", (void *)&x, (void *)&c);
	CHECK("%p%p", (void *)NULL, (void *)NULL);
}

static void	test_ints(void)
{
	CHECK("%d", 0);
	CHECK("%d", 1);
	CHECK("%d", -1);
	CHECK("%d", 9);
	CHECK("%d", 10);
	CHECK("%d", -9);
	CHECK("%d", -10);
	CHECK("%d", 42);
	CHECK("%d", -42);
	CHECK("%d", 100);
	CHECK("%d", 123456789);
	CHECK("%d", INT_MAX);
	CHECK("%d", INT_MIN);
	CHECK("%d", INT_MAX - 1);
	CHECK("%d", INT_MIN + 1);
	CHECK("%i", 0);
	CHECK("%i", -1);
	CHECK("%i", 42);
	CHECK("%i", INT_MAX);
	CHECK("%i", INT_MIN);
	CHECK("%d%d", 7, -7);
	CHECK("[%d]", -7);
	CHECK("%d %i", 5, 6);
}

static void	test_unsigned(void)
{
	CHECK("%u", 0);
	CHECK("%u", 1);
	CHECK("%u", 9);
	CHECK("%u", 10);
	CHECK("%u", 42);
	CHECK("%u", -1);
	CHECK("%u", -42);
	CHECK("%u", INT_MAX);
	CHECK("%u", INT_MIN);
	CHECK("%u", UINT_MAX);
	CHECK("%u", 4294967295U);
	CHECK("[%u]", 99);
	CHECK("%u %u", 3, 4);
}

static void	test_hex(void)
{
	CHECK("%x", 0);
	CHECK("%x", 1);
	CHECK("%x", 9);
	CHECK("%x", 10);
	CHECK("%x", 15);
	CHECK("%x", 16);
	CHECK("%x", 255);
	CHECK("%x", 256);
	CHECK("%x", 0xdeadbeef);
	CHECK("%x", INT_MAX);
	CHECK("%x", INT_MIN);
	CHECK("%x", -1);
	CHECK("%x", UINT_MAX);
	CHECK("%X", 0);
	CHECK("%X", 10);
	CHECK("%X", 15);
	CHECK("%X", 255);
	CHECK("%X", 0xdeadbeef);
	CHECK("%X", INT_MIN);
	CHECK("%X", -1);
	CHECK("%X", UINT_MAX);
	CHECK("%x %X", 0xabc, 0xabc);
	CHECK("[%x][%X]", 0xff, 0xff);
}

static void	test_percent_and_text(void)
{
	CHECK("");
	CHECK("hola");
	CHECK("hola mundo\n");
	CHECK("\n");
	CHECK("\t\n");
	CHECK("%%");
	CHECK("%%%%");
	CHECK("%%%%%%");
	CHECK("100%%");
	CHECK("%%d");
	CHECK("%%%%d");
	CHECK("a%%b%%c");
	CHECK("%% %% %%");
	CHECK("sin conversiones ni argumentos");
	CHECK("raros: \\ \" ' ~ ` ^ {} []");
}

static void	test_mixed(void)
{
	CHECK("%c %s %p %d %i %u %x %X %%", 'a', "s", (void *)&g_total,
		1, 2, 3, 4, 5);
	CHECK("%d|%i|%u", -5, -6, 7);
	CHECK("%x %X %d", 255, 255, 255);
	CHECK("%d%%%d%%", 50, 100);
	CHECK("%d %d %d %d %d %d %d", 1, 2, 3, 4, 5, 6, 7);
	CHECK("%u %u %u %u %u %u %u %u", 1, 2, 3, 4, 5, 6, 7, 8);
	CHECK("%d %d %d %d %d %d %d %d %d %d %d %d %d %d",
		1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14);
	CHECK("%s=%d (%x) [%c]", "valor", INT_MIN, INT_MAX, 'z');
	CHECK("%s%c%s", "a", 0, "b");
}

static void	test_long_output(void)
{
	static char	big[10001];

	memset(big, 'z', 10000);
	CHECK("%s", big);
	CHECK("%s%s", big, big);
	CHECK("%s|%s|%s", big, "x", big);
}

static void	test_errors(void)
{
	int	r;
	int	fd;

	fflush(stdout);
	g_saved = dup(1);
	fd = open("/dev/full", O_WRONLY);
	dup2(fd, 1);
	r = ft_printf("abc%d\n", 5);
	dup2(g_saved, 1);
	close(g_saved);
	close(fd);
	g_total++;
	if (r != -1)
	{
		g_fail++;
		printf("[KO] %3d  write falla (/dev/full): devolvio %d, esperado -1\n",
			g_total, r);
	}
	else
		printf("[OK] %3d  write falla (/dev/full): devuelve -1\n", g_total);
}

int	main(void)
{
	test_chars();
	test_strings();
	test_pointers();
	test_ints();
	test_unsigned();
	test_hex();
	test_percent_and_text();
	test_mixed();
	test_long_output();
	test_errors();
	printf("\n%d/%d casos correctos%s\n", g_total - g_fail, g_total,
		g_fail ? "  <-- HAY FALLOS" : "  - todo OK");
	return (g_fail != 0);
}
```

</details>

## Recursos

### Referencias

- `man 3 printf`: especificación de la función original.
- `man 3 stdarg`: `va_start`, `va_arg`, `va_copy`, `va_end`.
- `man 2 write`.
- `man ar`: creación de librerías estáticas.
- `subject.pdf` de ft_printf, versión 12.0.

### Uso de IA

Se usó Claude Code para estas tareas:

- **Testeo:** ejecutar `norminette`, comprobar el `Makefile`
  (flags, reglas, relink), comparar la salida y el valor de retorno de
  `ft_printf` contra el `printf` real en más de 70 casos límite, y pasar
  Valgrind y AddressSanitizer.
- **Escritura del tester** incluido en este README.
- **Redacción de este README.**

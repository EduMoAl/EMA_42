*Este proyecto ha sido creado como parte del currículo de 42 por emoraga, aboukfal.*

# push_swap

## Descripción

**push_swap** recibe una lista de enteros (el stack `a`) y escribe por la
salida estándar una secuencia de operaciones que la ordena de menor a mayor,
con el menor en la cima, usando un segundo stack `b` vacío al principio. El
objetivo es usar el menor número posible de operaciones.

Solo se permiten estas 11 operaciones:

| Operación | Efecto |
|---|---|
| `sa` / `sb` / `ss` | Intercambia los dos primeros elementos de `a` / `b` / ambos |
| `pa` / `pb` | Mueve la cima de `b` a `a` / la cima de `a` a `b` |
| `ra` / `rb` / `rr` | Rota hacia arriba: la cima pasa al fondo (`a` / `b` / ambos) |
| `rra` / `rrb` / `rrr` | Rota hacia abajo: el fondo pasa a la cima (`a` / `b` / ambos) |

La complejidad de cada estrategia se mide en **número de operaciones de
push_swap**, no en comparaciones ni en tiempo de CPU.

### Índice de desorden

Antes de mover nada se calcula el índice de desorden de `a`: la fracción de
pares (i < j) con `a[i] > a[j]`. Vale 0 si `a` está ordenado y 1 si está en
orden inverso. Se calcula **una sola vez**, en `main` y antes de cualquier
movimiento, en O(n²) comparaciones (no genera operaciones), y ese mismo valor
se pasa a la estrategia adaptativa. Con 0 o 1 elementos no hay pares y vale 0.
Si vale 0, el programa no escribe ninguna operación.

`algo_n_2` y `algo_n` también llaman a `disorder_index`, pero no para medir el
desorden inicial: lo usan como comprobación de "¿`a` ya está ordenado?"
(índice 0) en mitad de la ordenación.

### Estrategias

| Flag | Estrategia | Clase (operaciones) |
|---|---|---|
| `--simple` | Selección del mínimo con parada anticipada | O(n²) |
| `--medium` | Bloques (chunks) de tamaño √n | O(n√n) |
| `--complex` | Quicksort con partición entre stacks | O(n log n) |
| `--adaptive` (por defecto) | Elige el método según el desorden | ver [Adaptativo](#adaptativo) |

### Archivos

| Archivo | Contenido |
|---|---|
| `main.c` | `main`, reserva de los stacks, ejecución de la estrategia, impresión de operaciones |
| `adaptive.c` | Lectura de argumentos (`split_input`), flags (`check_input`) y estrategia adaptativa |
| `check_input.c` | Validación de números, reconocimiento de flags |
| `strings_to_ints.c` | Conversión de las cadenas validadas a `int` |
| `errors.c` | `print_error`, `free_split`, detección de duplicados |
| `disorder_index.c` | Índice de desorden |
| `add_algo.c` | Registro de cada operación en un array dinámico |
| `swap.c`, `push.c`, `rotate.c`, `reverse_rotate.c` | Las 11 operaciones |
| `algo_n_2.c` | Estrategia simple |
| `algo_n_sqrt_n.c`, `aux_fun_algo_n_sqrt_n.c` | Estrategia intermedia, `rank` y `aprox_sqrt_n` |
| `algo_n_log_n.c` | Estrategia compleja (quicksort) |
| `algo_n.c`, `lis.c`, `sort_extracted.c` | Régimen de desorden bajo del adaptativo |
| `small_sort.c` | Entradas de 2 a 5 números en el adaptativo |
| `bench.c` | Nombres de las operaciones y modo `--bench` |
| `headers.h` | Estructura `t_algo`, constantes y prototipos |
| `libft/` | Libft con su propio `Makefile` |

## Instrucciones

### Compilación

```sh
make          # compila libft y después push_swap
make clean    # borra los objetos (también los de libft)
make fclean   # borra los objetos, push_swap y libft.a
make re       # recompila desde cero
```

Se compila con `cc -Wall -Wextra -Werror`. El `Makefile` compila primero la
libft con su propio `Makefile` y no hace relink si no hay cambios.

### Uso

```sh
./push_swap 2 1 3 6 5 8              # adaptativo (por defecto)
./push_swap --simple 5 4 3 2 1       # fuerza la estrategia O(n²)
./push_swap --medium 5 4 3 2 1       # fuerza la estrategia O(n√n)
./push_swap --complex 5 4 3 2 1      # fuerza la estrategia O(n log n)
./push_swap --bench 4 67 3 87 23     # además, métricas por stderr
```

Las flags van **delante** de los números y se leen como mucho dos (una de
modo y `--bench`, en cualquier orden). Una flag después de un número, una flag
desconocida o tres flags dan `Error`. Si se indican dos flags de modo, se usa
la última. Si solo hay flags y ningún número, el programa no escribe nada.

Cada argumento puede contener varios números separados por espacios:
`./push_swap "3 2 1"` equivale a `./push_swap 3 2 1`, y se pueden mezclar
(`3 "2 1" 0`). Esto coincide con el `checker_linux` de referencia y hace que
`ARG="3 2 1"; ./push_swap $ARG` funcione en cualquier shell: bash parte `$ARG`
en palabras, pero zsh no (opción `SH_WORD_SPLIT`, `man zshoptions`).

Sin argumentos, el programa no escribe nada.

### Errores

El programa escribe `Error\n` por la salida de error, y nada por la salida
estándar, si:

- algún argumento no es un entero: `one`, `1a`, `1.5`, `+`, `-`, `++5`;
- algún número no cabe en un `int`: fuera de [−2147483648, 2147483647];
- hay números repetidos (`0` y `-0` cuentan como el mismo);
- algún argumento no contiene ningún número: `""`, `" "`, `1 "" 2`;
- hay una flag mal colocada o desconocida.

Se acepta un signo opcional (`+5` vale 5) y los ceros a la izquierda.

### Modo `--bench`

Tras la ordenación, escribe por **stderr** (nunca por stdout, para no interferir
con el checker). Por ejemplo, `./push_swap --bench 4 67 3 87 23 > /dev/null`
escribe:

```
[bench] disorder:  40.00%
[bench] strategy:  Adaptive / O(n)
[bench] total_ops:  9
[bench]  sa:  0  sb:  0  ss:  0  pa:  2  pb:  2
[bench]  ra:  4  rb:  0  rr:  0  rra:  1  rrb:  0  rrr:  0
```

La línea `strategy` depende de la estrategia usada:

| Caso | `strategy` |
|---|---|
| `--simple` | `Simple / O(n^2)` |
| `--medium` | `Medium / O(n√n)` |
| `--complex` | `Complex / O(n log n)` |
| Adaptativo, n ≤ 5 | `Adaptive / O(n)` |
| Adaptativo, d < 0,2 | `Adaptive / O(n + k log k)` |
| Adaptativo, resto de casos | `Adaptive / O(n log n)` |

### Verificación con el checker

```sh
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker_linux $ARG     # OK
shuf -i 0-9999 -n 500 > args.txt; ./push_swap $(cat args.txt) | wc -l
```

## Algoritmos y justificación

Todas las estrategias trabajan sobre la estructura `t_algo`: dos arrays de
`int` del tamaño de la entrada (`stack_a`, `stack_b`, con la cima en la
posición 0) y un array dinámico `sec` donde cada operación guarda su código.
Al terminar, `main` traduce los códigos a texto. Si una reserva de memoria
falla en cualquier punto, se libera todo y se escribe `Error`.

### Simple: selección, O(n²)

1. Buscar el mínimo de `a` y subirlo por el camino más corto (`ra` si está en
   la mitad superior, `rra` si está en la inferior).
2. `pb` para apartarlo en `b`.
3. Repetir hasta que lo que queda en `a` esté ordenado (parada anticipada).
4. `pa` hasta vaciar `b`: los mínimos salen en orden inverso y quedan en `a` de
   menor a mayor.

**Cota:** con i elementos en `a`, subir el mínimo cuesta como mucho i/2
rotaciones. En total, ½·Σ i + 2n ≈ **n²/4 + 2n** → O(n²).

**Por qué selección:** es el método más fácil de razonar y encaja con estas
operaciones, porque cada número hace un solo viaje a `b` y uno de vuelta. La
burbuja solo intercambia vecinos y necesita muchas rotaciones por pasada; la
inserción obligaría a rotar `b` para colocar cada número en medio de una parte
ya ordenada.

### Intermedio: bloques de √n, O(n√n)

0. `rank`: sustituir cada número por su posición en el orden final (0..n−1).
   No genera operaciones.
1. Tamaño de bloque g = ⌊√n⌋. El bloque k contiene los rangos k·g … (k+1)·g − 1.
2. Mandar los bloques a `b` en orden: si la cima de `a` es del bloque actual,
   `pb`; si no, `ra`.
3. Devolver: buscar el máximo de `b`, subirlo por el camino más corto
   (`rb`/`rrb`) y `pa`, hasta vaciar `b`.

**Cota:** mandar los bloques cuesta como mucho n²/(2g) + n operaciones;
devolverlos, n·g/2 + n. Total: n²/(2g) + n·g/2 + 2n. Derivando respecto a g,
el mínimo está en **g = √n**, y queda **n√n + 2n** → O(n√n).

### Complejo: quicksort entre stacks, O(n log n)

0. `rank`, como en la estrategia intermedia.
1. `quick_a(lo, n)` ordena los n elementos de la cima de `a`, que contienen
   exactamente los rangos lo … lo+n−1. Como el tramo tiene rangos
   consecutivos, el pivote lo + n/2 es la **mediana exacta**: `pb` de la mitad
   menor, se deshacen las rotaciones hechas, y se llama a `quick_a` sobre la
   mitad mayor (que queda en `a`) y a `quick_b` sobre la menor (que está en
   `b`).
2. `quick_b(lo, n)` es simétrica: devuelve a `a` la mitad mayor del tramo de
   `b`, la ordena con `quick_a` y sigue con la mitad menor.
3. Casos base: 0 o 1 elementos no hacen nada; 2 elementos, `sa` si hace falta.

**Cota:** partir un tramo de m elementos cuesta O(m) operaciones (cada
elemento se empuja o se rota como mucho una vez, y las rotaciones se deshacen
otra vez). Como el pivote es la mediana exacta, cada nivel divide los tramos
por la mitad: hay ⌈log₂ n⌉ niveles de O(n) → **O(n log n)**.

### Adaptativo

La estrategia por defecto mira primero el tamaño y después el desorden d:

| Caso | Método | Cota (operaciones) |
|---|---|---|
| n ≤ 5 | `sort_small` | ≤ 2 con 3 números, ≤ 10 con 5 |
| d < 0,2 | LIS + extraer, ordenar, mezclar | O(n + k log k), O(n log n) en el peor caso |
| 0,2 ≤ d < 0,5 | Quicksort entre stacks | O(n log n) ⊂ O(n√n) |
| d ≥ 0,5 | Quicksort entre stacks | O(n log n) |

#### Umbrales

Los valores 0,2 y 0,5 los fija el enunciado. Los valores frontera van al
régimen superior: 0,2 es desorden medio y 0,5 es desorden alto. La
interpretación es esta:

- **d < 0,2:** menos de uno de cada cinco pares está invertido. La mayor parte
  de la entrada ya está en orden relativo, así que compensa conservar esa parte
  en `a` y mover solo lo que estorba.
- **d ≥ 0,5:** la mitad o más de los pares están invertidos, que es lo que
  tiene una entrada aleatoria (en promedio, d ≈ 0,5). No hay ninguna estructura
  que aprovechar.
- **0,2 ≤ d < 0,5:** el enunciado exige O(n√n). Usamos el quicksort porque la
  notación O es una **cota superior**: todo método O(n log n) es también
  O(n√n), así que cumple el requisito y además hace menos operaciones. Una
  entrada aleatoria cae a menudo justo por debajo de 0,5; con el método de
  bloques, 500 números llegaban a unas 8400 operaciones; con el quicksort no
  pasan de unas 6100.

#### Régimen bajo: extraer, ordenar y mezclar

0. Subir el mínimo a la cima por el camino más corto. Una entrada que solo
   está rotada queda ordenada así, con 1 o 2 operaciones.
1. **LIS (`lis.c`).** Calcular en C, sin generar operaciones, la
   **subsecuencia creciente más larga** de `a` con programación dinámica en
   O(n²) comparaciones: para cada posición i, `len[i]` es la longitud de la
   mejor subsecuencia creciente que termina en i, y `prev[i]` la posición
   anterior de esa subsecuencia. Se marcan sus elementos. Es el conjunto más
   grande que ya está en orden relativo, así que el número de elementos que hay
   que mover, k = n − |LIS|, es el mínimo posible.
2. **Extraer (n operaciones).** Recorrer `a` una vez: `ra` si el elemento está
   marcado, `pb` si no. `a` queda ordenado con el menor arriba y `b` contiene
   los k elementos sacados.
3. **Ordenar los k elementos (`sort_extracted.c`, O(k log k)).** Se sustituyen
   sus valores por 0..k−1 (el quicksort necesita rangos consecutivos) y se
   ordenan con `quick_b`. Quedan ordenados en la cima de `a`, y después se
   restauran sus valores reales.
4. **Mezclar (O(n)).** `pb` de los k elementos (en la cima de `b` queda el
   mayor). Mientras `b` no esté vacío, se compara el último elemento de `a`
   todavía no procesado con la cima de `b`: si el de `a` es mayor, `rra`; si
   no, `pa`. La secuencia ordenada se va construyendo en la cima, del mayor al
   menor. Al final, el mínimo se sube por el camino más corto.

**Cota:** n + O(k log k) + 2k + n = **O(n + k log k)**. Si solo unos pocos
elementos están fuera de sitio, es O(n). En el peor caso, con k proporcional a
n, es O(n log n).

#### Por qué O(n) es imposible en todo el régimen bajo

El enunciado pide O(n) para d < 0,2. **Ningún algoritmo puede cumplirlo para
todas esas entradas**, por un argumento de conteo:

- Se toma un prefijo ordenado y un bloque final de m elementos en cualquier
  orden. El bloque aporta como mucho m(m−1)/2 inversiones, y en promedio
  m(m−1)/4. La condición m(m−1)/4 < 0,2 · n(n−1)/2 se cumple con m ≈ 0,63n.
  Al menos la mitad de las m! ordenaciones del bloque tienen como mucho la media
  de inversiones, así que hay del orden de m! entradas distintas con d < 0,2.
- Una secuencia de t operaciones sobre un alfabeto de 11 operaciones solo puede
  distinguir 11ᵗ entradas. Hace falta 11ᵗ ≥ m!, es decir, t ≥ log₁₁(m!).
- Como log(m!) = Θ(m log m) y m ≈ 0,63n, t = **Ω(n log n)**.

| n | m | Mínimo de operaciones (log₁₁ m!) | Operaciones por elemento |
|---|---|---|---|
| 100 | 63 | 84 | 0,84 |
| 500 | 316 | 628 | 1,26 |
| 5000 | 3162 | 9310 | 1,86 |

El mínimo de operaciones por elemento crece con n, así que no está acotado por
una constante y no puede ser O(n). Por eso el bench declara la cota que
realmente se garantiza, **O(n + k log k)**: es O(n) cuando la entrada está casi
ordenada (k pequeño) y O(n log n) en el peor caso, que es lo mejor posible
según este argumento.

#### Entradas pequeñas (`small_sort.c`)

- 2 números: `sa` si hace falta.
- 3 números: según dónde esté el máximo, `ra` (máximo arriba) o `rra` (máximo
  en medio) lo lleva al fondo, y después `sa` si hace falta. Como mucho 2
  operaciones, que es el mínimo posible para las 6 permutaciones.
- 4 o 5 números: subir el mínimo por el camino más corto y `pb` hasta que
  queden 3; ordenar los 3; `pa` hasta vaciar `b`. Como mucho 10 operaciones.

Solo se usa en el modo adaptativo: con una flag forzada se ejecuta siempre el
algoritmo de esa flag, como pide el enunciado.

### Resumen de cotas

| Estrategia | Operaciones (peor caso) | Memoria adicional |
|---|---|---|
| Simple | n²/4 + 2n → O(n²) | O(n) |
| Intermedia | n√n + 2n → O(n√n) | O(n) |
| Compleja | O(n log n) | O(n) |
| Adaptativa, d < 0,2 | O(n + k log k) ⊆ O(n log n) | O(n): tablas de la LIS (3n `int`) y copia de los k extraídos |
| Adaptativa, d ≥ 0,2 | O(n log n) | O(n) |

La memoria incluye los dos stacks (2n `int`) y el registro de operaciones, que
ocupa un `int` por operación (como mucho el doble, por la estrategia de
reserva por duplicación).

### Medidas

Media y máximo de 50 entradas aleatorias de 100 números y 30 de 500,
verificadas con `checker_linux`:

| Flag | 100 (media / máx) | 500 (media / máx) |
|---|---|---|
| `--simple` | 1463 / 1665 | 32088 / 35026 |
| `--medium` | 812 / 850 | 8203 / 8348 |
| `--complex` | 863 / 893 | 6029 / 6087 |
| por defecto (`--adaptive`) | 864 / 893 | 6037 / 6135 |

Régimen bajo, prefijo ordenado y bloque final aleatorio de 0,6n (d ≈ 0,18):

| n | Operaciones | Operaciones por elemento |
|---|---|---|
| 100 | 584 | 5,8 |
| 500 | 4207 | 8,4 |
| 1000 | 9481 | 9,4 |
| 2000 | 21054 | 10,5 |
| 4000 | 46317 | 11,5 |

Las operaciones por elemento crecen como log n, de acuerdo con la cota
O(n + k log k). Con pocos elementos desplazados (n/20 intercambios de vecinos)
se mantienen en unas 2,1 por elemento, independientemente de n.

## Contribuciones

| Persona | Contribución |
|---|---|
| **emoraga** | Estructura `t_algo` y las 11 operaciones, `add_algo`, `disorder_index`, estrategia simple (`algo_n_2`), estrategia intermedia (`algo_n_sqrt_n`, `rank`, `aprox_sqrt_n`), diseño del adaptativo (umbrales, orden de las comprobaciones, cálculo único del desorden), lectura de varios números por argumento (`split_input`) y el argumento de la cota inferior |
| **aboukfal** | Validación inicial de la entrada (`is_valid_number`, `all_valid`, `strings_to_ints`), estrategia compleja (`algo_n_log_n`), `main.c`, `bench.c`, `errors.c` y la primera versión del régimen bajo (`algo_n`) |

## Recursos

### Referencias

- Enunciado de push_swap de 42 (versión 1.0).
- D. E. Knuth, *The Art of Computer Programming*, vol. 3, *Sorting and
  Searching*: cota inferior de la ordenación y análisis del quicksort.
- T. H. Cormen, C. E. Leiserson, R. L. Rivest y C. Stein, *Introduction to
  Algorithms*: quicksort (cap. 7), cota inferior Ω(n log n) de la ordenación
  por comparaciones (cap. 8), programación dinámica (cap. 14–15, en función de
  la edición).
- Subsecuencia creciente más larga (*longest increasing subsequence*):
  formulación con programación dinámica en O(n²).
- Notación O: definición como cota superior asintótica.
- `man 3 malloc`, `man 3 free`, `man 2 write`, `man make`,
  `man zshoptions` (`SH_WORD_SPLIT`).

### Uso de IA

Se usó Claude Code (Anthropic) en estas tareas:

- **Tutoría:** explicación de conceptos (notación O, la cota inferior por
  conteo, precedencia de operadores, lectura de informes de AddressSanitizer y
  Valgrind), revisión de código y correcciones simuladas con el enunciado.
- **Pruebas:** escritura de algunos tests de cada algoritmo y de un tester en bash
  que compara la entrada con `checker_linux`, mide el rendimiento y pasa
  Valgrind. No forman parte de la entrega.
- **Redacción de este README.**

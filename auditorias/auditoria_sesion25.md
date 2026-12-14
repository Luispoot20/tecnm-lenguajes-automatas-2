# Bitácora de Requerimientos y Auditoría IA — Sesión 25
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Control de Flujo: Bucles while y for  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Luis Enrique Noh Poot  
**Matrícula:** 24531400  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Estructura de ciclo en instrucciones TAC  
Al programar a mano identifiqué que no bastaba con imprimir las instrucciones del ciclo: también debía administrar dos etiquetas diferentes, una para el inicio y otra para el fin. El contador de etiquetas tenía que avanzar dos posiciones después de cada ciclo para evitar que dos ciclos consecutivos reutilizaran los mismos nombres.

Otra parte delicada fue respetar el orden de las instrucciones. En while se coloca la etiqueta de inicio, el salto condicional hacia el final, el salto de regreso y la etiqueta final. En for, la inicialización se emite antes de la etiqueta, mientras que la actualización se coloca antes del GOTO de regreso. También tuve que contemplar que inicio o post pueden ser NULL, y que no se debe escribir fuera del arreglo cuando no hay espacio suficiente.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Garantía de actualización de iterador |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Actúa como ingeniero de software especializado en compiladores y generación de
código intermedio. Implementa en C99 las funciones emitir_while() y emitir_for()
respetando exactamente las firmas declaradas en api_sesion25.h:

void emitir_while(char lineas[][64], int max, int *n,
                  const char *cond, int *etiquetas);

void emitir_for(char lineas[][64], int max, int *n,
                const char *inicio, const char *cond,
                const char *post, int *etiquetas);

La función emitir_while debe anexar cuatro líneas:
1. Etiqueta de inicio (Lx:).
2. Salto condicional IFFALSE <cond> GOTO Ly.
3. GOTO Lx para regresar al inicio.
4. Etiqueta de fin (Ly:).

La función emitir_for debe anexar, en orden:
1. La inicialización, solamente si inicio no es NULL.
2. La etiqueta de inicio.
3. El salto condicional IFFALSE <cond> GOTO <etiqueta_fin>.
4. La actualización, solamente si post no es NULL.
5. El GOTO a la etiqueta de inicio.
6. La etiqueta de fin.

Cada ciclo debe consumir dos etiquetas y actualizar *etiquetas para que los
ciclos posteriores utilicen nombres distintos. Las líneas se deben agregar
desde la posición *n y el contador *n debe avanzar según el número de líneas
emitidas. Verifica los punteros, los límites max y la capacidad de cada línea
de 64 caracteres; ante parámetros inválidos o espacio insuficiente, no escribas
fuera de los arreglos ni avances los contadores.

Usa únicamente C99 y la biblioteca estándar. No incluyas main(), porque el
harness proporciona el suyo. Devuelve código modular y analiza la complejidad.
Compila sin advertencias con -Wall -Wextra -Werror.
```

---

## 3. Código Devuelto por el Modelo
```c
/* ia_sesion25_c.c - Fase 2: El Cientifico
 *
 * Pega aqui el codigo que te devolvio la IA, con la MISMA firma
 * que declara api_sesion25.h. No puede traer main().
 */
#include "api_sesion25.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>

static int crear_etiquetas(int contador,
                           char inicio[16], char fin[16]) {
    int a = snprintf(inicio, 16, "L%d", contador);
    int b = snprintf(fin, 16, "L%d", contador + 1);

    return a >= 0 && a < 16 && b >= 0 && b < 16;
}

static int preparar_linea(char salida[64], const char *formato,
                          const char *primero, const char *segundo) {
    int escritos = snprintf(salida, 64, formato, primero, segundo);

    return escritos >= 0 && escritos < 64;
}

static void anexar(char destino[][64], int posicion,
                   char fuente[][64], int cantidad) {
    for (int i = 0; i < cantidad; ++i) {
        strcpy(destino[posicion + i], fuente[i]);
    }
}

void emitir_while(char lineas[][64], int max, int *n,
                  const char *cond, int *etiquetas) {
    char inicio[16];
    char fin[16];
    char bloque[4][64];
    int siguiente = 0;

    if (lineas == NULL || n == NULL || etiquetas == NULL ||
        cond == NULL || max <= 0 || *n < 0 || *n > max ||
        max - *n < 4 || *etiquetas > INT_MAX - 2) {
        return;
    }

    if (!crear_etiquetas(*etiquetas, inicio, fin)) {
        return;
    }

    if (!preparar_linea(bloque[siguiente++], "%s:", inicio, "") ||
        !preparar_linea(bloque[siguiente++], "IFFALSE %s GOTO %s",
                        cond, fin) ||
        !preparar_linea(bloque[siguiente++], "GOTO %s", inicio, "") ||
        !preparar_linea(bloque[siguiente++], "%s:", fin, "")) {
        return;
    }

    anexar(lineas, *n, bloque, siguiente);
    *n += siguiente;
    *etiquetas += 2;
}

void emitir_for(char lineas[][64], int max, int *n,
                const char *inicio, const char *cond,
                const char *post, int *etiquetas) {
    char etiqueta_inicio[16];
    char etiqueta_fin[16];
    char bloque[6][64];
    int siguiente = 0;

    if (lineas == NULL || n == NULL || etiquetas == NULL ||
        cond == NULL || max <= 0 || *n < 0 || *n > max ||
        *etiquetas > INT_MAX - 2) {
        return;
    }

    if (!crear_etiquetas(*etiquetas,
                         etiqueta_inicio, etiqueta_fin)) {
        return;
    }

    if (inicio != NULL) {
        if (!preparar_linea(bloque[siguiente++],
                            "%s", inicio, "")) {
            return;
        }
    }

    if (!preparar_linea(bloque[siguiente++],
                        "%s:", etiqueta_inicio, "") ||
        !preparar_linea(bloque[siguiente++],
                        "IFFALSE %s GOTO %s",
                        cond, etiqueta_fin)) {
        return;
    }

    if (post != NULL) {
        if (!preparar_linea(bloque[siguiente++],
                            "%s", post, "")) {
            return;
        }
    }

    if (!preparar_linea(bloque[siguiente++],
                        "GOTO %s", etiqueta_inicio, "") ||
        !preparar_linea(bloque[siguiente++],
                        "%s:", etiqueta_fin, "")) {
        return;
    }

    if (max - *n < siguiente) {
        return;
    }

    anexar(lineas, *n, bloque, siguiente);
    *n += siguiente;
    *etiquetas += 2;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Bucles anidados y condiciones de parada

### Salida del harness
```text
=== AUDITORIA SESION 25 - Esqueleto TAC de while y for ===
Caso                               esperado:              obtenido:              resultado
[ 1] while: marca de inicio             esperado: L0:          obtenido: L0:          OK
[ 2] while: condicion
     esperado: IFFALSE a < b GOTO L1
     obtenido: IFFALSE a < b GOTO L1
     -> OK
[ 3] dos ciclos sin colision            esperado: L2:          obtenido: L2:          OK
[ 4] for: inicializacion                esperado: i = 0        obtenido: i = 0        OK
[ 5] for: actualizacion                 esperado: i = i + 1    obtenido: i = i + 1    OK
[ 6] for sin post (NULL)                esperado: 5            obtenido: 5            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion25.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
Durante una ejecución anterior apareció un error de enlazado: undefined reference to emitir_while y undefined reference to emitir_for. Esto indicaba que el archivo artesano_sesion25_c.c que se estaba compilando no contenía las definiciones de las funciones, aunque el harness sí las declaraba y las llamaba.

En la celda de IA también apareció el error api_sesion24.h: No such file or directory. El problema fue una mezcla de archivos de dos sesiones: el código de IA conservaba el nombre de la cabecera de la sesión 24. Se corrigió utilizando #include "api_sesion25.h" y asegurando que el archivo del Artesano contuviera ambas funciones. Después se volvieron a ejecutar las celdas que escriben la API, las implementaciones y el harness de la sesión 25.
> 

---
**Firma digital:** Luis Enrique Noh Poot

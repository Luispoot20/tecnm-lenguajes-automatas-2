# Bitácora de Requerimientos y Auditoría IA — Sesión 28
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Optimización: Constant Folding  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Luis Enrique Noh Poot  
**Matrícula:** 24531400  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Plegado y simplificación de constantes  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
Al implementar la función plegar() manualmente, la parte más delicada fue distinguir un número entero completo de una cadena que solo empieza con números. Por ejemplo, 25 debe reconocerse como entero, pero 25abc debe conservarse como operando de una expresión. También fue necesario cuidar los límites de long long para que una suma o multiplicación demasiado grande no provocara desbordamiento.

Otra restricción fue construir la salida usando snprintf() y respetar la capacidad cap del búfer. En la división había que comprobar que el divisor no fuera cero; cuando la operación no se puede resolver de forma segura, se debe conservar la instrucción TAC original.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Reducción estática en compilación |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy trabajando en C99 para la materia Lenguajes y Autómatas II. Debo
implementar una función que realice Constant Folding sobre una instrucción TAC.
La compilación usa GCC con -Wall -Wextra -Werror.

Rol:
Actúa como ingeniero de software especializado en compiladores y optimización
de código intermedio.

Especificación:
Implementa exactamente esta función:
void plegar(char *dst, int cap, const char *res, const char *op,
            const char *a, const char *b);

La función debe:
1. Reconocer operandos que sean enteros completos, incluyendo signo opcional.
   No debe aceptar prefijos numéricos con caracteres sobrantes.
2. Plegar operaciones entre dos enteros para +, -, * y /.
3. Evitar el desbordamiento de long long; si la operación no se puede calcular
   con seguridad, conservar la instrucción original.
4. No realizar una división cuando el divisor sea cero.
5. Aplicar las identidades x + 0 = x, 0 + x = x, x * 1 = x,
   1 * x = x y x * 0 = 0, 0 * x = 0.
6. Si no puede plegar la expresión, escribirla sin cambios semánticos:
   res = a op b.
7. Respetar la capacidad del búfer dst y evitar escribir fuera de sus límites.
8. No incluir main(), porque el programa principal pertenece al harness.

Output:
Entrega solo código C99 modular, compatible con la firma exacta y sin
advertencias con -Wall -Wextra -Werror. Explica brevemente su complejidad
temporal y espacial.
```

---

## 3. Código Devuelto por el Modelo
```c
/* ia_sesion28_c.c - Fase 2: El Cientifico
 *
 * Pega aqui el codigo que te devolvio la IA, con la MISMA firma
 * que declara api_sesion28.h. No puede traer main().
 */
#include "api_sesion28.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int convertir(const char *s, long long *salida) {
    char *final;
    long long valor;
    const char *p;

    if (s == NULL || salida == NULL || *s == '\0') {
        return 0;
    }

    p = s + ((*s == '-' || *s == '+') ? 1 : 0);
    if (*p == '\0') return 0;

    for (; *p != '\0'; ++p) {
        if (*p < '0' || *p > '9') return 0;
    }

    errno = 0;
    valor = strtoll(s, &final, 10);
    if (errno == ERANGE || *final != '\0') return 0;

    *salida = valor;
    return 1;
}

static int operar(const char *op, long long x, long long y,
                  long long *z) {
    if (strcmp(op, "+") == 0) {
        if ((y > 0 && x > LLONG_MAX - y) ||
            (y < 0 && x < LLONG_MIN - y)) return 0;
        *z = x + y;
        return 1;
    }

    if (strcmp(op, "-") == 0) {
        if ((y < 0 && x > LLONG_MAX + y) ||
            (y > 0 && x < LLONG_MIN + y)) return 0;
        *z = x - y;
        return 1;
    }

    if (strcmp(op, "*") == 0) {
        if (x == 0 || y == 0) {
            *z = 0;
            return 1;
        }
        if ((x == -1 && y == LLONG_MIN) ||
            (y == -1 && x == LLONG_MIN)) return 0;

        if (x > 0) {
            if ((y > 0 && x > LLONG_MAX / y) ||
                (y < 0 && y < LLONG_MIN / x)) return 0;
        } else {
            if ((y > 0 && x < LLONG_MIN / y) ||
                (y < 0 && x < LLONG_MAX / y)) return 0;
        }

        *z = x * y;
        return 1;
    }

    if (strcmp(op, "/") == 0) {
        if (y == 0 || (x == LLONG_MIN && y == -1)) return 0;
        *z = x / y;
        return 1;
    }

    return 0;
}

static void poner(char *dst, int cap, const char *res,
                  const char *a, const char *op, const char *b,
                  int modo, long long valor) {
    int n;

    if (modo == 1) {
        n = snprintf(dst, (size_t)cap, "%s = %s", res, a);
    } else if (modo == 2) {
        n = snprintf(dst, (size_t)cap, "%s = 0", res);
    } else if (modo == 3) {
        n = snprintf(dst, (size_t)cap, "%s = %lld", res, valor);
    } else {
        n = snprintf(dst, (size_t)cap, "%s = %s %s %s",
                     res, a, op, b);
    }

    if (n < 0 || n >= cap) {
        dst[0] = '\0';
    }
}

void plegar(char *dst, int cap, const char *res, const char *op,
            const char *a, const char *b) {
    long long x = 0, y = 0, z = 0;
    int ax, by, modo = 0;

    if (dst == NULL || cap <= 0) return;
    dst[0] = '\0';

    if (res == NULL || op == NULL || a == NULL || b == NULL) return;

    ax = convertir(a, &x);
    by = convertir(b, &y);

    if (strcmp(op, "+") == 0 && by && y == 0) {
        modo = 1;
    } else if (strcmp(op, "+") == 0 && ax && x == 0) {
        poner(dst, cap, res, b, op, a, 1, 0);
        return;
    } else if (strcmp(op, "*") == 0 && by && y == 1) {
        modo = 1;
    } else if (strcmp(op, "*") == 0 && ax && x == 1) {
        poner(dst, cap, res, b, op, a, 1, 0);
        return;
    } else if (strcmp(op, "*") == 0 &&
               ((by && y == 0) || (ax && x == 0))) {
        modo = 2;
    } else if (ax && by && operar(op, x, y, &z)) {
        modo = 3;
    }

    if (modo == 1) {
        poner(dst, cap, res, a, op, b, modo, 0);
    } else if (modo == 2) {
        poner(dst, cap, res, a, op, b, modo, 0);
    } else if (modo == 3) {
        poner(dst, cap, res, a, op, b, modo, z);
    } else {
        poner(dst, cap, res, a, op, b, 0, 0);
    }
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Simplificación de expresiones constantes

### Salida del harness
```text
=== AUDITORIA SESION 28 - Plegado de constantes e identidades ===
Caso                               esperado:              obtenido:              resultado
[ 1] 3 + 5                              esperado: _t0 = 8      obtenido: _t0 = 8      OK
[ 2] 2 * 3                              esperado: _t0 = 6      obtenido: _t0 = 6      OK
[ 3] 7 - 10                             esperado: _t0 = -3     obtenido: _t0 = -3     OK
[ 4] x + 0                              esperado: _t0 = x      obtenido: _t0 = x      OK
[ 5] x + y (sin plegar)                 esperado: _t0 = x + y  obtenido: _t0 = x + y  OK
[ 6] 10 / 0 (no plegar)                 esperado: _t0 = 10 / 0 obtenido: _t0 = 10 / 0 OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion28.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
El harness oficial no incluye pruebas específicas para operandos numéricos mal formados, como 9x, ni para operaciones cuyo resultado exceda el rango de long long. Tampoco verifica de forma directa todas las identidades equivalentes, como 0 + x, x * 1 y 0 * x.

Al revisar el código de IA observé que ya cuenta con validación de enteros completos mediante convertir() y comprobaciones de desbordamiento en operar(). Por eso no fue necesario modificar su implementación: amplié las pruebas con esos casos y confirmé que ambas versiones conservan la operación cuando no es seguro plegarla. Las diez pruebas adicionales pasaron en las dos implementaciones.

La división entre cero también se conserva como instrucción TAC, tal como solicita el contrato, en lugar de intentar calcularla.
> 

---
**Firma digital:** Luis Enrique Noh Poot

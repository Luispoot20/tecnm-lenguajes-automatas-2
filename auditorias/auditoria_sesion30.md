# Bitácora de Requerimientos y Auditoría IA — Sesión 30
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Hito 3: Generador de TAC End-to-End  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Luis Enrique Noh Poot  
**Matrícula:** 24531400  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Traductor completo de AST a TAC  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad fue combinar el recorrido recursivo del árbol con la optimización sin perder la relación entre los subárboles y los temporales. Cada nodo puede producir un literal, una variable o un temporal. Por eso fue necesario conservar el estado de cada resultado y distinguir cuándo una operación podía resolverse durante la compilación.

También hubo que controlar el tamaño de los arreglos de salida: cada instrucción tiene un máximo de 63 caracteres útiles y el número de instrucciones no puede superar max. Otro punto importante fue evitar plegar divisiones entre cero y manejar los límites de long long antes de realizar operaciones aritméticas.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Contrato de Emisión Lineal Optimizada |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy implementando en C99 un generador de código intermedio TAC para un compilador.
Debo respetar exactamente la estructura Nodo y la firma declaradas en
api_sesion30.h. El compilador utiliza -Wall -Wextra -Werror.

Rol:
Actúa como ingeniero de software especializado en compiladores, AST,
generación de código de tres direcciones y optimización local.

Especificación:
Implementa:
int generar_tac_opt(const Nodo *raiz, char lineas[][64], int max,
                    char *resultado, int cap);

Los nodos hoja usan tipo 'N' para números y 'V' para variables.
Los nodos binarios usan tipo 'B', el operador en op y los hijos izq y der.

Recorre el árbol respetando la precedencia ya representada por el AST.
Cuando ambos operandos de una operación son constantes, calcula el resultado
en compilación y no emitas una instrucción TAC.
Simplifica x + 0, x * 1 y x * 0 sin generar instrucciones innecesarias.
No pliegues una división entre cero: conserva esa operación como TAC.
Emite instrucciones con temporales consecutivos (_t0, _t1, ...).
Guarda en resultado el literal, variable o temporal que contiene el valor final.
Respeta max, el tamaño de 64 caracteres por línea y cap para resultado.
Comprueba desbordamientos aritméticos y errores de entrada.
No cambies la API y no agregues main(), porque main() está en el harness.

Output:
Devuelve únicamente código C modular, compatible con C99, y una explicación
breve de la complejidad temporal y espacial.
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
*Pruebas ejecutadas:* Suite de 5 programas complejos

### Salida del harness
```text
=== AUDITORIA SESION 27 - Desplazamientos para arreglos 1D y 2D ===
Caso                               esperado:              obtenido:              resultado
[ 1] 1D: i * 4                          esperado: _t0 = i * 4  obtenido: _t0 = i * 4  OK
[ 2] 1D: A[_t0]                         esperado: _t1 = A[_t0] obtenido: _t1 = A[_t0] OK
[ 3] 2D: i * 3                          esperado: _t0 = i * 3  obtenido: _t0 = i * 3  OK
[ 4] 2D: offset por ancho
     esperado: _t2 = _t1 * 4
     obtenido: _t2 = _t1 * 4
     -> OK
[ 5] 2D: M[_t2]                         esperado: _t3 = M[_t2] obtenido: _t3 = M[_t2] OK
[ 6] base NULL (sin acceso)             esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion27.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
El harness no incluye un caso con un operador desconocido. Al probar un nodo binario con el operador ?, tanto la implementación inicial del Artesano como la de IA generaron una instrucción como _t0 = x ? y en lugar de rechazar el AST. Esto sucede porque la función valida el tipo de nodo y sus hijos, pero no comprueba que el operador pertenezca al conjunto admitido.
> 

---
**Firma digital:** Luis Enrique Noh Poot

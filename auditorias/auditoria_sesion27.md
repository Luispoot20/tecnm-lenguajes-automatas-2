# Bitácora de Requerimientos y Auditoría IA — Sesión 27
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Indexación de Arreglos en TAC  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Luis Enrique Noh Poot 
**Matrícula:** 24531400  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Cálculo de desplazamientos base + offset  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
Al codificar a mano, la parte más delicada fue mantener el orden correcto de las operaciones y administrar los temporales. Para un arreglo de una dimensión, primero se multiplica el índice por el ancho del elemento y después se utiliza ese desplazamiento para leer desde la base. Para dos dimensiones, primero se aplana el índice con i * filas + j, luego se multiplica por el ancho y finalmente se realiza la lectura.

También fue necesario revisar los límites de los buffers de 64 caracteres, comprobar que max tuviera espacio para todas las instrucciones y evitar que el contador de temporales se desbordara. Un error en el orden de las operaciones puede producir una dirección distinta a la celda solicitada.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Aplanado de direcciones unidimensionales |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto: Estoy implementando la generación de código intermedio TAC en C99
para un compilador. Debes respetar exactamente las firmas declaradas en
api_sesion27.h.

Rol: Actúa como un ingeniero de software especializado en compiladores y
generación de código de tres direcciones.

Especificación:
1. Implementa emitir_acceso() para un arreglo 1D. Debe generar primero
   una instrucción que multiplique el índice por el ancho del elemento y
   después una instrucción de lectura base[offset].
2. Implementa emitir_acceso_2d() para un arreglo 2D. Debe calcular primero
   i * filas + j, después multiplicar ese índice lineal por el ancho del
   elemento y finalmente leer base[offset].
3. Los temporales deben numerarse consecutivamente desde *temporales y
   el contador debe actualizarse por la cantidad de temporales emitidos.
4. Si base es NULL, no debe emitir instrucciones y debe devolver 0.
5. Valida los punteros, las dimensiones, el ancho, el espacio indicado por
   max y que el contador no se desborde.
6. Cada línea debe caber en 64 caracteres.

Output: Devuelve únicamente código C modular que implemente ambas funciones,
sin main(), sin cambiar las firmas y sin utilizar bibliotecas no estándar.
El código debe compilar con gcc -std=c11 -Wall -Wextra -Werror.
Incluye un breve análisis de complejidad temporal y espacial.
```

---

## 3. Código Devuelto por el Modelo
```c
/* artesano_sesion27_c.c - Fase 1: El Artesano (sin IA)
 * Desplazamientos para arreglos 1D y 2D.
 *
 * Implementa lo que declara api_sesion27.h.
 * El harness compila este archivo junto con el suyo: no escribas main().
 */
#include "api_sesion27.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>

int emitir_acceso(char lineas[][64], int max, const char *base,
                  const char *indice, int ancho, int *temporales) {
    char nuevas[2][64];
    char t0[16], t1[16];
    int n0, n1, a, b;

    if (base == NULL) return 0;

    if (lineas == NULL || indice == NULL || temporales == NULL ||
        max < 2 || ancho <= 0 || *temporales < 0 ||
        *temporales > INT_MAX - 2) {
        return 0;
    }

    n0 = snprintf(t0, sizeof t0, "_t%d", *temporales);
    n1 = snprintf(t1, sizeof t1, "_t%d", *temporales + 1);

    if (n0 < 0 || n0 >= (int)sizeof t0 ||
        n1 < 0 || n1 >= (int)sizeof t1) {
        return 0;
    }

    a = snprintf(nuevas[0], sizeof nuevas[0],
                 "%s = %s * %d", t0, indice, ancho);

    b = snprintf(nuevas[1], sizeof nuevas[1],
                 "%s = %s[%s]", t1, base, t0);

    if (a < 0 || a >= 64 || b < 0 || b >= 64) {
        return 0;
    }

    strcpy(lineas[0], nuevas[0]);
    strcpy(lineas[1], nuevas[1]);

    *temporales += 2;
    return 2;
}

int emitir_acceso_2d(char lineas[][64], int max, const char *base,
                     const char *i, const char *j, int filas,
                     int ancho, int *temporales) {
    char nuevas[4][64];
    char t0[16], t1[16], t2[16], t3[16];
    int n0, n1, n2, n3;
    int a, b, c, d;

    if (base == NULL) return 0;

    if (lineas == NULL || i == NULL || j == NULL ||
        temporales == NULL || max < 4 || filas <= 0 ||
        ancho <= 0 || *temporales < 0 ||
        *temporales > INT_MAX - 4) {
        return 0;
    }

    n0 = snprintf(t0, sizeof t0, "_t%d", *temporales);
    n1 = snprintf(t1, sizeof t1, "_t%d", *temporales + 1);
    n2 = snprintf(t2, sizeof t2, "_t%d", *temporales + 2);
    n3 = snprintf(t3, sizeof t3, "_t%d", *temporales + 3);

    if (n0 < 0 || n0 >= (int)sizeof t0 ||
        n1 < 0 || n1 >= (int)sizeof t1 ||
        n2 < 0 || n2 >= (int)sizeof t2 ||
        n3 < 0 || n3 >= (int)sizeof t3) {
        return 0;
    }

    a = snprintf(nuevas[0], sizeof nuevas[0],
                 "%s = %s * %d", t0, i, filas);

    b = snprintf(nuevas[1], sizeof nuevas[1],
                 "%s = %s + %s", t1, t0, j);

    c = snprintf(nuevas[2], sizeof nuevas[2],
                 "%s = %s * %d", t2, t1, ancho);

    d = snprintf(nuevas[3], sizeof nuevas[3],
                 "%s = %s[%s]", t3, base, t2);

    if (a < 0 || a >= 64 || b < 0 || b >= 64 ||
        c < 0 || c >= 64 || d < 0 || d >= 64) {
        return 0;
    }

    for (int k = 0; k < 4; ++k) {
        strcpy(lineas[k], nuevas[k]);
    }

    *temporales += 4;
    return 4;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Arreglos multidimensionales en TAC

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
El harness original no verifica de forma directa la segunda instrucción del acceso 2D (_t1 = _t0 + j) ni comprueba el valor final del contador de temporales. Tampoco incluye pruebas para capacidad insuficiente, ancho igual a cero o posible desbordamiento del contador.

Esto no produjo fallas en los dos códigos, pero sí dejaba partes del contrato sin comprobar. Para cubrir esos puntos agregué pruebas adicionales que verifican el aplanado i * filas + j, la lectura final, el avance de los temporales, el rechazo de parámetros inválidos y la protección contra desbordamiento. Las dos implementaciones pasaron las ocho pruebas adicionales.
> 

---
**Firma digital:** Luis Enrique Noh Poot

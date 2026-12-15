# Bitácora de Requerimientos y Auditoría IA — Sesión 31
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Introducción a Ensamblador x86-64  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Luis Enrique Noh Poot  
**Matrícula:** 24531400  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Mapeo de TAC a instrucciones mov/add/sub  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La dificultad principal fue interpretar correctamente la cadena del cuádruplo tN = A op B. No bastaba con localizar el operador: también había que validar el destino, leer operandos decimales con signo, permitir espacios y rechazar expresiones incompletas o con caracteres sobrantes.

Otra restricción importante fue evitar el desbordamiento de enteros con operaciones long en C. Las funciones auxiliares de la primera versión comprueban el rango antes de sumar, restar o multiplicar, para evitar comportamiento indefinido. Sin embargo, esa protección por sí sola no reproduce el comportamiento de envoltura (wraparound) de las instrucciones aritméticas x86-64 cuando el resultado excede 64 bits. Este caso se detectó en la auditoría adicional y se corrigió posteriormente.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Sintaxis estándar de ensamblador GNU |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto (C): Implementa en C99 para GCC x86-64, usando únicamente la biblioteca estándar. La implementación debe incluir api_sesion31.h y compilar con -Wall -Wextra -Werror. No agregues main() porque el harness ya lo proporciona.

Rol (R): Actúa como ingeniero de software especializado en compiladores, representación TAC y arquitectura x86-64.

Especificación (E):
1. Implementa exactamente estas firmas:
   const char *mnemonico(char op);
   long ejecutar_tac(const char *tac);
2. mnemonico debe mapear '+' a "addq", '-' a "subq", '*' a "imulq" y cualquier operador desconocido a "nop".
3. ejecutar_tac recibe un cuádruplo con formato tN = A op B. El destino tN contiene una t seguida de uno o más dígitos; A y B son literales decimales con signo; se permiten espacios entre los elementos.
4. Debe evaluar +, - y * y devolver el resultado correspondiente a la operación de la CPU x86-64. Un cuádruplo mal formado o una operación no admitida devuelve cero.
5. Evita comportamiento indefinido de C al manejar desbordamiento y no realices accesos fuera de los límites de las cadenas.

Output (O): Devuelve únicamente código C modular, compatible con C99, sin main(), con auxiliares static cuando convenga. Explica brevemente la complejidad temporal y espacial.
```

---

## 3. Código Devuelto por el Modelo
```c
/* artesano_sesion31_c.c - Fase 1: El Artesano (sin IA)
 * Mapeo de TAC a instrucciones mov/add/sub.
 *
 * Implementa lo que declara api_sesion31.h.
 * El harness compila este archivo junto con el suyo: no escribas main().
 */
#include "api_sesion31.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>

const char *mnemonico(char op) {
    switch (op) {
        case '+': return "addq";
        case '-': return "subq";
        case '*': return "imulq";
        default:  return "nop";
    }
}

static void saltar_espacios(const char **p) {
    while (**p != '\0' && isspace((unsigned char)**p)) {
        ++(*p);
    }
}

static int leer_literal(const char **p, long *valor) {
    char *fin;
    long n;

    saltar_espacios(p);
    errno = 0;
    n = strtol(*p, &fin, 10);

    if (fin == *p || errno == ERANGE) {
        return 0;
    }

    *valor = n;
    *p = fin;
    return 1;
}

static int sumar_seguro(long a, long b, long *r) {
    if ((b > 0 && a > LONG_MAX - b) ||
        (b < 0 && a < LONG_MIN - b)) {
        return 0;
    }
    *r = a + b;
    return 1;
}

static int restar_seguro(long a, long b, long *r) {
    if ((b < 0 && a > LONG_MAX + b) ||
        (b > 0 && a < LONG_MIN + b)) {
        return 0;
    }
    *r = a - b;
    return 1;
}

static int multiplicar_seguro(long a, long b, long *r) {
    if (a == 0 || b == 0) {
        *r = 0;
        return 1;
    }

    if ((a == -1 && b == LONG_MIN) ||
        (b == -1 && a == LONG_MIN)) {
        return 0;
    }

    if (a > 0) {
        if ((b > 0 && a > LONG_MAX / b) ||
            (b < 0 && b < LONG_MIN / a)) {
            return 0;
        }
    } else {
        if ((b > 0 && a < LONG_MIN / b) ||
            (b < 0 && a < LONG_MAX / b)) {
            return 0;
        }
    }

    *r = a * b;
    return 1;
}

long ejecutar_tac(const char *tac) {
    const char *p;
    long a, b, resultado;
    char op;

    if (tac == NULL) {
        return 0;
    }

    p = tac;
    saltar_espacios(&p);

    /* El destino debe tener el formato t seguido de dígitos. */
    if (*p != 't') {
        return 0;
    }
    ++p;

    if (!isdigit((unsigned char)*p)) {
        return 0;
    }
    while (isdigit((unsigned char)*p)) {
        ++p;
    }

    saltar_espacios(&p);
    if (*p != '=') {
        return 0;
    }
    ++p;

    if (!leer_literal(&p, &a)) {
        return 0;
    }

    saltar_espacios(&p);
    op = *p;

    if (op != '+' && op != '-' && op != '*') {
        return 0;
    }
    ++p;

    if (!leer_literal(&p, &b)) {
        return 0;
    }

    saltar_espacios(&p);
    if (*p != '\0') {
        return 0;
    }

    switch (op) {
        case '+':
            return sumar_seguro(a, b, &resultado)
                   ? resultado : 0;

        case '-':
            return restar_seguro(a, b, &resultado)
                   ? resultado : 0;

        case '*':
            return multiplicar_seguro(a, b, &resultado)
                   ? resultado : 0;

        default:
            return 0;
    }
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Ejecución de operaciones aritméticas en CPU

### Salida del harness
```text
=== AUDITORIA SESION 31 - Mapeo de TAC a instrucciones mov/add/sub ===
Caso                               esperado:              obtenido:              resultado
[ 1] mnemonico('+')                     esperado: addq         obtenido: addq         OK
[ 2] mnemonico('*')                     esperado: imulq        obtenido: imulq        OK
[ 3] mnemonico('?')                     esperado: nop          obtenido: nop          OK
[ 4] ejecutar_tac("t0 = 4 + 5")         esperado: 9            obtenido: 9            OK
[ 5] ejecutar_tac("t1 = 10 - 25")       esperado: -15          obtenido: -15          OK
[ 6] ejecutar_tac("t2 = 7 * 6")         esperado: 42           obtenido: 42           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion31.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
La IA omitió reproducir el desbordamiento aritmético de la CPU. Su función protegía contra el desbordamiento de long y devolvía cero cuando la suma, resta o multiplicación excedía el rango. Esa decisión evita el desbordamiento con signo en C, pero no coincide con lo que hace una instrucción x86-64 de 64 bits, que conserva el resultado módulo 2⁶⁴.

Lo detecté agregando pruebas con LONG_MAX + 1, LONG_MIN - 1 y una multiplicación que excede el rango. La solución fue efectuar las operaciones sobre unsigned long y copiar los bits al resultado long mediante memcpy, considerando el objetivo x86-64 de la práctica. Tras el ajuste, las seis pruebas oficiales y las seis adicionales pasaron en ambas versiones.
> 

---
**Firma digital:** Luis Enrique Noh Poot

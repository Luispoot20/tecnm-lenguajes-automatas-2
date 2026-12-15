# Bitácora de Requerimientos y Auditoría IA — Sesión 36
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Traducción de Comparaciones y Saltos  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Luis Enrique Noh Poot  
**Matrícula:** 24531400  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Instrucciones cmp, jmp y saltos condicionales  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
Al programar a mano, la parte más delicada fue distinguir los saltos para comparaciones con signo y sin signo. Aunque los operadores se escriben igual (<, <=, >, >=), el ensamblador utiliza instrucciones diferentes porque interpreta las banderas de la CPU de manera distinta. También fue necesario contemplar los operadores de igualdad, que utilizan los mismos saltos en ambos casos, además de devolver un valor seguro cuando el operador es nulo o desconocido.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Mapeo de banderas de estado de CPU |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy implementando la traducción de comparaciones y saltos condicionales
para un generador de ensamblador x86-64 con sintaxis AT&T. El proyecto
compila en C99 con GCC y utiliza un harness que evalúa las funciones
declaradas en api_sesion36.h.

Rol:
Actúa como ingeniero de software especializado en compiladores,
arquitectura x86-64 y generación de código.

Especificación:
Implementa exactamente estas funciones:
const char *salto_para(const char *operador, int con_signo);
int evaluar_salto(const char *operador, long a, long b);

Los operadores permitidos son <, <=, >, >=, == y !=.
Para comparaciones con signo, utiliza jl, jle, jg y jge.
Para comparaciones sin signo, utiliza jb, jbe, ja y jae.
La igualdad debe utilizar je y la diferencia jne, independientemente
del tipo de comparación.
Si el operador es nulo o desconocido, salto_para debe devolver "nop".
evaluar_salto debe devolver 1 cuando la comparación sea verdadera y
0 cuando sea falsa o el operador sea desconocido.

Respeta las firmas del encabezado, utiliza únicamente bibliotecas
estándar, evita memoria dinámica, no incluyas main() y compila con:
gcc -std=c11 -Wall -Wextra -Werror.

Output:
Entrega código C modular para ambas funciones y explica brevemente
su complejidad temporal y espacial.
```

---

## 3. Código Devuelto por el Modelo
```c
/* ia_sesion36_c.c - Fase 2: El Cientifico
 *
 * Pega aqui el codigo que te devolvio la IA, con la MISMA firma
 * que declara api_sesion36.h. No puede traer main().
 */
#include "api_sesion36.h"
#include <string.h>

typedef struct {
    const char *operador;
    const char *salto_con_signo;
    const char *salto_sin_signo;
} SaltoRelacional;

typedef int (*Comparador)(long, long);

typedef struct {
    const char *operador;
    Comparador comparar;
} ReglaComparacion;

static int es_menor(long a, long b) {
    return a < b;
}

static int es_menor_igual(long a, long b) {
    return a <= b;
}

static int es_mayor(long a, long b) {
    return a > b;
}

static int es_mayor_igual(long a, long b) {
    return a >= b;
}

static int es_igual(long a, long b) {
    return a == b;
}

static int es_distinto(long a, long b) {
    return a != b;
}

const char *salto_para(const char *operador, int con_signo) {
    static const SaltoRelacional tabla[] = {
        {"<",  "jl",  "jb"},
        {"<=", "jle", "jbe"},
        {">",  "jg",  "ja"},
        {">=", "jge", "jae"},
        {"==", "je",  "je"},
        {"!=", "jne", "jne"}
    };

    if (operador == NULL) {
        return "nop";
    }

    for (unsigned int i = 0;
         i < sizeof tabla / sizeof tabla[0]; ++i) {

        if (strcmp(operador, tabla[i].operador) == 0) {
            return con_signo
                ? tabla[i].salto_con_signo
                : tabla[i].salto_sin_signo;
        }
    }

    return "nop";
}

int evaluar_salto(const char *operador, long a, long b) {
    static const ReglaComparacion tabla[] = {
        {"<",  es_menor},
        {"<=", es_menor_igual},
        {">",  es_mayor},
        {">=", es_mayor_igual},
        {"==", es_igual},
        {"!=", es_distinto}
    };

    if (operador == NULL) {
        return 0;
    }

    for (unsigned int i = 0;
         i < sizeof tabla / sizeof tabla[0]; ++i) {

        if (strcmp(operador, tabla[i].operador) == 0) {
            return tabla[i].comparar(a, b);
        }
    }

    return 0;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Estructuras if y ciclos en ensamblador

### Salida del harness
```text
=== AUDITORIA SESION 36 - Instrucciones cmp, jmp y saltos condicionales ===
Caso                               esperado:              obtenido:              resultado
[ 1] salto_para("<", 1)                 esperado: jl           obtenido: jl           OK
[ 2] salto_para("<", 0)                 esperado: jb           obtenido: jb           OK
[ 3] salto_para("==", 0)                esperado: je           obtenido: je           OK
[ 4] evaluar_salto("<", 3, 5)           esperado: 1            obtenido: 1            OK
[ 5] evaluar_salto(">=", 5, 5)          esperado: 1            obtenido: 1            OK
[ 6] evaluar_salto("!=", 7, 7)          esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion36.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
El punto que el código de IA y el harness no dejan suficientemente explícito es la diferencia entre seleccionar un salto sin signo y evaluar una comparación sin signo. La función salto_para() sí recibe con_signo y puede elegir entre jl y jb, por ejemplo. Sin embargo, evaluar_salto() recibe únicamente dos valores de tipo long y no recibe una bandera de signo.

Por esa razón, evaluar_salto() realiza comparaciones con signo según el tipo declarado en la API. No puede representar por sí sola todos los casos de comparación de enteros sin signo, especialmente valores mayores que LONG_MAX. Para mantener la compatibilidad con el harness no se modificó la firma. Se comprobó por separado que salto_para() devuelve los mnemónicos correctos para todas las comparaciones con y sin signo y que evaluar_salto() respeta la semántica de long.
> 

---
**Firma digital:** Luis Enrique Noh Poot

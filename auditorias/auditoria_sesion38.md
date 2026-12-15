# Bitácora de Requerimientos y Auditoría IA — Sesión 38
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Enlace y Creación de Binarios ELF  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Luis Enrique Noh Poot  
**Matrícula:**  24531400  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Llamada a ensamblador as y enlazador gcc  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La dificultad principal fue recorrer la tabla de símbolos sin utilizar memoria dinámica y distinguir cada token completo. No basta con buscar la letra U: se debe comprobar que los dos últimos caracteres del token sean exactamente :U. También hay que evitar contar símbolos terminados en :T o en otras cadenas.

En codigo_salida() se debe conservar únicamente el byte inferior del entero. La conversión a unsigned int y la máscara 0xFFu permiten obtener ese resultado incluso cuando el retorno original es negativo.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Generación de binario ejecutable nativo |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto: Estoy implementando ejercicios de la fase de enlace de un compilador
en C99. El código se compila con GCC usando -Wall -Wextra -Werror.

Rol: Actúa como ingeniero de software especializado en compiladores y enlazadores ELF.

Especificación: Implementa exactamente las siguientes funciones, sin cambiar
sus firmas:

int codigo_salida(int retorno_main);
int simbolos_sin_resolver(const char *tabla);

La primera debe devolver únicamente los 8 bits inferiores del valor recibido,
equivalente a retorno_main & 0xFF. Debe comportarse correctamente con valores
negativos y valores mayores que 255.

La segunda recibe una cadena que contiene tokens de símbolos separados por
espacios. Cuenta únicamente los tokens cuyo sufijo final sea exactamente ":U".
Los símbolos terminados en ":T" o en cualquier otro sufijo no se cuentan.
Una cadena vacía o un puntero NULL debe devolver cero. Recorre la cadena sin
reservar memoria dinámica y evita accesos fuera de los límites de cada token.

Output: Entrega código C99 modular compatible con api_sesion38.h, sin main(),
sin bibliotecas externas y con análisis breve de complejidad temporal y espacial.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion38.h"
#include <ctype.h>
#include <limits.h>
#include <stddef.h>

static int token_indefinido(const char *inicio,
                            const char *fin) {
    return (fin - inicio >= 2 &&
            fin[-2] == ':' &&
            fin[-1] == 'U');
}

int codigo_salida(int retorno_main) {
    unsigned int byte_bajo;

    byte_bajo = (unsigned int)retorno_main % 256u;

    return (int)byte_bajo;
}

int simbolos_sin_resolver(const char *tabla) {
    const char *cursor;
    int encontrados = 0;

    if (tabla == NULL) {
        return 0;
    }

    cursor = tabla;

    while (*cursor != '\0') {
        const char *inicio;
        const char *fin;

        while (*cursor != '\0' &&
               isspace((unsigned char)*cursor)) {
            ++cursor;
        }

        if (*cursor == '\0') {
            break;
        }

        inicio = cursor;

        while (*cursor != '\0' &&
               !isspace((unsigned char)*cursor)) {
            ++cursor;
        }

        fin = cursor;

        if (token_indefinido(inicio, fin)) {
            if (encontrados < INT_MAX) {
                ++encontrados;
            }
        }
    }

    return encontrados;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Comprobación de código de salida ($?)

### Salida del harness
```text
=== AUDITORIA SESION 38 - Llamada a ensamblador as y enlazador gcc ===
Caso                               esperado:              obtenido:              resultado
[ 1] codigo_salida(42)                  esperado: 42           obtenido: 42           OK
[ 2] codigo_salida(256)                 esperado: 0            obtenido: 0            OK
[ 3] codigo_salida(-1)                  esperado: 255          obtenido: 255          OK
[ 4] simbolos_sin_resolver("printf:U malloc:U main:T") esperado: 2            obtenido: 2            OK
[ 5] simbolos_sin_resolver("")          esperado: 0            obtenido: 0            OK
[ 6] simbolos_sin_resolver("main:T")    esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion38.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
El harness oficial no incluye todos los formatos posibles de espacios ni todos los límites del valor de retorno. La implementación de IA ya utiliza isspace() y valida tabla == NULL, por lo que esos escenarios se manejan correctamente; sin embargo, no aparecen como casos independientes en el harness oficial.

Para comprobarlo amplié las pruebas sin cambiar el contrato ni la implementación. Añadí retornos negativos y mayores que 255, una tabla nula, separadores mixtos (tabulaciones y saltos de línea), sufijos parecidos a :U, símbolos repetidos y una tabla que contiene únicamente espacios.
> 

---
**Firma digital:** Luis Enrique Noh Poot

# Bitácora de Requerimientos y Auditoría IA — Sesión 32
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Asignación Ingenua de Registros  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Luis Enrique Noh Poot  
**Matrícula:** 24531400  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Asignador directo de temporales a registros  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
Al codificarlo manualmente, la parte más delicada fue convertir el número que acompaña a cada temporal en un desplazamiento negativo de pila. Cada temporal ocupa 8 bytes, por lo que t0 corresponde a -8, t1 a -16 y así sucesivamente. También fue necesario revisar que el número no provocara un desbordamiento al calcular el desplazamiento o al convertirlo a int.

Otra consideración fue validar el formato de entrada: solo se acepta una t seguida de uno o más dígitos. Para el mapeo de registros se utilizó una tabla fija, respetando el orden solicitado: %rax, %rbx, %r10 y %r11. Los índices fuera de ese rango deben devolver ninguno.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Uso de registros de propósito general |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto: Estoy implementando en C99 una parte del backend de un compilador para x86-64. El programa recibe nombres de temporales y debe ubicarlos en ranuras de la pila, además de seleccionar registros de trabajo.

Rol: Actúa como ingeniero de software especializado en compiladores, generación de código y arquitectura x86-64.

Especificación:
1. Implementa exactamente las funciones declaradas en api_sesion32.h:
   int slot_temporal(const char *temporal);
   const char *registro_de_trabajo(int indice);
2. Cada temporal tiene formato tN, donde N es un entero decimal no negativo.
3. Cada temporal ocupa 8 bytes. Su desplazamiento es -8 * (N + 1).
4. Si el nombre no tiene el formato t seguido de uno o más dígitos, devuelve 0.
5. Evita desbordamientos al convertir N y calcular el desplazamiento. Si el desplazamiento no cabe en int, devuelve 0.
6. Los registros deben asignarse en este orden: índice 0 -> %rax, 1 -> %rbx, 2 -> %r10 y 3 -> %r11. Para cualquier otro índice devuelve la cadena "ninguno".
7. Utiliza C99 estándar, no uses memoria dinámica y no incluyas main().

Output: Devuelve únicamente el código C modular para ambas funciones, compatible con -std=c11 -Wall -Wextra -Werror. Explica brevemente la complejidad temporal y espacial.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion32.h"
#include <errno.h>
#include <limits.h>
#include <ctype.h>
#include <stdlib.h>

int slot_temporal(const char *temporal) {
    const char *p;
    char *fin;
    long numero;
    long max_indice;

    if (temporal == NULL || temporal[0] != 't' ||
        temporal[1] == '\0') {
        return 0;
    }

    /* Validar que después de la t solo aparezcan dígitos. */
    for (p = temporal + 1; *p != '\0'; ++p) {
        if (!isdigit((unsigned char)*p)) {
            return 0;
        }
    }

    max_indice = (long)(-(long long)INT_MIN / 8LL - 1LL);

    errno = 0;
    numero = strtol(temporal + 1, &fin, 10);

    if (errno == ERANGE || *fin != '\0' ||
        numero < 0 || numero > max_indice) {
        return 0;
    }

    return (int)(-8LL * ((long long)numero + 1LL));
}

const char *registro_de_trabajo(int indice) {
    switch (indice) {
        case 0:
            return "%rax";

        case 1:
            return "%rbx";

        case 2:
            return "%r10";

        case 3:
            return "%r11";

        default:
            return "ninguno";
    }
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Mapeo eficiente de registros RAX, RBX

### Salida del harness
```text
=== AUDITORIA SESION 32 - Asignador directo de temporales a registros ===
Caso                               esperado:              obtenido:              resultado
[ 1] slot_temporal("t0")                esperado: -8           obtenido: -8           OK
[ 2] slot_temporal("t7")                esperado: -64          obtenido: -64          OK
[ 3] slot_temporal("x")                 esperado: 0            obtenido: 0            OK
[ 4] registro_de_trabajo(0)             esperado: %rax         obtenido: %rax         OK
[ 5] registro_de_trabajo(3)             esperado: %r11         obtenido: %r11         OK
[ 6] registro_de_trabajo(4)             esperado: ninguno      obtenido: ninguno      OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion32.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
La IA no dejó documentada ni acompañada de pruebas específicas la frontera entre el último desplazamiento que cabe en un int y el primer índice que ya produce un desplazamiento fuera de ese rango. Tampoco los seis casos oficiales prueban nombres mal formados más variados ni números decimales extremadamente grandes.

Para revisar ese límite, se agregaron pruebas con el índice máximo válido para el tipo int de la plataforma (t268435455 en el entorno de 32 bits de int), el siguiente (t268435456), números enormes, signos, espacios, sufijos y cadenas vacías. La versión de IA utiliza strtol() y errno == ERANGE; la artesanal controla el crecimiento del número antes de multiplicar y sumar cada dígito. En ambos casos, las entradas no válidas devuelven cero y el desplazamiento límite produce INT_MIN sin desbordamiento.
> 

---
**Firma digital:** Luis Enrique Noh Poot

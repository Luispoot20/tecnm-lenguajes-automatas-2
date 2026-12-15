# Bitácora de Requerimientos y Auditoría IA — Sesión 39
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Auditoría de Rendimiento y Memoria  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Luis Enrique Noh Poot  
**Matrícula:**  24531400  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Inspección de tiempos y fugas de memoria  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
Al implementar las funciones identifiqué dos cuidados principales. En bloques_arena() no se puede multiplicar objetos * tamano directamente como int, porque el resultado podría desbordarse antes de calcular los bloques. Por eso convertí ambos valores a long long antes de multiplicar y después validé que el número de bloques cupiera en int.

En fugas_en_log() tuve que recorrer la cadena por tokens, no carácter por carácter sin contexto. Cada token debe ser exactamente m o f; una liberación cuando no hay reservas pendientes vuelve inconsistente la bitácora. También es necesario tratar correctamente un puntero NULL, una cadena vacía y los espacios entre eventos.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Compilador sin memory leaks en Heap |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto: Estoy implementando un ejercicio de auditoría de rendimiento y
memoria de un compilador en C99. El código se compila con GCC utilizando
-Wall -Wextra -Werror.

Rol: Actúa como ingeniero de software especializado en compiladores,
administración de memoria y programación en C.

Especificación:
Implementa exactamente estas funciones:

int bloques_arena(int objetos, int tamano, int bloque);
int fugas_en_log(const char *log);

Para bloques_arena:
- Cada objeto ocupa tamano bytes.
- Calcula objetos * tamano y devuelve cuántos bloques de tamaño bloque
  se necesitan, redondeando hacia arriba.
- Si objetos o tamano son cero, devuelve cero, siempre que los parámetros
  sean válidos.
- Si objetos o tamano son negativos, o bloque es menor o igual que cero,
  devuelve -1.
- Evita desbordamientos al multiplicar y devuelve -1 si el resultado no
  cabe en el tipo de retorno int.

Para fugas_en_log:
- La cadena contiene tokens separados por espacios.
- El token "m" representa una reserva y aumenta el número de reservas vivas.
- El token "f" representa una liberación y disminuye el número de reservas vivas.
- Si aparece una liberación sin una reserva pendiente, devuelve -1.
- Si aparece un token distinto de "m" o "f", devuelve -1.
- Si el puntero es NULL, devuelve -1.
- Si la cadena está vacía o no contiene eventos, devuelve cero.
- Al final devuelve el número de reservas que siguen vivas.

Output: Entrega únicamente código C99 modular, compatible con api_sesion39.h,
sin main() ni bibliotecas externas. Utiliza memoria auxiliar constante y
explica brevemente la complejidad temporal y espacial.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion39.h"
#include <limits.h>
#include <ctype.h>
#include <stddef.h>

int bloques_arena(int objetos, int tamano, int bloque) {
    long long bytes_por_objeto;
    long long cantidad_objetos;
    long long completos;
    long long resto;

    if (objetos < 0 || tamano < 0 || bloque <= 0) {
        return -1;
    }

    if (objetos == 0 || tamano == 0) {
        return 0;
    }

    bytes_por_objeto = (long long)tamano;
    cantidad_objetos = (long long)objetos;

    completos = (cantidad_objetos * bytes_por_objeto) /
                (long long)bloque;

    resto = (cantidad_objetos * bytes_por_objeto) %
            (long long)bloque;

    if (resto > 0) {
        completos++;
    }

    return completos > INT_MAX ? -1 : (int)completos;
}

int fugas_en_log(const char *log) {
    const unsigned char *cursor;
    int vivas = 0;

    if (log == NULL) {
        return -1;
    }

    cursor = (const unsigned char *)log;

    while (*cursor != '\0') {
        unsigned char token;

        while (*cursor != '\0' && isspace(*cursor)) {
            ++cursor;
        }

        if (*cursor == '\0') {
            break;
        }

        token = *cursor++;

        if (*cursor != '\0' && !isspace(*cursor)) {
            return -1;
        }

        if (token == 'm') {
            if (vivas == INT_MAX) {
                return -1;
            }
            ++vivas;
        } else if (token == 'f') {
            if (vivas == 0) {
                return -1;
            }
            --vivas;
        } else {
            return -1;
        }
    }

    return vivas;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Compilación de programas largos

### Salida del harness
```text
=== AUDITORIA SESION 39 - Inspeccion de tiempos y fugas de memoria ===
Caso                               esperado:              obtenido:              resultado
[ 1] bloques_arena(1000, 32, 4096)      esperado: 8            obtenido: 8            OK
[ 2] bloques_arena(10, 32, 1024)        esperado: 1            obtenido: 1            OK
[ 3] bloques_arena(0, 32, 4096)         esperado: 0            obtenido: 0            OK
[ 4] fugas_en_log("m f")                esperado: 0            obtenido: 0            OK
[ 5] fugas_en_log("m m f")              esperado: 1            obtenido: 1            OK
[ 6] fugas_en_log("f")                  esperado: -1           obtenido: -1           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion39.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
Al revisar el código de IA, no encontré un defecto funcional dentro del contrato del notebook. Sin embargo, los seis casos oficiales no cubren todos los límites: no prueban parámetros negativos, bloque igual a cero, multiplicaciones grandes, una tabla de eventos nula, tokens de más de un carácter ni separadores como tabulaciones y saltos de línea.

Para ampliar la auditoría preparé pruebas adicionales con esos escenarios. Las dos implementaciones las superaron. No fue necesario cambiar el código; la mejora consistió en ampliar la verificación para comprobar explícitamente esos casos.
> 

---
**Firma digital:** Luis Enrique Noh Poot

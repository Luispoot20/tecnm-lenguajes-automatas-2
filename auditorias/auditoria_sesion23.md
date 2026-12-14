# Bitácora de Requerimientos y Auditoría IA — Sesión 23
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Etiquetas y Saltos Incondicionales  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Emiliano Xooc Hau  
**Matrícula:** 24531400  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Generador de etiquetas e instrucciones goto  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
Al programarlo a mano, la parte más importante fue respetar el tamaño del búfer recibido en cap. No basta con formar la etiqueta: hay que comprobar que la cadena completa cabe en dst. También tuve que cuidar que el contador solo avance cuando la etiqueta se escribió correctamente. Para emitir_flujo, debía distinguir entre generar un salto (GOTO L2) y escribir la marca de destino (L2:). Además, la etiqueta puede ser NULL, por lo que hay que evitar intentar leerla y dejar la salida vacía.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Trazabilidad del flujo de control |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto (C):
Estoy trabajando en la sesión 23 de Lenguajes y Autómatas II. El programa se compila en C con GCC y con las opciones -std=c11 -Wall -Wextra -Werror. La interfaz está definida en api_sesion23.h.

Rol (R):
Actúa como ingeniero de software especializado en C y en generación de código intermedio para compiladores.

Especificación (E):
Implementa exactamente estas funciones, sin cambiar sus firmas:
void nueva_etiqueta(char *dst, int cap, int *contador);
void emitir_flujo(char *dst, int cap, const char *etiqueta, int es_salto);

nueva_etiqueta debe escribir en dst la etiqueta formada por la letra L seguida del valor actual de *contador (por ejemplo, L0, L5 o L10). Después de escribir correctamente la etiqueta, incrementa el contador. Si dst o contador son NULL, cap no es positivo o la cadena no cabe completa, no escribas fuera del límite ni consumas el contador; deja dst como cadena vacía cuando sea posible.

emitir_flujo debe escribir "GOTO etiqueta" cuando es_salto sea distinto de cero y "etiqueta:" cuando sea cero. Si etiqueta es NULL, debe dejar dst como cadena vacía. Respeta cap y evita dejar una cadena parcial si el texto no cabe.

Output (O):
Entrega código C modular para ambas funciones, sin main(), sin asignación dinámica de memoria y compatible con api_sesion23.h. Explica brevemente la complejidad temporal y el uso de memoria. No cambies la interfaz.
```

---

## 3. Código Devuelto por el Modelo
```c
/* ia_sesion23_c.c - Fase 2: El Cientifico
 *
 * Pega aqui el codigo que te devolvio la IA, con la MISMA firma
 * que declara api_sesion23.h. No puede traer main().
 */
#include "api_sesion23.h"
#include <limits.h>
#include <stdio.h>

/* Construye una cadena sin dejar un resultado parcial si no hay espacio. */
static int escribir_formato(char *dst, int cap,
                            const char *formato, const char *texto) {
    int cantidad;

    if (dst == NULL || cap <= 0 || formato == NULL || texto == NULL) {
        return 0;
    }

    dst[0] = '\0';
    cantidad = snprintf(dst, (size_t)cap, formato, texto);

    if (cantidad < 0 || cantidad >= cap) {
        dst[0] = '\0';
        return 0;
    }

    return 1;
}

void nueva_etiqueta(char *dst, int cap, int *contador) {
    char numero[32];
    int cantidad;

    if (dst == NULL || cap <= 0 || contador == NULL) {
        return;
    }

    dst[0] = '\0';
    cantidad = snprintf(numero, sizeof numero, "%d", *contador);

    if (cantidad < 0 || cantidad >= (int)sizeof numero) {
        return;
    }

    if (escribir_formato(dst, cap, "L%s", numero) &&
        *contador < INT_MAX) {
        ++(*contador);
    }
}

void emitir_flujo(char *dst, int cap, const char *etiqueta, int es_salto) {
    if (dst == NULL || cap <= 0) {
        return;
    }

    dst[0] = '\0';

    if (etiqueta == NULL) {
        return;
    }

    if (es_salto != 0) {
        (void)escribir_formato(dst, cap, "GOTO %s", etiqueta);
    } else {
        (void)escribir_formato(dst, cap, "%s:", etiqueta);
    }
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Saltos adelante y atrás estructurados
gcc -std=c11 -Wall -Wextra -Werror harness_sesion23_c.c artesano_sesion23_c.c -o test_artesano
gcc -std=c11 -Wall -Wextra -Werror harness_sesion23_c.c ia_sesion23_c.c -o test_ia

### Salida del harness
```text
=== AUDITORIA SESION 23 - Etiquetas y saltos incondicionales ===
Caso                               esperado:              obtenido:              resultado
[ 1] nueva_etiqueta(L0)                 esperado: L0           obtenido: L0           OK
[ 2] nueva_etiqueta(L5)                 esperado: L5           obtenido: L5           OK
[ 3] emitir_flujo(GOTO L2)              esperado: GOTO L2      obtenido: GOTO L2      OK
[ 4] emitir_flujo(marca L2)             esperado: L2:          obtenido: L2:          OK
[ 5] emitir_flujo(NULL)                 esperado:              obtenido:              OK
[ 6] nueva_etiqueta(L10)                esperado: L10          obtenido: L10          OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion23.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
El harness original no prueba el límite superior del contador (INT_MAX) ni una capacidad insuficiente de dst. Al revisar el código de IA encontré que, cuando *contador == INT_MAX, la función todavía escribe L2147483647, pero no incrementa el contador porque ya no puede avanzar sin provocar desbordamiento. Si se vuelve a llamar, genera la misma etiqueta, lo que rompe la condición de etiquetas únicas. El mismo problema estaba presente en la versión artesanal, así que no sería correcto atribuírselo únicamente a la IA.
> 

---
**Firma digital:** [Usuario de GitHub]

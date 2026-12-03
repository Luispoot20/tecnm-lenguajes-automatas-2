# Bitácora de Requerimientos y Auditoría IA — Sesión 21
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Fundamentos de Código de 3 Direcciones  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Luis Enrique Noh Poot  
**Matrícula:** 24531400  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Representación en Cuádruplos (op,a,b,r)  
Al elaborar la primera versión tuve que cuidar dos cosas que parecen sencillas, pero afectan directamente el resultado: llevar el contador de temporales en el orden correcto y conservar el mismo formato para todas las instrucciones. La primera llamada debía producir _t0, y las siguientes debían avanzar sin reutilizar el nombre anterior.

También fue necesario decidir qué hacer cuando una instrucción no utiliza todos sus operandos. En lugar de dejar espacios vacíos, el contrato pide escribir _ en los campos que llegan como NULL. Para no escribir fuera del arreglo recibido, utilicé snprintf() y comprobé que el destino y su capacidad fueran válidos.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Generación de temporales únicos (_t0..) |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Actúa como un programador experto en C y generación de código intermedio
para compiladores.

Implementa exactamente estas funciones del contrato api_sesion21.h:

void nuevo_temporal(char *dst, int cap, int *contador);
void emitir_cuadruplo(char *dst, int cap, const char *op,
                      const char *a1, const char *a2, const char *res);

Requisitos para nuevo_temporal:
1. Escribir el temporal con formato _tK, usando el valor actual de contador.
2. La primera llamada con contador en 0 debe producir _t0.
3. Incrementar el contador después de generar correctamente el temporal.
4. Validar dst, cap y contador antes de utilizarlos.
5. No incrementar el contador si el buffer no tiene capacidad suficiente.

Requisitos para emitir_cuadruplo:
1. Formatear la instrucción como (op, a1, a2, res).
2. Sustituir cada argumento NULL por el carácter _.
3. Escribir directamente en dst, respetando cap.
4. No reservar memoria dinámica, no utilizar variables globales y no incluir main.

El código debe compilar con:
gcc -std=c11 -Wall -Wextra -Werror

Entrega el código completo y explica las validaciones realizadas y su
complejidad temporal y espacial.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion21.h"
#include <limits.h>
#include <stdio.h>

void nuevo_temporal(char *dst, int cap, int *contador) {
    if (dst == NULL || cap <= 0) {
        return;
    }

    dst[0] = '\0';
    if (contador == NULL || *contador < 0 || *contador == INT_MAX) {
        return;
    }

    int necesarios = snprintf(dst, (size_t)cap, "_t%d", *contador);
    if (necesarios < 0 || necesarios >= cap) {
        dst[0] = '\0';
        return;
    }

    *contador += 1;
}

static const char *campo_seguro(const char *campo) {
    if (campo == NULL) {
        return "_";
    }
    return campo;
}

void emitir_cuadruplo(char *dst, int cap, const char *op,
                      const char *a1, const char *a2, const char *res) {
    if (dst == NULL || cap <= 0) {
        return;
    }

    (void)snprintf(dst, (size_t)cap, "(%s, %s, %s, %s)",
                   campo_seguro(op), campo_seguro(a1),
                   campo_seguro(a2), campo_seguro(res));
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Expresiones aritméticas compuestas

### Salida del harness
```text
=== AUDITORIA SESION 21 - Cuadruplos y temporales unicos ===
Caso                               esperado:              obtenido:              resultado
[ 1] nuevo_temporal(_t0)                esperado: _t0          obtenido: _t0          OK
[ 2] nuevo_temporal(_t7)                esperado: _t7          obtenido: _t7          OK
[ 3] cuadruplo de a + b
     esperado: (+, a, b, _t0)
     obtenido: (+, a, b, _t0)
     -> OK
[ 4] cuadruplo de _t0 * c
     esperado: (*, _t0, c, _t1)
     obtenido: (*, _t0, c, _t1)
     -> OK
[ 5] asignacion simple                  esperado: (=, a, _, x) obtenido: (=, a, _, x) OK
[ 6] goto sin operandos
     esperado: (goto, L1, _, _)
     obtenido: (goto, L1, _, _)
     -> OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion21.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
Al revisar el funcionamiento identifiqué un caso que el harness no contempla: entregar un buffer demasiado pequeño para almacenar un cuádruplo completo. snprintf() evita escribir fuera de los límites y deja la cadena terminada, pero puede producir una instrucción recortada. Eso sería un problema si después se intenta interpretar ese texto como una instrucción TAC válida.

La mejora que conviene incorporar es revisar el valor que devuelve snprintf(). Si el resultado es negativo o es igual o mayor que la capacidad disponible, se puede dejar dst[0] = '\0' para indicar que no se generó un cuádruplo completo. Este escenario no forma parte de los seis casos oficiales, por lo que no lo presento como una prueba aprobada.

También observé que nuevo_temporal() protege el contador para no incrementarlo cuando no puede escribir el nombre completo. Esa comprobación es importante porque un temporal truncado no debe consumirse ni provocar que se salte un número del contador.
> 

---
**Firma digital:** Luis Enrique Noh Poot

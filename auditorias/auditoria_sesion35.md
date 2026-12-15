# Bitácora de Requerimientos y Auditoría IA — Sesión 35
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Paso de Argumentos por Registro  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Luis Enrique Noh Poot 
**Matrícula:**  24531400  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Mapeo a registros RDI, RSI, RDX, RCX, R8, R9  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
Al implementar la asignación manual, la parte importante fue separar los argumentos enteros/punteros de los argumentos flotantes. No se debe utilizar un solo contador para ambos tipos, porque System V mantiene bancos de registros independientes: seis registros generales y ocho registros XMM. También fue necesario definir qué sucede cuando se supera el límite o se recibe un índice negativo o un tipo no reconocido.

En en_pila() se debe contar el exceso de cada banco por separado y después sumar ambos resultados. La validación de los parámetros evita calcular cantidades negativas o inconsistentes.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Alineación de pila a 16 bytes |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto: Estoy implementando el backend de un compilador en C99 y debo respetar
la interfaz api_sesion35.h. Compila con GCC usando -Wall -Wextra -Werror.

Rol: Actúa como ingeniero de software especializado en compiladores y en la
convención de llamada System V AMD64.

Especificación:
1. Implementa:
   const char *registro_argumento(int indice, char tipo);
   int en_pila(int total, int flotantes);

2. Para argumentos enteros ('e') y punteros ('p'), utiliza en orden:
   %rdi, %rsi, %rdx, %rcx, %r8 y %r9.
3. Para argumentos flotantes ('f'), utiliza %xmm0 hasta %xmm7.
   El banco XMM lleva un índice independiente del banco de registros generales.
4. Si se excede el banco correspondiente, devuelve "pila".
5. Para índices negativos o tipos desconocidos, devuelve "ninguno".
6. en_pila(total, flotantes) debe validar que total y flotantes no sean
   negativos y que flotantes no sea mayor que total. En entradas inválidas
   devuelve -1.
7. Calcula por separado los argumentos enteros que exceden seis registros y
   los flotantes que exceden ocho registros. Devuelve la suma de ambos excesos.
8. No agregues main() ni cambies las firmas del encabezado.

Output: Devuelve únicamente código C modular y una breve explicación de la
complejidad temporal y espacial.
```

---

## 3. Código Devuelto por el Modelo
```c
/* ia_sesion35_c.c - Fase 2: El Cientifico
 *
 * Pega aqui el codigo que te devolvio la IA, con la MISMA firma
 * que declara api_sesion35.h. No puede traer main().
 */
#include "api_sesion35.h"

const char *registro_argumento(int indice, char tipo) {
    if (indice < 0) {
        return "ninguno";
    }

    switch (tipo) {
        case 'e':
        case 'p':
            switch (indice) {
                case 0: return "%rdi";
                case 1: return "%rsi";
                case 2: return "%rdx";
                case 3: return "%rcx";
                case 4: return "%r8";
                case 5: return "%r9";
                default: return "pila";
            }

        case 'f':
            switch (indice) {
                case 0: return "%xmm0";
                case 1: return "%xmm1";
                case 2: return "%xmm2";
                case 3: return "%xmm3";
                case 4: return "%xmm4";
                case 5: return "%xmm5";
                case 6: return "%xmm6";
                case 7: return "%xmm7";
                default: return "pila";
            }

        default:
            return "ninguno";
    }
}

int en_pila(int total, int flotantes) {
    int enteros;
    int exceso_enteros = 0;
    int exceso_flotantes = 0;

    if (total < 0 || flotantes < 0 || flotantes > total) {
        return -1;
    }

    enteros = total - flotantes;

    if (enteros > 6) {
        exceso_enteros = enteros - 6;
    }

    if (flotantes > 8) {
        exceso_flotantes = flotantes - 8;
    }

    return exceso_enteros + exceso_flotantes;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Funciones con múltiples parámetros

### Salida del harness
```text
=== AUDITORIA SESION 35 - Mapeo a registros RDI, RSI, RDX, RCX, R8, R9 ===
Caso                               esperado:              obtenido:              resultado
[ 1] registro_argumento(0, 'e')         esperado: %rdi         obtenido: %rdi         OK
[ 2] registro_argumento(5, 'e')         esperado: %r9          obtenido: %r9          OK
[ 3] registro_argumento(3, 'f')         esperado: %xmm3        obtenido: %xmm3        OK
[ 4] registro_argumento(6, 'e')         esperado: pila         obtenido: pila         OK
[ 5] en_pila(8, 0)                      esperado: 2            obtenido: 2            OK
[ 6] en_pila(7, 3)                      esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion35.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
El harness oficial no revisa todos los límites de los bancos de registros. Solo prueba un argumento entero en el primer registro, uno en el último registro entero, un flotante intermedio, el primer entero que cae en pila y dos conteos de argumentos. Por eso, por sí solo no demuestra el funcionamiento con punteros, el último registro XMM, el noveno flotante, tipos desconocidos ni parámetros inválidos.

La implementación de IA no presentó un fallo en esos puntos: las pruebas adicionales confirmaron que también maneja correctamente esos casos. La mejora fue ampliar la validación y no cambiar el algoritmo.
> 

---
**Firma digital:** Luis Enrique Noh Poot

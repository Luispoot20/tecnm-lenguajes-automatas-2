# Bitácora de Requerimientos y Auditoría IA — Sesión 24
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Control de Flujo: Sentencia if-else  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Luis Enrique Noh Poot  
**Matrícula:** 24531400  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Saltos condicionales y evaluación booleana  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
Al implementar la función a mano, la principal dificultad fue traducir correctamente el comportamiento de && y || a instrucciones de salto. Para && se necesita enviar el flujo a la etiqueta de salida cuando cualquiera de los operandos sea falso (IFFALSE). Para || se debe saltar cuando un operando sea verdadero (IFTRUE). También fue necesario controlar el caso en que b es NULL, porque una condición simple debe generar solamente un salto.

Otra restricción importante fue respetar la firma exacta de la API y el tamaño fijo de cada línea (64 caracteres). Se utilizó snprintf para evitar escribir cadenas fuera del espacio disponible y no se agregó main(), ya que el harness proporciona el punto de entrada.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Cortocircuito lógico en expresiones |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto: Estoy trabajando en la sesión 24 de Lenguajes y Autómatas II. Necesito implementar en C99 una función que genere instrucciones de salto condicional para expresiones lógicas compuestas. La compilación se realiza con GCC usando -std=c11 -Wall -Wextra -Werror.

Rol: Actúa como ingeniero de software especializado en compiladores y generación de código intermedio (TAC).

Especificación: Implementa exactamente esta función:
int emitir_condicion(char lineas[][64], int max, const char *a,
                     const char *b, char op, const char *etiqueta);

Reglas:
1. Si op es '&' (AND), genera una instrucción IFFALSE para cada operando no nulo.
2. Si op es '|' (OR), genera una instrucción IFTRUE para cada operando no nulo.
3. Cada instrucción debe tener el formato: TIPO operando GOTO etiqueta.
4. Si b es NULL, genera solamente el salto para a.
5. Usa la misma etiqueta para ambos saltos y conserva el orden de los operandos.
6. No escribas más de max instrucciones ni más de 63 caracteres por línea, sin contar el terminador nulo.
7. Devuelve la cantidad de instrucciones emitidas.
8. Valida los parámetros y no agregues main(), porque el harness ya lo contiene.

Output: Devuelve únicamente el código C modular compatible con api_sesion24.h y explica brevemente su complejidad temporal y espacial.
```

---

## 3. Código Devuelto por el Modelo
```c
/* ia_sesion24_c.c - Fase 2: El Cientifico
 *
 * Pega aqui el codigo que te devolvio la IA, con la MISMA firma
 * que declara api_sesion24.h. No puede traer main().
 */
#include "api_sesion24.h"
#include <stdio.h>

int emitir_condicion(char lineas[][64], int max, const char *a,
                     const char *b, char op, const char *etiqueta) {
    const char *operandos[2];
    const char *instruccion;
    int cantidad;
    int emitidas = 0;

    if (lineas == NULL || max <= 0 || a == NULL || etiqueta == NULL) {
        return 0;
    }

    switch (op) {
        case '&':
            instruccion = "IFFALSE";
            break;

        case '|':
            instruccion = "IFTRUE";
            break;

        default:
            return 0;
    }

    for (int i = 0; i < max; ++i) {
        lineas[i][0] = '\0';
    }

    operandos[0] = a;
    operandos[1] = b;
    cantidad = (b == NULL) ? 1 : 2;

    for (int i = 0; i < cantidad && i < max; ++i) {
        int escritos = snprintf(lineas[i], 64, "%s %s GOTO %s",
                                instruccion, operandos[i], etiqueta);

        if (escritos < 0 || escritos >= 64) {
            lineas[i][0] = '\0';
            break;
        }

        ++emitidas;
    }

    return emitidas;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Condiciones compuestas con AND y OR


### Salida del harness
```text
=== AUDITORIA SESION 24 - Saltos condicionales con cortocircuito ===
Caso                               esperado:              obtenido:              resultado
[ 1] a && b (primer salto)
     esperado: IFFALSE a GOTO L9
     obtenido: IFFALSE a GOTO L9
     -> OK
[ 2] a && b (segundo salto)
     esperado: IFFALSE b GOTO L9
     obtenido: IFFALSE b GOTO L9
     -> OK
[ 3] a && b (dos saltos)                esperado: 2            obtenido: 2            OK
[ 4] a || b (primer salto)
     esperado: IFTRUE a GOTO L9
     obtenido: IFTRUE a GOTO L9
     -> OK
[ 5] a || b (segundo salto)
     esperado: IFTRUE b GOTO L9
     obtenido: IFTRUE b GOTO L9
     -> OK
[ 6] condicion simple (b NULL)
     esperado: IFFALSE a GOTO L0
     obtenido: IFFALSE a GOTO L0
     -> OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion24.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
El harness oficial no prueba qué ocurre cuando se solicita generar una condición compuesta (b != NULL) pero el arreglo solo tiene espacio para una instrucción (max == 1). En ese escenario, la versión de IA escribe el primer salto y devuelve 1, aunque la condición AND/OR necesita dos saltos para representar ambos operandos. Esto puede dejar una condición incompleta.

Para corregir ese caso, se debe validar la capacidad necesaria antes de escribir: una condición simple requiere una línea y una condición compuesta requiere dos. La validación se agrega después de comprobar el operador y antes de limpiar o modificar el arreglo:
> 

---
**Firma digital:** Luis Enrique Noh Poot

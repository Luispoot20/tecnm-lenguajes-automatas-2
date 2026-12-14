# Bitácora de Requerimientos y Auditoría IA — Sesión 22
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Generación de TAC para Expresiones  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Luis Enrique Noh Poot  
**Matrícula:** 24531400
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Traductor de nodos AST a TAC  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La parte más delicada fue recorrer el árbol en postorden. Primero se debe procesar el hijo izquierdo, después el derecho y al final generar la instrucción del operador. Si se emite el operador antes de terminar sus hijos, se pierde el orden de evaluación y la precedencia de la expresión. También tuve que cuidar los límites de memoria: cada resultado temporal ocupa un arreglo de 16 caracteres y cada instrucción TAC tiene un máximo de 63 caracteres útiles, además de no superar el valor de max. Para evitar escribir fuera de los arreglos utilicé snprintf y comprobé su valor de retorno.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Conservación de precedencia de operadores |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy trabajando en C para la materia Lenguajes y Autómatas II. Debes respetar
exactamente la estructura Nodo y la firma declaradas en api_sesion22.h:

int generar_tac(const Nodo *raiz, char lineas[][64], int max);

typedef struct Nodo {
    char tipo;
    char op;
    char valor[16];
    struct Nodo *izq;
    struct Nodo *der;
} Nodo;

Rol:
Actúa como un ingeniero de software especializado en compiladores y generación
 de código intermedio de tres direcciones (TAC).

Especificación:
1. Recorre el AST en postorden: primero el hijo izquierdo, luego el derecho y
   al final el operador.
2. Las hojas tienen tipo 'H'; copia su valor como operando y no emitas líneas.
3. Los nodos binarios tienen tipo 'B'; emite exactamente una línea TAC por
   operador con el formato: _tN = operando_izquierdo operador operando_derecho.
4. Genera los temporales en secuencia, comenzando por _t0, sin reutilizarlos.
5. Respeta max y nunca escribas más de 63 caracteres útiles en cada línea de
   lineas, cuyo tamaño por fila es 64.
6. Valida punteros, tipo de nodo, operador, hijos y que valor tenga terminador
   nulo dentro de sus 16 posiciones.
7. No cambies la firma de la API, no agregues main() y evita advertencias con
   -Wall -Wextra -Werror.

Output:
Entrega únicamente una implementación C modular y compilable, más una breve
explicación de su complejidad temporal y espacial. Usa snprintf para controlar
los tamaños de salida.
```

---

## 3. Código Devuelto por el Modelo
```c
/* ia_sesion22_c.c - Fase 2: El Cientifico
 *
 * Pega aqui el codigo que te devolvio la IA, con la MISMA firma
 * que declara api_sesion22.h. No puede traer main().
 */
#include "api_sesion22.h"
#include <stdio.h>
#include <string.h>

typedef struct {
    char nombres[64][16];
    unsigned int usados;
} BancoTemporales;

static const char *nuevo_temporal(BancoTemporales *banco,
                                  unsigned int *secuencia) {
    int escritos;

    if (banco == NULL || secuencia == NULL ||
        banco->usados >= 64) {
        return NULL;
    }

    escritos = snprintf(banco->nombres[banco->usados],
                        sizeof banco->nombres[0],
                        "_t%u", *secuencia);

    if (escritos < 0 ||
        escritos >= (int)sizeof banco->nombres[0]) {
        return NULL;
    }

    ++(*secuencia);
    return banco->nombres[banco->usados++];
}

static int generar_subarbol(const Nodo *n, char lineas[][64],
                            int max, int *emitidas,
                            BancoTemporales *banco,
                            unsigned int *secuencia,
                            char valor[16]) {
    char operando_izq[16];
    char operando_der[16];
    const char *temporal;
    int escritos;

    if (n == NULL || valor == NULL) {
        return 0;
    }

    switch (n->tipo) {
        case 'H':
            if (memchr(n->valor, '\0', sizeof n->valor) == NULL) {
                return 0;
            }

            escritos = snprintf(valor, 16, "%s", n->valor);
            return escritos >= 0 && escritos < 16;

        case 'B':
            if (n->op == '\0' ||
                n->izq == NULL || n->der == NULL) {
                return 0;
            }
            break;

        default:
            return 0;
    }

    /* Recorrido postorden */
    if (!generar_subarbol(n->izq, lineas, max, emitidas,
                          banco, secuencia, operando_izq)) {
        return 0;
    }

    if (!generar_subarbol(n->der, lineas, max, emitidas,
                          banco, secuencia, operando_der)) {
        return 0;
    }

    if (*emitidas >= max || banco->usados >= 64) {
        return 0;
    }

    temporal = nuevo_temporal(banco, secuencia);

    if (temporal == NULL) {
        return 0;
    }

    escritos = snprintf(lineas[*emitidas], 64,
                        "%s = %s %c %s",
                        temporal, operando_izq,
                        n->op, operando_der);

    if (escritos < 0 || escritos >= 64) {
        lineas[*emitidas][0] = '\0';
        return 0;
    }

    escritos = snprintf(valor, 16, "%s", temporal);

    if (escritos < 0 || escritos >= 16) {
        lineas[*emitidas][0] = '\0';
        return 0;
    }

    ++(*emitidas);
    return 1;
}

int generar_tac(const Nodo *raiz, char lineas[][64], int max) {
    BancoTemporales banco = {0};
    unsigned int secuencia = 0;
    int emitidas = 0;
    char resultado[16];

    if (lineas == NULL || max <= 0) {
        return 0;
    }

    for (int i = 0; i < max; ++i) {
        lineas[i][0] = '\0';
    }

    if (raiz == NULL) {
        return 0;
    }

    (void)generar_subarbol(raiz, lineas, max, &emitidas,
                           &banco, &secuencia, resultado);

    return emitidas;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
gcc -std=c11 -Wall -Wextra -Werror harness_sesion22_c.c artesano_sesion22_c.c -o test_artesano && ./test_artesano
gcc -std=c11 -Wall -Wextra -Werror harness_sesion22_c.c ia_sesion22_c.c -o test_ia && ./test_ia
### Salida del harness
```text
=== AUDITORIA SESION 22 - Traductor de AST a TAC con precedencia ===
Caso                               esperado:              obtenido:              resultado
[ 1] a + b * c                          esperado: _t0 = b * c  obtenido: _t0 = b * c  OK
[ 2] a + b * c (2a linea)
     esperado: _t1 = a + _t0
     obtenido: _t1 = a + _t0
     -> OK
[ 3] (a + b) * c
     esperado: _t1 = _t0 * c
     obtenido: _t1 = _t0 * c
     -> OK
[ 4] x * (y - z) + w
     esperado: _t2 = _t1 + w
     obtenido: _t2 = _t1 + w
     -> OK
[ 5] hoja sin operaciones               esperado: 0            obtenido: 0            OK
[ 6] (a + b) * (c - d)
     esperado: _t2 = _t0 * _t1
     obtenido: _t2 = _t0 * _t1
     -> OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion22.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
Caso borde no cubierto por el harness oficial: un árbol puede tener un subárbol izquierdo válido que ya genera una instrucción y, después, un subárbol derecho inválido (por ejemplo, un nodo con tipo == 'X'). La función recursiva detecta el nodo inválido y devuelve error, pero la función principal de la versión IA descarta ese resultado al llamar a generar_subarbol y devolver directamente el contador de líneas emitidas. En esa situación devuelve una salida parcial, por ejemplo _t0 = a + b, aunque el árbol completo no pudo traducirse.

Lo comprobé con una prueba adicional construida para ese caso: ambas implementaciones originales devolvieron 1 y conservaron la línea parcial _t0 = a + b. Este caso no forma parte de los seis escenarios oficiales, por lo que no cambia el resultado de 6/6; sí revela una limitación adicional.
> 

---
**Firma digital:** Luis Enrique Noh Poot

# Bitácora de Requerimientos y Auditoría IA — Sesión 40
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Hito 4: Demostración Final del Compilador  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Luis Enrique Noh Poot  
**Matrícula:**  24531400  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Compilador Modular Funcional Completo  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
a principal dificultad fue integrar el recorrido de las sentencias con los ayudantes que ya proporciona el notebook. La función debe leer una asignación, evaluar el lado derecho usando el estado actual de las variables, guardar o actualizar el valor y continuar hasta encontrar return. También es importante que return detenga inmediatamente la ejecución.

Otra restricción es que la tabla de variables es fija: se utiliza un arreglo de 16 elementos y cada nombre tiene espacio para 15 caracteres más el terminador nulo. No se utiliza memoria dinámica, así que el control del número de variables y de la longitud de los nombres es importante.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Reporte Final de Arquitectura y Pruebas |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto: Estoy implementando el hito final de un compilador modular en C99.
El ayudante de lectura de nombres, números y variables ya existe en el
archivo del Artesano. El harness compila con GCC y las opciones
-std=c11 -Wall -Wextra -Werror.

Rol: Actúa como ingeniero de software especializado en compiladores,
analizadores sencillos e intérpretes.

Especificación: Implementa exactamente:
long ejecutar_programa(const char *fuente);

Respeta el contrato de api_sesion40.h:
typedef struct { char nombre[16]; long valor; } Variable;

El mini lenguaje contiene asignaciones y una sentencia return. Cada expresión
tiene como máximo un operador entre dos átomos y solo admite +, - y *.
Las asignaciones se ejecutan en orden; una asignación posterior puede usar
variables anteriores o actualizar una variable existente. Las variables no
asignadas valen cero. Al encontrar return, evalúa la expresión y termina.
Si no hay return, la fuente está vacía o fuente es NULL, devuelve cero.

Para la versión artesanal, conserva y utiliza los ayudantes que ya están
declarados en el notebook. No agregues main(), no cambies las firmas de la
API y no uses memoria dinámica.

Output: Devuelve la implementación completa y modular de ejecutar_programa(),
más una explicación breve de complejidad temporal, espacial y límites de
la representación de variables.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion40.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

#define MAX_VARIABLES 16

static const char *omitir_espacios(const char *p) {
    while (*p != '\0' && isspace((unsigned char)*p)) {
        ++p;
    }

    return p;
}

static int inicio_identificador(char c) {
    return isalpha((unsigned char)c) || c == '_';
}

static int parte_identificador(char c) {
    return isalnum((unsigned char)c) || c == '_';
}

static const char *obtener_identificador(
    const char *p, char destino[16]) {

    size_t i = 0;

    while (parte_identificador(*p)) {
        if (i < 15) {
            destino[i++] = *p;
        }

        ++p;
    }

    destino[i] = '\0';
    return p;
}

static long valor_variable(
    const Variable *vars, int cantidad, const char *nombre) {

    for (int i = 0; i < cantidad; ++i) {
        if (strcmp(vars[i].nombre, nombre) == 0) {
            return vars[i].valor;
        }
    }

    return 0;
}

static const char *obtener_atomo(
    const char *p,
    const Variable *vars,
    int cantidad,
    long *valor) {

    int signo = 1;

    p = omitir_espacios(p);

    if (*p == '+' || *p == '-') {
        if (*p == '-') {
            signo = -1;
        }

        p = omitir_espacios(p + 1);
    }

    if (*p >= '0' && *p <= '9') {
        long numero = 0;

        while (*p >= '0' && *p <= '9') {
            numero = numero * 10 + (*p - '0');
            ++p;
        }

        *valor = signo * numero;
        return p;
    }

    if (inicio_identificador(*p)) {
        char nombre[16];

        p = obtener_identificador(p, nombre);
        *valor = signo * valor_variable(vars, cantidad, nombre);

        return p;
    }

    *valor = 0;
    return p;
}

static long obtener_expresion(
    const char *p,
    const Variable *vars,
    int cantidad,
    const char **fin) {

    long izquierda = 0;
    long derecha = 0;
    char operador;

    p = obtener_atomo(p, vars, cantidad, &izquierda);
    p = omitir_espacios(p);

    operador = *p;

    if (operador == '+' ||
        operador == '-' ||
        operador == '*') {

        p = obtener_atomo(p + 1, vars, cantidad, &derecha);

        if (operador == '+') {
            izquierda += derecha;
        } else if (operador == '-') {
            izquierda -= derecha;
        } else {
            izquierda *= derecha;
        }
    }

    *fin = p;
    return izquierda;
}

static int es_return(const char *p) {
    return strncmp(p, "return", 6) == 0 &&
           (p[6] == '\0' || p[6] == ';' ||
            isspace((unsigned char)p[6]));
}

long ejecutar_programa(const char *fuente) {
    Variable variables[MAX_VARIABLES];
    int cantidad = 0;
    const char *cursor;

    if (fuente == NULL) {
        return 0;
    }

    cursor = fuente;

    while (1) {
        char nombre[16];
        const char *despues_nombre;
        const char *fin_expresion;
        long resultado;
        int indice = -1;

        cursor = omitir_espacios(cursor);

        while (*cursor == ';') {
            cursor = omitir_espacios(cursor + 1);
        }

        if (*cursor == '\0') {
            return 0;
        }

        /* Ejecutar return y terminar el programa. */
        if (es_return(cursor)) {
            return obtener_expresion(
                cursor + 6,
                variables,
                cantidad,
                &fin_expresion
            );
        }

        if (!inicio_identificador(*cursor)) {
            while (*cursor != '\0' && *cursor != ';') {
                ++cursor;
            }

            if (*cursor == ';') {
                ++cursor;
            }

            continue;
        }

        despues_nombre = obtener_identificador(cursor, nombre);
        despues_nombre = omitir_espacios(despues_nombre);

        if (*despues_nombre != '=') {
            cursor = despues_nombre;

            while (*cursor != '\0' && *cursor != ';') {
                ++cursor;
            }

            if (*cursor == ';') {
                ++cursor;
            }

            continue;
        }

        resultado = obtener_expresion(
            despues_nombre + 1,
            variables,
            cantidad,
            &fin_expresion
        );

        if (fin_expresion == despues_nombre + 1) {
            while (*fin_expresion != '\0' &&
                   *fin_expresion != ';') {
                ++fin_expresion;
            }
        }

        /* Buscar la variable para actualizarla. */
        for (int i = 0; i < cantidad; ++i) {
            if (strcmp(variables[i].nombre, nombre) == 0) {
                indice = i;
                break;
            }
        }

        if (indice >= 0) {
            variables[indice].valor = resultado;
        } else if (cantidad < MAX_VARIABLES) {
            (void)snprintf(
                variables[cantidad].nombre,
                sizeof variables[cantidad].nombre,
                "%s",
                nombre
            );

            variables[cantidad].valor = resultado;
            ++cantidad;
        }

        cursor = omitir_espacios(fin_expresion);

        if (*cursor == ';') {
            ++cursor;
        } else if (*cursor != '\0') {
            while (*cursor != '\0' && *cursor != ';') {
                ++cursor;
            }

            if (*cursor == ';') {
                ++cursor;
            }
        }
    }
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Seis programas representativos (la batería de 10 va en el proyecto)

### Salida del harness
```text
=== AUDITORIA SESION 40 - Compilador Modular Funcional Completo ===
Caso                               esperado:              obtenido:              resultado
[ 1] x = 5; return x + 3                esperado: 8            obtenido: 8            OK
[ 2] x = 2; y = x * 3; return y - 1     esperado: 5            obtenido: 5            OK
[ 3] a = 4; b = a * a; return b         esperado: 16           obtenido: 16           OK
[ 4] return 7                           esperado: 7            obtenido: 7            OK
[ 5] x = 0; return x                    esperado: 0            obtenido: 0            OK
[ 6] return z                           esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion40.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
El caso que no cubre el harness oficial es el de identificadores que superan los 15 caracteres permitidos por Variable.nombre[16]. La función obtener_identificador() de la IA guarda como máximo 15 caracteres, pero continúa avanzando por el resto del nombre. Esto provoca que dos identificadores diferentes que compartan los primeros 15 caracteres se conviertan en el mismo nombre dentro de la tabla. La implementación artesanal tiene el mismo límite porque su ayudante leer_nombre() también trunca el texto.
> 

---
**Firma digital:** Luis Enrique Noh Poot

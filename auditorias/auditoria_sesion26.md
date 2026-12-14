# Bitácora de Requerimientos y Auditoría IA — Sesión 26
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** TAC para Llamadas a Funciones  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Luis Enrique Noh Poot  
**Matrícula:** 24531400  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Instrucciones param, call y return  
Al implementar las funciones a mano, la parte más delicada fue controlar el orden de los argumentos y el número de líneas que se agregan al arreglo lineas. Cada argumento distinto de NULL debe producir una instrucción PARAM, primero a1 y después a2. Después se debe generar un solo CALL con el total real de parámetros.

También fue necesario respetar el límite de 64 caracteres por instrucción y comprobar que exista espacio suficiente (max - *n) antes de copiar las instrucciones. Para evitar dejar una llamada incompleta, primero construí las líneas en un arreglo temporal y después las copié al arreglo de salida. En las llamadas anidadas, el resultado de la función interna se conserva en un temporal y se utiliza como argumento de la llamada externa.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Convención de paso de argumentos TAC |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy trabajando en la sesión 26 de Lenguajes y Autómatas II. El entorno es C99
con GCC y las opciones -Wall -Wextra -Werror. Debo utilizar únicamente la API
proporcionada en api_sesion26.h.

Rol:
Actúa como un ingeniero de software especializado en compiladores y generación
de código intermedio de tres direcciones (TAC).

Especificación:
Implementa estas funciones con las firmas exactas:

int emitir_llamada(char lineas[][64], int max, int *n,
                   const char *funcion, const char *a1,
                   const char *a2, const char *resultado);

void emitir_return(char *dst, int cap, const char *valor);

Reglas:
1. Cada argumento distinto de NULL genera una instrucción PARAM.
2. Los parámetros deben emitirse en el orden a1 y después a2.
3. La instrucción CALL debe indicar la cantidad real de PARAM emitidos.
4. Si resultado no es NULL, generar: resultado = CALL funcion, cantidad.
5. Si resultado es NULL, generar: CALL funcion, cantidad.
6. Una llamada sin argumentos debe generar CALL funcion, 0.
7. Las llamadas anidadas deben conservar el temporal producido por la llamada
   interna para utilizarlo en la llamada externa.
8. emitir_return debe escribir RETURN valor cuando valor no sea NULL y RETURN
   cuando sea NULL.
9. No escribir fuera de los límites de lineas ni superar 63 caracteres útiles
   por instrucción más el terminador nulo.
10. No modificar n si no se pudo agregar la llamada completa.
11. Validar punteros y capacidades.
12. No incluir main(), porque el harness ya lo proporciona.

Output:
Entrega código C modular, comentarios breves y análisis de complejidad.
```

---

## 3. Código Devuelto por el Modelo
```c
/* ia_sesion26_c.c - Fase 2: El Cientifico
 *
 * Pega aqui el codigo que te devolvio la IA, con la MISMA firma
 * que declara api_sesion26.h. No puede traer main().
 */
#include "api_sesion26.h"
#include <stdio.h>
#include <string.h>

static int construir_parametro(char destino[64],
                               const char *argumento) {
    int longitud = snprintf(destino, 64, "PARAM %s", argumento);
    return longitud >= 0 && longitud < 64;
}

static int construir_call(char destino[64], const char *funcion,
                          int total, const char *resultado) {
    int longitud;

    if (resultado != NULL) {
        longitud = snprintf(destino, 64, "%s = CALL %s, %d",
                            resultado, funcion, total);
    } else {
        longitud = snprintf(destino, 64, "CALL %s, %d",
                            funcion, total);
    }

    return longitud >= 0 && longitud < 64;
}

int emitir_llamada(char lineas[][64], int max, int *n,
                   const char *funcion, const char *a1,
                   const char *a2, const char *resultado) {
    char bloque[3][64];
    const char *argumentos[2] = {a1, a2};
    int parametros = 0;
    int pendientes = 0;

    if (lineas == NULL || n == NULL || funcion == NULL ||
        max <= 0 || *n < 0 || *n > max) {
        return 0;
    }

    for (int i = 0; i < 2; ++i) {
        if (argumentos[i] == NULL) {
            continue;
        }

        if (!construir_parametro(bloque[pendientes], argumentos[i])) {
            return 0;
        }

        ++pendientes;
        ++parametros;
    }

    if (!construir_call(bloque[pendientes], funcion,
                        parametros, resultado)) {
        return 0;
    }
    ++pendientes;

    if (pendientes > max - *n) {
        return 0;
    }

    for (int i = 0; i < pendientes; ++i) {
        strcpy(lineas[*n + i], bloque[i]);
    }

    *n += pendientes;
    return pendientes;
}

void emitir_return(char *dst, int cap, const char *valor) {
    int escritos;

    if (dst == NULL || cap <= 0) {
        return;
    }

    escritos = (valor == NULL)
        ? snprintf(dst, (size_t)cap, "RETURN")
        : snprintf(dst, (size_t)cap, "RETURN %s", valor);

    if (escritos < 0 || escritos >= cap) {
        dst[0] = '\0';
    }
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Llamadas anidadas f(g(x))

### Salida del harness
```text
=== AUDITORIA SESION 26 - Llamadas, parametros y retorno ===
Caso                               esperado:              obtenido:              resultado
[ 1] PARAM x                            esperado: PARAM x      obtenido: PARAM x      OK
[ 2] PARAM y                            esperado: PARAM y      obtenido: PARAM y      OK
[ 3] CALL con dos argumentos
     esperado: _t0 = CALL f, 2
     obtenido: _t0 = CALL f, 2
     -> OK
[ 4] llamada anidada f(g(x))
     esperado: _t1 = CALL f, 1
     obtenido: _t1 = CALL f, 1
     -> OK
[ 5] CALL sin argumentos
     esperado: _t0 = CALL p, 0
     obtenido: _t0 = CALL p, 0
     -> OK
[ 6] RETURN con valor                   esperado: RETURN _t0   obtenido: RETURN _t0   OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion26.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
El harness oficial no comprueba explícitamente el caso de retorno sin valor (valor == NULL), aunque la especificación indica que debe producir únicamente RETURN. Tampoco prueba que a1 sea NULL mientras a2 contiene un argumento, ni que la llamada se rechace cuando el arreglo no tiene espacio suficiente.

Para cubrir esos huecos agregué cuatro pruebas complementarias. Ambas implementaciones produjeron RETURN correctamente, emitieron el argumento disponible, conservaron n cuando no había capacidad suficiente y evitaron dejar una instrucción truncada en el buffer. Los cuatro casos adicionales pasaron en ambas versiones. No fue necesario cambiar el código de la IA para superar esas pruebas.
> 

---
**Firma digital:** Luis Enrique Noh Poot

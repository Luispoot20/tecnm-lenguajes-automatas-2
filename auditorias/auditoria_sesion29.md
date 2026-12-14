# Bitácora de Requerimientos y Auditoría IA — Sesión 29
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Optimización: Dead Code Elimination  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Luis Enrique Nooh Poot 
**Matrícula:** 24531400  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Detección de código inalcanzable  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
Al implementar la función a mano, la parte más delicada fue controlar cuándo comienza y cuándo termina un bloque de código muerto. Después de encontrar una instrucción GOTO o RETURN, las instrucciones siguientes deben descartarse, pero una etiqueta debe conservarse porque marca un punto al que puede llegar otro salto. Al encontrar esa etiqueta, el flujo vuelve a considerarse alcanzable.

También fue necesario compactar el arreglo en el mismo espacio de memoria sin alterar el orden de las instrucciones que sobreviven. Para eso se usó un índice de lectura y otro de escritura. La función no reserva memoria dinámica y debe atender correctamente el caso de una lista vacía.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Análisis de flujo tras retornos y gotos |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy implementando en C99 una optimización de código intermedio (TAC)
para eliminar instrucciones inalcanzables. El archivo api_sesion29.h declara:
int eliminar_muerto(char lineas[][64], int n);

Rol:
Actúa como ingeniero de software especializado en compiladores y optimización.

Especificación:
Implementa eliminar_muerto() para compactar el arreglo recibido en el mismo
arreglo. Debe conservar las instrucciones en su orden original. Después de
una instrucción GOTO o RETURN, debe descartar las instrucciones siguientes
hasta encontrar una etiqueta, identificada porque termina en dos puntos (:).
La etiqueta también debe conservarse y, después de ella, el código vuelve
a considerarse alcanzable. Las instrucciones GOTO y RETURN no se eliminan.
Una lista vacía debe devolver 0. No cambies la firma ni agregues main().
Evita accesos fuera de los límites y no uses memoria dinámica.

Output:
Entrega únicamente código C modular compatible con GCC, sin bibliotecas
no estándar, e indica la complejidad temporal y espacial.
```

---

## 3. Código Devuelto por el Modelo
```c
/* ia_sesion29_c.c - Fase 2: El Cientifico
 *
 * Pega aqui el codigo que te devolvio la IA, con la MISMA firma
 * que declara api_sesion29.h. No puede traer main().
 */
#include "api_sesion29.h"
#include <string.h>

enum TipoInstruccion {
    INSTRUCCION_NORMAL,
    INSTRUCCION_ETIQUETA,
    INSTRUCCION_TERMINAL
};

static enum TipoInstruccion clasificar(const char *linea) {
    size_t longitud;

    if (linea == NULL) {
        return INSTRUCCION_NORMAL;
    }

    longitud = strlen(linea);

    if (longitud > 0 && linea[longitud - 1] == ':') {
        return INSTRUCCION_ETIQUETA;
    }

    if ((longitud >= 4 &&
         memcmp(linea, "GOTO", 4) == 0 &&
         (longitud == 4 || linea[4] == ' ' || linea[4] == '\t')) ||
        (longitud >= 6 &&
         memcmp(linea, "RETURN", 6) == 0 &&
         (longitud == 6 || linea[6] == ' ' || linea[6] == '\t'))) {
        return INSTRUCCION_TERMINAL;
    }

    return INSTRUCCION_NORMAL;
}

int eliminar_muerto(char lineas[][64], int n) {
    int i;
    int salida = 0;
    int descartar = 0;

    if (lineas == NULL || n <= 0) {
        return 0;
    }

    for (i = 0; i < n; ++i) {
        enum TipoInstruccion tipo = clasificar(lineas[i]);

        if (tipo == INSTRUCCION_ETIQUETA) {
            if (salida != i) {
                memmove(lineas[salida], lineas[i], 64);
            }

            ++salida;
            descartar = 0;
        } else if (!descartar) {
            if (salida != i) {
                memmove(lineas[salida], lineas[i], 64);
            }

            ++salida;

            if (tipo == INSTRUCCION_TERMINAL) {
                descartar = 1;
            }
        }
    }

    return salida;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Eliminación de bloques inalcanzables

### Salida del harness
```text
=== AUDITORIA SESION 29 - Eliminacion de codigo inalcanzable ===
Caso                               esperado:              obtenido:              resultado
[ 1] tras GOTO: nuevo tamano            esperado: 4            obtenido: 4            OK
[ 2] tras GOTO: etiqueta viva           esperado: L1:          obtenido: L1:          OK
[ 3] tras RETURN: nuevo tamano          esperado: 4            obtenido: 4            OK
[ 4] tras RETURN: etiqueta viva         esperado: L5:          obtenido: L5:          OK
[ 5] sin codigo muerto                  esperado: 3            obtenido: 3            OK
[ 6] lista vacia                        esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion29.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
La eliminación de código muerto requiere distinguir correctamente las instrucciones terminales de las etiquetas que reanudan el flujo. El harness oficial comprueba los casos principales, pero las pruebas adicionales permitieron descubrir un problema de espacios en la versión inicial de IA. Al normalizar el texto solo durante la clasificación, se corrigió el problema sin cambiar las instrucciones guardadas.
> 

---
**Firma digital:** Luis Enrique Noh Poot

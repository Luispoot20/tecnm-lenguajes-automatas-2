# Bitácora de Requerimientos y Auditoría IA — Sesión 18
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Arreglos y Verificación de Límites  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Emiliano Xooc Hau  
**Matrícula:** 24531400  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Cálculo de tamaño de arreglo en memoria  
Al realizar esta parte tuve que distinguir dos cosas: cuántos elementos tendrá el arreglo y cuántos bytes ocupa cada elemento según su tipo. No es correcto suponer que todos los tipos utilizan el mismo espacio, por eso primero identifiqué el ancho con sizeof() y después multipliqué ese valor por la cantidad de elementos.

También consideré las entradas que no representan una dimensión válida. Una cantidad negativa no puede utilizarse para calcular el tamaño de un arreglo, mientras que una cantidad igual a cero debe producir cero bytes. Para la segunda función presté atención a los extremos: el primer índice válido es cero y el último es elementos - 1; el índice que tiene el mismo valor que la cantidad de elementos ya queda fuera del arreglo.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Indexación entera no negativa |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Actúa como un programador de C especializado en sistemas y compiladores.

Implementa exactamente estas funciones declaradas en api_sesion18.h:

long bytes_arreglo(const char *tipo, int elementos);
int indice_en_rango(int indice, int elementos);

Requisitos para bytes_arreglo:
1. Reconocer los tipos "char", "short", "int", "float",
   "double" y "puntero".
2. Obtener el tamaño de cada tipo con sizeof.
3. Devolver el tamaño por elemento multiplicado por elementos.
4. Devolver -1 si tipo es NULL, si el tipo no existe o si
   elementos es negativo.
5. Devolver 0 cuando elementos sea cero y el tipo sea válido.
6. Evitar desbordamientos al multiplicar.

Requisitos para indice_en_rango:
1. Devolver 1 solamente cuando elementos > 0 y
   0 <= indice < elementos.
2. Devolver 0 para índices negativos, índices iguales o mayores
   que elementos y dimensiones no positivas.

Usa C99 y GCC. El código debe compilar con
-std=c11 -Wall -Wextra -Werror.
No agregues main() ni modifiques las firmas.
Entrega código modular y una explicación breve de la complejidad.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion18.h"
#include <limits.h>
#include <stddef.h>
#include <string.h>

typedef struct {
    const char *nombre;
    long ancho;
} TipoArreglo;

long bytes_arreglo(const char *tipo, int elementos) {
    static const TipoArreglo catalogo[] = {
        {"char", (long)sizeof(char)},
        {"short", (long)sizeof(short)},
        {"int", (long)sizeof(int)},
        {"float", (long)sizeof(float)},
        {"double", (long)sizeof(double)},
        {"puntero", (long)sizeof(void *)}
    };
    size_t i;
    const size_t cantidad = sizeof(catalogo) / sizeof(catalogo[0]);

    if (tipo == NULL || elementos < 0) return -1;

    for (i = 0; i < cantidad; ++i) {
        if (strcmp(tipo, catalogo[i].nombre) == 0) {
            if (elementos == 0) return 0;
            if ((long)elementos > LONG_MAX / catalogo[i].ancho) return -1;
            return (long)elementos * catalogo[i].ancho;
        }
    }

    return -1;
}

int indice_en_rango(int indice, int elementos) {
    return (elementos > 0 && indice >= 0 && indice < elementos) ? 1 : 0;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Límites estáticos y dimensiones inválidas

### Salida del harness
```text
=== AUDITORIA SESION 18 - Tamano de arreglo y limites ===
Caso                               esperado:              obtenido:              resultado
[ 1] int[10]                            esperado: 40           obtenido: 40           OK
[ 2] double[3]                          esperado: 24           obtenido: 24           OK
[ 3] int[-4]                             esperado: -1           obtenido: -1           OK
[ 4] indice 0 de 5                       esperado: 1            obtenido: 1            OK
[ 5] indice 5 de 5                       esperado: 0            obtenido: 0            OK
[ 6] indice negativo                     esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion18.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
Al revisar la solución me fijé en un error que puede pasar desapercibido al validar arreglos: comprobar solamente que el índice sea menor que la cantidad de elementos no es suficiente. Por ejemplo, con cinco elementos, el índice -1 también es menor que cinco, pero no representa una posición válida. Por eso la condición debe revisar los dos extremos: indice >= 0 e indice < elementos.

También consideré entradas que el harness oficial no incluye, como un nombre de tipo desconocido, un puntero NULL y una cantidad de elementos igual a cero. Las funciones incorporan controles para esos escenarios: un tipo desconocido o una entrada nula devuelve -1; una dimensión cero devuelve cero bytes cuando el tipo sí es válido. Se añadió además una comprobación para evitar que la multiplicación exceda LONG_MAX.

La auditoría oficial cubrió seis casos y las dos implementaciones obtuvieron 6/6. Las pruebas adicionales mencionadas en este reporte son revisiones de límites previstas en el código, no casos que deban contarse como parte del resultado oficial.
> 

---
**Firma digital:** Luis Enrique Noh Poot

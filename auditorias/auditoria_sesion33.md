# Bitácora de Requerimientos y Auditoría IA — Sesión 33
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Derramamiento a Memoria (Spilling)  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Luis Enrique Noh Poot  
**Matrícula:** 24531400  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Manejo de pila ante agotamiento de registros  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
Al realizar la implementación manual, la parte más importante fue distinguir entre la cantidad de valores vivos y la cantidad de registros disponibles. Si los valores vivos no superan los registros, no se necesita reservar ninguna ranura adicional. Cuando los superan, la diferencia indica cuántos valores deben derramarse a memoria.

En la selección de la víctima tuve que recorrer el arreglo de próximos usos y conservar el índice que tuviera el valor más lejano. También fue importante mantener el primer índice cuando existía un empate, porque el contrato indica que debe ganar el índice menor. Para evitar accesos inválidos, se comprueba si el puntero es NULL y si el tamaño del arreglo es menor o igual a cero.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Instrucciones push/pop hacia stack frame |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Estoy trabajando en la sesión 33 de Lenguajes y Autómatas II. El código debe
ser compatible con C99 y compilar con GCC usando -Wall -Wextra -Werror.
Debes respetar exactamente las funciones declaradas en api_sesion33.h.

Rol:
Actúa como ingeniero de software especializado en compiladores y asignación
de registros.

Especificación:
Implementa:
1. int ranuras_derrame(int vivas, int registros);
   - Devuelve 0 si los valores vivos caben en los registros.
   - Si no caben, devuelve la diferencia entre valores vivos y registros.
   - Maneja entradas inválidas sin provocar errores.

2. int victima_desalojo(const int *proximos, int n);
   - Devuelve el índice cuyo próximo uso sea el más lejano.
   - Si existe empate, devuelve el índice menor.
   - Si el arreglo es NULL o n <= 0, devuelve -1.

Output:
Entrega únicamente código C modular, sin main(), que incluya api_sesion33.h.
Evita accesos fuera de límites y asignaciones dinámicas innecesarias.
Explica brevemente la complejidad temporal y espacial de las funciones.
```

---

## 3. Código Devuelto por el Modelo
```c
/* ia_sesion33_c.c - Fase 2: El Cientifico
 *
 * Pega aqui el codigo que te devolvio la IA, con la MISMA firma
 * que declara api_sesion33.h. No puede traer main().
 */
#include "api_sesion33.h"
#include <stddef.h>

static int cantidad_que_no_cabe(int valores_vivos,
                                int registros_disponibles) {
    if (valores_vivos <= 0 || registros_disponibles < 0) {
        return 0;
    }

    return (valores_vivos > registros_disponibles)
        ? valores_vivos - registros_disponibles
        : 0;
}

int ranuras_derrame(int vivas, int registros) {
    return cantidad_que_no_cabe(vivas, registros);
}

int victima_desalojo(const int *proximos, int n) {
    int mejor_indice = -1;
    int uso_mas_lejano = 0;

    if (proximos == NULL || n <= 0) {
        return -1;
    }

    for (int i = 0; i < n; ++i) {
        if (mejor_indice == -1 ||
            proximos[i] > uso_mas_lejano ||
            (proximos[i] == uso_mas_lejano &&
             i < mejor_indice)) {

            uso_mas_lejano = proximos[i];
            mejor_indice = i;
        }
    }

    return mejor_indice;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Estrés con más de 10 variables activas

### Salida del harness
```text
=== AUDITORIA SESION 33 - Manejo de pila ante agotamiento de registros ===
Caso                               esperado:              obtenido:              resultado
[ 1] ranuras_derrame(12, 8)             esperado: 4            obtenido: 4            OK
[ 2] ranuras_derrame(10, 8)             esperado: 2            obtenido: 2            OK
[ 3] ranuras_derrame(3, 8)              esperado: 0            obtenido: 0            OK
[ 4] victima_desalojo({1,9,4}, 3)       esperado: 1            obtenido: 1            OK
[ 5] victima_desalojo({2,2,2}, 3)       esperado: 0            obtenido: 0            OK
[ 6] victima_desalojo(NULL, 0)          esperado: -1           obtenido: -1           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion33.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
La implementación de IA resuelve correctamente el empate porque recorre el arreglo desde el índice cero y solo sustituye la víctima cuando encuentra un próximo uso estrictamente mayor. Sin embargo, la condición adicional i < mejor_indice dentro del empate es redundante: al recorrer los índices en orden ascendente, un índice posterior nunca será menor que el índice ya seleccionado. No provoca un resultado incorrecto, pero se puede simplificar eliminando esa comparación.

También revisé arreglos con valores negativos y un arreglo de doce elementos para comprobar que la selección no dependa de que los próximos usos sean positivos ni de que el arreglo sea pequeño. Ambas versiones eligieron la víctima esperada.
> 

---
**Firma digital:** Luis Enrique Noh Poot

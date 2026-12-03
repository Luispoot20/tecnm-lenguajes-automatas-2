# Bitácora de Requerimientos y Auditoría IA — Sesión 19
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Estructuras (struct) y Miembros  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Luis Enrique Noh Poot  
**Matrícula:** 24531400  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Offsets de miembros en estructuras  
Al hacer el cálculo manual entendí que los campos de una estructura no siempre quedan uno después de otro. El compilador puede dejar espacios entre ellos para que cada dato comience en una dirección adecuada para su tipo. A esos espacios se les conoce como padding.

La parte que más atención requirió fue distinguir el tamaño de un tipo de su alineación. sizeof indica cuántos bytes ocupa el dato, mientras que _Alignof permite conocer el requisito de alineación que utiliza el compilador. Si se confunden ambos valores, el offset calculado puede no coincidir con la disposición real de la estructura.

Para resolverlo recorrí los campos en el orden recibido. Antes de asignar una posición, ajusté el cursor al siguiente múltiplo de la alineación del campo. Después sumé su tamaño. Para calcular el tamaño total repetí el proceso y, al final, apliqué el padding necesario para que la estructura completa quedara alineada.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Alineación de memoria por palabras |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Actúa como un ingeniero de software especializado en C y en
la representación de datos de un compilador.

Implementa las siguientes funciones respetando exactamente
las declaraciones de api_sesion19.h:

int offset_campo(const Campo *campos, int total, const char *nombre);
int tamano_struct(const Campo *campos, int total);

a) Cada Campo contiene un nombre y un tipo.
b) Los tipos admitidos son char, short, int, float y double.
c) Para cada campo, calcula el inicio alineando el cursor
   con el requisito de alineación del tipo.
d) Usa sizeof para obtener el tamaño y _Alignof para obtener
   la alineación correspondiente.
e) offset_campo devuelve el offset del miembro solicitado.
f) Si el miembro no existe, la lista es NULL, el nombre es NULL,
   total es negativo o aparece un tipo no reconocido, devuelve -1.
g) tamano_struct suma los campos considerando el padding entre
   ellos y aplica padding final hasta la alineación máxima.
h) Una estructura con cero campos devuelve 0 cuando la lista
   proporcionada no es NULL.
i) Evita desbordamientos al realizar las sumas y ajustes.
j) No uses memoria dinámica ni agregues main().

Entrega código modular compatible con GCC y explica la
complejidad de las funciones.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion19.h"
#include <limits.h>
#include <stddef.h>
#include <string.h>

typedef struct {
    const char *nombre;
    int tamano;
    int alineacion;
} TipoLayout;

static const TipoLayout TIPOS[] = {
    {"char",   (int)sizeof(char),   (int)_Alignof(char)},
    {"short",  (int)sizeof(short),  (int)_Alignof(short)},
    {"int",    (int)sizeof(int),    (int)_Alignof(int)},
    {"float",  (int)sizeof(float),  (int)_Alignof(float)},
    {"double", (int)sizeof(double), (int)_Alignof(double)}
};

static int buscar_layout(const char *tipo, int *tamano, int *alineacion) {
    size_t cantidad = sizeof(TIPOS) / sizeof(TIPOS[0]);

    if (tipo == NULL || tamano == NULL || alineacion == NULL) return 0;

    for (size_t i = 0; i < cantidad; ++i) {
        if (strcmp(tipo, TIPOS[i].nombre) == 0) {
            *tamano = TIPOS[i].tamano;
            *alineacion = TIPOS[i].alineacion;
            return 1;
        }
    }

    return 0;
}

static int siguiente_offset(int cursor, int alineacion, int *offset) {
    int resto;
    int ajuste;

    if (offset == NULL || cursor < 0 || alineacion <= 0) return 0;

    resto = cursor % alineacion;
    ajuste = (resto == 0) ? 0 : alineacion - resto;

    if (cursor > INT_MAX - ajuste) return 0;

    *offset = cursor + ajuste;
    return 1;
}

int offset_campo(const Campo *campos, int total, const char *nombre) {
    int cursor = 0;

    if (campos == NULL || nombre == NULL || total < 0) return -1;

    for (int i = 0; i < total; ++i) {
        int tamano, alineacion, offset;

        if (campos[i].nombre == NULL ||
            !buscar_layout(campos[i].tipo, &tamano, &alineacion) ||
            !siguiente_offset(cursor, alineacion, &offset)) {
            return -1;
        }

        if (strcmp(nombre, campos[i].nombre) == 0) return offset;

        if (offset > INT_MAX - tamano) return -1;
        cursor = offset + tamano;
    }

    return -1;
}

int tamano_struct(const Campo *campos, int total) {
    int cursor = 0;
    int alineacion_struct = 1;

    if (campos == NULL || total < 0) return -1;
    if (total == 0) return 0;

    for (int i = 0; i < total; ++i) {
        int tamano, alineacion, offset;

        if (campos[i].nombre == NULL ||
            !buscar_layout(campos[i].tipo, &tamano, &alineacion) ||
            !siguiente_offset(cursor, alineacion, &offset)) {
            return -1;
        }

        if (offset > INT_MAX - tamano) return -1;
        cursor = offset + tamano;

        if (alineacion > alineacion_struct) {
            alineacion_struct = alineacion;
        }
    }

    {
        int tamano_final;
        if (!siguiente_offset(cursor, alineacion_struct, &tamano_final)) return -1;
        return tamano_final;
    }
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Acceso a miembros inexistentes

### Salida del harness
```text
=== AUDITORIA SESION 19 - Offsets de miembros y tamano de struct ===
Caso                               esperado:              obtenido:              resultado
[ 1] struct char e int: b               esperado: 4            obtenido: 4            OK
[ 2] struct de tres campos: c           esperado: 8            obtenido: 8            OK
[ 3] tamano total con padding           esperado: 12           obtenido: 12           OK
[ 4] double seguido de char             esperado: 16           obtenido: 16           OK
[ 5] miembro inexistente                esperado: -1           obtenido: -1           OK
[ 6] struct sin campos                  esperado: 0            obtenido: 0            OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion19.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
Al revisar el cálculo, el punto que podía provocar un resultado equivocado era tratar el tamaño de un tipo como si fuera siempre su alineación. Son propiedades relacionadas, pero no significan lo mismo. Para evitar esa confusión, las dos versiones consultan sizeof y _Alignof por separado.

También consideré el caso de recibir un tipo que no esté en la lista admitida. Si el programa no lo detecta, podría calcular un offset con información incompleta. Por eso las funciones auxiliares devuelven un indicador de error cuando encuentran un tipo desconocido o un nombre de campo nulo, y las funciones principales responden con -1.

El harness comprueba seis situaciones concretas, pero no incluye directamente una lista con un tipo desconocido ni todos los argumentos nulos. Esos casos quedan controlados por las validaciones del código, aunque no deben confundirse con pruebas ejecutadas por el harness oficial.

La ejecución con GCC produjo seis resultados correctos para cada implementación. No hubo advertencias con las opciones -std=c11 -Wall -Wextra -Werror.
> 

---
**Firma digital:** Luis Enrique Noh Poot

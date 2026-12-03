# Bitácora de Requerimientos y Auditoría IA — Sesión 20
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Hito 2: Analizador Semántico y Scopes  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Luis Enrique Noh Poot  
**Matrícula:** 24531400  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Integración de Tabla de Símbolos y AST  
Al construir esta parte me concentré en cómo un identificador puede estar declarado en distintos bloques de un mismo programa. El problema principal fue recorrer los ámbitos sin perder la relación entre el bloque actual y sus padres. La búsqueda debía comenzar en el ámbito más cercano, porque una variable local puede ocultar otra que tenga el mismo nombre en un ámbito externo.

Para resolverlo recorrí la cadena usando el puntero padre y un contador de nivel. El nivel cero representa el ámbito actual; cada vez que subo al padre aumento el contador. Para contar los símbolos visibles tuve que agregar otra revisión: un nombre que ya aparece en un nivel más interno no debe contarse otra vez cuando aparece en un ámbito externo.

También tomé en cuenta que cada ámbito tiene un arreglo limitado por AMBITO_MAX. Antes de recorrer sus posiciones, limité el valor de total al espacio disponible. Así evito acceder a posiciones fuera del arreglo cuando los datos del ámbito llegan con un contador mayor al máximo permitido.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Contrato de Validación Semántica Integral |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Actúa como un ingeniero de software especializado en C y
análisis semántico de compiladores.

Implementa las funciones declaradas en api_sesion20.h:

int profundidad_de(const Ambito *actual, const char *nombre);
int contar_visibles(const Ambito *actual);

La estructura Ambito contiene:
- un arreglo simbolos[AMBITO_MAX],
- un contador total,
- un puntero padre que enlaza con el ámbito exterior.

Requisitos para profundidad_de:
1. Comenzar la búsqueda en el ámbito actual.
2. Devolver 0 si el nombre está en el ámbito actual.
3. Aumentar el nivel al avanzar hacia cada padre.
4. Devolver el nivel del primer ámbito donde aparezca el nombre.
5. Devolver -1 si el nombre no existe.
6. Devolver -2 si actual o nombre es NULL.

Requisitos para contar_visibles:
1. Contar los nombres visibles desde el ámbito actual y sus padres.
2. Contar cada nombre una sola vez.
3. Aplicar shadowing: si el mismo nombre aparece en un ámbito
   interno y en uno externo, prevalece el interno.
4. Ignorar posiciones cuyo símbolo sea NULL.
5. Devolver -2 cuando actual sea NULL.

Seguridad:
- No recorrer más de AMBITO_MAX posiciones por ámbito.
- No modificar la estructura recibida.
- No reservar memoria dinámica.
- Respetar exactamente las firmas y no incluir main().
- Compilar con GCC usando -std=c11 -Wall -Wextra -Werror.

Entrega el código C modular y explica su complejidad.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion20.h"
#include <string.h>

static int cantidad(const Ambito *ambito) {
    if (ambito == NULL || ambito->total <= 0) {
        return 0;
    }
    return ambito->total < AMBITO_MAX ? ambito->total : AMBITO_MAX;
}

int profundidad_de(const Ambito *actual, const char *nombre) {
    const Ambito *nivel;
    int profundidad = 0;

    if (actual == NULL || nombre == NULL) {
        return -2;
    }

    for (nivel = actual; nivel != NULL; nivel = nivel->padre) {
        int i;
        for (i = 0; i < cantidad(nivel); ++i) {
            const char *simbolo = nivel->simbolos[i];
            if (simbolo != NULL && strcmp(simbolo, nombre) == 0) {
                return profundidad;
            }
        }
        ++profundidad;
    }

    return -1;
}

static int aparece_en_ambitos_internos(const Ambito *actual,
                                       const Ambito *limite,
                                       const char *nombre) {
    const Ambito *p;

    for (p = actual; p != NULL && p != limite; p = p->padre) {
        int i;
        for (i = 0; i < cantidad(p); ++i) {
            if (p->simbolos[i] != NULL &&
                strcmp(p->simbolos[i], nombre) == 0) {
                return 1;
            }
        }
    }

    return 0;
}

int contar_visibles(const Ambito *actual) {
    const Ambito *p;
    int total = 0;

    if (actual == NULL) {
        return -2;
    }

    for (p = actual; p != NULL; p = p->padre) {
        int i;
        for (i = 0; i < cantidad(p); ++i) {
            const char *nombre = p->simbolos[i];
            int duplicado;
            int j;

            if (nombre == NULL) {
                continue;
            }

            duplicado = aparece_en_ambitos_internos(actual, p, nombre);

            /* Resolver también duplicados previos en el mismo ámbito. */
            for (j = 0; j < i && !duplicado; ++j) {
                if (p->simbolos[j] != NULL &&
                    strcmp(p->simbolos[j], nombre) == 0) {
                    duplicado = 1;
                }
            }

            if (!duplicado) {
                ++total;
            }
        }
    }

    return total;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Casos complejos de shadowing y ámbito

### Salida del harness
```text
=== AUDITORIA SESION 20 - Resolucion de nombres y visibilidad ===
Caso                               esperado:              obtenido:              resultado
[ 1] nombre en el ambito actual         esperado: 0            obtenido: 0            OK
[ 2] nombre dos niveles arriba          esperado: 2            obtenido: 2            OK
[ 3] shadowing gana el interno          esperado: 0            obtenido: 0            OK
[ 4] nombre no visible                  esperado: -1           obtenido: -1           OK
[ 5] visibles sin repetir               esperado: 3            obtenido: 3            OK
[ 6] ambito NULL                        esperado: -2           obtenido: -2           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion20.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
Al revisar las soluciones me fijé en que el valor total controla cuántas posiciones del arreglo simbolos se recorren. Si ese contador fuera mayor que AMBITO_MAX, un recorrido directo podría leer fuera de los límites del arreglo. Las dos implementaciones limitan la cantidad de posiciones al máximo definido en la interfaz; así evitan ese acceso indebido.

También observé que las seis pruebas oficiales no incluyen una cadena de ámbitos circular. Las funciones siguen el puntero padre hasta encontrar NULL, por lo que presuponen que los ámbitos forman una jerarquía válida, sin ciclos. El laboratorio no pide validar esa estructura ni el harness construye un ciclo; por eso lo documento como una condición del diseño y no afirmo que ese caso esté probado.

La diferencia principal entre las soluciones está en la organización del conteo: la artesanal realiza las comprobaciones dentro de contar_visibles(), mientras que la de IA concentra la búsqueda de nombres ocultos en una función auxiliar. En las seis situaciones del harness, ambas produjeron los mismos resultados.
> 

---
**Firma digital:** Luis Enrique Noh Poot

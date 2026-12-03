# Bitácora de Requerimientos y Auditoría IA — Sesión 16
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Firmas de Función y Parámetros  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Luis Enrique Noh Poot  
**Matrícula:** 24531400  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Registro de prototipos y aridad  
Al realizar esta parte tuve que resolver cómo buscar una función dentro de un catálogo y verificar que la llamada utilizara la cantidad correcta de argumentos. La dificultad principal fue distinguir tres resultados diferentes: cuando la función existe y la cantidad de argumentos coincide, cuando existe pero la aridad es distinta y cuando el nombre no está registrado.

También consideré las entradas que no deben procesarse, como un catálogo nulo, un nombre nulo o una cantidad de argumentos negativa. Para evitar confundir los casos, primero validé los datos de entrada y después recorrí el catálogo comparando los nombres exactamente con strcmp().

La implementación artesanal recorre el arreglo con un índice i. Cuando encuentra el nombre solicitado, compara la aridad y devuelve inmediatamente el resultado correspondiente. Si termina el recorrido sin encontrarlo, devuelve -1.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Coincidencia estricta de parámetros |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Actúa como un ingeniero de software especializado en C y en
el desarrollo de compiladores.

Implementa la función siguiente respetando exactamente la firma
de api_sesion16.h:

int verificar_llamada(const Funcion *catalogo, int total,
                      const char *nombre, int nargs);

La estructura Funcion contiene:
- nombre: nombre de la función registrada.
- aridad: cantidad de parámetros formales.

Requisitos:
1. Buscar el nombre de forma exacta dentro de las primeras
   `total` entradas del catálogo.
2. Devolver 1 si encuentra el nombre y la aridad coincide
   exactamente con nargs.
3. Devolver 0 si el nombre existe, pero la aridad es diferente.
4. Devolver -1 si el nombre no está registrado.
5. Devolver -1 si catalogo o nombre son NULL.
6. Devolver -1 si nargs o total son negativos.
7. Una función registrada con aridad cero solo acepta una
   llamada con cero argumentos.
8. No modificar el catálogo ni reservar memoria dinámica.
9. No cambiar la firma, no agregar main() y utilizar únicamente
   C estándar.
10. El código debe compilar con GCC usando
    -std=c11 -Wall -Wextra -Werror.

Entrega solamente la implementación modular y una explicación
breve de su complejidad temporal y espacial.
```

---

## 3. Código Devuelto por el Modelo
```c
/* ia_sesion16_c.c - Fase 2: El Cientifico
 *
 * Pega aqui el codigo que te devolvio la IA, con la MISMA firma
 * que declara api_sesion16.h. No puede traer main().
 */
#include "api_sesion16.h"
#include <string.h>

int verificar_llamada(const Funcion *catalogo, int total,
                      const char *nombre, int nargs) {

    const Funcion *actual = catalogo;
    int restantes = total;

    /* Validar los datos de entrada */
    if (catalogo == NULL || nombre == NULL ||
        nargs < 0 || total < 0) {
        return -1;
    }

    /* Buscar la función registrada */
    while (restantes > 0) {

        if (actual->nombre != NULL &&
            strcmp(actual->nombre, nombre) == 0) {

            /* Verificar la aridad */
            return (actual->aridad == nargs) ? 1 : 0;
        }

        actual++;
        restantes--;
    }

    /* No se encontró el nombre */
    return -1;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Llamadas con número incorrecto de args

### Salida del harness
```text
=== AUDITORIA SESION 16 - Registro de prototipos y aridad ===
Caso                               esperado:              obtenido:              resultado
[ 1] suma con 3 argumentos              esperado: 1            obtenido: 1            OK
[ 2] suma con 2 argumentos              esperado: 0            obtenido: 0            OK
[ 3] suma con 4 argumentos              esperado: 0            obtenido: 0            OK
[ 4] funcion no registrada              esperado: -1           obtenido: -1           OK
[ 5] main sin argumentos                esperado: 1            obtenido: 1            OK
[ 6] nombre NULL                        esperado: -1           obtenido: -1           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion16.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
Al revisar la solución de IA, observé que el recorrido termina cuando se encuentra la primera coincidencia del nombre. Esto es correcto para el catálogo utilizado en la práctica, que registra una firma por nombre. Sin embargo, el harness no incluye un caso con nombres duplicados y aridades diferentes. En un catálogo mal formado de ese tipo, el resultado dependería de cuál de las entradas aparezca primero.

No cambié la búsqueda porque el contrato de esta sesión pide buscar el nombre exacto en el catálogo y no define una regla para resolver nombres duplicados ni solicita validar la unicidad del registro. Como comprobación adicional, identifiqué que el caso de total == 0 también terminaría devolviendo -1, ya que el ciclo no se ejecuta y no se encuentra ninguna función. Ese caso no forma parte de los seis tests oficiales.

La principal conclusión de la revisión es que el resultado de la llamada depende de dos verificaciones separadas: primero encontrar el identificador de la función y después comparar su aridad. Mantener esas situaciones diferenciadas evita reportar como simple error de argumentos una función que ni siquiera está registrada.
> 

---
**Firma digital:** Luis Enrique Noh Poot

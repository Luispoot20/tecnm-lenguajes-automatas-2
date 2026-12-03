# Bitácora de Requerimientos y Auditoría IA — Sesión 17
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Comprobación Semántica de Retornos  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Luis Enrique Noh Poot  
**Matrícula:** 24531400  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Validación de tipo de sentencia return  
Al elaborar la función manualmente, tuve que separar dos revisiones que al principio parecía que podían hacerse juntas: primero comprobar si el tipo de la expresión que se devuelve es compatible con el tipo declarado por la función y después revisar si todas las rutas de ejecución tienen un retorno.

La dificultad fue mantener el orden de los diagnósticos. Por ejemplo, si una función promete devolver int pero la expresión es double, el problema principal es el tipo incompatible. No conviene informar primero que falta un retorno en otra ruta, porque se estaría ocultando el error de tipo.

También tuve que considerar las entradas inválidas: los punteros pueden llegar como NULL, el total de rutas no puede ser cero y el número de rutas con return no debe ser mayor que el total. Para resolverlo utilicé una función auxiliar que compara los tipos y después validé las rutas.
Código artesanal — artesano_sesion17_c.c
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Rutas de ejecución con retorno garantizado |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Actúa como un ingeniero de software especializado en C
 y análisis semántico de compiladores.

Implementa exactamente esta función:

int diagnosticar_retorno(const char *tipo_funcion,
                         const char *tipo_expresion,
                         int rutas_totales,
                         int rutas_con_return);

Reglas:
1. Si alguno de los punteros de tipo es NULL, devuelve -1.
2. Si rutas_totales es cero o negativo, devuelve -1.
3. Si rutas_con_return es negativo o mayor que rutas_totales,
   devuelve -1.
4. La conversión se acepta únicamente cuando el tipo destino
   es igual o más ancho que el tipo origen.
5. Los tipos numéricos, de menor a mayor, son:
   char, int, float y double.
6. Una función void solo admite una expresión de retorno void;
   devolver un valor en una función void es incompatible.
7. Si el tipo es incompatible, devuelve 1.
8. Después de validar el tipo, si una función no-void tiene
   menos rutas con return que rutas totales, devuelve 2.
9. Si no existe ningún problema, devuelve 0.
10. El diagnóstico de tipo debe tener prioridad sobre el de
    rutas incompletas.
11. No uses memoria dinámica ni incluyas main().
12. Incluye api_sesion17.h y conserva la firma exacta.
13. El código debe compilar con GCC usando:
    -std=c11 -Wall -Wextra -Werror.

Entrega código modular y explica brevemente su complejidad.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion17.h"
#include <string.h>

static int rango_tipo(const char *tipo) {
    if (strcmp(tipo, "char") == 0) {
        return 1;
    }

    if (strcmp(tipo, "int") == 0) {
        return 2;
    }

    if (strcmp(tipo, "float") == 0) {
        return 3;
    }

    if (strcmp(tipo, "double") == 0) {
        return 4;
    }

    return 0;
}

static int tipos_compatibles(const char *destino,
                             const char *origen) {
    int rango_destino;
    int rango_origen;

    if (strcmp(destino, "void") == 0 ||
        strcmp(origen, "void") == 0) {
        return strcmp(destino, "void") == 0 &&
               strcmp(origen, "void") == 0;
    }

    rango_destino = rango_tipo(destino);
    rango_origen = rango_tipo(origen);

    if (rango_destino == 0 || rango_origen == 0) {
        return 0;
    }

    return rango_origen <= rango_destino;
}

int diagnosticar_retorno(const char *tipo_funcion,
                         const char *tipo_expresion,
                         int rutas_totales,
                         int rutas_con_return) {
    if (tipo_funcion == NULL || tipo_expresion == NULL ||
        rutas_totales <= 0 || rutas_con_return < 0 ||
        rutas_con_return > rutas_totales) {
        return -1;
    }

    /* Primero se valida el tipo; después, las rutas. */
    if (!tipos_compatibles(tipo_funcion, tipo_expresion)) {
        return 1;
    }

    if (strcmp(tipo_funcion, "void") != 0 &&
        rutas_con_return < rutas_totales) {
        return 2;
    }

    return 0;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Funciones sin retorno o retornos mixtos

### Salida del harness
```text
=== AUDITORIA SESION 17 - Validacion de retornos y rutas ===
Caso                               esperado:              obtenido:              resultado
[ 1] int con int y dos rutas            esperado: 0            obtenido: 0            OK
[ 2] void devuelve valor                esperado: 1            obtenido: 1            OK
[ 3] ruta sin retorno                   esperado: 2            obtenido: 2            OK
[ 4] double acepta int                  esperado: 0            obtenido: 0            OK
[ 5] int no acepta double               esperado: 1            obtenido: 1            OK
[ 6] cero rutas de ejecucion            esperado: -1           obtenido: -1           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion17.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
Al revisar la solución generada por IA me fijé en que no bastaba con contar cuántas rutas tienen return; también era necesario establecer qué diagnóstico debía prevalecer cuando se presentan dos problemas al mismo tiempo.

Por ejemplo, una función declarada como int puede tener una expresión de retorno double y, además, dejar una ruta sin retorno. En ese caso se debe reportar primero la incompatibilidad de tipos, que corresponde al código 1, en lugar de devolver el código 2 por las rutas incompletas.

Para asegurar ese orden, las dos implementaciones validan primero los tipos y solamente después comparan rutas_totales con rutas_con_return. También se revisan los punteros nulos y los conteos inválidos antes de realizar las demás comprobaciones.

Los seis casos del harness permiten comprobar los diagnósticos principales. No prueban todas las combinaciones posibles, por ejemplo, todos los tipos desconocidos o los conteos negativos; por eso no afirmo que esos escenarios hayan sido cubiertos por la salida oficial.
> 

---
**Firma digital:** Luis Enrique Noh Poot

# Bitácora de Requerimientos y Auditoría IA — Sesión 37
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Integración de Pipeline del Compilador  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Luis Enrique Noh Poot  
**Matrícula:**  24531400
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Conexión de Frontend, TAC y Backend  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
La principal dificultad fue construir una cadena de ensamblador completa y conservar exactamente el formato que espera el ensamblador GNU. También fue necesario controlar el tamaño del buffer antes de escribir para evitar dejar una salida incompleta cuando no hay espacio suficiente.

En C, otro detalle importante es que snprintf() interpreta el carácter % como parte de una especificación de formato. Por eso, en la implementación artesanal se escribieron %%rbp, %%rsp y %%rax en el formato para producir literalmente %rbp, %rsp y %rax en el ensamblador.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Flujo modular completo sin fisuras |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto: Estoy implementando el backend de un compilador en C99 para generar
ensamblador GNU x86-64. El harness utiliza GCC con -Wall -Wextra -Werror.

Rol: Actúa como ingeniero de software especializado en compiladores y ABI
System V AMD64.

Especificación: Implementa exactamente esta función:
int emitir_funcion(const char *nombre, int retorno, char *salida, int cap);

La salida debe contener, en líneas separadas y terminadas en '\n':
.text
.globl <nombre>
<nombre>:
pushq %rbp
movq %rsp, %rbp
movq $<retorno>, %rax
leave
ret

Valida que los punteros requeridos no sean NULL y que cap sea positivo.
Si la capacidad es insuficiente, devuelve -1 y no escribas una salida parcial.
Si la operación tiene éxito, devuelve 0. Usa únicamente bibliotecas estándar
de C y no agregues main(), porque el harness ya lo proporciona.

Output: Devuelve solamente la implementación C completa y modular. Explica
brevemente su complejidad temporal y espacial.
```

---

## 3. Código Devuelto por el Modelo
```c
#include "api_sesion37.h"
#include <stdio.h>
#include <stddef.h>

int emitir_funcion(const char *nombre, int retorno, char *salida, int cap) {
    static const char antes_nombre[] = ".text\n.globl ";
    static const char entre_nombre[] =
        ":\npushq %rbp\nmovq %rsp, %rbp\nmovq $";
    static const char despues_retorno[] =
        ", %rax\nleave\nret\n";

    int requeridos;
    int escrito;

    if (nombre == NULL || salida == NULL || cap <= 0) {
        return -1;
    }

    requeridos = snprintf(NULL, 0, "%s%s%s%d%s",
                          antes_nombre,
                          nombre,
                          entre_nombre,
                          retorno,
                          despues_retorno);

    if (requeridos < 0 || (size_t)requeridos >= (size_t)cap) {
        return -1;
    }

    escrito = snprintf(salida, (size_t)cap, "%s%s%s%d%s",
                       antes_nombre,
                       nombre,
                       entre_nombre,
                       retorno,
                       despues_retorno);

    if (escrito != requeridos) {
        salida[0] = '\0';
        return -1;
    }

    return 0;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Compilación de código fuente a ASM

### Salida del harness
```text
=== AUDITORIA SESION 37 - Conexion de Frontend, TAC y Backend ===
Caso                               esperado:              obtenido:              resultado
[ 1] emitir_funcion("main", 7)          esperado: 0            obtenido: 0            OK
[ 2] salida .globl main                 esperado: 1            obtenido: 1            OK
[ 3] salida pushq %rbp                  esperado: 1            obtenido: 1            OK
[ 4] salida movq $7, %rax               esperado: 1            obtenido: 1            OK
[ 5] emitir_funcion(NULL)               esperado: -1           obtenido: -1           OK
[ 6] buffer de 16 bytes                 esperado: -1           obtenido: -1           OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion37.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
El harness oficial verifica que nombre no sea NULL, pero no comprueba que el contenido sea un identificador válido de ensamblador. La versión de IA, igual que la artesanal, acepta una cadena vacía o una cadena que contenga espacios o saltos de línea. Eso puede producir una etiqueta inválida o permitir que se inserten líneas adicionales en el texto ensamblador.

Para comprobarlo añadí pruebas con nombre = "", nombre = "7main" y un nombre con salto de línea. Las implementaciones originales no rechazaban todos esos valores. La corrección consiste en validar el nombre antes de medir o escribir la salida: debe comenzar con una letra ASCII o guion bajo, y continuar únicamente con letras, dígitos o guion bajo.
> 

---
**Firma digital:** Luis Enrique Noh Poot

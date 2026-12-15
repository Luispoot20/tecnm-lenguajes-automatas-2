# Bitácora de Requerimientos y Auditoría IA — Sesión 34
**Materia:** Lenguajes y Autómatas II (SCD-1016)  
**Tema:** Marco de Pila y Prólogo/Epílogo  
**Docente Titular:** MCC. Iván Márquez Larios (`ijmarquezl`)  
**Estudiante:** Luis Enrique Noh Poot  
**Matrícula:**  24531400  
**Track:** C (el harness evalúa C; la versión en Rust es opcional y no se califica con este harness)  

---

## 1. Fase 1: El Artesano (Dificultad Manual)
*Reto:* Configuración de punteros RBP y RSP  
*Describe qué problema o restricción de memoria/sintaxis identificaste al codificar a mano:*
Al implementar marco_alineado() tuve que considerar que el tamaño del marco no depende únicamente de los bytes de variables locales. También importa cuántos registros callee-saved se guardaron previamente en la pila, porque cada registro ocupa 8 bytes y modifica la alineación de %rsp.

La restricción principal fue calcular el ajuste mínimo para que el tamaño final sea suficiente para las variables locales y deje la pila alineada a 16 bytes. También fue necesario rechazar valores negativos y evitar desbordamientos al sumar el ajuste al número de bytes locales.

La función epilogo() fue más sencilla: debe devolver exactamente leave; ret, sin espacios ni instrucciones adicionales.
> 

---

## 2. Fase 2: El Científico (Ingeniería de Requerimientos C-R-E-O)

### 2.1 Matriz de Especificación Formal
| Elemento C-R-E-O | Definición Técnica |
| :--- | :--- |
| **Contexto (C)** | C99 / GCC o Rust 2021 sin bibliotecas no estándar |
| **Rol (R)** | Ingeniero de software de sistemas y compiladores |
| **Especificación (E)** | Convención de llamada ABI System V |
| **Output (O)** | Solo código modular y análisis de complejidad |

### 2.2 Prompt Estructurado
```text
Contexto:
Estoy implementando en C99 una parte de un generador de código x86-64 bajo la convención ABI System V. El prólogo ya ejecutó push de %rbp y después guardó k registros callee-saved. Cada registro general preservado ocupa 8 bytes. Necesito calcular la cantidad de bytes N que se restará a %rsp para reservar las variables locales y mantener la alineación requerida de 16 bytes.

Rol:
Actúa como ingeniero de software especializado en compiladores, arquitectura x86-64 y convenciones de llamada.

Especificación:
Implementa exactamente estas funciones, sin cambiar sus firmas:
int marco_alineado(int locales, int callee_saved);
const char *epilogo(void);

Reglas:
- Si locales o callee_saved es negativo, marco_alineado debe devolver -1.
- N debe ser el menor tamaño que cubra los bytes de variables locales y deje %rsp alineado a 16 bytes, considerando que el prólogo ya empujó %rbp y los callee-saved.
- El cálculo debe contemplar que cada registro callee-saved ocupa 8 bytes.
- Evita desbordamientos de enteros.
- epilogo debe devolver exactamente la cadena "leave; ret".
- Usa únicamente C estándar; no agregues main().
- El código debe compilar con GCC usando -std=c11 -Wall -Wextra -Werror.

Output:
Entrega solo las implementaciones modulares y una breve explicación de la complejidad temporal y espacial.
```

---

## 3. Código Devuelto por el Modelo
```c
/* ia_sesion34_c.c - Fase 2: El Cientifico
 *
 * Pega aqui el codigo que te devolvio la IA, con la MISMA firma
 * que declara api_sesion34.h. No puede traer main().
 */
#include "api_sesion34.h"
#include <limits.h>

int marco_alineado(int locales, int callee_saved) {
    long long bytes;
    long long objetivo;
    long long faltante;
    long long resultado;

    if (locales < 0 || callee_saved < 0) {
        return -1;
    }

    bytes = (long long)locales;

    /*
     * La cantidad de registros guardados determina
     * si el marco debe ocupar 0 u 8 modulo 16.
     */
    objetivo = (callee_saved % 2 != 0) ? 8LL : 0LL;

    faltante = (objetivo - (bytes % 16LL) + 16LL) % 16LL;

    resultado = bytes + faltante;

    if (resultado > INT_MAX) {
        return -1;
    }

    return (int)resultado;
}

const char *epilogo(void) {
    static const char secuencia[] = "leave; ret";

    return secuencia;
}
```

---

## 4. Fase 3: El Auditor (Resultados del Test Harness)
*Pruebas ejecutadas:* Preservación de registros Callee-Saved

### Salida del harness
```text
=== AUDITORIA SESION 34 - Configuracion de punteros RBP y RSP ===
Caso                               esperado:              obtenido:              resultado
[ 1] marco_alineado(0, 0)               esperado: 0            obtenido: 0            OK
[ 2] marco_alineado(8, 0)               esperado: 16           obtenido: 16           OK
[ 3] marco_alineado(24, 0)              esperado: 32           obtenido: 32           OK
[ 4] marco_alineado(8, 1)               esperado: 8            obtenido: 8            OK
[ 5] marco_alineado(-1, 0)              esperado: -1           obtenido: -1           OK
[ 6] epilogo()                          esperado: leave; ret   obtenido: leave; ret   OK

RESULTADO: 6/6 pruebas superadas
TODO EN VERDE. Documenta tu auditoria en auditorias/auditoria_sesion34.md
```

* [ ] Caso base y límites superados sin *Crash*.
* [ ] No existen accesos fuera de límites ni *Memory Leaks*.
* [ ] La complejidad teórica coincide con la implementada.

### Reporte Crítico
*¿Qué caso borde o problema omitió la IA y cómo lo solucionaste?*
La plantilla pregunta qué caso borde omitió la IA. En las pruebas realizadas no encontré un defecto funcional en la implementación de IA del notebook: además de pasar los seis casos oficiales, también superó los nueve casos adicionales de límites y alineación.

El caso que el harness oficial no cubre directamente es el límite superior de int. Lo comprobé usando valores cercanos a INT_MAX, incluyendo un caso donde el ajuste de alineación ya no cabe en el tipo de retorno. La implementación de IA utiliza long long para realizar el cálculo intermedio y después verifica que el resultado no supere INT_MAX. La versión artesanal utiliza una comprobación previa con INT_MAX - ajuste. Ambas devuelven -1 cuando el resultado no es representable.
> 

---
**Firma digital:** Luis Enrique Noh Poot

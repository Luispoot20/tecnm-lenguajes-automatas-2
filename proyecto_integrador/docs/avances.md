# Avances del proyecto

**Equipo:** Emiliano Xooc Hau, Luis Enrique Noh Poot y Jose Alfredo Nahuat Canul.

**Repositorio:** https://github.com/Emilianorgb/tecnm-lenguajes-automatas-2

**Tag actual:** `v0.3-hito3`

---

## Avance 0 · Sesión 05 · Hito 0

1. **Qué compila hoy (comando exacto):** Se preparó la estructura inicial del proyecto y el entorno de trabajo.
2. **Qué falla y por qué:** Todavía no se tenía implementado el compilador ni el reconocimiento de instrucciones.
3. **Qué sigue:** Crear los archivos principales del proyecto y comenzar con el análisis léxico.
4. **Commit:** No se tiene registrado el hash de esta sesión.

---

## Avance 1 · Sesión 08

1. **Qué compila hoy (comando exacto):** Se comenzó a trabajar con el código en C y la estructura del compilador.
2. **Qué falla y por qué:** Faltaba completar el reconocimiento de tokens y el análisis de la sintaxis.
3. **Qué sigue:** Terminar el lexer y comenzar a implementar el parser.
4. **Commit:** No se tiene registrado el hash de esta sesión.

---

## Avance 2 · Sesión 15

1. **Qué compila hoy (comando exacto):** `make clean && make`
2. **Qué falla y por qué:** Faltaba completar el análisis semántico y revisar los errores de variables no declaradas.
3. **Qué sigue:** Implementar el análisis semántico básico y mejorar los mensajes de error.
4. **Commit:** `c5418fe` — Hito 1: implementar lexer y parser de Lenguajito.

---

## Avance 3 · Sesión 25

1. **Qué compila hoy (comando exacto):** Pendiente de implementación y comprobación para esta etapa.
2. **Qué falla y por qué:** Todavía no se ha completado la generación de código intermedio y las optimizaciones.
3. **Qué sigue:** Implementar el código de tres direcciones (TAC), el plegado de constantes y la eliminación de código muerto.
4. **Commit:** Pendiente.

---

## Avance 4 · Sesión 35

1. **Qué compila hoy (comando exacto):** Pendiente de implementación y comprobación para esta etapa.
2. **Qué falla y por qué:** Todavía falta completar la generación de código ensamblador y la ejecución del programa compilado.
3. **Qué sigue:** Implementar el ensamblador x86-64 y realizar las pruebas finales.
4. **Commit:** Pendiente.

---

## Avance actual · Hito 1

1. **Qué compila hoy (comando exacto):**
   - `make clean`
   - `make`
   - `make test-hito1`

   **Resultado:** La compilación terminó correctamente y se superaron las 4 de 4 pruebas.

2. **Qué falla y por qué:**
   - El análisis semántico está implementado de forma básica y todavía necesita ampliarse.
   - Falta completar la tabla de símbolos y los ámbitos.
   - Todavía no se genera código intermedio TAC.
   - Falta implementar la generación de código ensamblador x86-64.
   - La ejecución mediante `--run` está pendiente.

3. **Qué sigue:**
   - Completar el análisis semántico.
   - Detectar variables redeclaradas mediante el error E02.
   - Implementar los ámbitos y mejorar los diagnósticos.
   - Continuar con los requisitos del Hito 2.

4. **Commit:** `40f8fc0` — `feat: integrar analisis semantico basico`.

**Tag de entrega:** `v0.1-hito1`

---

## Resultado de las pruebas

Se ejecutaron los siguientes comandos:

```bash
make clean
make
make test-hito1
```

El resultado fue:

```text
Hito 1: 4/4 pruebas superadas
```

También se comprobaron los modos:

- `--tokens`: reconoce los tokens del lenguaje.
- `--ast`: muestra el árbol de sintaxis abstracta.
- `--check`: realiza la revisión semántica básica.

**Estado:** Hito 1 compilado y probado correctamente.


---

## Avance actual · Hito 2

1. **Qué compila hoy (comando exacto):**
   - `make clean all`
   - `make test-hito1`
   - `make test-hito2`

   **Resultado:** La compilación terminó correctamente. Se superaron las 4 pruebas del Hito 1 y las 14 pruebas del Hito 2.

2. **Qué se implementó:**
   - Manejo de tabla de símbolos y ámbitos.
   - Detección de variables no declaradas, redeclaradas y sin inicializar.
   - Análisis de inicialización en estructuras `if` y `while`.
   - Integración del intérprete mediante `--run`.
   - Detección de división entre cero y desbordamientos numéricos.

3. **Qué sigue:**
   - Continuar con los requisitos de los siguientes hitos.
   - Implementar la generación de código intermedio TAC.
   - Trabajar en las optimizaciones y la generación de código ensamblador.

4. **Commit:** `76627b4` — `feat: completar integracion del Hito 2 de Lenguajito`.

**Tag de entrega:** `v0.2-hito2`

## Evidencias del Hito 2

Los resultados de compilación y pruebas se guardaron en:

- `evidencias/hito1/compilacion.txt`
- `evidencias/hito1/pruebas.txt`
- `evidencias/hito2/compilacion.txt`
- `evidencias/hito2/pruebas.txt`

**Resultado de las pruebas:**

```text
Hito 1: 4/4 pruebas superadas
Hito 2: 14/14 pruebas superadas
```

---

## Avance actual · Hito 3

1. **Qué compila hoy (comando exacto):**
   - `make clean all`
   - `make test-hito1`
   - `make test-hito2`
   - `make test-hito3`

   **Resultado:** La compilación terminó correctamente y se superaron las 33 pruebas de los tres hitos.

2. **Qué se implementó:**
   - Generación de código intermedio de tres direcciones mediante `--tac`.
   - Generación de temporales y etiquetas.
   - Plegado de constantes.
   - Generación de estructuras `if`, `else` y `while`.
   - Resolución de variables mediante ámbitos y manejo de sombreado.
   - Comprobación de temporales únicos y ausencia de temporales sin uso en los programas revisados.

3. **Resultados de pruebas:**
   - Hito 1: 4/4.
   - Hito 2: 14/14.
   - Hito 3: 15/15.
   - Validación adicional: sin temporales sin uso ni definiciones duplicadas en los programas revisados.

4. **Qué sigue:**
   - Revisar los requisitos restantes del Hito 3.
   - Revisar si existen otras optimizaciones requeridas en la especificación.
   - Continuar con la generación de código ensamblador x86-64.

5. **Commit:** `0e16c55` — `feat: completar integracion del Hito 3 de Lenguajito`.

**Tag de entrega:** `v0.3-hito3`.

**Evidencias:**
- `evidencias/hito3/compilacion.txt`
- `evidencias/hito3/pruebas.txt`
- `docs/entrega_hito3.md`

---

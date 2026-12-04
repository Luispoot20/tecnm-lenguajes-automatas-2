# Registro de apoyo de Inteligencia Artificial en el desarrollo del Hito 3

## 1. Información del proyecto

- **Proyecto:** Lenguajito – Compilador
- **Asignatura:** Lenguajes y Autómatas II
- **Equipo:** Emiliano Xooc Hau, Luis Enrique Noh Poot y Jose Alfredo Nahuat Canul.
- **Repositorio:** https://github.com/Emilianorgb/tecnm-lenguajes-automatas-2
- **Hito:** 3 – Generación de código intermedio y optimización
- **Etiqueta:** Pendiente de creación.
- **Commit:** Pendiente.

## 2. Herramienta de inteligencia artificial utilizada

Se utilizó ChatGPT como herramienta de apoyo durante el desarrollo del Hito 3.

La herramienta ayudó a comprender la generación de código de tres direcciones, revisar la estructura del generador TAC, analizar errores y corregir el manejo de ámbitos y variables sombreadas.

Las sugerencias fueron revisadas e integradas por el equipo. Los resultados se comprobaron mediante la compilación y las pruebas automatizadas.

## 3. Bitácora C-R-E-O

| C – Consulta | R – Respuesta de IA | E – Evaluación del equipo | O – Observación y resultado |
|---|---|---|---|
| ¿Cómo generar código de tres direcciones a partir del AST? | Se explicó cómo recorrer los nodos del árbol sintáctico y producir instrucciones intermedias. | Se revisó la propuesta y se integró un generador en C. | Se incorporó el modo `--tac`. |
| ¿Cómo generar temporales y etiquetas? | Se explicó cómo utilizar contadores para crear identificadores únicos. | Se integraron contadores para temporales y etiquetas. | Se generan identificadores como `_t0` y `L1`. |
| ¿Cómo realizar el plegado de constantes? | Se explicó cómo evaluar expresiones cuyos operandos son constantes. | Se integró la evaluación de expresiones constantes y se comprobó con pruebas. | Las expresiones constantes pueden generarse directamente con su resultado. |
| ¿Cómo generar estructuras condicionales y ciclos? | Se explicó el uso de saltos condicionales, etiquetas y saltos incondicionales. | Se integró la generación para `if`, `else` y `while`. | Se producen instrucciones de control de flujo en TAC. |
| ¿Cómo resolver variables de diferentes ámbitos? | Se explicó cómo mantener una tabla de símbolos con referencias a los ámbitos padres. | Se adaptó el generador para registrar y buscar variables según su ámbito. | Se corrigió el sombreado de variables con identificadores internos diferentes. |
| ¿Cómo comprobar que el Hito 3 funciona? | Se indicó cómo utilizar la compilación y las pruebas automatizadas. | Se ejecutaron las pruebas en Ubuntu mediante WSL. | Se superaron las 15 pruebas del Hito 3. |

## 4. Participación de la IA

La inteligencia artificial se utilizó como apoyo para comprender conceptos, analizar errores y proponer posibles soluciones durante el desarrollo.

El equipo revisó las sugerencias, realizó las modificaciones correspondientes y comprobó los resultados mediante la compilación y las pruebas automatizadas.

La herramienta no sustituyó la participación de los integrantes ni la revisión del código.

## 5. Verificación del proyecto

Se ejecutaron los siguientes comandos:

```bash
make clean all
make test-hito1
make test-hito2
make test-hito3


```

Resultados obtenidos:

- Compilación: correcta.
- Hito 1: 4/4 pruebas superadas.
- Hito 2: 14/14 pruebas superadas.
- Hito 3: 15/15 pruebas superadas.

También se comprobó el modo:

- `--tac`: generación de código intermedio de tres direcciones.

Se realizó una prueba adicional de sombreado de variables, comprobando que las variables de ámbitos diferentes se representan con identificadores internos distintos.

También se realizó una comprobación adicional sobre los temporales generados
por los programas de `tests/validos` y `tests/tac`. Se verificó que:

- Cada temporal tenga una definición única.
- Ningún temporal definido quede sin utilizar.
- No existan definiciones duplicadas de temporales.

El resultado de esta comprobación fue satisfactorio: no se encontraron
temporales sin uso ni definiciones duplicadas en los programas revisados.


## 6. Evidencias

Los registros de compilación y pruebas se encuentran en:

- `evidencias/hito3/compilacion.txt`
- `evidencias/hito3/pruebas.txt`

## 7. Conclusión

Durante el Hito 3 se incorporó la generación de código intermedio de tres direcciones al compilador Lenguajito.

Se implementó la generación de expresiones, asignaciones, instrucciones de impresión, estructuras condicionales y ciclos. También se incorporó el plegado de constantes y el manejo de ámbitos para distinguir variables sombreadas.

Finalmente, se realizaron las pruebas automatizadas de los tres hitos, obteniendo 33 de 33 pruebas superadas.

La inteligencia artificial fue una herramienta de apoyo, mientras que el equipo realizó la integración, revisión y comprobación del proyecto.

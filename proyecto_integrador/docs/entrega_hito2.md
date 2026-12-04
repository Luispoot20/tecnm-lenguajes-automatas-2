# Registro de apoyo de Inteligencia Artificial en el desarrollo del Hito 2

## 1. Información del proyecto

- **Proyecto:** Lenguajito – Compilador
- **Asignatura:** Lenguajes y Autómatas II
- **Equipo:** Emiliano Xooc Hau, Luis Enrique Noh Poot y Jose Alfredo Nahuat Canul.
- **Repositorio:** https://github.com/Emilianorgb/tecnm-lenguajes-automatas-2
- **Hito:** 2 – Análisis semántico e intérprete
- **Etiqueta:** `v0.2-hito2`
- **Commit:** `76627b4`

## 2. Herramienta de inteligencia artificial utilizada

Se utilizó ChatGPT como herramienta de apoyo durante el desarrollo del Hito 2.

La herramienta ayudó a comprender el análisis semántico, revisar errores del código, orientar la integración del intérprete y organizar las pruebas y la documentación.

Las sugerencias fueron revisadas y comprobadas mediante la compilación y ejecución del proyecto.

## 3. Bitácora C-R-E-O

| C – Consulta | R – Respuesta de IA | E – Evaluación del equipo | O – Observación y resultado |
|---|---|---|---|
| ¿Cómo implementar una tabla de símbolos y los ámbitos? | Se proporcionaron explicaciones para organizar las variables y sus ámbitos. | Se revisó la estructura propuesta y se integró al análisis semántico. | Se incorporó el manejo de ámbitos y variables. |
| ¿Cómo detectar variables no inicializadas? | Se explicó cómo llevar el control del estado de inicialización de cada variable. | Se revisó el comportamiento con programas de prueba. | Se agregó la detección de variables utilizadas sin valor. |
| ¿Cómo corregir el análisis de variables dentro de if y while? | Se propuso guardar y restaurar el estado de inicialización para analizar las ramas y los ciclos. | Se aplicó la corrección y se comprobaron diferentes casos. | Se mejoró la revisión semántica del flujo de ejecución. |
| ¿Cómo integrar un intérprete al compilador? | Se explicó cómo recorrer el AST y ejecutar sus instrucciones. | Se integró el intérprete y se comprobó la compilación. | Se habilitó la ejecución mediante `--run`. |
| ¿Cómo controlar errores numéricos? | Se explicaron mecanismos para detectar división entre cero y desbordamientos. | Se revisaron los casos de prueba y los mensajes generados. | Se incorporaron controles para estos errores. |
| ¿Cómo comprobar que el Hito 2 funciona? | Se indicó cómo utilizar el Makefile y las pruebas automatizadas. | Se ejecutaron los comandos en Ubuntu mediante WSL. | Se superaron las 14 pruebas del Hito 2. |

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

```

Resultados obtenidos:

- Compilación: correcta.
- Hito 1: 4/4 pruebas superadas.
- Hito 2: 14/14 pruebas superadas.

También se comprobaron los siguientes modos:

- `--tokens`: reconocimiento de tokens.
- `--ast`: construcción y visualización del árbol sintáctico.
- `--check`: análisis semántico.
- `--run`: ejecución de instrucciones del lenguaje.

## 6. Evidencias

Los registros de compilación y pruebas se encuentran en:

- `evidencias/hito1/compilacion.txt`
- `evidencias/hito1/pruebas.txt`
- `evidencias/hito2/compilacion.txt`
- `evidencias/hito2/pruebas.txt`

## 7. Conclusión

Durante el Hito 2 se avanzó en el análisis semántico y se integró un intérprete para ejecutar programas escritos en Lenguajito.

También se mejoró el control de variables, los ámbitos y la detección de errores durante el análisis y la ejecución.

Finalmente, se realizaron las pruebas automatizadas de ambos hitos, obteniendo 4 de 4 pruebas superadas en el Hito 1 y 14 de 14 en el Hito 2.

La inteligencia artificial fue una herramienta de apoyo, mientras que el equipo realizó la integración, revisión y comprobación del proyecto.

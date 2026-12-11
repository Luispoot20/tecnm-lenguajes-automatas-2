# Registro de apoyo de Inteligencia Artificial en el desarrollo del Hito 4

## 1. Información del proyecto

- **Proyecto:** Lenguajito – Compilador
- **Asignatura:** Lenguajes y Autómatas II
- **Equipo:** Emiliano Xooc Hau, Luis Enrique Noh Poot y Jose Alfredo Nahuat Canul.
- **Repositorio:** https://github.com/Luispoot20/tecnm-lenguajes-automatas-2
- **Hito:** 4 – Generación de código ensamblador y ejecución.
- **Etiqueta:** Pendiente de creación.
- **Commit:** `1432a47` – Implementa generador de ensamblador x86-64.

## 2. Herramienta de inteligencia artificial utilizada

Se utilizó ChatGPT como herramienta de apoyo durante el desarrollo del Hito 4.

La herramienta ayudó a comprender la generación de código ensamblador x86-64, revisar la estructura del generador, analizar errores de compilación e integrar el modo `--asm` dentro del compilador.

También se utilizó como apoyo para revisar los comandos de compilación y comprobar que el ensamblador generado pudiera convertirse en un ejecutable mediante GCC.

Las sugerencias fueron revisadas e integradas por el equipo. Los resultados se comprobaron mediante la compilación y las pruebas realizadas.

## 3. Bitácora C-R-E-O

| C – Consulta | R – Respuesta de IA | E – Evaluación del equipo | O – Observación y resultado |
|---|---|---|---|
| ¿Cómo generar ensamblador x86-64 a partir del AST? | Se explicó cómo recorrer los nodos del árbol sintáctico y traducirlos a instrucciones ensamblador. | Se revisó la propuesta y se creó el archivo `src/codegen.c`. | Se incorporó la estructura inicial del generador. |
| ¿Cómo generar instrucciones para operaciones aritméticas? | Se explicó el uso de registros como `%rax` y `%rcx`, junto con instrucciones aritméticas. | Se integró la generación para suma, resta, multiplicación y división. | Se generan instrucciones como `addq`, `subq`, `imulq` e `idivq`. |
| ¿Cómo generar código para números negativos? | Se explicó el uso de la instrucción `negq`. | Se incorporó el tratamiento de nodos de negación. | El generador puede producir instrucciones para expresiones negativas. |
| ¿Cómo implementar la instrucción `print()`? | Se explicó cómo utilizar la función `printf` y pasar argumentos mediante registros. | Se integró la llamada a `printf` en el generador. | Se pueden imprimir resultados numéricos mediante el código generado. |
| ¿Cómo integrar el generador al compilador? | Se indicó cómo declarar la función y agregar un modo de compilación. | Se modificaron `compilador.c` y `compilador.h`. | Se incorporó el modo `--asm`. |
| ¿Cómo comprobar que el ensamblador generado funciona? | Se explicó cómo guardar el ensamblador en un archivo `.s`, compilarlo con GCC y ejecutar el resultado. | Se realizaron pruebas en Ubuntu mediante WSL. | El programa de prueba produjo correctamente el resultado `7`. |

## 4. Participación de la IA

La inteligencia artificial se utilizó como apoyo para comprender conceptos, analizar errores de compilación y proponer posibles soluciones durante el desarrollo.

El equipo revisó las sugerencias, realizó las modificaciones correspondientes y comprobó los resultados mediante la compilación, la generación de ensamblador y la ejecución de un programa de prueba.

La herramienta no sustituyó la participación de los integrantes ni la revisión del código.

## 5. Verificación del proyecto

Se ejecutaron los siguientes comandos:

```bash
make clean
make
make test-hito4
make test
```

Resultados obtenidos:

- Compilación: correcta.
- Hito 4: 16/16 pruebas superadas.
- Pruebas generales: 20/20 pruebas superadas.

También se comprobó el modo:

- `--asm`: generación de código ensamblador x86-64.

Se realizó una prueba adicional utilizando los siguientes comandos:

```bash
./lenguajito tests/validos/01_suma.lj --asm > suma.s
gcc -no-pie suma.s -o suma
./suma
```

Resultado obtenido:

```text
7
```

La prueba confirmó que el ensamblador generado para ese programa pudo compilarse y ejecutarse correctamente como un ejecutable independiente.

## 6. Evidencias

Los registros de compilación y pruebas se pueden guardar en:

- `evidencias/hito4/compilacion.txt`
- `evidencias/hito4/pruebas.txt`
- `evidencias/hito4/generacion_ensamblador.txt`
- `evidencias/hito4/ejecucion.txt`

## 7. Conclusión

Durante el Hito 4 se comenzó a incorporar la generación de código ensamblador x86-64 al compilador Lenguajito.

Se creó un generador capaz de traducir operaciones aritméticas, números negativos y llamadas de impresión a instrucciones ensamblador. También se integró el modo `--asm` para permitir generar el código desde el compilador.

Como comprobación adicional, se generó un archivo ensamblador, se compiló utilizando GCC y se ejecutó correctamente, obteniendo el resultado esperado de 7.

La inteligencia artificial fue una herramienta de apoyo para comprender e implementar esta funcionalidad, mientras que el equipo realizó la integración, revisión y comprobación del código.

El desarrollo del Hito 4 continúa, ya que todavía falta integrar la ejecución del código generado dentro del modo `--run` y ampliar el soporte para las demás estructuras del lenguaje.

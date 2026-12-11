# Lenguajito · Proyecto Integrador

**Compilador desarrollado en C para la materia de Lenguajes y Autómatas II.**

[Repositorio en GitHub](https://github.com/Emilianorgb/tecnm-lenguajes-automatas-2)

Lenguajito es un compilador que permite analizar programas escritos con un lenguaje de programación propio. El proyecto contempla diferentes etapas del proceso de compilación, desde el reconocimiento de tokens y el análisis sintáctico hasta la revisión semántica y la generación de código intermedio.

---

## 1. Información del proyecto

**Materia:** Lenguajes y Autómatas II  
**Proyecto:** Proyecto Integrador · Lenguajito  
**Lenguaje de implementación:** C  
**Estándar:** C11  
**Versión actual:** `v0.3-hito3`

### Integrantes

- **Emiliano Xooc Hau**
- **Luis Enrique Noh Poot**
- **Jose Alfredo Nahuat Canul**

---

## 2. Tecnologías utilizadas

| Tecnología | Uso |
|---|---|
| C11 | Desarrollo del compilador |
| GCC | Compilación del código fuente |
| Make | Automatización de compilación y pruebas |
| Git | Control de versiones |
| GitHub | Repositorio y colaboración |

---

## 3. Funcionalidades implementadas

### Hito 1 · Análisis léxico y sintáctico

En esta etapa se desarrollaron las funciones iniciales del compilador.

- Reconocimiento y clasificación de tokens.
- Análisis de la estructura sintáctica.
- Construcción del árbol de sintaxis abstracta (AST).
- Identificación de errores sintácticos.
- Revisión básica de los programas.

**Modos disponibles:**

- `--tokens`: muestra los tokens reconocidos.
- `--ast`: muestra el árbol de sintaxis abstracta.
- `--check`: realiza la revisión del programa.

### Hito 2 · Análisis semántico e intérprete

Se incorporaron mecanismos para comprobar el uso correcto de las variables y ejecutar programas.

- Tabla de símbolos.
- Manejo de ámbitos anidados.
- Detección de variables no declaradas.
- Detección de redeclaraciones en el mismo ámbito.
- Detección de variables sin inicializar.
- Revisión de inicialización en estructuras `if` y `while`.
- Detección de división entre cero constante.
- Ejecución de programas mediante el modo `--run`.

### Hito 3 · Código intermedio TAC

En esta etapa se incorporó la generación de código intermedio de tres direcciones.

- Generación de código mediante `--tac`.
- Creación de temporales y etiquetas.
- Plegado de constantes.
- Generación de instrucciones para asignaciones y expresiones.
- Manejo de estructuras condicionales `if` y `else`.
- Generación de ciclos `while`.
- Manejo de ámbitos y sombreado de variables.
- Comprobación de temporales únicos y temporales sin uso en los programas revisados.

---

## 4. Requisitos del sistema

Para trabajar con el proyecto se necesita:

- GCC compatible con C11.
- Make.
- Git (opcional, para clonar y actualizar el repositorio).
- Una terminal compatible con los comandos de compilación.

---

## 5. Instalación y compilación

Primero se debe clonar el repositorio:

```bash
git clone https://github.com/Emilianorgb/tecnm-lenguajes-automatas-2.git
```

Entrar a la carpeta del proyecto:

```bash
cd tecnm-lenguajes-automatas-2/proyecto_integrador
```

Compilar el programa:

```bash
make clean
make
```

Al finalizar correctamente, se genera el ejecutable `lenguajito`.

---

## 6. Uso del compilador

La estructura general para ejecutar el programa es:

```bash
./lenguajito ARCHIVO.lj MODO
```

Donde `ARCHIVO.lj` representa el programa que se desea analizar y `MODO` indica la operación que realizará el compilador.

### Ejemplos de ejecución

Mostrar los tokens:

```bash
./lenguajito programa.lj --tokens
```

Mostrar el árbol de sintaxis abstracta:

```bash
./lenguajito programa.lj --ast
```

Comprobar la sintaxis y semántica:

```bash
./lenguajito programa.lj --check
```

Ejecutar el programa:

```bash
./lenguajito programa.lj --run
```

Generar código intermedio:

```bash
./lenguajito programa.lj --tac
```

**Nota:** El modo `--run` se encuentra implementado como intérprete del AST para probar la semántica. La ejecución de un binario generado corresponde al trabajo del Hito 4.

---

## 7. Ejecución de pruebas

El proyecto cuenta con pruebas organizadas por hitos.

Para ejecutar las pruebas del Hito 1:

```bash
make test-hito1
```

Para ejecutar las pruebas del Hito 2:

```bash
make test-hito2
```

Para ejecutar las pruebas del Hito 3:

```bash
make test-hito3
```

Las pruebas permiten comprobar el funcionamiento de los diferentes componentes del compilador.

---

## 8. Resultados obtenidos

De acuerdo con los registros de compilación y pruebas, los resultados alcanzados son:

| Hito | Pruebas superadas | Estado |
|---|---:|---|
| Hito 1 | 4/4 | Completado |
| Hito 2 | 14/14 | Completado |
| Hito 3 | 15/15 | Completado |
| **Total** | **33/33** | **Superadas** |

La compilación y las pruebas de los tres primeros hitos se realizaron correctamente.

---

## 9. Funcionalidades pendientes

El proyecto continúa con los requisitos del Hito 4.

Entre las actividades pendientes se encuentran:

- Generación de código ensamblador x86-64.
- Implementación del modo `--asm`.
- Generación del código ensamblador en formato AT&T.
- Enlazado y generación de un ejecutable.
- Pruebas finales del compilador.

---

## 10. Estructura del proyecto

La organización general del proyecto es la siguiente:

```text
proyecto_integrador/
│
├── src/
│   └── Código fuente del compilador
│
├── tests/
│   └── Pruebas del proyecto
│
├── docs/
│   ├── guia-proyecto.md
│   ├── gramatica.md
│   ├── avances.md
│   ├── entrega_hito1.md
│   ├── entrega_hito2.md
│   └── entrega_hito3.md
│
├── documentos/
│   └── Documentación de apoyo
│
├── evidencias/
│   ├── hito1/
│   ├── hito2/
│   └── hito3/
│
├── makefile
└── README.md
```

La carpeta `tests/` corresponde a las pruebas proporcionadas para el proyecto y debe conservarse de acuerdo con la guía oficial.

---

## 11. Documentación

Para conocer más detalles del desarrollo se pueden consultar los siguientes archivos:

- [Guía del proyecto](https://github.com/Emilianorgb/tecnm-lenguajes-automatas-2/blob/main/proyecto_integrador/documentos/guia-proyecto.md)
- [Gramática de Lenguajito](https://github.com/Emilianorgb/tecnm-lenguajes-automatas-2/blob/main/proyecto_integrador/documentos/gramatica.md)
- [Registro de avances](https://github.com/Emilianorgb/tecnm-lenguajes-automatas-2/blob/main/proyecto_integrador/documentos/avances.md)
- [Entrega del Hito 1](https://github.com/Emilianorgb/tecnm-lenguajes-automatas-2/blob/main/proyecto_integrador/documentos/entrega_hito1.md)
- [Entrega del Hito 2](https://github.com/Emilianorgb/tecnm-lenguajes-automatas-2/blob/main/proyecto_integrador/documentos/entrega_hito2.md)
- [Entrega del Hito 3](https://github.com/Emilianorgb/tecnm-lenguajes-automatas-2/blob/main/proyecto_integrador/documentos/entrega_hito3.md)

También se incluyen las carpetas `documentos/` y `evidencias/`, donde se conserva material de apoyo y los registros de las pruebas realizadas.

---

## 12. Conclusión

El desarrollo de Lenguajito permitió implementar las principales etapas iniciales de un compilador, comenzando con el reconocimiento de tokens y el análisis sintáctico, continuando con la revisión semántica y la ejecución de programas, hasta llegar a la generación de código intermedio.

Los resultados de los tres primeros hitos muestran que las funcionalidades implementadas superaron las 33 pruebas registradas. El siguiente paso consiste en completar el backend para generar código ensamblador y finalizar el proyecto integrador.

---

**Proyecto Integrador · Lenguajes y Autómatas II**  
**Repositorio:** https://github.com/Emilianorgb/tecnm-lenguajes-automatas-2

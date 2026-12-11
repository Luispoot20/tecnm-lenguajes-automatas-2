# Pruebas Propias – Lenguajito

## Descripción

Esta carpeta contiene pruebas adicionales desarrolladas para comprobar el comportamiento del compilador Lenguajito ante situaciones específicas que pueden generar errores durante la ejecución de un programa.

El objetivo es verificar que el compilador detecte correctamente estos errores y muestre un mensaje indicando su ubicación y tipo.

## Pruebas incluidas

| Archivo | Descripción | Error esperado |
|---|---|---|
| `01_desbordamiento.lj` | Comprueba el desbordamiento numérico al superar el valor máximo de un entero. | E05 |
| `02_division_cero.lj` | Comprueba la detección de una división entre cero. | E04 |

## Estructura

```text
propias/
├── 01_desbordamiento.lj
├── 01_desbordamiento.err
├── 02_division_cero.lj
├── 02_division_cero.err
├── README.md
└── run_propias.py
```

## Ejecución

Para ejecutar las pruebas desde la carpeta `proyecto_integrador/`, utilizar:

```bash
python3 tests/propias/run_propias.py
```

También se pueden ejecutar individualmente:

```bash
./lenguajito tests/propias/01_desbordamiento.lj --run
```

```bash
./lenguajito tests/propias/02_division_cero.lj --run
```

## Resultados

Las pruebas verifican que el compilador genere los errores correspondientes:

- **E05:** Desbordamiento numérico.
- **E04:** División entre cero.

Resultado comprobado:

```text
OK: 01_desbordamiento.lj - E05
OK: 02_division_cero.lj - E04

Pruebas propias: 2/2
```

## Objetivo

Estas pruebas complementan los casos de prueba generales del proyecto y permiten comprobar el manejo de errores numéricos en Lenguajito.

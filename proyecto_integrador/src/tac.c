/* tac.c - Generador de codigo de tres direcciones de Lenguajito. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#include "compilador.h"

#define TAM_VALOR 128

typedef struct {
    long long valor;
    int constante;
} ResultadoConstante;

typedef struct {
    unsigned temporal;
    unsigned etiqueta;
} GeneradorTAC;

static GeneradorTAC generador;

#define MAX_SIMBOLOS_TAC 256

typedef struct {
    char nombre[TAM_VALOR];
    char interno[TAM_VALOR];
} SimboloTAC;

typedef struct AmbitoTAC {
    SimboloTAC simbolos[MAX_SIMBOLOS_TAC];
    size_t cantidad;
    unsigned id;
    struct AmbitoTAC* padre;
} AmbitoTAC;

static AmbitoTAC* ambito_actual;
static unsigned siguiente_ambito;
static int errores_tac;

/* Buscar una variable desde el ambito actual hacia sus padres. */
static const char* buscar_variable_tac(const char* nombre) {
    for (AmbitoTAC* ambito = ambito_actual;
         ambito != NULL;
         ambito = ambito->padre) {

        for (size_t i = 0; i < ambito->cantidad; i++) {
            if (strcmp(ambito->simbolos[i].nombre, nombre) == 0) {
                return ambito->simbolos[i].interno;
            }
        }
    }

    return nombre;
}

/* Registrar una variable en el ambito actual. */
static const char* registrar_variable_tac(const char* nombre) {
    if (ambito_actual == NULL) {
        fprintf(stderr, "Error TAC: no existe un ambito para registrar '%s'.\n", nombre);
        errores_tac++;
        return NULL;
    }

    if (ambito_actual->cantidad >= MAX_SIMBOLOS_TAC) {
        fprintf(stderr, "Error TAC: limite de variables alcanzado.\n");
        errores_tac++;
        return NULL;
    }

    SimboloTAC* simbolo =
        &ambito_actual->simbolos[ambito_actual->cantidad];

    snprintf(simbolo->nombre, sizeof(simbolo->nombre), "%s", nombre);

    int sombreada = 0;

    for (AmbitoTAC* padre = ambito_actual->padre;
         padre != NULL;
         padre = padre->padre) {

        for (size_t i = 0; i < padre->cantidad; i++) {
            if (strcmp(padre->simbolos[i].nombre, nombre) == 0) {
                sombreada = 1;
                break;
            }
        }

        if (sombreada) {
            break;
        }
    }

    if (sombreada) {
        snprintf(
            simbolo->interno,
            sizeof(simbolo->interno),
            "%s__ambito_%u",
            nombre,
            ambito_actual->id
        );
    }
    else {
        snprintf(
            simbolo->interno,
            sizeof(simbolo->interno),
            "%s",
            nombre
        );
    }

    ambito_actual->cantidad++;
    return simbolo->interno;
}

/* Entrar en un nuevo ambito. */
static int entrar_ambito_tac(void) {
    AmbitoTAC* nuevo = calloc(1, sizeof(AmbitoTAC));

    if (nuevo == NULL) {
        return 0;
    }

    nuevo->padre = ambito_actual;
    nuevo->id = ++siguiente_ambito;
    ambito_actual = nuevo;

    return 1;
}

/* Salir del ambito actual. */
static void salir_ambito_tac(void) {
    if (ambito_actual == NULL) {
        return;
    }

    AmbitoTAC* anterior = ambito_actual->padre;
    free(ambito_actual);
    ambito_actual = anterior;
}

/* Evaluar una operacion constante sin provocar desbordamientos. */
static ResultadoConstante evaluar_constante(
    const AST* nodo
) {
    ResultadoConstante resultado = {0, 0};

    if (nodo == NULL) {
        return resultado;
    }

    if (nodo->tipo == AST_NUM) {
        char* fin = NULL;
        long long valor = strtoll(nodo->valor, &fin, 10);

        if (fin != nodo->valor && *fin == '\0') {
            resultado.valor = valor;
            resultado.constante = 1;
        }

        return resultado;
    }

    if (nodo->tipo == AST_NEG) {
        ResultadoConstante hijo =
            evaluar_constante(nodo->izquierda);

        if (hijo.constante && hijo.valor != LLONG_MIN) {
            resultado.valor = -hijo.valor;
            resultado.constante = 1;
        }

        return resultado;
    }

    if (nodo->tipo != AST_BINARIA) {
        return resultado;
    }

    ResultadoConstante izquierda =
        evaluar_constante(nodo->izquierda);

    ResultadoConstante derecha =
        evaluar_constante(nodo->derecha);

    if (!izquierda.constante || !derecha.constante) {
        return resultado;
    }

    long long a = izquierda.valor;
    long long b = derecha.valor;
    long long valor = 0;
    int valido = 1;

    if (strcmp(nodo->valor, "+") == 0) {
        valido = !__builtin_add_overflow(a, b, &valor);
    }
    else if (strcmp(nodo->valor, "-") == 0) {
        valido = !__builtin_sub_overflow(a, b, &valor);
    }
    else if (strcmp(nodo->valor, "*") == 0) {
        valido = !__builtin_mul_overflow(a, b, &valor);
    }
    else if (strcmp(nodo->valor, "/") == 0) {
        if (b == 0 || (a == LLONG_MIN && b == -1)) {
            valido = 0;
        }
        else {
            valor = a / b;
        }
    }
    else if (strcmp(nodo->valor, "<") == 0) {
        valor = a < b;
    }
    else if (strcmp(nodo->valor, "<=") == 0) {
        valor = a <= b;
    }
    else if (strcmp(nodo->valor, ">") == 0) {
        valor = a > b;
    }
    else if (strcmp(nodo->valor, ">=") == 0) {
        valor = a >= b;
    }
    else if (strcmp(nodo->valor, "==") == 0) {
        valor = a == b;
    }
    else if (strcmp(nodo->valor, "!=") == 0) {
        valor = a != b;
    }
    else {
        valido = 0;
    }

    if (valido) {
        resultado.valor = valor;
        resultado.constante = 1;
    }

    return resultado;
}

/* Generar un nombre temporal. */
static void nuevo_temporal(char* destino, size_t capacidad) {
    snprintf(
        destino,
        capacidad,
        "_t%u",
        generador.temporal++
    );
}

/* Generar una etiqueta. */
static void nueva_etiqueta(char* destino, size_t capacidad) {
    snprintf(
        destino,
        capacidad,
        "L%u",
        ++generador.etiqueta
    );
}

/* Generar codigo para una expresion. */
static void generar_expresion(
    const AST* nodo,
    char* destino,
    size_t capacidad
) {
    if (nodo == NULL) {
        snprintf(destino, capacidad, "0");
        return;
    }

    ResultadoConstante constante =
        evaluar_constante(nodo);

    if (constante.constante) {
        snprintf(
            destino,
            capacidad,
            "%lld",
            constante.valor
        );
        return;
    }

    if (nodo->tipo == AST_NUM) {
        snprintf(destino, capacidad, "%s", nodo->valor);
        return;
    }

    if (nodo->tipo == AST_VAR) {
        snprintf(
            destino,
            capacidad,
            "%s",
            buscar_variable_tac(nodo->valor)
        );
        return;
    }

    if (nodo->tipo == AST_NEG) {
        char operando[TAM_VALOR];

        generar_expresion(
            nodo->izquierda,
            operando,
            sizeof(operando)
        );

        char temporal[TAM_VALOR];
        nuevo_temporal(temporal, sizeof(temporal));

        printf("%s = - %s\n", temporal, operando);
        snprintf(destino, capacidad, "%s", temporal);
        return;
    }

    if (nodo->tipo == AST_BINARIA) {
        char izquierda[TAM_VALOR];
        char derecha[TAM_VALOR];
        char temporal[TAM_VALOR];

        generar_expresion(
            nodo->izquierda,
            izquierda,
            sizeof(izquierda)
        );

        generar_expresion(
            nodo->derecha,
            derecha,
            sizeof(derecha)
        );

        nuevo_temporal(temporal, sizeof(temporal));

        printf(
            "%s = %s %s %s\n",
            temporal,
            izquierda,
            nodo->valor,
            derecha
        );

        snprintf(destino, capacidad, "%s", temporal);
    }
}

/* Generar instrucciones de un nodo. */
static void generar_sentencia(const AST* nodo) {
    if (nodo == NULL || errores_tac > 0) {
        return;
    }

    switch (nodo->tipo) {

    case AST_PROGRAMA:
        for (size_t i = 0; i < nodo->cantidad_hijos; i++) {
            generar_sentencia(nodo->hijos[i]);
        }
        break;

    case AST_BLOQUE:
        if (!entrar_ambito_tac()) {
            fprintf(stderr, "Error: no se pudo crear un ambito TAC.\n");
            errores_tac++;
            return;
        }

        for (size_t i = 0; i < nodo->cantidad_hijos; i++) {
            generar_sentencia(nodo->hijos[i]);
        }

        salir_ambito_tac();
        break;

    case AST_DECLARAR: {
        char resultado[TAM_VALOR];
        const char* interno;

        if (nodo->izquierda != NULL) {
            generar_expresion(
                nodo->izquierda,
                resultado,
                sizeof(resultado)
            );
        }

        interno = registrar_variable_tac(nodo->valor);

        if (interno == NULL) {
            break;
        }

        if (nodo->izquierda != NULL) {
            printf("%s = %s\n", interno, resultado);
        }
        break;
    }

    case AST_ASIGNAR: {
        char resultado[TAM_VALOR];

        generar_expresion(
            nodo->izquierda,
            resultado,
            sizeof(resultado)
        );

        printf(
            "%s = %s\n",
            buscar_variable_tac(nodo->valor),
            resultado
        );
        break;
    }

    case AST_IMPRIMIR: {
        char resultado[TAM_VALOR];

        generar_expresion(
            nodo->izquierda,
            resultado,
            sizeof(resultado)
        );

        printf("print %s\n", resultado);
        break;
    }

    case AST_SI: {
        char condicion[TAM_VALOR];
        char etiqueta_si_no[TAM_VALOR];
        char etiqueta_fin[TAM_VALOR];

        generar_expresion(
            nodo->izquierda,
            condicion,
            sizeof(condicion)
        );

        nueva_etiqueta(
            etiqueta_si_no,
            sizeof(etiqueta_si_no)
        );

        printf(
            "ifFalso %s goto %s\n",
            condicion,
            etiqueta_si_no
        );

        generar_sentencia(nodo->derecha);

        if (nodo->tercero != NULL) {
            nueva_etiqueta(
                etiqueta_fin,
                sizeof(etiqueta_fin)
            );

            printf("goto %s\n", etiqueta_fin);
            printf("%s:\n", etiqueta_si_no);

            generar_sentencia(nodo->tercero);

            printf("%s:\n", etiqueta_fin);
        }
        else {
            printf("%s:\n", etiqueta_si_no);
        }

        break;
    }

    case AST_MIENTRAS: {
        char condicion[TAM_VALOR];
        char etiqueta_inicio[TAM_VALOR];
        char etiqueta_fin[TAM_VALOR];

        nueva_etiqueta(
            etiqueta_inicio,
            sizeof(etiqueta_inicio)
        );

        nueva_etiqueta(
            etiqueta_fin,
            sizeof(etiqueta_fin)
        );

        printf("%s:\n", etiqueta_inicio);

        generar_expresion(
            nodo->izquierda,
            condicion,
            sizeof(condicion)
        );

        printf(
            "ifFalso %s goto %s\n",
            condicion,
            etiqueta_fin
        );

        generar_sentencia(nodo->derecha);

        printf("goto %s\n", etiqueta_inicio);
        printf("%s:\n", etiqueta_fin);

        break;
    }

    default:
        break;
    }
}

/* Punto de entrada del generador TAC. */
int tac_generar(const AST* programa) {
    if (programa == NULL) {
        return 1;
    }

    generador.temporal = 0;
    generador.etiqueta = 0;
    siguiente_ambito = 0;
    errores_tac = 0;

    ambito_actual = calloc(1, sizeof(AmbitoTAC));

    if (ambito_actual == NULL) {
        fprintf(stderr, "Error: no se pudo crear el ambito global TAC.\n");
        return 1;
    }

    generar_sentencia(programa);

    while (ambito_actual != NULL) {
        salir_ambito_tac();
    }

    return errores_tac > 0 ? 1 : 0;
}

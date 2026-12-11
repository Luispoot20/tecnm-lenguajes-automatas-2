/* codegen.c - Generador de ensamblador x86-64 AT&T. */

#include <stdio.h>
#include <string.h>

#include "compilador.h"

static int generar_expresion(const AST* nodo) {
    if (nodo == NULL) {
        return 1;
    }

    switch (nodo->tipo) {
    case AST_NUM:
        printf("    movq $%s, %%rax\n", nodo->valor);
        return 0;

    case AST_NEG:
        if (generar_expresion(nodo->izquierda) != 0) {
            return 1;
        }
        printf("    negq %%rax\n");
        return 0;

    case AST_BINARIA:
        if (generar_expresion(nodo->izquierda) != 0) {
            return 1;
        }

        printf("    pushq %%rax\n");

        if (generar_expresion(nodo->derecha) != 0) {
            return 1;
        }

        printf("    movq %%rax, %%rcx\n");
        printf("    popq %%rax\n");

        if (strcmp(nodo->valor, "+") == 0) {
            printf("    addq %%rcx, %%rax\n");
        } else if (strcmp(nodo->valor, "-") == 0) {
            printf("    subq %%rcx, %%rax\n");
        } else if (strcmp(nodo->valor, "*") == 0) {
            printf("    imulq %%rcx, %%rax\n");
        } else if (strcmp(nodo->valor, "/") == 0) {
            printf("    cqto\n");
            printf("    idivq %%rcx\n");
        } else {
            fprintf(stderr,
                "Error: operador no soportado por el generador: %s\n",
                nodo->valor);
            return 1;
        }

        return 0;

    default:
        fprintf(stderr,
            "Error: expresion no soportada por el generador.\n");
        return 1;
    }
}

static int generar_sentencia(const AST* nodo) {
    if (nodo == NULL) {
        return 1;
    }

    switch (nodo->tipo) {
    case AST_PROGRAMA:
    case AST_BLOQUE:
        for (size_t i = 0; i < nodo->cantidad_hijos; i++) {
            if (generar_sentencia(nodo->hijos[i]) != 0) {
                return 1;
            }
        }
        return 0;

    case AST_IMPRIMIR:
        if (generar_expresion(nodo->izquierda) != 0) {
            return 1;
        }

        printf("    movq %%rax, %%rsi\n");
        printf("    leaq .LC0(%%rip), %%rdi\n");
        printf("    xorl %%eax, %%eax\n");
        printf("    call printf@PLT\n");
        return 0;

    default:
        fprintf(stderr,
            "Error: sentencia no soportada por el generador.\n");
        return 1;
    }
}

int codegen_generar(const AST* programa) {
    if (programa == NULL) {
        return 1;
    }

    printf(".section .rodata\n");
    printf(".LC0:\n");
    printf("    .string \"%%ld\\n\"\n");
    printf(".text\n");
    printf(".globl main\n");
    printf(".type main, @function\n");
    printf("main:\n");
    printf("    pushq %%rbp\n");
    printf("    movq %%rsp, %%rbp\n");

    if (generar_sentencia(programa) != 0) {
        return 1;
    }

    printf("    movl $0, %%eax\n");
    printf("    popq %%rbp\n");
    printf("    ret\n");
    printf(".section .note.GNU-stack,\"\",@progbits\n");

    return 0;
}

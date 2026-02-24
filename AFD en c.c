#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_TOKEN 100

// Estados del AFD
typedef enum {
    ESTADO_INICIO,
    ESTADO_SUMA,
    ESTADO_INCREMENTO,
    ESTADO_ID,
    ESTADO_ERROR
} Estado;

// Tipos de token
typedef enum {
    TOKEN_SUMA,
    TOKEN_INCREMENTO,
    TOKEN_ID,
    TOKEN_NO_VALIDO
} TipoToken;

// Estructura para almacenar tokens
typedef struct {
    char lexema[MAX_TOKEN];
    TipoToken tipo;
    bool aceptado;
} Token;

// Función para determinar el tipo de token
TipoToken reconocer_token(const char* palabra) {
    // Verificar incremento (++)
    if (strcmp(palabra, "++") == 0) {
        return TOKEN_INCREMENTO;
    }
    
    // Verificar suma (+)
    if (strcmp(palabra, "+") == 0) {
        return TOKEN_SUMA;
    }
    
    // Verificar identificador [A-Z][a-z0-9]*
    if (strlen(palabra) > 0 && isupper(palabra[0])) {
        bool valido = true;
        for (int i = 1; i < strlen(palabra); i++) {
            if (!islower(palabra[i]) && !isdigit(palabra[i])) {
                valido = false;
                break;
            }
        }
        if (valido) {
            return TOKEN_ID;
        }
    }
    
    return TOKEN_NO_VALIDO;
}

// Función para obtener el nombre del token
const char* nombre_token(TipoToken tipo) {
    switch(tipo) {
        case TOKEN_SUMA: return "SUMA";
        case TOKEN_INCREMENTO: return "INCREMENTO";
        case TOKEN_ID: return "ID";
        default: return "NO VÁLIDO";
    }
}

// Función para tokenizar la entrada
void tokenizar_entrada(FILE* archivo, Token tokens[], int* num_tokens) {
    char c;
    char buffer[MAX_TOKEN];
    int pos = 0;
    *num_tokens = 0;
    
    while ((c = fgetc(archivo)) != EOF) {
        // Manejar operadores ++ y +
        if (c == '+') {
            // Guardar token anterior si existe
            if (pos > 0) {
                buffer[pos] = '\0';
                strcpy(tokens[*num_tokens].lexema, buffer);
                tokens[*num_tokens].tipo = reconocer_token(buffer);
                tokens[*num_tokens].aceptado = (tokens[*num_tokens].tipo != TOKEN_NO_VALIDO);
                (*num_tokens)++;
                pos = 0;
            }
            
            // Verificar si es ++
            int next = fgetc(archivo);
            if (next == '+') {
                strcpy(tokens[*num_tokens].lexema, "++");
                tokens[*num_tokens].tipo = TOKEN_INCREMENTO;
                tokens[*num_tokens].aceptado = true;
                (*num_tokens)++;
            } else {
                // Devolver el siguiente carácter si no es +
                if (next != EOF) {
                    ungetc(next, archivo);
                }
                strcpy(tokens[*num_tokens].lexema, "+");
                tokens[*num_tokens].tipo = TOKEN_SUMA;
                tokens[*num_tokens].aceptado = true;
                (*num_tokens)++;
            }
        }
        // Manejar espacios y saltos de línea
        else if (isspace(c)) {
            if (pos > 0) {
                buffer[pos] = '\0';
                strcpy(tokens[*num_tokens].lexema, buffer);
                tokens[*num_tokens].tipo = reconocer_token(buffer);
                tokens[*num_tokens].aceptado = (tokens[*num_tokens].tipo != TOKEN_NO_VALIDO);
                (*num_tokens)++;
                pos = 0;
            }
        }
        // Acumular otros caracteres
        else {
            buffer[pos++] = c;
            if (pos >= MAX_TOKEN - 1) {
                buffer[pos] = '\0';
                strcpy(tokens[*num_tokens].lexema, buffer);
                tokens[*num_tokens].tipo = TOKEN_NO_VALIDO;
                tokens[*num_tokens].aceptado = false;
                (*num_tokens)++;
                pos = 0;
            }
        }
    }
    
    // Guardar último token si existe
    if (pos > 0) {
        buffer[pos] = '\0';
        strcpy(tokens[*num_tokens].lexema, buffer);
        tokens[*num_tokens].tipo = reconocer_token(buffer);
        tokens[*num_tokens].aceptado = (tokens[*num_tokens].tipo != TOKEN_NO_VALIDO);
        (*num_tokens)++;
    }
}

int main() {
    char nombre_archivo[100];
    FILE* archivo;
    Token tokens[1000];
    int num_tokens;
    
    printf("========================================\n");
    printf("ANALIZADOR LEXICO - AFD\n");
    printf("========================================\n");
    printf("Tokens reconocidos:\n");
    printf("  +  -> SUMA\n");
    printf("  ++ -> INCREMENTO\n");
    printf("  [A-Z][a-z0-9]* -> ID\n");
    printf("========================================\n\n");
    
    printf("Ingrese el nombre del archivo de entrada: ");
    scanf("%s", nombre_archivo);
    
    archivo = fopen(nombre_archivo, "r");
    if (archivo == NULL) {
        printf("Error: No se pudo abrir el archivo '%s'\n", nombre_archivo);
        
        // Crear archivo de ejemplo
        printf("Creando archivo de ejemplo 'entrada.txt'...\n");
        archivo = fopen("entrada.txt", "w");
        if (archivo != NULL) {
            fprintf(archivo, "Variable1 + ++ OtraVar99 ++\n");
            fprintf(archivo, "x + 123 ++ NoValido +");
            fclose(archivo);
            printf("Archivo de ejemplo creado. Intente nuevamente.\n");
        }
        return 1;
    }
    
    tokenizar_entrada(archivo, tokens, &num_tokens);
    fclose(archivo);
    
    printf("\n========================================\n");
    printf("RESULTADOS DEL ANALISIS\n");
    printf("========================================\n");
    
    for (int i = 0; i < num_tokens; i++) {
        printf("%-12s %-15s -> '%s'\n",
               tokens[i].aceptado ? "✓ ACEPTADO" : "✗ NO ACEPTADO",
               tokens[i].aceptado ? nombre_token(tokens[i].tipo) : "",
               tokens[i].lexema);
    }
    
    printf("========================================\n");
    
    return 0;
}
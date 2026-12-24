#pragma once
#include "tokens.h"
#include "../utils/output_functions.h"
#include <stdio.h>

typedef struct{
    Token_type type;
    char *content;
    size_t len;
    int line;
    int col;
}Token;

void output_token_data(const Token *tok){
    printf("%s" , token_type_name(tok->type));
    if(tok->content != NULL){
        printf(" :- ");
        printf_escape_characaters_output(tok->content);
    }
    printf("\n");
}
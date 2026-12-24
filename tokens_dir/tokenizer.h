#pragma once
#include "tokens_struct.h"
#include "../utils/arena_allocator.h"
#include "../utils/vector.h"
#include "../utils/output_functions.h"

static const char arr[32][9] = {
    "if" , "do" , "int" , "for" , 
    "char" , "long" , "void" , "enum" , "else" , "case" , "auto" , "goto" ,
    "short" , "float" , "union" , "while" , "break" , "const" ,
    "double" , "signed" , "struct" , "switch" , "return" , "static" , "extern" , "sizeof" ,
    "typedef" , "default" , "unsigned" , "continue" , "register" , "volatile"
};
static const Token_type tok_Arr[32] = {
    TOK_IF , TOK_DO , TOK_INT , TOK_FOR ,
    TOK_CHAR , TOK_LONG , TOK_VOID , TOK_ENUM , TOK_ELSE , TOK_CASE , TOK_AUTO , TOK_GOTO ,
    TOK_SHORT , TOK_FLOAT , TOK_UNION , TOK_WHILE , TOK_BREAK , TOK_CONST ,
    TOK_DOUBLE , TOK_SIGNED , TOK_STRUCT , TOK_SWITCH , TOK_RETURN , TOK_STATIC , TOK_EXTERN , TOK_SIZEOF ,
    TOK_TYPEDEF , TOK_DEFAULT , TOK_UNSIGNED , TOK_CONTINUE , TOK_REGISTER , TOK_VOLATILE
};

typedef struct{
    char *code;
    int position;
    int line;
    int column;
    Vector Tokens;
    Arena Token_data;
}lexer;

static inline const char peek(const lexer *lex){
    return (lex->code[lex->position]);
}

static inline const int character_match(const lexer *lex , const char *str){
    char inp = peek(lex);
    return (inp != '\0'  && strchr(str , inp) != NULL);
}

static inline const char peek_next(const lexer *lex){
    if(peek(lex) == '\0'){
        return '\0';
    }
    return (lex->code[lex->position + 1]);
}

static inline const int is_at_end(const lexer *lex){
    return (peek(lex) == '\0');
}

static inline void advance(lexer *lex){
    if(!is_at_end(lex)){
        if(character_match(lex , "\n")){
            lex->line++;
            lex->column = 1;
        }
        else{
            lex->column++;
        }
        lex->position++;
    }
}

Token make_token_arena_allocated_tokens(const Token_type type, const int line , const int col, Arena *a, const size_t len){
    Token tok;
    tok.type = type;
    tok.line = line;
    tok.col = col;
    tok.len = len;
    tok.content = (char*)arena_alloc( a , tok.len + 1);
    return tok;
}

Token make_token_pre_defined_tokens(const Token_type type , const lexer *lex){
    Token tok;
    tok.type = type;
    tok.line = lex->line;
    tok.col = lex->column;
    tok.content = NULL;
    tok.len = 0;
    return tok;
}

static inline const int is_octal_digit(const char c){
    return (c -'0' < 8 && c-'0' >= 0);
}

static inline const int is_hexadecimal_digit(const char c){
    return ((c - '0' <= 9 && c - '0' >= 0) || (c - 'a' >= 0 && c - 'f' <=0) || (c - 'A' >= 0 && c - 'F' <=0 ));
}

static inline const int hexadecimal_digit_val(const char c){
    if(c - '0' <= 9 && c - '0' >= 0){
        return (c - '0');
    }
    else if(c - 'a' >= 0 && c - 'f' <=0){
        return (c - 'a') + 10;
    }
    else{
        return (c - 'A') + 10;
    }
}

static inline const int is_alphabatical(const char c){
    return ((c <= 'z' && c>= 'a') || (c <= 'Z' && c >= 'A'));
}

static inline const int is_numeric(const char c){
    return (c - '0' >= 0 && c -'9' <= 0);
}

static inline const int is_valid_Exponential_start(const lexer *lex){
    return (character_match(lex , "eE") && (is_numeric(peek_next(lex)) || ((peek_next(lex) == '+' || peek_next(lex) == '-') && is_numeric(lex->code[lex->position + 2]))));
}

static inline const int is_valid_hexadecimal_start(const lexer *lex){
    return character_match(lex, "0") && (peek_next(lex) == 'x' || peek_next(lex) == 'X') && is_hexadecimal_digit(lex->code[lex->position + 2]);
}

static inline const int is_valid_suffix_for_number(const lexer *lex){
    char current = peek(lex);
    char next = peek_next(lex);
    if(current == 'u' || current == 'U'){
        return 1;
    }
    if((current == 'l' && next == 'l') || (current == 'L' && next == 'L')){
        return 2;
    }
    if(current == 'f' || current == 'F'){
        return 3;
    }
    if((current == 'l' && next == 'L') || (current == 'L' && next == 'l')){
        disp_error(lex->code , lex->line , lex->column , lex->position , 3 , "invalid suffix 'lL/Ll' on integer literal; for long long both letters must have the same case (ll or LL)");
    }
    else if(current == 'l' || current == 'L'){
        return 4;
    }
    return 0;
}

void add_char_to_vector(const lexer *lex , Vector *v){
    char c = peek(lex);
    push_vector(v , &c);
}

void check_for_identifier(lexer *lex , const int identifier_len , const int starting_pos , const int range_start , const int range_end , int *is_keyword){
    for(int i = range_start ; i < range_end ; i++){
        if(!memcmp(arr[i] , &lex->code[starting_pos] , identifier_len)){
            Token temp = make_token_pre_defined_tokens(tok_Arr[i] , lex);
            temp.col -= identifier_len;
            temp.col++;
            push_vector(&lex->Tokens , &temp);
            *is_keyword = 1;
            break;
        }
    }
}

void make_and_insert_char_token(lexer *lex , const int start_col , const int start_pos , const unsigned char c){
    advance(lex);
    if(!character_match(lex , "'")){
        int forgot_closing_quote = 1;
        while((!character_match(lex , "\n")) && (!is_at_end(lex))){
            if(character_match(lex , "'")){
                forgot_closing_quote = 0;
                break;
            }
            advance(lex);
        }
        if(forgot_closing_quote){
            disp_error(lex->code , lex->line , start_col , start_pos , 3 , "expected a closing ' after the character");
        }
        else{
            disp_error(lex->code , lex->line , start_col , start_pos, 3 , "a character literal holds exactly one character, but this one has more; for text, use a string with double quotes like \"ab\"");
        }
    }
    Token char_token = make_token_arena_allocated_tokens(TOK_CHAR_LIT, lex->line , start_col , &lex->Token_data , 1);
    memcpy(char_token.content, &c , 1);
    char_token.content[1] = '\0';
    push_vector(&lex->Tokens , &char_token);
    advance(lex);
}

unsigned char escape_sequence_switch_statement(lexer *lex, const int start_line){
    unsigned char c;
    switch (peek(lex)){
        case 'n':
            c ='\n';
            break;
        case 't':
            c = '\t';
            break;
        case 'r':
            c = '\r';
            break;
        case '\\':
            c = '\\';
            break;
        case '"':
            c = '"';
            break;
        case '\'':
            c = '\'';
            break;
        case '?':
            c = '\?';
            break;
        case 'a':
            c = '\a';
            break;
        case 'b':
            c = '\b';
            break;
        case 'f':
            c = '\f';
            break;
        case 'v':
            c = '\v';
            break;
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':{
            int sum = 0;
            int i = 0;
            while(i < 3 && is_octal_digit(peek(lex))){
                sum *= 8;
                sum += peek(lex) - '0';
                if(is_octal_digit(peek_next(lex)) && i < 2){      
                    advance(lex);
                }
                else{
                    break;
                }
                i++;
            }
            if(sum <= 255){
                c = sum;
            }
            else{
                disp_error(lex->code , start_line , lex->column - i - 1 , lex->position ,3 ,  "Octal escape value = %d , is out of range, (a char can hold 0 to 255, so the max is \\377)" , sum);
            }
            break;
        }                        
        case 'x':{
            int sum = 0;
            int i = 0;
            advance(lex);
            int leading_0 = 1;
            if(!is_hexadecimal_digit(peek(lex))){
                disp_error(lex->code , start_line , lex->column - 1 , lex->position , 3 , "\\x must be followed by at least one hex digit (0-9, a-f) , %c is not a valid hexadecimal digit" , peek(lex));
            }
            while(is_hexadecimal_digit(peek(lex)) && i < 2){
                if(leading_0){
                    if(character_match(lex , "0")){
                        if(is_hexadecimal_digit(peek_next(lex))){
                            advance(lex);
                        }
                        else{
                            break;
                        }
                        continue;
                    }
                    else{
                        leading_0 = 0;
                        continue;
                    }
                }
                else{
                    sum *= 16;
                    sum += hexadecimal_digit_val(peek(lex));
                    if(is_hexadecimal_digit(peek_next(lex)) && i < 1){
                        advance(lex);
                    }
                    else{
                        break;
                    }
                    i++;
                }
            }
            if(i == 1 && is_hexadecimal_digit(peek_next(lex))){
                disp_error(lex->code , start_line , lex->column , lex->position , 3 , "a hex escape can have at most 2 significant hex digits (leading zeros don't count), and \\x keeps reading until it finds a character that isn't a hex digit; to write text right after it, split the string there");
            }
            c = sum;
            break;
        }
        default:
            disp_error(lex->code , start_line , lex->column - 1 , lex->position , 3 , "unknown escape sequence \\%c" , peek(lex));
            break;
    }
    return c;
}

lexer *tokenizer(char *source){
    lexer *lex = (lexer *)malloc(sizeof(lexer));
    lex->code = source;
    lex->position = 0;
    lex->line = 1;
    lex->column = 1;
    initialize_vector( &lex->Tokens , sizeof(Token));

    initialize_arena(&lex->Token_data);

    while(!is_at_end(lex)){

        //for strings
        if(character_match(lex , "\"")){
            int start_line = lex->line;
            int start_col = lex->column;
            int start_pos = lex->position;
            advance(lex);
            Vector string_data;
            initialize_vector(&string_data , 1);
            while(1){
                //if it ended
                if(is_at_end(lex)){
                    disp_error(lex->code , start_line , start_col , start_pos , 3 , "String starts here but is never closed ,(did you forget a closing quote?)");
                }
                //for escape sequences
                else if(character_match(lex , "\\")){
                    advance(lex);
                    if(is_at_end(lex)){
                        disp_error(lex->code , lex->line , lex->column - 1 , lex->position - 1 , 3, "file ends right after a backslash, the file may be cut off");
                    }
                    unsigned char c;
                    c = escape_sequence_switch_statement(lex , start_line);
                    push_vector(&string_data , &c);
                    advance(lex);
                }
                //string end
                else if(character_match(lex , "\"")){
                    Token string_token = make_token_arena_allocated_tokens(TOK_STRING , start_line , start_col , &lex->Token_data , string_data.len);
                    if(string_data.len){
                        memcpy(string_token.content , string_data.data , string_data.len);
                    }
                    string_token.content[string_data.len] = '\0';
                    push_vector(&lex->Tokens , &string_token);  
                    free_vector_mem(&string_data);
                    advance(lex);
                    break;
                }
                // line changed mid string
                else if(character_match(lex , "\n")){
                    disp_error(lex->code , start_line , start_col , start_pos , 3 , "a string can't span lines, if this one was meant to continue, close it with \" or use \\n for a line break");
                }
                //normal chars
                else{
                    add_char_to_vector(lex , &string_data);
                    advance(lex);
                }
            }
            continue;
        }

        // for whitespaces
        if(character_match(lex , " \t\r\n\f\v")){
            advance(lex);
            continue;
        }

        // for single instance character 
        if(character_match(lex , "(){}[];,~?:#")){
            Token temp;
            switch (peek(lex)){
            case '(':
                temp = make_token_pre_defined_tokens(TOK_OPEN_ROUND , lex);
                push_vector(&lex->Tokens , &temp);
                break;
            case ')':
                temp = make_token_pre_defined_tokens(TOK_CLOSE_ROUND , lex);
                push_vector(&lex->Tokens , &temp);
                break;
            case '{':
                temp = make_token_pre_defined_tokens(TOK_OPEN_CURLY , lex);
                push_vector(&lex->Tokens , &temp);
                break;
            case '}':
                temp = make_token_pre_defined_tokens(TOK_CLOSE_CURLY , lex);
                push_vector(&lex->Tokens , &temp);
                break;
            case '[':
                temp = make_token_pre_defined_tokens(TOK_OPEN_SQUARE , lex);
                push_vector(&lex->Tokens , &temp);
                break;
            case ']':
                temp = make_token_pre_defined_tokens(TOK_CLOSE_SQUARE , lex);
                push_vector(&lex->Tokens , &temp);
                break;
            case ';':
                temp = make_token_pre_defined_tokens(TOK_SEMICOLON , lex);
                push_vector(&lex->Tokens , &temp);
                break;
            case ',':
                temp = make_token_pre_defined_tokens(TOK_COMMA , lex);
                push_vector(&lex->Tokens , &temp);
                break;
            case '~':
                temp = make_token_pre_defined_tokens(TOK_TILDE , lex);
                push_vector(&lex->Tokens , &temp);
                break;
            case '?':
                temp = make_token_pre_defined_tokens(TOK_QUESTION , lex);
                push_vector(&lex->Tokens , &temp);
                break;
            case ':':
                temp = make_token_pre_defined_tokens(TOK_COLON, lex);
                push_vector(&lex->Tokens , &temp);
                break;
            case '#':
                temp = make_token_pre_defined_tokens(TOK_HASH , lex);
                push_vector(&lex->Tokens , &temp);
                break;
            default:
                break;
            }
            advance(lex);
            continue;
        }

        //for single line comments
        if(character_match(lex , "/") && peek_next(lex) == '/'){
            while(peek(lex) != '\n' && !is_at_end(lex)){
                advance(lex);
            }
            continue;
        }

        //for multi line comments
        if(character_match(lex , "/")  && peek_next(lex) == '*'){
            int start_line = lex->line;
            int start_col = lex->column; 
            int start_pos = lex->position;
            advance(lex);
            advance(lex);
            while((peek(lex) != '*' || peek_next(lex) != '/') && !is_at_end(lex)){
                advance(lex);
            }
            if(is_at_end(lex)){
                disp_error(lex->code ,start_line , start_col , start_pos , 3 , "Multi line comment started but never close (did you forget a missing \"*\\\"?)" );
            }
            advance(lex);
            advance(lex);
            continue;
        }

        //for integers and floats
        if(is_numeric(peek(lex)) || (character_match(lex , ".") && is_numeric(peek_next(lex)))){
            int is_float = 0;
            int is_exponenet = 0;
            int is_hexadecimal = 0;
            int start_col = lex->column;
            int suffix_added = 0;
            int starting_pos = lex->position;
            int number_length = 0;
            while(is_numeric(peek(lex)) || (!is_float && character_match(lex, "."))  || (!is_exponenet && is_valid_Exponential_start(lex)) || (is_hexadecimal && is_hexadecimal_digit(peek(lex))) || ( !suffix_added &&  is_valid_suffix_for_number(lex))){
                
                number_length++;
                
                int valid_suffix_val = is_valid_suffix_for_number(lex);

                if(valid_suffix_val && !(valid_suffix_val == 3 && is_hexadecimal)){
                    suffix_added = 1;
                    switch (valid_suffix_val){
                    case 3:
                        advance(lex);
                        break;
                    case 4:
                        advance(lex);
                        if(is_valid_suffix_for_number(lex) == 1){
                            number_length++;
                            advance(lex);
                        }
                        break;
                    case 2:
                        advance(lex);
                        number_length++;
                        advance(lex);
                        if(is_valid_suffix_for_number(lex) == 1){
                            number_length++;
                            advance(lex);
                        }
                        break;
                    case 1:
                        advance(lex);
                        if(is_valid_suffix_for_number(lex) == 4){
                            number_length++;
                            advance(lex);
                        }
                        else if(is_valid_suffix_for_number(lex) == 2){
                            number_length++;
                            advance(lex);
                            number_length++;
                            advance(lex);
                        }
                        break;
                    }
                    break;
                }
                else{
                    if(number_length == 1 && is_valid_hexadecimal_start(lex)){
                        is_hexadecimal = 1;
                        number_length++;
                        advance(lex);
                        number_length++;
                        advance(lex);
                    }

                    if(character_match(lex , ".")){
                        is_float = 1;
                    }
                
                    if(is_valid_Exponential_start(lex) && !is_hexadecimal){
                        is_exponenet = 1;
                        is_float = 1;
                        if(peek_next(lex) == '+' || peek_next(lex) == '-'){
                            advance(lex);
                            number_length++;
                        }
                    }
                
                    advance(lex);
                }
            }
            Token_type type = TOK_INT_LIT;
            if(is_float){
                type = TOK_FLOAT_LIT;
            }
            Token numeric_token = make_token_arena_allocated_tokens(type , lex->line , start_col , &lex->Token_data , number_length);
            memcpy(numeric_token.content , &lex->code[starting_pos] , number_length);
            numeric_token.content[number_length] = '\0';
            push_vector(&lex->Tokens , &numeric_token);
            continue;
        }

        // for characters which are present in multiple tokens
        if(character_match(lex , "+-*/%=!<>&|^.")){
            Token temp;
            switch(peek(lex)){
                case '+':
                    if(peek_next(lex) == '+'){
                        temp = make_token_pre_defined_tokens(TOK_PLUS_PLUS , lex);
                        push_vector(&lex->Tokens , &temp);
                        advance(lex);
                    }
                    else if(peek_next(lex) == '='){
                        temp = make_token_pre_defined_tokens(TOK_PLUS_EQUALS , lex);
                        push_vector(&lex->Tokens , &temp);
                        advance(lex);
                    }
                    else{
                        temp = make_token_pre_defined_tokens(TOK_PLUS , lex);
                        push_vector(&lex->Tokens , &temp);
                    }
                    break;
                case '-':
                    if(peek_next(lex) == '-'){
                        temp = make_token_pre_defined_tokens(TOK_MINUS_MINUS , lex);
                        push_vector(&lex->Tokens , &temp);
                        advance(lex);
                    }
                    else if(peek_next(lex) == '='){
                        temp = make_token_pre_defined_tokens(TOK_MINUS_EQUALS , lex);
                        push_vector(&lex->Tokens , &temp);
                        advance(lex);
                    }
                    else if(peek_next(lex) == '>'){
                        temp = make_token_pre_defined_tokens(TOK_ARROW , lex);
                        push_vector(&lex->Tokens , &temp);
                        advance(lex);
                    }
                    else{
                        temp = make_token_pre_defined_tokens(TOK_MINUS , lex);
                        push_vector(&lex->Tokens , &temp);
                    }
                    break;
                case '*':
                    if(peek_next(lex) == '='){
                        temp = make_token_pre_defined_tokens(TOK_STAR_EQUALS , lex);
                        push_vector(&lex->Tokens , &temp);
                        advance(lex);
                    }
                    else{
                        temp = make_token_pre_defined_tokens(TOK_STAR , lex);
                        push_vector(&lex->Tokens , &temp);
                    }
                    break;
                case '/':
                    if(peek_next(lex) == '='){
                        temp = make_token_pre_defined_tokens(TOK_SLASH_EQUALS , lex);
                        push_vector(&lex->Tokens , &temp);
                        advance(lex);
                    }
                    else{
                        temp = make_token_pre_defined_tokens(TOK_SLASH , lex);
                        push_vector(&lex->Tokens , &temp);
                    }
                    break;
                case '%':
                    if(peek_next(lex) == '='){
                        temp = make_token_pre_defined_tokens(TOK_PERCENT_EQUALS , lex);
                        push_vector(&lex->Tokens , &temp);
                        advance(lex);
                    }
                    else{
                        temp = make_token_pre_defined_tokens(TOK_PERCENT , lex);
                        push_vector(&lex->Tokens , &temp);
                    }
                    break;
                case '=':
                    if(peek_next(lex) == '='){
                        temp = make_token_pre_defined_tokens(TOK_EQUALS , lex);
                        push_vector(&lex->Tokens , &temp);
                        advance(lex);
                    }
                    else{
                        temp = make_token_pre_defined_tokens(TOK_ASSIGN , lex);
                        push_vector(&lex->Tokens , &temp);
                    }
                    break;
                case '!':
                    if(peek_next(lex) == '='){
                        temp = make_token_pre_defined_tokens(TOK_NOT_EQUALS , lex);
                        push_vector(&lex->Tokens , &temp);
                        advance(lex);
                    }
                    else{
                        temp = make_token_pre_defined_tokens(TOK_NOT , lex);
                        push_vector(&lex->Tokens , &temp);
                    }
                    break;
                case '<':
                    if(peek_next(lex) == '='){
                        temp = make_token_pre_defined_tokens(TOK_LESS_EQUAL , lex);
                        push_vector(&lex->Tokens , &temp);
                        advance(lex);
                    }
                    else if(peek_next(lex) == '<'){
                        if(lex->code[lex->position + 2] == '='){
                            temp = make_token_pre_defined_tokens(TOK_LSHIFT_EQUALS , lex);
                            push_vector(&lex->Tokens , &temp);
                            advance(lex);
                            advance(lex);
                        }
                        else{
                            temp = make_token_pre_defined_tokens(TOK_LEFT_SHIFT , lex);
                            push_vector(&lex->Tokens , &temp);
                            advance(lex);
                        }
                    }
                    else{
                        temp = make_token_pre_defined_tokens(TOK_LESS , lex);
                        push_vector(&lex->Tokens , &temp);
                    }
                    break;
                case '>':
                    if(peek_next(lex) == '='){
                        temp = make_token_pre_defined_tokens(TOK_GREATER_EQUAL , lex);
                        push_vector(&lex->Tokens , &temp);
                        advance(lex);
                    }
                    else if(peek_next(lex) == '>'){
                        if(lex->code[lex->position + 2] == '='){
                            temp = make_token_pre_defined_tokens(TOK_RSHIFT_EQUALS , lex);
                            push_vector(&lex->Tokens , &temp);
                            advance(lex);
                            advance(lex);
                        }
                        else{
                            temp = make_token_pre_defined_tokens(TOK_RIGHT_SHIFT , lex);
                            push_vector(&lex->Tokens , &temp);
                            advance(lex);
                        }
                    }
                    else{
                        temp = make_token_pre_defined_tokens(TOK_GREATER , lex);
                        push_vector(&lex->Tokens , &temp);
                    }
                    break;
                case '&':
                    if(peek_next(lex) == '&'){
                        temp = make_token_pre_defined_tokens(TOK_AND_AND , lex);
                        push_vector(&lex->Tokens , &temp);
                        advance(lex);
                    }
                    else if(peek_next(lex) == '='){
                        temp = make_token_pre_defined_tokens(TOK_AND_EQUALS , lex);
                        push_vector(&lex->Tokens , &temp);
                        advance(lex);
                    }
                    else{
                        temp = make_token_pre_defined_tokens(TOK_AMPERSAND , lex);
                        push_vector(&lex->Tokens , &temp);
                    }
                    break;
                case '|':
                    if(peek_next(lex) == '|'){
                        temp = make_token_pre_defined_tokens(TOK_OR_OR , lex);
                        push_vector(&lex->Tokens , &temp);
                        advance(lex);
                    }
                    else if(peek_next(lex) == '='){
                        temp = make_token_pre_defined_tokens(TOK_OR_EQUALS , lex);
                        push_vector(&lex->Tokens , &temp);
                        advance(lex);
                    }
                    else{
                        temp = make_token_pre_defined_tokens(TOK_PIPE , lex);
                        push_vector(&lex->Tokens , &temp);
                    }
                    break;
                case '^':
                    if(peek_next(lex) == '='){
                        temp = make_token_pre_defined_tokens(TOK_XOR_EQUALS , lex);
                        push_vector(&lex->Tokens , &temp);
                        advance(lex);
                    }
                    else{
                        temp = make_token_pre_defined_tokens(TOK_CARET , lex);
                        push_vector(&lex->Tokens , &temp);
                    }
                    break;
                case '.':
                    if(peek_next(lex) == '.'  && lex->code[lex->position + 2] == '.'){
                        temp = make_token_pre_defined_tokens(TOK_ELLIPSIS , lex);
                        push_vector(&lex->Tokens , &temp);
                        advance(lex);
                        advance(lex);
                    }
                    else{
                        temp = make_token_pre_defined_tokens(TOK_DOT , lex);
                        push_vector(&lex->Tokens , &temp);
                    }
                    break;
                default:
                    break;
            }
            advance(lex);
            continue;
        }
    
        //for identifiers and keywords
        if(is_alphabatical(peek(lex)) || peek(lex) == '_'){
            int starting_pos = lex->position;
            int identifier_len = 1;
            while(is_alphabatical(peek_next(lex)) || peek_next(lex) == '_' || is_numeric(peek_next(lex))){
                advance(lex);
                identifier_len++;
            }
            int is_keyword = 0;

            switch (identifier_len){
                case 2:
                    check_for_identifier(lex , identifier_len , starting_pos , 0 , 2 , &is_keyword);
                    break;
                case 3:
                    check_for_identifier(lex , identifier_len , starting_pos , 2 , 4 , &is_keyword);
                    break;
                case 4:
                    check_for_identifier(lex , identifier_len , starting_pos , 4 , 12 , &is_keyword);
                    break;
                case 5:
                    check_for_identifier(lex , identifier_len , starting_pos , 12 , 18 , &is_keyword);
                    break;
                case 6:
                    check_for_identifier(lex , identifier_len , starting_pos , 18 , 26 , &is_keyword);
                    break;
                case 7:
                    check_for_identifier(lex , identifier_len , starting_pos , 26 , 28 , &is_keyword);
                    break;
                case 8:
                    check_for_identifier(lex , identifier_len , starting_pos , 28 , 32 , &is_keyword);
                    break;
            }
            
            if(!is_keyword){
                Token temp = make_token_arena_allocated_tokens(TOK_IDENTIFIER , lex->line , lex->column - identifier_len + 1 , &lex->Token_data , identifier_len);
                memcpy(temp.content , &lex->code[starting_pos] , identifier_len);
                temp.content[identifier_len] = '\0';
                push_vector(&lex->Tokens , &temp);
            }
            advance(lex);
            continue;
        }
        
        // for chars
        if(character_match(lex , "'")){
            int start_col = lex->column;
            int start_pos = lex->position;
            advance(lex);
            unsigned char c;
            // file ended in between char declaration
            if(is_at_end(lex)){
                disp_error(lex->code , lex->line, lex->column - 1 , lex->position - 1 , 3 , "character literal starts here but the file ends before it is closed (missing a closing '?)");
            }
            //escape sequence characters
            else if(character_match(lex , "\\")){
                advance(lex);
                if(is_at_end(lex)){
                    disp_error(lex->code , lex->line , lex->column , lex->position , 3 , "file ends right after backslash, the file may be cut off");
                }  
                c = escape_sequence_switch_statement(lex , lex->line);
                make_and_insert_char_token(lex , start_col , start_pos , c);
            }
            //empty char string
            else if(character_match(lex , "'")){
                disp_error(lex->code , lex->line , lex->column ,lex->position , 3 , " ('')holds no character; a character literal needs one character between the quotes (like 'a' or '\\n')");
            }
            //for line change in between char
            else if(character_match(lex , "\n")){
                disp_error(lex->code , lex->line, start_col , start_pos , 3 , "a character can't span lines, if this one was meant to continue, close it with ' or use \\n for a line break");
            }
            //for normal chars
            else{
                c = peek(lex);
                make_and_insert_char_token(lex, start_col, start_pos, c);
            }
            continue;
        }
    
        //for unexpected characters
        else{
            disp_error(lex->code , lex->line ,lex->column , lex->position , 3 , "unexpected character");
        }
    }

    Token eof = make_token_pre_defined_tokens(TOK_EOF , lex);
    push_vector(&lex->Tokens , &eof);
    return lex;
}

void show_lexed_tokens(const lexer * lex){
    for(int i = 0 ; i < lex->Tokens.len ; i++){
        output_token_data((Token *)get_element(&lex->Tokens,i));
    }
}

void free_lexer_memory(lexer *lex){
    free_arena(&lex->Token_data);
    free_vector_mem(&lex->Tokens);
    free(lex);
}

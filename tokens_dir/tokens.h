#pragma once
typedef enum{
    TOK_EOF,
 
    // literals and names
    TOK_INT_LIT,
    TOK_FLOAT_LIT,
    TOK_CHAR_LIT,
    TOK_STRING,
    TOK_IDENTIFIER,
 
    // brackets
    TOK_OPEN_ROUND,
    TOK_CLOSE_ROUND,
    TOK_OPEN_CURLY,
    TOK_CLOSE_CURLY,
    TOK_OPEN_SQUARE,
    TOK_CLOSE_SQUARE,
 
    // comparison
    TOK_ASSIGN,          // =
    TOK_EQUALS,          // ==
    TOK_NOT_EQUALS,      // !=
    TOK_LESS,
    TOK_LESS_EQUAL,
    TOK_GREATER,
    TOK_GREATER_EQUAL,
 
    // logical
    TOK_AND_AND,         // &&
    TOK_OR_OR,           // ||
    TOK_NOT,            // !
 
    // symbols
    TOK_HASH,
    TOK_COLON,
    TOK_SEMICOLON,
    TOK_QUESTION,
    TOK_COMMA,
    TOK_DOT,
    TOK_ARROW,           // ->
    TOK_ELLIPSIS,        // ...
 
    // arithmetic
    TOK_PLUS,
    TOK_MINUS,
    TOK_STAR,
    TOK_SLASH,
    TOK_PERCENT,
    TOK_PLUS_PLUS,
    TOK_MINUS_MINUS,
 
    // bitwise
    TOK_AMPERSAND,       // &
    TOK_PIPE,            // |
    TOK_CARET,           // ^
    TOK_TILDE,           // ~
    TOK_LEFT_SHIFT,      // <<
    TOK_RIGHT_SHIFT,     // >>
 
    // compound assignment
    TOK_PLUS_EQUALS,
    TOK_MINUS_EQUALS,
    TOK_STAR_EQUALS,
    TOK_SLASH_EQUALS,
    TOK_PERCENT_EQUALS,
    TOK_AND_EQUALS,
    TOK_OR_EQUALS,
    TOK_XOR_EQUALS,
    TOK_LSHIFT_EQUALS,
    TOK_RSHIFT_EQUALS,
 
    // keywords: types
    TOK_INT,
    TOK_CHAR,
    TOK_SHORT,
    TOK_LONG,
    TOK_FLOAT,
    TOK_DOUBLE,
    TOK_VOID,
    TOK_SIGNED,
    TOK_UNSIGNED,
 
    // keywords: compound types
    TOK_STRUCT,
    TOK_UNION,
    TOK_ENUM,
    TOK_TYPEDEF,
 
    // keywords: control flow
    TOK_IF,
    TOK_ELSE,
    TOK_FOR,
    TOK_WHILE,
    TOK_DO,
    TOK_SWITCH,
    TOK_CASE,
    TOK_DEFAULT,
    TOK_BREAK,
    TOK_CONTINUE,
    TOK_GOTO,
    TOK_RETURN,
 
    // keywords: storage and qualifiers
    TOK_STATIC,
    TOK_EXTERN,
    TOK_VOLATILE,
    TOK_REGISTER,
    TOK_AUTO,
    TOK_CONST,
 
    // keywords: other
    TOK_SIZEOF,
}Token_type;

const char *token_type_name(Token_type type){
    switch(type){
        case TOK_EOF: 
            return "TOK_EOF";

        // literals and names
        case TOK_INT_LIT: 
            return "TOK_INT_LIT";
        case TOK_FLOAT_LIT: 
            return "TOK_FLOAT_LIT";
        case TOK_CHAR_LIT: 
            return "TOK_CHAR_LIT";
        case TOK_STRING: 
            return "TOK_STRING";
        case TOK_IDENTIFIER: 
            return "TOK_IDENTIFIER";

        // brackets
        case TOK_OPEN_ROUND: 
            return "TOK_OPEN_ROUND";
        case TOK_CLOSE_ROUND: 
            return "TOK_CLOSE_ROUND";
        case TOK_OPEN_CURLY: 
            return "TOK_OPEN_CURLY";
        case TOK_CLOSE_CURLY: return 
            "TOK_CLOSE_CURLY";
        case TOK_OPEN_SQUARE: 
            return "TOK_OPEN_SQUARE";
        case TOK_CLOSE_SQUARE: 
            return "TOK_CLOSE_SQUARE";

        // comparison
        case TOK_ASSIGN: 
            return "TOK_ASSIGN";
        case TOK_EQUALS: 
            return "TOK_EQUALS";
        case TOK_NOT_EQUALS: 
            return "TOK_NOT_EQUALS";
        case TOK_LESS: 
            return "TOK_LESS";
        case TOK_LESS_EQUAL: 
            return "TOK_LESS_EQUAL";
        case TOK_GREATER: 
            return "TOK_GREATER";
        case TOK_GREATER_EQUAL: 
            return "TOK_GREATER_EQUAL";

        // logical
        case TOK_AND_AND: 
            return "TOK_AND_AND";
        case TOK_OR_OR: 
            return "TOK_OR_OR";
        case TOK_NOT: 
            return "TOK_NOT";

        // symbols
        case TOK_HASH: 
            return "TOK_HASH";
        case TOK_COLON: 
            return "TOK_COLON";
        case TOK_SEMICOLON: 
            return "TOK_SEMICOLON";
        case TOK_QUESTION: 
            return "TOK_QUESTION";
        case TOK_COMMA: 
            return "TOK_COMMA";
        case TOK_DOT: 
            return "TOK_DOT";
        case TOK_ARROW: 
            return "TOK_ARROW";
        case TOK_ELLIPSIS: 
            return "TOK_ELLIPSIS";

        // arithmetic
        case TOK_PLUS: 
            return "TOK_PLUS";
        case TOK_MINUS:     
            return "TOK_MINUS";
        case TOK_STAR: 
            return "TOK_STAR";
        case TOK_SLASH: 
            return "TOK_SLASH";
        case TOK_PERCENT: 
            return "TOK_PERCENT";
        case TOK_PLUS_PLUS: 
            return "TOK_PLUS_PLUS";
        case TOK_MINUS_MINUS: 
            return "TOK_MINUS_MINUS";

        // bitwise
        case TOK_AMPERSAND: 
            return "TOK_AMPERSAND";
        case TOK_PIPE: 
            return "TOK_PIPE";
        case TOK_CARET: 
            return "TOK_CARET";
        case TOK_TILDE: 
            return "TOK_TILDE";
        case TOK_LEFT_SHIFT: 
            return "TOK_LEFT_SHIFT";
        case TOK_RIGHT_SHIFT: 
            return "TOK_RIGHT_SHIFT";

        // compound assignment
        case TOK_PLUS_EQUALS: 
            return "TOK_PLUS_EQUALS";
        case TOK_MINUS_EQUALS: 
            return "TOK_MINUS_EQUALS";
        case TOK_STAR_EQUALS: 
            return "TOK_STAR_EQUALS";
        case TOK_SLASH_EQUALS: 
            return "TOK_SLASH_EQUALS";
        case TOK_PERCENT_EQUALS: 
            return "TOK_PERCENT_EQUALS";
        case TOK_AND_EQUALS: 
            return "TOK_AND_EQUALS";
        case TOK_OR_EQUALS: 
            return "TOK_OR_EQUALS";
        case TOK_XOR_EQUALS: 
            return "TOK_XOR_EQUALS";
        case TOK_LSHIFT_EQUALS: 
            return "TOK_LSHIFT_EQUALS";
        case TOK_RSHIFT_EQUALS: 
            return "TOK_RSHIFT_EQUALS";

        // keywords: types
        case TOK_INT: 
            return "TOK_INT";
        case TOK_CHAR: 
            return "TOK_CHAR";
        case TOK_SHORT: 
            return "TOK_SHORT";
        case TOK_LONG: 
            return "TOK_LONG";
        case TOK_FLOAT: 
            return "TOK_FLOAT";
        case TOK_DOUBLE: 
            return "TOK_DOUBLE";
        case TOK_VOID: 
            return "TOK_VOID";
        case TOK_SIGNED: 
            return "TOK_SIGNED";
        case TOK_UNSIGNED: 
            return "TOK_UNSIGNED";

        // keywords: compound types
        case TOK_STRUCT: 
            return "TOK_STRUCT";
        case TOK_UNION: 
            return "TOK_UNION";
        case TOK_ENUM: 
            return "TOK_ENUM";
        case TOK_TYPEDEF: 
            return "TOK_TYPEDEF";

        // keywords: control flow
        case TOK_IF: 
            return "TOK_IF";
        case TOK_ELSE: 
            return "TOK_ELSE";
        case TOK_FOR: 
            return "TOK_FOR";
        case TOK_WHILE: 
            return "TOK_WHILE";
        case TOK_DO: 
            return "TOK_DO";
        case TOK_SWITCH: 
            return "TOK_SWITCH";
        case TOK_CASE: 
            return "TOK_CASE";
        case TOK_DEFAULT: 
            return "TOK_DEFAULT";
        case TOK_BREAK: 
            return "TOK_BREAK";
        case TOK_CONTINUE: 
            return "TOK_CONTINUE";
        case TOK_GOTO: 
            return "TOK_GOTO";
        case TOK_RETURN: 
            return "TOK_RETURN";

        // keywords: storage and qualifiers
        case TOK_STATIC: 
            return "TOK_STATIC";
        case TOK_EXTERN: 
            return "TOK_EXTERN";
        case TOK_VOLATILE: 
            return "TOK_VOLATILE";
        case TOK_REGISTER: 
            return "TOK_REGISTER";
        case TOK_AUTO: 
            return "TOK_AUTO";
        case TOK_CONST: 
            return "TOK_CONST";

        // keywords: other
        case TOK_SIZEOF: 
            return "TOK_SIZEOF";
    }
    return "TOK_UNKNOWN";
}

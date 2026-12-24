#include "tokens_dir/tokenizer.h"

char* read_user_file(const char *user_file){
    FILE *file_code = fopen(user_file,"rb");
    if(file_code == NULL){
        fprintf(stderr, "Error oepning source file: file not found");
        exit(4);
    }
    fseek(file_code,0,SEEK_END);
    long long file_len=ftell(file_code);
    fseek(file_code,0,SEEK_SET);

    char *buffer = malloc(file_len + 1);
    if(buffer == NULL){
        fprintf(stderr, "Internal Error :- Memory allocation failed: Out of memory");
        fclose(file_code);
        exit(4);
    }

    fread(buffer , 1 , file_len , file_code);
    buffer[file_len] = '\0';

    fclose(file_code);
    return buffer;
}


int main(int argc,char *argv[]){
    if(argc < 2){
        fprintf(stderr,"please include the file path to be interpreted");
        exit(4);
    }
    char *source_code = read_user_file(argv[1]);
    
    lexer *tokenized_data = tokenizer(source_code);
    if(argc >= 3 && !strcmp(argv[2],"-l")){
        show_lexed_tokens(tokenized_data);
        free_lexer_memory(tokenized_data);
    }
}
#include "lex.h"
#include <stdlib.h>
#include <stdio.h>

int main()
{
    long lSize;
    char *buffer;
    FILE* fp = fopen("test/full.pl0", "rb");


    if( !fp ) perror("blah.txt"),exit(1);
    fseek( fp , 0L , SEEK_END);
    lSize = ftell( fp );
    rewind( fp );

    /* allocate memory for entire content */
    buffer = calloc( 1, lSize+1 );
    if( !buffer ) fclose(fp),fputs("memory alloc fails",stderr),exit(1);

    /* copy the file into the buffer */
    if( 1!=fread( buffer , lSize, 1 , fp) )
    fclose(fp),free(buffer),fputs("entire read fails",stderr),exit(1);
    lexer_T* lex = init_lexer(buffer);
    
    while (1)
    {
        token_t *token = lexer_next_token(lex);
        if (token->type == TOK_EOF)
        {
            free(token->value);
            free(token);
            break;
        }
        printf("%s: %s\n", tok_to_string(token), token->value);
        free(token->value);
        free(token);
    }
    fclose(fp);
    free(buffer);
    return 0;
}
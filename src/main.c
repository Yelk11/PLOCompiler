#include "lex.h"
#include "ast.h"
#include "parse.h"
#include <stdlib.h>
#include <stdio.h>

int main(int argc, char *argv[])
{
    long lSize;
    char *buffer;
    FILE* fp = fopen(argv[1], "rb");


    if( !fp ) perror(argv[1]),exit(1);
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
    

    ast_print(parse(lex), 1);
    fclose(fp);
    free(buffer);
    return 0;
}
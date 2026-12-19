#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lsh.h"

char **lsh_split_line(char *line)
{
    size_t bufsize = LSH_TOK_BUFSIZE;
    size_t position = 0;
    char **tokens = malloc(bufsize * sizeof(*tokens));
    char *token;

    if (tokens == NULL) {
        fprintf(stderr, "lsh: allocation error\n");
        exit(EXIT_FAILURE);
    }

    for (token = strtok(line, LSH_TOK_DELIM);
         token != NULL;
         token = strtok(NULL, LSH_TOK_DELIM)) {
        if (position + 1 >= bufsize) {
            size_t new_size = bufsize * 2;
            char **new_tokens = realloc(tokens, new_size * sizeof(*tokens));

            if (new_tokens == NULL) {
                free(tokens);
                fprintf(stderr, "lsh: allocation error\n");
                exit(EXIT_FAILURE);
            }

            tokens = new_tokens;
            bufsize = new_size;
        }

        tokens[position] = token;
        position++;
    }

    tokens[position] = NULL;
    return tokens;
}

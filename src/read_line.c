#include <stdio.h>
#include <stdlib.h>

#include "lsh.h"

char *lsh_read_line(void)
{
    size_t bufsize = LSH_RL_BUFSIZE;
    size_t position = 0;
    char *buffer = malloc(bufsize);
    int c;

    if (buffer == NULL) {
        fprintf(stderr, "lsh: allocation error\n");
        exit(EXIT_FAILURE);
    }

    while ((c = getchar()) != EOF && c != '\n') {
        if (position + 1 >= bufsize) {
            size_t new_size = bufsize * 2;
            char *new_buffer = realloc(buffer, new_size);

            if (new_buffer == NULL) {
                free(buffer);
                fprintf(stderr, "lsh: allocation error\n");
                exit(EXIT_FAILURE);
            }

            buffer = new_buffer;
            bufsize = new_size;
        }

        buffer[position] = (char)c;
        position++;
    }

    /* A bare EOF means there is no more input at all. */
    if (c == EOF && position == 0) {
        free(buffer);
        return NULL;
    }

    buffer[position] = '\0';
    return buffer;
}

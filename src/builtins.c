#include <stdio.h>
#include <unistd.h>

#include "lsh.h"

const char *const builtin_str[] = {
    "cd",
    "help",
    "exit",
};

int (*const builtin_func[])(char **) = {
    lsh_cd,
    lsh_help,
    lsh_exit,
};

int lsh_num_builtins(void)
{
    return (int)(sizeof(builtin_str) / sizeof(builtin_str[0]));
}

int lsh_cd(char **args)
{
    if (args[1] == NULL) {
        fprintf(stderr, "lsh: expected argument to \"cd\"\n");
    } else if (chdir(args[1]) != 0) {
        perror("lsh");
    }

    return 1;
}

int lsh_help(char **args)
{
    int i;

    (void)args;

    printf("lsh - a small Unix shell\n");
    printf("Type program names and arguments, and hit enter.\n");
    printf("The following are built in:\n");

    for (i = 0; i < lsh_num_builtins(); i++) {
        printf("  %s\n", builtin_str[i]);
    }

    printf("Use the man command for information on other programs.\n");
    return 1;
}

int lsh_exit(char **args)
{
    (void)args;
    return 0;
}

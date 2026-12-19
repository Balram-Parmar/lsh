#ifndef LSH_H
#define LSH_H

/*
 * lsh - a small Unix shell written in C.
 */

/* Initial buffer sizes and the characters that separate arguments. */
#define LSH_RL_BUFSIZE 1024
#define LSH_TOK_BUFSIZE 64
#define LSH_TOK_DELIM " \t\r\n\a"

/* Read-eval loop. Runs until a builtin returns 0 or stdin reaches EOF. */
void lsh_loop(void);

/*
 * Read one line from stdin, without the trailing newline.
 * Returns NULL when end-of-file is reached before any input.
 */
char *lsh_read_line(void);

/*
 * Split a line into a NULL-terminated argument vector.
 * The array points into `line`, which is modified in place.
 * The caller owns the returned array (but not the strings).
 */
char **lsh_split_line(char *line);

/* Fork and execute an external command, then wait for it to finish. */
int lsh_launch(char **args);

/* Run a builtin if the command matches, otherwise launch an external program. */
int lsh_execute(char **args);

/* Builtin commands. Each returns 1 to keep the shell running, 0 to exit. */
int lsh_cd(char **args);
int lsh_help(char **args);
int lsh_exit(char **args);

/* Number of entries in the builtin tables. */
int lsh_num_builtins(void);

extern const char *const builtin_str[];
extern int (*const builtin_func[])(char **);

#endif /* LSH_H */

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "allocator.h"
#include "stats.h"

#define LINE_LEN 256
#define MAX_ARGS 5
#define DELIMS " \t\r\n"

/* Accept only a whole, positive decimal number. */
static int parse_size(const char *text, long long *out)
{
    char *end;
    long long value;

    if (!isdigit((unsigned char)text[0]))
        return 0;
    errno = 0;
    value = strtoll(text, &end, 10);
    if (errno == ERANGE || *end != '\0' || value <= 0)
        return 0;
    *out = value;
    return 1;
}

static void uppercase(char *s)
{
    for (; *s != '\0'; s++)
        *s = (char)toupper((unsigned char)*s);
}

static void handle_request(Memory *m, char *args[])
{
    long long size;
    char strategy;

    if (strlen(args[1]) >= NAME_LEN) {
        printf("Error: process name is too long\n");
        return;
    }
    if (!parse_size(args[2], &size)) {
        printf("Error: size must be a positive integer\n");
        return;
    }
    uppercase(args[3]);
    if (strlen(args[3]) != 1 || strchr("FBWN", args[3][0]) == NULL) {
        printf("Error: strategy must be F, B, W or N\n");
        return;
    }
    strategy = args[3][0];

    switch (memory_request(m, args[1], size, strategy)) {
    case ALLOC_OK:
        printf("Allocated %lld bytes to %s\n", size, args[1]);
        break;
    case ALLOC_NO_SPACE:
        printf("Error: insufficient memory, no hole can hold %lld bytes\n", size);
        break;
    case ALLOC_DUPLICATE:
        printf("Error: process %s already has memory\n", args[1]);
        break;
    case ALLOC_NO_HOST_MEMORY:
        printf("Error: the simulator ran out of memory\n");
        break;
    }
}

/* Returns 0 when the user wants to exit. */
static int run_command(Memory *m, char *line)
{
    char *args[MAX_ARGS];
    int count = 0;
    char *token = strtok(line, DELIMS);

    while (token != NULL && count < MAX_ARGS) {
        args[count++] = token;
        token = strtok(NULL, DELIMS);
    }
    if (count == 0)
        return 1;
    uppercase(args[0]);

    if (strcmp(args[0], "RQ") == 0 && count == 4) {
        handle_request(m, args);
    } else if (strcmp(args[0], "RL") == 0 && count == 2) {
        if (memory_release(m, args[1]))
            printf("Released memory of %s\n", args[1]);
        else
            printf("Error: process %s was not found\n", args[1]);
    } else if (strcmp(args[0], "C") == 0 && count == 1) {
        memory_compact(m);
        printf("Memory compacted\n");
    } else if (strcmp(args[0], "STAT") == 0 && count == 1) {
        print_status(m);
    } else if (strcmp(args[0], "X") == 0 && count == 1) {
        return 0;
    } else {
        printf("Error: invalid command\n");
        printf("Use: RQ <name> <size> <F|B|W|N>, RL <name>, C, STAT, X\n");
    }
    return 1;
}

int main(int argc, char *argv[])
{
    Memory memory;
    char line[LINE_LEN];
    long long size;

    if (argc != 2 || !parse_size(argv[1], &size)) {
        fprintf(stderr, "Usage: %s <memory size in bytes>\n", argv[0]);
        return EXIT_FAILURE;
    }
    if (!memory_init(&memory, size)) {
        fprintf(stderr, "Error: could not start the allocator\n");
        return EXIT_FAILURE;
    }

    for (;;) {
        printf("allocator>");
        fflush(stdout);
        if (fgets(line, sizeof line, stdin) == NULL)
            break;
        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
                ;
            printf("Error: input line is too long\n");
            continue;
        }
        if (!run_command(&memory, line))
            break;
    }

    memory_destroy(&memory);
    return EXIT_SUCCESS;
}

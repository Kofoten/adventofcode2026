#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>

static int parse_int_in_range(const char *s, int min_val, int max_val, int *out)
{
    if (s == NULL || *s == '\0' || out == NULL)
    {
        return 0;
    }

    errno = 0;
    char *end = NULL;
    long val = strtol(s, &end, 10);

    if (errno == ERANGE || end == s || *end != '\0')
    {
        return 0;
    }

    if (val < min_val || val > max_val)
    {
        return 0;
    }

    *out = (int)val;
    return 1;
}

static char *read_stdin_all(size_t *out_len)
{
    size_t cap = 4096;
    size_t len = 0;
    char *buf = malloc(cap);
    if (buf == NULL)
    {
        return NULL;
    }

    for (;;)
    {
        if (len + 1 >= cap)
        {
            size_t next_cap = cap * 2;
            char *next_buf = realloc(buf, next_cap);
            if (next_buf == NULL)
            {
                free(buf);
                return NULL;
            }
            buf = next_buf;
            cap = next_cap;
        }

        size_t n = fread(buf + len, 1, cap - len - 1, stdin);
        len += n;

        if (n == 0)
        {
            break;
        }
    }

    if (ferror(stdin))
    {
        free(buf);
        return NULL;
    }

    buf[len] = '\0';
    if (out_len != NULL)
    {
        *out_len = len;
    }
    return buf;
}

void solve_day01_part1(const char *input, size_t len);
void solve_day01_part2(const char *input, size_t len);
void solve_day02_part1(const char *input, size_t len);
void solve_day02_part2(const char *input, size_t len);
void solve_day03_part1(const char *input, size_t len);
void solve_day03_part2(const char *input, size_t len, int verbose);
void solve_day04_part1(const char *input, size_t len);
void solve_day04_part2(const char *input, size_t len);
void solve_day05_part1(const char *input, size_t len, int verbose);
void solve_day05_part2(const char *input, size_t len);
void solve_day06_part1(const char *input, size_t len, int verbose);

void solve_day07_part1(const char *input, size_t len, int verbose);

void solve_day08_part1(const char *input, size_t len);
void solve_day08_part2(const char *input, size_t len);
void solve_day09_part1(char *input, size_t len, int verbose);
void solve_day09_part2(char *input, size_t len, int verbose);
void solve_day10_part1(const char *input, size_t len);

void solve_day11_part1(const char *input, size_t len);

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        const char *appname = (argc > 0 && argv[0] != NULL) ? argv[0] : "program";
        fprintf(stderr, "%s requires 2 arguments: %s <day> <part>\n", appname, appname);
        return 1;
    }

    int day;
    if (!parse_int_in_range(argv[1], 1, 25, &day))
    {
        fprintf(stderr, "Invalid value for argument day: %s. Must be a value in range 1-25.\n", argv[1]);
        return 1;
    }

    int part;
    if (!parse_int_in_range(argv[2], 1, 2, &part))
    {
        fprintf(stderr, "Invalid value for argument part: %s. Must be a value in range 1-2.\n", argv[2]);
        return 1;
    }

    int verbose = 0;
    for (int i = 3; i < argc; i++)
    {
        if (argv[i] != NULL && (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--verbose") == 0))
        {
            verbose = 1;
        }
    }

    size_t input_len = 0;
    char *input = read_stdin_all(&input_len);
    if (input == NULL)
    {
        fprintf(stderr, "Failed to read input from stdin\n");
        return 42;
    }

    if (verbose)
    {
        printf("Read %zu bytes\n", input_len);
    }

    int key = day * 10 + part;

    switch (key)
    {
    case 11:
        solve_day01_part1(input, input_len);
        break;
    case 12:
        solve_day01_part2(input, input_len);
        break;
    case 21:
        solve_day02_part1(input, input_len);
        break;
    case 22:
        solve_day02_part2(input, input_len);
        break;
    case 31:
        solve_day03_part1(input, input_len);
        break;
    case 32:
        solve_day03_part2(input, input_len, verbose);
        break;
    case 41:
        solve_day04_part1(input, input_len);
        break;
    case 42:
        solve_day04_part2(input, input_len);
        break;
    case 51:
        solve_day05_part1(input, input_len, verbose);
        break;
    case 52:
        solve_day05_part2(input, input_len);
        break;
    case 61:
        solve_day06_part1(input, input_len, verbose);
        break;
    case 71:
        solve_day07_part1(input, input_len, verbose);
        break;
    case 81:
        solve_day08_part1(input, input_len);
        break;
    case 82:
        solve_day08_part2(input, input_len);
        break;
    case 91:
        solve_day09_part1(input, input_len, verbose);
        break;
    case 92:
        solve_day09_part2(input, input_len, verbose);
        break;
    case 101:
        solve_day10_part1(input, input_len);
        break;
    case 111:
        solve_day11_part1(input, input_len);
        break;
    default:
        fprintf(stderr, "No solution for day %d, part %d\n", day, part);
        free(input);
        return 1;
    }

    free(input);
    return 0;
}
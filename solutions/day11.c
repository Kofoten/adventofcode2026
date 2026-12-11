#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

void solve_day11_part1(const char *input, size_t len)
{
    int64_t acc = 2026;

    const char *p = input + 6;
    const char *limit = input + len;

    char operation = '\0';
    int64_t operation_val = 0;
    int64_t operation_val_sign = 1;
    char condition = '\0';
    int64_t condition_val = 0;
    int64_t condition_val_sign = 1;

    uint8_t state = 0;
    while (p < limit)
    {
        if (*p == '\n')
        {
            condition_val *= condition_val_sign;
            if (condition == '\0' || (condition == '<' && acc < condition_val) || (condition == '>' && acc > condition_val))
            {
                operation_val *= operation_val_sign;
                switch (operation)
                {
                case '+':
                    acc += operation_val;
                    break;
                case '-':
                    acc = operation_val - acc;
                    break;
                default:
                    fprintf(stderr, "Invalid operation: %c", operation);
                    break;
                }
            }

            operation = '\0';
            operation_val = 0;
            operation_val_sign = 1;
            condition = '\0';
            condition_val = 0;
            condition_val_sign = 1;
            state = 0;
            p += 7;
            continue;
        }

        switch (state)
        {
        case 0:
            if (*p == 'a')
            {
                operation = '+';
                p += 6;
            }
            else
            {
                operation = '-';
            }
            state = 1;
            continue;
        case 1:
            if (*p == ' ')
            {
                state = 2;
            }
            else if (*p == '-')
            {
                operation_val_sign = -1;
            }
            else if (*p >= '0' && *p <= '9')
            {
                operation_val = operation_val * 10 + (*p - 48);
            }
            break;
        case 2:
            if (*p == '<' || *p == '>')
            {
                condition = *p;
                state = 3;
                p += 2;
                continue;
            }
            break;
        case 3:
            if (*p == '-')
            {
                condition_val_sign = -1;
            }
            else if (*p >= '0' && *p <= '9')
            {
                condition_val = condition_val * 10 + (*p - 48);
            }
            break;
        }

        p++;
    }

    printf("%lld\n", acc);
}

void solve_day11_part2(const char *input, size_t len)
{
    int64_t acc = 2026;

    const char *p = input + 6;
    const char *limit = input + len;

    char operation = '\0';
    int64_t operation_val = 0;
    int64_t operation_val_sign = 1;
    char condition = '\0';
    int64_t condition_val = 0;
    int64_t condition_val_sign = 1;

    uint8_t state = 0;
    while (p < limit)
    {
        if (*p == '\n')
        {
            condition_val *= condition_val_sign;
            if (condition == '\0' || (condition == '<' && acc < condition_val) || (condition == '>' && acc > condition_val))
            {
                operation_val *= operation_val_sign;
                switch (operation)
                {
                case '+':
                    acc += operation_val;
                    break;
                case '-':
                    acc = operation_val - acc;
                    break;
                default:
                    fprintf(stderr, "Invalid operation: %c", operation);
                    break;
                }
            }

            operation = '\0';
            operation_val = 0;
            operation_val_sign = 1;
            condition = '\0';
            condition_val = 0;
            condition_val_sign = 1;
            state = 0;
            p += 7;
            continue;
        }

        switch (state)
        {
        case 0:
            if (*p == 'a')
            {
                operation = '+';
                p += 6;
            }
            else
            {
                operation = '-';
            }
            state = 1;
            continue;
        case 1:
            if (*p == ' ')
            {
                state = 2;
            }
            else if (*p == '-')
            {
                operation_val_sign = -1;
            }
            else if (*p >= '0' && *p <= '9')
            {
                operation_val = operation_val * 10 + (*p - 48);
            }
            break;
        case 2:
            if (*p == '<' || *p == '>')
            {
                condition = *p;
                state = 3;
                p += 2;
                continue;
            }
            break;
        case 3:
            if (*p == '-')
            {
                condition_val_sign = -1;
            }
            else if (*p >= '0' && *p <= '9')
            {
                condition_val = condition_val * 10 + (*p - 48);
            }
            break;
        }

        p++;
    }

    printf("%lld\n", acc);
}
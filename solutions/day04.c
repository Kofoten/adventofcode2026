#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

void solve_day04_part1(const char *input, size_t len)
{
    size_t instruction_count = 0;
    size_t lsi = 0;
    for (size_t i = 0; i < len; i++)
    {
        if (input[i] == '\n')
        {
            size_t ll = i - lsi;
            for (size_t j = 1; j <= ll; j++)
            {
                int valid = 1;
                for (size_t k = 0; k < ll; k++)
                {
                    if (input[lsi + k] == '?')
                    {
                        continue;
                    }

                    for (size_t p = k; p >= j; p -= j)
                    {
                        size_t s = p - j;
                        if (input[lsi + s] != '?' && input[lsi + s] != input[lsi + k])
                        {
                            valid = 0;
                            break;
                        }
                    }

                    if (!valid)
                    {
                        break;
                    }
                }

                if (valid)
                {
                    instruction_count += j;
                    break;
                }
            }

            lsi = i + 1;
        }
    }

    printf("%zu\n", instruction_count);
}

void solve_day04_part2(const char *input, size_t len)
{
    char *data = malloc(len);
    size_t nl_count = 0;

    for (size_t i = 0; i < len; i++)
    {
        if (input[i] == '\n')
        {
            nl_count++;
        }
        else
        {
            data[i - nl_count] = input[i];
        }
    }

    size_t instruction_count = 0;
    size_t data_len = len - nl_count;
    for (size_t j = 1; j <= data_len; j++)
    {
        int valid = 1;
        for (size_t k = 0; k < data_len; k++)
        {
            if (data[k] == '?')
            {
                continue;
            }

            for (size_t p = k; p >= j; p -= j)
            {
                size_t s = p - j;
                if (data[s] != '?' && data[s] != data[k])
                {
                    valid = 0;
                    break;
                }
            }

            if (!valid)
            {
                break;
            }
        }

        if (valid)
        {
            instruction_count += j;
            break;
        }
    }

    free(data);

    printf("%zu\n", instruction_count);
}
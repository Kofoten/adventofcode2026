#include <stdlib.h>
#include <stdio.h>
#include <limits.h>

void solve_day01_part1(const char *input, size_t len)
{
    const char *p = input;
    const char *limit = input + len;

    int *counters = calloc(1000, sizeof(int));

    while (p < limit)
    {
        int number = 0;
        while (p < limit && *p != '\n')
        {
            if (*p >= '0' && *p <= '9')
            {
                number = number * 10 + ((int)*p - 48);
            }
            p++;
        }

        counters[number]++;

        if (p < limit && *p == '\n')
        {
            p++;
        }
    }

    int *top_counts = calloc(3, sizeof(int));
    int *top_indicies = calloc(3, sizeof(int));
    int i;
    for (i = 0; i < 1000; i++)
    {
        int j;
        for (j = 0; j < 3; j++)
        {
            if (counters[i] > top_counts[j])
            {
                top_counts[j] = counters[i];
                top_indicies[j] = i;
                break;
            }
        }
    }

    printf("%d", top_indicies[0] * top_indicies[1] * top_indicies[2]);
    free(top_indicies);
    free(top_counts);
    free(counters);
}

void solve_day01_part2(const char *input, size_t len)
{
    const char *p = input;
    const char *limit = input + len;

    int *counters = calloc(1000, sizeof(int));

    while (p < limit)
    {
        int number = 0;
        while (p < limit && *p != '\n')
        {
            if (*p >= '0' && *p <= '9')
            {
                number = number * 10 + ((int)*p - 48);
            }
            p++;
        }

        counters[number]++;

        if (p < limit && *p == '\n')
        {
            p++;
        }
    }

    int *top_counts = calloc(3, sizeof(int));
    int *top_indicies = calloc(3, sizeof(int));
    int i;

    for (i = 0; i < 3; i++)
    {
        top_counts[i] = INT_MAX;
    }

    for (i = 0; i < 1000; i++)
    {
        if (counters[i] == 0)
        {
            continue;
        }

        int j;
        for (j = 0; j < 3; j++)
        {
            if (counters[i] < top_counts[j])
            {
                top_counts[j] = counters[i];
                top_indicies[j] = i;
                break;
            }
        }
    }

    printf("%d", top_indicies[0] * top_indicies[1] * top_indicies[2]);
    free(top_indicies);
    free(top_counts);
    free(counters);
}
#include <stdlib.h>
#include <stdio.h>
#include <limits.h>

static int *get_counts(const char *input, size_t len)
{
    const char *p = input;
    const char *limit = input + len;

    int *counts = calloc(1000, sizeof(int));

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

        counts[number]++;

        if (p < limit && *p == '\n')
        {
            p++;
        }
    }

    return counts;
}

void solve_day01_part1(const char *input, size_t len)
{
    int *counts = get_counts(input, len);

    int *top_counts = calloc(3, sizeof(int));
    int *top_indicies = calloc(3, sizeof(int));
    int i;
    for (i = 0; i < 1000; i++)
    {
        int j;
        size_t si = 0;
        for (j = 1; j < 3; j++)
        {
            if (top_counts[j] < top_counts[si])
            {
                si = j;
            }
        }

        if (counts[i] > top_counts[si])
        {
            top_counts[si] = counts[i];
            top_indicies[si] = i;
        }
    }

    printf("%d\n", top_indicies[0] * top_indicies[1] * top_indicies[2]);
    free(top_indicies);
    free(top_counts);
    free(counts);
}

void solve_day01_part2(const char *input, size_t len)
{
    int *counts = get_counts(input, len);

    int *top_counts = calloc(3, sizeof(int));
    int *top_indicies = calloc(3, sizeof(int));
    int i;

    for (i = 0; i < 3; i++)
    {
        top_counts[i] = INT_MAX;
    }

    for (i = 0; i < 1000; i++)
    {
        if (counts[i] == 0)
        {
            continue;
        }

        int j;
        size_t li = 0;
        for (j = 1; j < 3; j++)
        {
            if (top_counts[j] > top_counts[li])
            {
                li = j;
            }
        }

        if (counts[i] < top_counts[li])
        {
            top_counts[li] = counts[i];
            top_indicies[li] = i;
        }
    }

    printf("%d\n", top_indicies[0] * top_indicies[1] * top_indicies[2]);
    free(top_indicies);
    free(top_counts);
    free(counts);
}
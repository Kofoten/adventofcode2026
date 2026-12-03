#include <stdlib.h>
#include <stdio.h>

static int color_index(char c)
{
    switch (c)
    {
    case 'r':
        return 0;
    case 'o':
        return 1;
    case 'y':
        return 2;
    case 'g':
        return 3;
    case 'b':
        return 4;
    case 'v':
        return 5;
    default:
        return -1;
    }
}

static int get_dist(char pos, char tar)
{
    int p = color_index(pos);
    int t = color_index(tar);
    if (p < 0 || t < 0)
    {
        return -1;
    }

    if (p == t)
    {
        return 6;
    }
    return (t - p + 6) % 6;
}

void solve_day02_part1(const char *input, size_t len)
{
    const char *p = input;
    const char *end = input + len;

    int dist = 0;
    char current = 'r';
    while (p < end)
    {
        int d = get_dist(current, *p);
        if (d < 0)
        {
            fprintf(stderr, "Invalid operation encountered: %c\n", *p);
            return;
        }

        dist += d;
        current = *p;
        p++;
    }

    printf("%d\n", dist);
}

void solve_day02_part2(const char *input, size_t len)
{
    int counts[6] = {0};

    for (size_t i = 0; i < len; i++)
    {
        int index = color_index(input[i]);
        if (index < 0)
        {
            fprintf(stderr, "Invalid operation encountered: %c\n", input[i]);
            return;
        }

        counts[index]++;
    }

    char prev = 'r';
    int dist = 0;
    if (counts[0] > 0)
    {
        dist += counts[0] * 6;
    }

    for (int i = 5; i > 0; i--)
    {
        if (counts[i] > 0)
        {
            char target = "roygbv"[i];
            dist += get_dist(prev, target);
            dist += (counts[i] - 1) * 6;
            prev = target;
        }
    }

    printf("%d\n", dist);
}
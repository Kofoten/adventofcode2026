#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

struct point
{
    size_t x;
    size_t y;
};

struct map
{
    const char *start;
    size_t len;
};

void solve_day10_part1(const char *input, size_t len)
{
    const char *start = input;
    char prev = '\0';
    struct map maps[10];
    size_t map_count = 0;
    size_t map_len = 0;
    for (size_t i = 0; i < len; i++)
    {
        map_len++;

        if (input[i] == '\n' && prev == '\n')
        {
            maps[map_count++] = (struct map){
                .start = start,
                .len = map_len - 2};
            map_len = 0;
            start = input + i + 1;
        }
    }

    for (size_t i = 0; i < map_count; i++)
    {
        const struct map map = maps[i];
        size_t line_len = 0;
        for (; line_len < map.len && map.start[line_len] != '\n'; line_len++)
        {
        }

        const size_t line_wrap = line_len + 1;

        for (size_t j = 0; j < map.len; j++)
        {
            if (map.start[j] == 'S')
            {
                struct point *queue = malloc(map.len * sizeof(struct point));
                size_t head = 0;
                size_t tail = 0;

                size_t x = j / line_wrap;
                size_t y = j % line_wrap;

                free(queue);
            }
        }
    }
}
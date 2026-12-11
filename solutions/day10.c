#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

struct map_node
{
    size_t index;
    struct map_node *prev;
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

        prev = input[i];
    }

    maps[map_count++] = (struct map){
        .start = start,
        .len = map_len};

    size_t answer = 1;
    for (size_t i = 0; i < map_count; i++)
    {
        const struct map map = maps[i];
        size_t line_len = 0;
        for (; line_len < map.len && map.start[line_len] != '\n'; line_len++)
        {
        }

        const size_t line_wrap = line_len + 1;

        size_t instruction_count = 0;
        for (size_t j = 0; j < map.len; j++)
        {
            if (map.start[j] == 'S')
            {
                size_t *visited = calloc(map.len, sizeof(size_t));
                struct map_node *queue = malloc(map.len * sizeof(struct map_node));
                size_t head = 0;
                size_t tail = 0;

                queue[tail++] = (struct map_node){
                    .index = j,
                    .prev = NULL,
                };

                while (head < tail)
                {
                    struct map_node *curr = &queue[head++];
                    if (visited[curr->index])
                    {
                        continue;
                    }

                    visited[curr->index] = 1;

                    if (map.start[curr->index] == '@')
                    {
                        for (struct map_node *p = curr; p->prev != NULL; p = p->prev)
                        {
                            instruction_count++;
                        }
                        break;
                    }

                    if (map.start[curr->index + 1] != '#' && (curr->prev == NULL || curr->index + 1 != curr->prev->index))
                    {
                        queue[tail++] = (struct map_node){
                            .index = curr->index + 1,
                            .prev = curr,
                        };
                    }

                    if (map.start[curr->index + line_wrap] != '#' && (curr->prev == NULL || curr->index + line_wrap != curr->prev->index))
                    {
                        queue[tail++] = (struct map_node){
                            .index = curr->index + line_wrap,
                            .prev = curr,
                        };
                    }

                    if (map.start[curr->index - 1] != '#' && (curr->prev == NULL || curr->index - 1 != curr->prev->index))
                    {
                        queue[tail++] = (struct map_node){
                            .index = curr->index - 1,
                            .prev = curr,
                        };
                    }

                    if (map.start[curr->index - line_wrap] != '#' && (curr->prev == NULL || curr->index - line_wrap != curr->prev->index))
                    {
                        queue[tail++] = (struct map_node){
                            .index = curr->index - line_wrap,
                            .prev = curr,
                        };
                    }
                }

                free(queue);
                free(visited);
            }
        }

        answer *= instruction_count;
    }

    printf("%zu\n", answer);
}
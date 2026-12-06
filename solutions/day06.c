#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

static size_t read_instruction_manual(const char *input, size_t len, uint16_t *light_ids, uint16_t *light_neighbours, int verbose)
{
    size_t light_ids_count = 0;

    const char *p = input;
    const char *limit = input + len;

    uint8_t state = 0;
    uint16_t light_id = 0;
    uint16_t neighbour_id = 0;
    while (p < limit)
    {
        switch (state)
        {
        case 0:
        {
            if (*p == '-')
            {
                light_ids[light_ids_count] = light_id;
                light_ids_count++;
                state = 1;
            }
            else
            {
                if (*p >= '0' && *p <= '9')
                {
                    light_id = light_id * 10 + ((int)*p - 48);
                }
            }
            break;
        }
        case 1:
        {
            uint8_t eol = *p == '\n';
            if (*p == ',' || eol)
            {
                for (size_t i = 0; i < 4; i++)
                {
                    if (light_neighbours[neighbour_id * 4 + i] == light_id)
                    {
                        break;
                    }

                    if (light_neighbours[neighbour_id * 4 + i] == 0)
                    {
                        light_neighbours[neighbour_id * 4 + i] = light_id;
                        break;
                    }
                }

                for (size_t i = 0; i < 4; i++)
                {
                    if (light_neighbours[light_id * 4 + i] == neighbour_id)
                    {
                        break;
                    }

                    if (light_neighbours[light_id * 4 + i] == 0)
                    {
                        light_neighbours[light_id * 4 + i] = neighbour_id;
                        break;
                    }
                }

                if (eol)
                {
                    if (verbose)
                    {
                        printf("Light %d parsed.\n", light_id);
                    }
                    light_id = 0;
                    state = 0;
                }

                neighbour_id = 0;
            }
            else
            {
                if (*p >= '0' && *p <= '9')
                {
                    neighbour_id = neighbour_id * 10 + ((int)*p - 48);
                }
            }
            break;
        }
        default:
            break;
        }

        p++;
    }

    return light_ids_count;
}

void solve_day06_part1(const char *input, size_t len, int verbose)
{
    uint16_t *light_neighbours = calloc(8192, sizeof(uint16_t));
    uint16_t *light_ids = calloc(2048, sizeof(uint16_t));

    size_t light_ids_count = read_instruction_manual(input, len, light_ids, light_neighbours, verbose);

    if (verbose)
    {
        printf("Done parsing! Read %zu light charts.\n", light_ids_count);
    }

    for (size_t i = 0; i < light_ids_count; i++)
    {
        uint16_t source = light_ids[i];

        if (verbose)
        {
            printf("Preparing search for light: %d\n", source);
        }

        uint8_t edge_found = 0;
        uint16_t rays[16] = {0}; // NOTE: 0 = curr, +1 = prev, +2 & +3 = prev_neighbours
        for (size_t j = 0; j < 4; j++)
        {
            uint16_t next = light_neighbours[source * 4 + j];
            rays[j * 4] = next;
            rays[j * 4 + 1] = source;

            if (next == 0)
            {
                edge_found = 1;
                break;
            }

            size_t neighbour_count = 0;
            for (size_t k = 0; k < 4; k++)
            {
                uint16_t x = light_neighbours[source * 4 + k];
                if (x == 0 || x == next)
                {
                    continue;
                }

                for (size_t l = 0; l < 4; l++)
                {
                    uint16_t y = light_neighbours[next * 4 + l];
                    if (y == source)
                    {
                        continue;
                    }

                    for (size_t m = 0; m < 4; m++)
                    {
                        if (light_neighbours[y * 4 + m] == x)
                        {
                            rays[j * 4 + 2 + neighbour_count] = x;
                            neighbour_count++;
                        }
                    }
                }
            }
        }

        if (verbose)
        {
            printf("Searching eadges from: %d\n", source);
        }

        uint16_t steps = 1;
        while (!edge_found)
        {
            for (size_t j = 0; j < 4; j++)
            {
                uint16_t curr = rays[j * 4];
                uint16_t prev = rays[j * 4 + 1];
                uint16_t next = 0;
                uint16_t next_neighbour_1 = 0;
                uint16_t next_neighbour_2 = 0;

                for (size_t k = 0; k < 4; k++)
                {
                    uint16_t candidate = light_neighbours[curr * 4 + k];

                    if (verbose)
                    {
                        printf("Evaluating %d -> %d -> %d \n", prev, curr, candidate);
                    }

                    if (candidate == prev)
                    {
                        continue;
                    }

                    uint8_t is_turn = 0;
                    for (size_t l = 0; l < 4; l++)
                    {
                        uint16_t candidate_neighbour = light_neighbours[candidate * 4 + l];
                        if (candidate_neighbour == rays[j * 4 + 2])
                        {
                            is_turn = 1;
                            next_neighbour_1 = candidate;
                        }
                        else if (candidate_neighbour == rays[j * 4 + 3])
                        {
                            is_turn = 1;
                            next_neighbour_2 = candidate;
                        }
                    }

                    if (is_turn)
                    {
                        continue;
                    }

                    next = candidate;
                }

                rays[j * 4] = next;
                rays[j * 4 + 1] = curr;
                rays[j * 4 + 2] = next_neighbour_1;
                rays[j * 4 + 3] = next_neighbour_2;

                if (next == 0)
                {
                    edge_found = 1;
                }
            }

            steps++;
        }

        if (verbose)
        {
            printf("Edge found for %d after %d steps.\n", source, steps);
        }

        uint8_t all_are_edge = 1;
        for (size_t j = 0; j < 4; j++)
        {
            if (rays[j * 4] != 0)
            {
                all_are_edge = 0;
            }
        }

        if (all_are_edge)
        {
            printf("%d\n", light_ids[i]);
            break;
        }
    }
}

void solve_day06_part2(const char *input, size_t len, int verbose)
{
    uint16_t *light_neighbours = calloc(8192, sizeof(uint16_t));
    uint16_t *light_ids = calloc(2048, sizeof(uint16_t));

    size_t light_ids_count = read_instruction_manual(input, len, light_ids, light_neighbours, verbose);

    if (verbose)
    {
        printf("Done parsing! Read %zu light charts.\n", light_ids_count);
    }

    for (size_t i = 0; i < light_ids_count; i++)
    {
        uint16_t source = light_ids[i];

        if (verbose)
        {
            printf("Preparing search for light: %d\n", source);
        }

        uint8_t edge_found = 0;
        uint16_t rays[16] = {0}; // NOTE: 0 = curr, +1 = prev, +2 & +3 = prev_neighbours
        for (size_t j = 0; j < 4; j++)
        {
            uint16_t next = light_neighbours[source * 4 + j];
            rays[j * 4] = next;
            rays[j * 4 + 1] = source;

            if (next == 0)
            {
                edge_found = 1;
                break;
            }

            size_t neighbour_count = 0;
            for (size_t k = 0; k < 4; k++)
            {
                uint16_t x = light_neighbours[source * 4 + k];
                if (x == 0 || x == next)
                {
                    continue;
                }

                for (size_t l = 0; l < 4; l++)
                {
                    uint16_t y = light_neighbours[next * 4 + l];
                    if (y == source)
                    {
                        continue;
                    }

                    for (size_t m = 0; m < 4; m++)
                    {
                        if (light_neighbours[y * 4 + m] == x)
                        {
                            rays[j * 4 + 2 + neighbour_count] = x;
                            neighbour_count++;
                        }
                    }
                }
            }
        }

        if (verbose)
        {
            printf("Searching eadges from: %d\n", source);
        }

        while (!edge_found)
        {
            for (size_t j = 0; j < 4; j++)
            {
                uint16_t curr = rays[j * 4];
                uint16_t prev = rays[j * 4 + 1];
                uint16_t next = 0;
                uint16_t next_neighbour_1 = 0;
                uint16_t next_neighbour_2 = 0;

                for (size_t k = 0; k < 4; k++)
                {
                    uint16_t candidate = light_neighbours[curr * 4 + k];

                    if (verbose)
                    {
                        printf("Evaluating %d -> %d -> %d \n", prev, curr, candidate);
                    }

                    if (candidate == prev)
                    {
                        continue;
                    }

                    uint8_t is_turn = 0;
                    for (size_t l = 0; l < 4; l++)
                    {
                        uint16_t candidate_neighbour = light_neighbours[candidate * 4 + l];
                        if (candidate_neighbour == rays[j * 4 + 2])
                        {
                            is_turn = 1;
                            next_neighbour_1 = candidate;
                        }
                        else if (candidate_neighbour == rays[j * 4 + 3])
                        {
                            is_turn = 1;
                            next_neighbour_2 = candidate;
                        }
                    }

                    if (is_turn)
                    {
                        continue;
                    }

                    next = candidate;
                }

                rays[j * 4] = next;
                rays[j * 4 + 1] = curr;
                rays[j * 4 + 2] = next_neighbour_1;
                rays[j * 4 + 3] = next_neighbour_2;

                if (next == 0)
                {
                    edge_found = 1;
                }
            }
        }

        if (verbose)
        {
            printf("Edge found for: %d\n", source);
        }

        uint8_t all_are_edge = 1;
        for (size_t j = 0; j < 4; j++)
        {
            if (rays[j * 4] != 0)
            {
                all_are_edge = 0;
            }
        }

        if (all_are_edge)
        {
            printf("%d\n", light_ids[i]);
            break;
        }
    }
}
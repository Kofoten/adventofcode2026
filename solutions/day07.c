#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

struct node_match
{
    size_t index;
    const char *end;
};

static struct node_match starts_with(const char *limit, const char *text, const char *pattern, size_t pattern_len)
{
    const char *text_ptr = text;
    const char *pattern_ptr = pattern;
    const char *pattern_end = pattern + pattern_len;
    while (text_ptr < limit && pattern_ptr < pattern_end)
    {
        if (*text_ptr != *pattern_ptr)
        {
            break;
        }

        text_ptr++;
        pattern_ptr++;
    }

    if (pattern_ptr == pattern_end)
    {
        return (struct node_match){
            .index = SIZE_MAX,
            .end = text_ptr};
    }

    return (struct node_match){
        .index = 0,
        .end = text_ptr};
}

static struct node_match find_node_index(const char *limit, const char **nodes, size_t nodes_len, const char *name)
{
    const char *end_ptr = name;
    while (end_ptr < limit && *end_ptr != ' ' && *end_ptr != '\n' && *end_ptr != '\0')
    {
        end_ptr++;
    }

    for (size_t i = 0; i < nodes_len; i++)
    {
        const char *node_ptr = nodes[i];
        if (node_ptr == 0)
        {
            continue;
        }

        const char *name_ptr = name;
        while (name_ptr < limit && node_ptr < limit)
        {
            if (*name_ptr == ' ' || *name_ptr == '\n' || *name_ptr == '\0')
            {
                if (*node_ptr == ' ' || *node_ptr == '\n' || *node_ptr == '\0')
                {
                    return (struct node_match){
                        .index = i,
                        .end = end_ptr};
                }

                break;
            }

            if (*name_ptr != *node_ptr)
            {
                break;
            }

            name_ptr++;
            node_ptr++;
        }
    }

    return (struct node_match){
        .index = SIZE_MAX,
        .end = end_ptr};
}

static size_t read_location_instructions(const char *input, size_t len, size_t max_nodes, uint64_t *instructions)
{
    const char *p = input;
    const char *limit = input + len + 1; // NOTE: Input always contain '\0' at the index equal to len, +1 allows check on that char.

    const char **node_ptrs = calloc(max_nodes, sizeof(char *));
    size_t node_count = 0;
    size_t node_index = 0;
    uint64_t current = 0;
    uint8_t state = 0;
    while (p < limit)
    {
        if (*p == '\0')
        {
            break;
        }

        switch (state)
        {
        case 0:
        {
            struct node_match match = find_node_index(limit, node_ptrs, node_count, p);
            if (match.index == SIZE_MAX)
            {
                node_index = node_count;
                node_ptrs[node_count++] = p;
            }
            else
            {
                node_index = match.index;
            }
            p = match.end + 1;
            state = 1;
            break;
        }
        case 1:
        {
            struct node_match match = starts_with(limit, p, "is between", 10);
            if (match.index == SIZE_MAX)
            {
                current |= 1;
                p = match.end + 1;
                state = 2;
                break;
            }

            match = starts_with(limit, p, "is at", 5);
            if (match.index == SIZE_MAX)
            {
                current |= 2;
                p = match.end + 1;
                state = 3;
                break;
            }

            match = starts_with(limit, p, "is", 2);
            if (match.index == SIZE_MAX)
            {
                current |= 3;
                p = match.end + 1;
                state = 4;
                break;
            }
        }
        case 2:
        {
            size_t left = 0;
            struct node_match left_match = find_node_index(limit, node_ptrs, node_count, p);
            if (left_match.index == SIZE_MAX)
            {
                left = node_count;
                node_ptrs[node_count++] = p;
            }
            else
            {
                left = left_match.index;
            }

            size_t right = 0;
            struct node_match right_match = find_node_index(limit, node_ptrs, node_count, left_match.end + 5);
            if (right_match.index == SIZE_MAX)
            {
                right = node_count;
                node_ptrs[node_count++] = left_match.end + 5;
            }
            else
            {
                right = right_match.index;
            }

            current |= left << 16;
            current |= right << 32;
            p = right_match.end + 1;

            instructions[node_index] = current;
            current = 0;
            state = 0;
            break;
        }
        case 3:
        {
            uint16_t number = 0;
            size_t number_count = 1;
            while (p < limit)
            {
                if (*p >= '0' && *p <= '9')
                {
                    number = number * 10 + ((uint16_t)*p - 48);
                }
                else
                {
                    size_t shift = number_count * 16;
                    current |= ((uint64_t)number) << shift;
                    number = 0;
                    number_count++;
                }

                if (*p == ' ' || *p == '\n' || *p == '\0')
                {
                    break;
                }
                else
                {
                    p++;
                }
            }

            p++;
            instructions[node_index] = current;
            state = 0;
            break;
        }
        case 4:
        {
            size_t number_count = 1;
            uint8_t negative = 0;
            uint16_t number = 0;
            while (p < limit)
            {
                if (*p == '-')
                {
                    negative = 1;
                }
                else if (*p >= '0' && *p <= '9')
                {
                    number = number * 10 + ((uint16_t)*p - 48);
                }
                else if (*p == ' ' || *p == ',')
                {
                    size_t shift = number_count * 16;
                    if (negative)
                    {
                        current |= ((uint64_t)(uint16_t)(0xFFFF - number)) << shift;
                    }
                    else
                    {
                        current |= ((uint64_t)number) << shift;
                    }

                    number_count++;
                    negative = 0;
                    number = 0;
                }

                if (*p == ' ')
                {
                    break;
                }
                else
                {
                    p++;
                }
            }

            p += 6;

            size_t node = 0;
            struct node_match match = find_node_index(limit, node_ptrs, node_count, p);
            if (match.index == SIZE_MAX)
            {
                node = node_count;
                node_ptrs[node_count++] = p;
            }
            else
            {
                node = match.index;
            }

            current |= node << 48;
            instructions[node_index] = current;
            p = match.end + 1;
            state = 0;
            break;
        }
        default:
            break;
        }
    }

    free(node_ptrs);
    return node_count;
}

void solve_day07_part1(const char *input, size_t len, int verbose)
{
    const size_t max_nodes = 1024;
    uint64_t *instructions = calloc(max_nodes, sizeof(uint64_t));

    const size_t node_count = read_location_instructions(input, len, max_nodes, instructions);

    if (verbose)
    {
        printf("Read %zu nodes...\n", node_count);
    }
}
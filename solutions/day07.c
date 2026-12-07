#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

typedef struct node_match
{
    size_t index;
    const char *end;
};

static struct node_match starts_with(const char *limit, const char *text, const char *pattern, size_t pattern_len)
{
    const char *text_ptr = text;
    const char *pattern_ptr = pattern;
    const size_t pattern_end = pattern + pattern_len;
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
    const char *name_ptr;
    for (size_t i = 0; i < nodes_len; i++)
    {
        const char *node_ptr = nodes[i];
        if (node_ptr == 0)
        {
            continue;
        }

        name_ptr = name;
        while (name_ptr < limit && node_ptr < limit)
        {
            if (*name_ptr == ' ' || *name_ptr == '\n' || *name_ptr == '\0')
            {
                if (*node_ptr == ' ' || *node_ptr == '\n' || *node_ptr == '\0')
                {
                    return (struct node_match){
                        .index = i,
                        .end = name_ptr};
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
        .end = name_ptr};
}

static size_t read_location_instructions(const char *input, size_t len, size_t max_nodes, uint64_t *instructions)
{
    const char *p = input;
    const char *limit = input + len + 1; // NOTE: Input always contain '\0' at the index equal to len, +1 allows check on that char.

    char *node_ptrs = calloc(max_nodes, sizeof(char));
    size_t node_count = 0;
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
            struct node_match match = find_node_index(limit, node_ptrs, max_nodes, p);
            if (match.index == SIZE_MAX)
            {
                current = node_count;
                node_ptrs[node_count++] = p;
            }
            else
            {
                current = match.index;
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
                current |= 1 << 12;
                p = match.end + 2;
                state = 2;
                break;
            }

            match = starts_with(limit, p, "is at", 5);
            if (match.index == SIZE_MAX)
            {
                current |= 2 << 12;
                p = match.end + 2;
                state = 3;
                break;
            }

            match = starts_with(limit, p, "is", 2);
            if (match.index == SIZE_MAX)
            {
                current |= 3 << 12;
                p = match.end + 2;
                state = 4;
                break;
            }
        }
        case 2:
        {
            size_t left = 0;
            struct node_match left_match = find_node_index(limit, node_ptrs, max_nodes, p);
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
            struct node_match right_match = find_node_index(limit, node_ptrs, max_nodes, left_match.end + 5);
            if (right_match.index == SIZE_MAX)
            {
                right = node_count;
                node_ptrs[node_count++] = right_match.end + 5;
            }
            else
            {
                right = right_match.index;
            }

            current |= left << 16;
            current |= right << 32;
            p = right_match.end + 1;

            current = 0;
            state = 0;
            break;
        }
        case 3:
        {
            size_t number_count = 1;
            while (p < limit && *p != ' ' && *p == '\n' && *p != '\0')
            {
                uint16_t number = 0;
                while (p < limit && *p != ' ' && *p == '\n' && *p != '\0' && *p != ',')
                {
                    number = number * 10 + ((uint16_t)*p - 48);
                    p++;
                }

                size_t shift = number_count * 16;
                current |= ((uint64_t)number) << shift;
                number_count++;
                p++;
            }

            state = 0;
            break;
        }
        case 4:
        {
            size_t number_count = 1;
            while (p < limit && *p != ' ')
            {
                uint8_t negative = 0;
                uint16_t number = 0;
                while (p < limit && *p != ' ' && *p != ',')
                {
                    if (*p == '-')
                    {
                        negative = 1;
                    }
                    else if (*p >= '0' && *p <= '9')
                    {
                        number = number * 10 + ((uint16_t)*p - 48);
                    }
                    p++;
                }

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
                p++;
            }

            p += 5;

            size_t node = 0;
            struct node_match match = find_node_index(limit, node_ptrs, max_nodes, p);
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
            p = match.end + 1;
            state = 0;
            break;
        }
        default:
            break;
        }
    }

    free(node_ptrs);
}

void solve_day07_part1(const char *input, size_t len, int verbose)
{
    const size_t max_nodes = 1024;
    const uint64_t *instructions = calloc(max_nodes, sizeof(uint64_t));

    const size_t node_count = read_location_instructions(input, len, max_nodes, instructions);

    if (verbose)
    {
        printf("Read %zu nodes...\n", node_count);
    }
}
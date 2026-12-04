#include <stdlib.h>
#include <stdio.h>

void solve_day03_part1(const char *input, size_t len)
{
    size_t line_len;
    for (line_len = 0; line_len < len; line_len++)
    {
        if (input[line_len] == '\n')
        {
            break;
        }
    }

    int square_count = 0;
    size_t l_num = 1;
    size_t stride = (size_t)line_len + 1;
    for (size_t i = stride; i < len; i++)
    {
        switch (input[i])
        {
        case '#':
        {
            size_t l_start = (size_t)l_num * stride;
            size_t l_index = i - l_start;
            size_t offset = l_num;
            if (l_index < offset)
            {
                offset = l_index;
            }

            for (size_t j = 1; j <= offset; j++)
            {
                size_t s = stride * (l_num - j);

                size_t l = i - j;
                size_t t = s + l_index;
                size_t tl = t - j;

                if (input[l] == '#' && input[t] == '#' && input[tl] == '#')
                {
                    square_count++;
                }
            }
            break;
        }
        case '\n':
            l_num++;
            break;
        default:
            continue;
        }
    }

    printf("%d\n", square_count);
}

struct tree
{
    size_t l;
    size_t c;
};

void solve_day03_part2(const char *input, size_t len, int verbose)
{
    size_t line_len;
    for (line_len = 0; line_len < len; line_len++)
    {
        if (input[line_len] == '\n')
        {
            break;
        }
    }

    int square_count = 0;

    size_t tree_count = 0;
    struct tree *trees = malloc(len * sizeof(struct tree));

    size_t l_num = 0;
    size_t stride = (size_t)line_len + 1;
    for (size_t i = 0; i < len; i++)
    {
        switch (input[i])
        {
        case '#':
        {
            size_t l_start = (size_t)l_num * stride;
            size_t l_index = i - l_start;

            struct tree curr;
            curr.l = l_num;
            curr.c = l_index;

            for (size_t j = 0; j < tree_count; j++)
            {
                if (trees[j].c >= curr.c)
                {
                    continue;
                }

                size_t l_off = curr.l - trees[j].l;
                size_t c_off = curr.c - trees[j].c;

                if (l_off >= line_len - curr.c || l_off >= line_len - trees[j].c || c_off > curr.l || c_off > trees[j].l)
                {
                    continue;
                }

                size_t l1 = curr.l - c_off;
                size_t c1 = curr.c + l_off;
                size_t l2 = trees[j].l - c_off;
                size_t c2 = trees[j].c + l_off;

                if (c1 >= line_len || c2 >= line_len)
                {
                    continue;
                }

                size_t i1 = l1 * stride + c1;
                size_t i2 = l2 * stride + c2;

                if (input[i1] == '#' && input[i2] == '#')
                {
                    if (verbose)
                    {
                        printf("hit: curr=(%zu,%zu) prev=(%zu,%zu) p1=(%zu,%zu) p2=(%zu,%zu)\n",
                               curr.l, curr.c, trees[j].l, trees[j].c, l1, c1, l2, c2);
                    }
                    square_count++;
                }
            }

            trees[tree_count] = curr;
            tree_count++;
            break;
        }
        case '\n':
            l_num++;
            break;
        default:
            continue;
        }
    }

    free(trees);

    printf("%d\n", square_count);
}
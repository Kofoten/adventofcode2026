#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

static uint32_t replace_digits(uint32_t source, uint32_t target, uint32_t replacement)
{
    if (source == 0)
    {
        if (target == 0)
        {
            return replacement;
        }

        return source;
    }

    uint32_t p = 1;
    uint32_t t = source;
    uint32_t r = 0;
    while (t != 0)
    {
        uint32_t d = t % 10;
        if (d == target)
        {
            d = replacement;
        }
        r += p * d;
        p *= 10;
        t /= 10;
    }

    return r;
}

static uint32_t to_oct(uint32_t value)
{
    if (value == 0)
    {
        return 0;
    }

    uint32_t o = 0;
    uint32_t p = 1;
    uint32_t t = value;

    while (t > 0)
    {
        uint32_t d = t & 7;
        o += d * p;
        p *= 10;
        t >>= 3;
    }

    return o;
}

static uint32_t do_op(uint32_t op, uint32_t val)
{
    uint32_t c = (op >> 4) & 31;
    switch (op & 7)
    {
    case 0:
        return val;
    case 1:
        return val * 10 + c;
    case 2:
        return val * c;
    case 3:
    {
        if (c == 0)
        {
            return val;
        }
        return val / c;
    }
    case 4:
        return replace_digits(val, c, (op >> 16) & 31);
    case 5:
        return to_oct(val);
    case 6:
        return val / 10;
    default:
        return val;
    }
}

static int op_to_str(uint32_t op, char *buf)
{
    uint32_t c = (op >> 4) & 31;
    switch (op & 7)
    {
    case 0:
        return sprintf(buf, "");
    case 1:
        return sprintf(buf, "[%d]", c);
    case 2:
        return sprintf(buf, "[*%d]", c);
    case 3:
        return sprintf(buf, "[/%d]", c);
    case 4:
        return sprintf(buf, "[%d->%d]", c, (op >> 16) & 31);
    case 5:
        return sprintf(buf, "[oct]");
    case 6:
        return sprintf(buf, "[bksp]");
    default:
        return -1;
    }
}

void solve_day05_part1(const char *input, size_t len, int verbose)
{
    (void)input;
    (void)len;

    uint32_t ops[10] = {
        0,
        1 + (6 << 4),
        2 + (8 << 4),
        1 + (9 << 4),
        5,
        6,
        2 + (9 << 4),
        3 + (3 << 4),
        4 + (5 << 16),
        4 + (1 << 4) + (9 << 16),
    };

    uint8_t seen[10000] = {0};
    uint32_t d_count = 0;
    uint32_t gtz_count = 0;
    uint32_t val = 0;
    for (size_t i = 1; i < 10; i++)
    {
        for (size_t j = 0; j < 10; j++)
        {
            for (size_t k = 0; k < 10; k++)
            {
                uint32_t v1 = do_op(ops[i], 0);
                uint32_t v2 = do_op(ops[j], v1);
                uint32_t v3 = do_op(ops[k], v2);

                char buf1[8];
                char buf2[8];
                char buf3[8];

                op_to_str(ops[i], buf1);
                op_to_str(ops[j], buf2);
                op_to_str(ops[k], buf3);

                if (verbose)
                {
                    printf("%zu %zu %zu: %s %s %s, v=%d -> %d -> %d\n", i, j, k, buf1, buf2, buf3, v1, v2, v3);
                }

                if (v3 > 0)
                {
                    gtz_count++;
                    if (!seen[v3])
                    {
                        seen[v3] = 1;
                        d_count++;
                        val += v3;
                    }
                }
            }
        }
    }

    if (verbose)
    {
        printf("Greater than zero: %d\n", gtz_count);
        printf("Distinct results: %d\n", d_count);
    }

    printf("%d\n", val);
}

void solve_day05_part2(const char *input, size_t len)
{
    (void)input;
    (void)len;

    uint32_t ops[9] = {
        1 + (6 << 4),
        2 + (8 << 4),
        1 + (9 << 4),
        5,
        6,
        2 + (9 << 4),
        3 + (3 << 4),
        4 + (5 << 16),
        4 + (1 << 4) + (9 << 16),
    };

    uint8_t seen[10000] = {0};
    uint32_t queue[10000];

    size_t start = 0;
    size_t end = 0;
    uint64_t res = 0;

    seen[0] = 1;
    queue[end++] = 0;

    while (start < end)
    {
        uint32_t curr = queue[start++];
        res += curr;

        for (size_t i = 0; i < 9; i++)
        {
            uint32_t next = do_op(ops[i], curr);
            if (next >= 10000)
            {
                next = curr;
            }

            if (!seen[next])
            {
                seen[next] = 1;
                queue[end++] = next;
            }
        }
    }

    printf("%lu\n", res);
}
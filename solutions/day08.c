#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

void solve_day08_part1(const char *input, size_t len)
{
    const char *p = input + 6;
    const char *end = input + len;

    char *data = (char *)malloc(4096);
    size_t data_len = 0;

    size_t pwd_start = 0;
    size_t pwd_len = 0;

    uint8_t state = 0;
    while (p < end)
    {
        switch (state)
        {
        case 0:
            if (*p == '\n')
            {
                p += 16;
                state = 1;
            }
            else
            {
                data[data_len++] = *p;
            }
            break;
        case 1:
            if (*p == '\n')
            {
                p += 17;
                state = 2;
            }
            else if (*p >= '0' && *p <= '9')
            {
                pwd_start = pwd_start * 10 + ((int)*p - 48);
            }
            break;
        case 2:
            if (*p >= '0' && *p <= '9')
            {
                pwd_len = pwd_len * 10 + ((int)*p - 48);
            }
            break;
        default:
            break;
        }
        p++;
    }

    size_t pwd_end = pwd_start + pwd_len;

    for (size_t i = 0; i < 4096; i++)
    {
        for (size_t j = 1 + i + i; j-- > i;)
        {
            char c = data[j];
            data[data_len++] = c;
        }

        if (data_len > pwd_end)
        {
            break;
        }
    }

    char *pwd_ptr = data + pwd_start - 1;
    printf("%.*s\n", (int)pwd_len, pwd_ptr);

    free(data);
}

void solve_day08_part2(const char *input, size_t len)
{
    const char *p = input + 6;
    const char *end = input + len;
    const char *seed_ptr = p;
    size_t seed_len = 0;

    size_t pwd_start = 0;
    size_t pwd_len = 0;

    uint8_t state = 0;
    while (p < end)
    {
        switch (state)
        {
        case 0:
            if (*p == '\n')
            {
                p += 16;
                state = 1;
            }
            else
            {
                seed_len++;
            }
            break;
        case 1:
            if (*p == '\n')
            {
                p += 17;
                state = 2;
            }
            else if (*p >= '0' && *p <= '9')
            {
                pwd_start = pwd_start * 10 + ((int)*p - 48);
            }
            break;
        case 2:
            if (*p >= '0' && *p <= '9')
            {
                pwd_len = pwd_len * 10 + ((int)*p - 48);
            }
            break;
        default:
            break;
        }
        p++;
    }

    pwd_start += 100000000000000ULL;
    size_t pwd_end = pwd_start + pwd_len;

    size_t chunk_count = 0;
    size_t chunk_end = seed_len;
    while (chunk_end < pwd_end)
    {
        chunk_end += ++chunk_count;
    }

    char *password = malloc(pwd_len + 1);
    for (size_t i = 0; i < pwd_len; i++)
    {
        size_t char_index = pwd_start + i - 1; // NOTE: Offset 1 indexed input.
        size_t char_chunk = chunk_count;
        size_t chunk_start = chunk_end - char_chunk;
        while (char_index < chunk_start)
        {
            chunk_start -= --char_chunk;
        }

        while (char_index >= seed_len)
        {
            size_t dist = char_index - chunk_start;
            char_index = 2 * char_chunk - 2 - dist;

            char_chunk = 0;
            size_t cur_end = seed_len;
            while (cur_end <= char_index)
            {
                cur_end += ++char_chunk;
            }
            chunk_start = cur_end - char_chunk;
        }

        password[i] = seed_ptr[char_index];
    }

    password[pwd_len] = '\0';

    printf("%s\n", password);

    free(password);
}
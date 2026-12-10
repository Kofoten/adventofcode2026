#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

static size_t get_line_len(const char *input, size_t len)
{
    size_t line_len = 0;
    for (; line_len < len; line_len++)
    {
        if (input[line_len] == '\n')
        {
            break;
        }
    }

    return line_len;
}

/*
 * Multipass is a nicer word for brute force. This function loops until it can
 * no longer determine any new pipe shapes. It then exits and the found pipe shapes
 * have now replaced its corresponding dot in input.
 */
static void multipass_fill_obvious(char *input, size_t len, size_t line_len, int verbose)
{
    *input = 'F';
    *(input + line_len - 1) = '7';
    *(input + len - 1) = 'J';
    *(input + len - line_len) = 'L';

    size_t pass_count = 0;
    uint8_t modified = 1;
    while (modified)
    {
        pass_count++;
        if (verbose)
        {
            printf("Pass %zu\n", pass_count);
        }

        modified = 0;
        for (size_t i = 0; i < len; i++)
        {
            size_t line_num = i / (line_len + 1);
            size_t line_col = i % (line_len + 1);

            char c = input[i];
            if (c == '.')
            {
                uint16_t mask = 0;
                if (line_col > 0)
                {
                    char x = input[i - 1];
                    if (x == '.')
                    {
                        mask |= 1;
                    }
                    else if (x == 'F' || x == '-' || x == 'L')
                    {
                        mask |= 16;
                    }
                }

                if (line_num > 0)
                {
                    char x = input[i - line_len - 1];
                    if (x == '.')
                    {
                        mask |= 2;
                    }
                    else if (x == 'F' || x == '|' || x == '7')
                    {
                        mask |= 32;
                    }
                }

                if (line_col + 1 < line_len)
                {
                    char x = input[i + 1];
                    if (x == '.')
                    {
                        mask |= 4;
                    }
                    else if (x == '7' || x == '-' || x == 'J')
                    {
                        mask |= 64;
                    }
                }

                if (i + line_len + 1 < len)
                {
                    char x = input[i + line_len + 1];
                    if (x == '.')
                    {
                        mask |= 8;
                    }
                    else if (x == 'L' || x == '|' || x == 'J')
                    {
                        mask |= 128;
                    }
                }

                switch (mask)
                {
                case 3:
                case 18:
                case 33:
                case 48:
                case 52:
                case 56:
                case 60:
                    // J: 00000011, 00010010, 00100001, 00110000, 00110100, 00111000, 00111100
                    input[i] = c = 'J';
                    modified = 1;
                    break;
                case 5:
                case 20:
                case 65:
                case 80:
                case 82:
                case 88:
                case 90:
                    // -: 00000101, 00010100, 01000001, 01010000, 01010010, 01011000, 01011010
                    input[i] = c = '-';
                    modified = 1;
                    break;
                case 6:
                case 36:
                case 66:
                case 96:
                case 97:
                case 104:
                case 105:
                    // L: 00000110, 00100100, 01000010, 01100000, 01100001, 01101000, 01101001
                    input[i] = c = 'L';
                    modified = 1;
                    break;
                case 9:
                case 24:
                case 129:
                case 144:
                case 146:
                case 148:
                case 150:
                    // 7. 00001001, 00011000, 10000001, 10010000, 10010010, 10010100, 10010110
                    input[i] = c = '7';
                    modified = 1;
                    break;
                case 10:
                case 40:
                case 130:
                case 160:
                case 161:
                case 164:
                case 165:
                    // |: 00001010, 00101000, 10000010, 10100000, 10100001, 10100100, 10100101
                    input[i] = c = '|';
                    modified = 1;
                    break;
                case 12:
                case 72:
                case 132:
                case 192:
                case 193:
                case 194:
                case 195:
                    // F: 00001100, 01001000, 10000100, 11000000, 11000001, 11000010, 11000011
                    input[i] = c = 'F';
                    modified = 1;
                    break;
                }
            }

            if (verbose)
            {
                printf("%c", c);
                if (i + 1 == len)
                {
                    printf("\n");
                }
            }
        }

        if (verbose)
        {
            printf("\n");
        }
    }

    if (verbose)
    {
        printf("Computed over %zu passes.\n", pass_count);
    }
}

static size_t calculate_print_time(const char *input, size_t len, size_t line_len)
{
    size_t time = 0;
    for (size_t i = 0; i < len; i++)
    {
        size_t line_num = i / (line_len + 1);
        size_t line_col = i % (line_len + 1);
        size_t pos_fac = 1 + line_num + (line_col * 1000);

        char c = input[i];
        switch (c)
        {
        case 'F':
            time += 5 * pos_fac;
            break;
        case '-':
            time += 3 * pos_fac;
            break;
        case '7':
            time += 7 * pos_fac;
            break;
        case '|':
            time += 2 * pos_fac;
            break;
        case 'J':
            time += 13 * pos_fac;
            break;
        case 'L':
            time += 11 * pos_fac;
            break;
        default:
            break;
        }
    }

    return time;
}

void solve_day09_part1(char *input, size_t len, int verbose)
{
    const size_t line_len = get_line_len(input, len);
    multipass_fill_obvious(input, len, line_len, verbose);
    const size_t time = calculate_print_time(input, len, line_len);

    printf("%zu\n", time);
}

static uint8_t validate(const char *input, size_t len, size_t line_len)
{
    uint8_t *visited = calloc(len, sizeof(uint8_t));
    for (size_t i = 0; i < len; i++)
    {
        if (input[i] == '#')
        {
            visited[i] = 1;
        }
    }

    size_t prev = 0;
    size_t index = 1;
    while (index != 0)
    {
        size_t line_num = index / (line_len + 1);
        }

    free(visited);
}

void solve_day09_part2(char *input, size_t len, int verbose)
{
    const size_t line_len = get_line_len(input, len);
    multipass_fill_obvious(input, len, line_len, verbose);

    for (size_t i = 0; i < len; i++)
    {
        const char c = input[i];
        if (c == '.')
        {
            // TODO: Amazing compute.
        }
    }

    const size_t time = calculate_print_time(input, len, line_len);

    printf("%zu\n", time);
}

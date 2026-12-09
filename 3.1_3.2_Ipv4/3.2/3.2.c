#define _POSIX_C_SOURCE 200809L

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

static int parse_ip(const char *text, uint32_t *ip)
{
    unsigned a, b, c, d;
    char tail;

    if (sscanf(text, "%u.%u.%u.%u%c", &a, &b, &c, &d, &tail) != 4)
        return -1;

    if (a > 255 || b > 255 || c > 255 || d > 255)
        return -1;

    *ip = (a << 24) | (b << 16) | (c << 8) | d;

    return 0;
}

/* Маска: 255.255.255.0 или /24. */
static int parse_mask(const char *text, uint32_t *mask)
{
    if (text[0] == '/')
    {
        char *end;
        long prefix = strtol(text + 1, &end, 10);

        if (*end || prefix < 0 || prefix > 32)
            return -1;

        *mask = prefix ? 0xFFFFFFFFu << (32 - prefix) : 0;

        return 0;
    }

    uint32_t value;

    if (parse_ip(text, &value) != 0)
        return -1;

    /* В корректной маске единицы идут подряд, затем нули. */
    uint32_t inverted = ~value + 1u;

    if (inverted && (inverted & (inverted - 1u)))
        return -1;

    *mask = value;

    return 0;
}

static void print_ip(uint32_t ip)
{
    printf("%u.%u.%u.%u", ip >> 24, (ip >> 16) & 255, (ip >> 8) & 255, ip & 255);
}

int main(int argc, char **argv)
{
    uint32_t gateway, mask;

    if (argc != 4 || parse_ip(argv[1], &gateway) != 0 ||
        parse_mask(argv[2], &mask) != 0)
    {
        fprintf(stderr, "Использование: %s <IP шлюза> <маска|/префикс> <N>\n"
                        "Пример: %s 192.168.1.1 255.255.255.0 1000\n",
                argv[0], argv[0]);
        return 1;
    }

    char *end;
    unsigned long count = strtoul(argv[3], &end, 10);

    if (*end || count == 0)
    {
        fprintf(stderr, "Некорректное количество пакетов: %s\n", argv[3]);
        return 1;
    }

    uint32_t network = gateway & mask;
    unsigned long local = 0;

    srand((unsigned)time(NULL) ^ (unsigned)getpid());

    for (unsigned long i = 0; i < count; ++i)
    {
        uint32_t destination = 0;

        for (int byte = 0; byte < 4; ++byte)
            destination = (destination << 8) | (uint32_t)(rand() & 0xFF);

        if ((destination & mask) == network)
            ++local;
    }

    printf("Шлюз:        ");
    print_ip(gateway);
    printf("\nМаска:       ");
    print_ip(mask);
    printf("\nПодсеть:     ");
    print_ip(network);
    printf("\nВсего пакетов: %lu\n\n", count);

    printf("Своя подсеть: %lu (%.2f%%)\n",
           local, 100.0 * (double)local / (double)count);
    printf("Другие сети:  %lu (%.2f%%)\n",
           count - local, 100.0 * (double)(count - local) / (double)count);

    return 0;
}

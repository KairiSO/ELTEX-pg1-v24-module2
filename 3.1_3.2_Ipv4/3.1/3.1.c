#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

static void show(unsigned mode)
{
    char text[10];

    for (int i = 0; i < 9; ++i)
        text[i] = mode & (1u << (8 - i)) ? "rwx"[i % 3] : '-';
    text[9] = '\0';

    printf("  буквенно: %s\n  цифрой:   %o\n  биты:     ", text, mode);

    for (int i = 8; i >= 0; --i)
        printf("%d%s", (mode >> i) & 1, i % 3 == 0 && i ? " " : "");
    putchar('\n');
}

static int parse(const char *s, unsigned *mode)
{
    if (*s && strspn(s, "01234567") == strlen(s))
    {
        *mode = (unsigned)strtoul(s, NULL, 8) & 0777;
        return 0;
    }

    if (strlen(s) != 9)
        return -1;

    *mode = 0;

    for (int i = 0; i < 9; ++i)
    {
        if (s[i] == '-')
            continue;

        if (s[i] != "rwx"[i % 3])
            return -1;

        *mode |= 1u << (8 - i);
    }

    return 0;
}

/* Команда вида u+x, g-w, o=r, a+rx; несколько через запятую. */
static int change(unsigned *mode, char *command)
{
    for (char *p = strtok(command, ","); p; p = strtok(NULL, ","))
    {
        unsigned who = 0, value = 0;
        int i = 0;

        for (; p[i] && strchr("ugoa", p[i]); ++i)
        {
            who |= p[i] == 'u' || p[i] == 'a' ? 0700 : 0;
            who |= p[i] == 'g' || p[i] == 'a' ? 0070 : 0;
            who |= p[i] == 'o' || p[i] == 'a' ? 0007 : 0;
        }

        char op = p[i++];

        if (!who)
            who = 0777;

        if (op != '+' && op != '-' && op != '=')
            return -1;

        for (; p[i]; ++i)
        {
            if (p[i] == 'r')
                value |= 0444;
            else if (p[i] == 'w')
                value |= 0222;
            else if (p[i] == 'x')
                value |= 0111;
            else
                return -1;
        }

        value &= who;

        if (op == '+')
            *mode |= value;
        else if (op == '-')
            *mode &= ~value;
        else
            *mode = (*mode & ~who) | value;
    }

    return 0;
}

static char *ask(char *buffer, const char *prompt)
{
    printf("%s", prompt);

    if (!fgets(buffer, 256, stdin))
        return NULL;

    buffer[strcspn(buffer, "\r\n")] = '\0';

    return buffer;
}

int main(void)
{
    unsigned mode = 0644;
    char choice[256], input[256];

    puts("1 - ввести права, 2 - права файла (stat), 3 - изменить, 0 - выход");

    while (ask(choice, "\n> "))
    {
        if (choice[0] == '0')
            break;

        if (choice[0] == '1')
        {
            if (!ask(input, "права (755 или rwxr-xr-x): "))
                break;

            if (parse(input, &mode) != 0)
                puts("некорректные права");
            else
                show(mode);
        }
        else if (choice[0] == '2')
        {
            struct stat info;

            if (!ask(input, "имя файла: "))
                break;

            if (stat(input, &info) != 0)
                perror("stat");
            else
            {
                mode = info.st_mode & 0777;
                printf("  файл: %s (сравните с ls -l)\n", input);
                show(mode);
            }
        }
        else if (choice[0] == '3')
        {
            unsigned updated = mode;

            if (!ask(input, "команда (u+x,g-w,o=r): "))
                break;

            if (change(&updated, input) != 0)
                puts("некорректная команда");
            else
            {
                mode = updated;
                show(mode);
            }
        }
        else
            puts("?");
    }

    return 0;
}

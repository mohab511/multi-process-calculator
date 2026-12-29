// negate.c - changes the sign of one number
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    char *end;

    if (argc != 2) {
        printf("Usage: negate <number>\n");
        return 1;
    }

    long a = strtol(argv[1], &end, 10);

    if (*end != '\0') {
        printf("negate: invalid number\n");
        return 2;
    }

    printf("%ld\n", -a);
    return 0;
}

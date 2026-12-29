// sub.c - subtracts the second number from the first
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    char *end1, *end2;

    if (argc != 3) {
        printf("Usage: sub <number> <number>\n");
        return 1;
    }

    long a = strtol(argv[1], &end1, 10);
    long b = strtol(argv[2], &end2, 10);

    // if strtol stopped before the end of the text, it was not a number
    if (*end1 != '\0' || *end2 != '\0') {
        printf("sub: invalid number\n");
        return 2;
    }

    printf("%ld\n", a - b);
    return 0;
}

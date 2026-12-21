#include <stdio.h>
#include "../include/config.h"

int main(void)
{
    int value = 10;

    printf("Normal calculation: %.2f%%\n", PERCENT(25, 100));
    printf("Division by zero: %.2f%%\n", PERCENT(25, 0));

    printf("Before macro: value = %d\n", value);
    printf("Macro result: %.2f%%\n", PERCENT(25, value++));

    printf("After macro: value = %d\n", value);

    return 0;
}

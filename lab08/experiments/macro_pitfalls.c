#include <stdio.h>
#include "drone.h"

#define SQUARE_BAD(x) x * x
#define SQUARE(x) ((x) * (x))

static int counter = 0;

static int next_value(void)
{
    return ++counter;
}

static inline int square_i(int x)
{
    return x * x;
}

int main(void)
{
    printf("SQUARE_BAD(2 + 3) = %d\n", SQUARE_BAD(2 + 3));
    printf("SQUARE(2 + 3) = %d\n", SQUARE(2 + 3));

    counter = 0;
    int bad_result = SQUARE(next_value());

    printf("\nSQUARE(next_value()) = %d\n", bad_result);
    printf("Counter after macro: %d\n", counter);

    counter = 0;
    int good_result = square_i(next_value());

    printf("\nsquare_i(next_value()) = %d\n", good_result);
    printf("Counter after inline: %d\n", counter);

    counter = 0;
    float macro_speed = KMH_TO_MS((float)next_value());

    printf("\nKMH_TO_MS result: %.4f\n", macro_speed);
    printf("Counter after macro: %d\n", counter);

    counter = 0;
    float inline_speed = kmh_to_ms_inline((float)next_value());

    printf("Inline result: %.4f\n", inline_speed);
    printf("Counter after inline: %d\n", counter);

    return 0;
}
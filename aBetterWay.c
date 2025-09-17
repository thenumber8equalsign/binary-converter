#include <stdint.h>
#include <stdio.h>

int main() {
    int i;
    scanf("%d", &i);
    if (i > 255 || i < 0) {
        printf("-1 < num < 256\n");
        return 1;
    }

    uint8_t j = i;
    for (int8_t k = 7; k >= 0; --k) {
         j <<= (7 - k);
         j >>= (7 - k);

        printf("%d", j >> k);
    }
    printf("\n");

    return 0;
}

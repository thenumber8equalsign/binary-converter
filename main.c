#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int power(int base, int exp) {
    int result = 1;


    for (int i = 0; i < exp; i++) {
        result *= base;
    }

    return result;
}

void convert(int n, int *binary, int keepreverse) {
    int reverse[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    for (int i = 0; n > 0; i++) {
        if (!keepreverse) {
            reverse[i] = n % 2;
        } else {
            binary[i] = n % 2;
        }
        n >>= 1; // fast way of dividing by 2
    }
    int j = 7;
    if (!keepreverse) {
        for (int i = 0, j = 7; i < 8; i++, j--) {
            binary[i] = reverse[j];
        }
    }
}

int dectobin() {
    int n;
    int includeNegative;
    char includeNegativeChar;
    printf("You have selected: decimal to binary\nWould you like to use Two's Complement to include negative numbers? [y\\n]: ");
    scanf("%c", &includeNegativeChar);
    while (getchar() != '\n');
    switch (includeNegativeChar) {
        case 'y': {
            includeNegative = 1;
            break;
        }
        case 'n' : {
            includeNegative = 0;
            break;
        }
        default: {
            printf("Thou hast not typeth y or n, exiting...\n");
            return 0;
            break;
        }
    }

    printf("Please type your number here: ");

    scanf("%d", &n);
    while (getchar() != '\n');
    int ogN = n;
    int binary[8] = {0, 0, 0, 0, 0, 0, 0, 0};

    if (n > 255) {
        printf("Your number is greater than 255, exiting...\n");
        return 0;
    } else if (n > 127 && includeNegative) {
        printf("Your number is greater than 127, and you have enabled Two's Complement, exiting...\n");
        return 0;
    } else if (n < -128 && includeNegative) {
        printf("Your number is less than -128, and you have enabled Two's Complement, exiting...\n");
        return 0;
    }

    if (n < 0 && includeNegative) {
        n = abs(n);
    } else if (!includeNegative && n < 0) {
        printf("Thou hast not allowed the use of negative numbers, exiting...\n");
        return 0;
    }

    if (ogN > 0) {
        convert(n, binary, 0);
        printf("%d%d%d%d%d%d%d%d\n", binary[0], binary[1], binary[2], binary[3], binary[4], binary[5], binary[6], binary[7]);
        return 0;
    }
    convert(n, binary, 1);
    n = 0;
    for (int i = 7; i >= 0; i--) {
        binary[i] = !binary[i];
        n += binary[i] * power(2, i);
    }
    n++;
    convert(n, binary, 0);
    printf("%d%d%d%d%d%d%d%d\n", binary[0], binary[1], binary[2], binary[3], binary[4], binary[5], binary[6], binary[7]);
    return 0;
}

int bintodec() {
    printf("You have selected: binary to decimal\n");
    printf("Are you using Two's Complement [y\\n]: ");
    int twocomp;
    char inputchar;
    scanf("%c", &inputchar);
    while (getchar() != '\n');

    switch (inputchar) {
        case 'y': {
            twocomp = 1;
            break;
        }
        case 'n' : {
            twocomp = 0;
            break;
        }
        default: {
            printf("Thou hast not typeth y or n, exiting...\n");
            return 0;
            break;
        }
    }

    int binary[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    int n = 0;
    char digits[9];

    printf("Type your 8 bit binary number here.\nAll the input should be on one line.\nThe most significant bit should be the leftmost bit:\n");
    scanf("%8s", digits);

    if (strchr(digits, '\0') - digits != 8) { // if the terminating character, the null character (0 or '\0'), is not in the 8th index
        printf("The input did not contain enough characters, or the input contained spaces, exiting...\n");
        return 0;
    }

    for (int i = 0; i < 8; i++) {
        if (!isdigit(digits[i])) {
            printf("The input contained characters that are not digits, exiting...\n");
            return 0;
        } else if (digits[i] - 48 != 0 && digits[i] - 48 != 1) {
            printf("The input contained numbers that are not 0 or 1, exiting...\n");
            return 0;
        } else {
            binary[i] = digits[i] - 48;
        }
    }
    while (getchar() != '\n');

    for (int i = 0; i < 8; i++) {
        if (i == 7 && twocomp) {
            n += -1 * binary[i] * power(2, i);
        } else {
            n += binary[i] * power(2, i);
        }
    }
    printf("%d\n", n);
    return 0;
}

int main() {
    char result;
    printf("Please select mode:\n1) Decimal to Binary\n2) Binary to Decimal\nPlease Note: there is a maximum of 8 bits\n");
    scanf("%c", &result);
    while (getchar() != '\n');
    switch (result) {
        case '1': {
            dectobin();
            break;
        }
        case '2': {
            bintodec();
            break;
        }
        default: {
            printf("You have not selected a valid option, exiting...\n");
            return 0;
            break;
        }
    }
    return 0;
}

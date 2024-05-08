#include <stdio.h>

int main() {

    char string[3][10];

    for (int i = 0; i < 9; i++) {
        string[1][i] = 'A';
    }
    string[1][9] = '\0';

    printf("%s\n",string[1]);

    return 0;
}
#include <stdio.h>

void readString(char s[], int size) {
    fgets(s, size, stdin);
    int i = 0;
    while (s[i] != '\0') {
        if (s[i] == '\n') s[i] = '\0';
        else i++;
    }
}

void concatenate(char s1[], char s2[]) {
    int i = 0, j = 0;
    while (s1[i] != '\0')
        i++;
    while (s2[j] != '\0') {
        s1[i] = s2[j];
        i++;
        j++;
    }
    s1[i] = '\0';
}

int main() {
    char str1[200], str2[100];
    printf("Enter first string: ");
    readString(str1, sizeof(str1));
    printf("Enter second string: ");
    readString(str2, sizeof(str2));
    concatenate(str1, str2);
    printf("Result: %s\n", str1);
    return 0;
}

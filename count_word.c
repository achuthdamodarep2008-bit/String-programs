#include <stdio.h>
#include <string.h>

int countWord(char sentence[], char word[]) {
    char temp[200], *token;
    int count = 0;
    strcpy(temp, sentence);
    token = strtok(temp, " ");
    while (token != NULL) {
        if (strcmp(token, word) == 0)
            count++;
        token = strtok(NULL, " ");
    }
    return count;
}

int main() {
    char sentence[200], word[50];
    printf("Enter a sentence: ");
    fgets(sentence, sizeof(sentence), stdin);
    sentence[strcspn(sentence, "\n")] = '\0';
    printf("Enter the word to count: ");
    scanf("%s", word);
    printf("'%s' appears %d time(s)\n", word, countWord(sentence, word));
    return 0;
}

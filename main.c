#include <stdio.h>
#include <stdlib.h>
#include <string.h> 
#include "main.h"

void display(word_list* word) {
    int n = 0;
    while(n < word->length) {
        printf("_ ");
        n++;
    }
    printf("Description: %s\n", word->word_description);
}
void score(word_list* word) {
    while(word->attempts > 0 && strcmp(word->guessed_letters, word->word) != 0) {
        printf("Attempts left: %d\n", word->attempts);
        display(word);
        char guess;
        printf("Enter a letter: ");
        scanf(" %c", &guess);
        int found = 0;
        for(int i = 0; i < word->length; i++) {
            if(word->word[i] == guess) {
                found = 1;
                break;
            }
        }
        if(found) {
            printf("Correct guess!\n");
            strncat(word->guessed_letters, &guess, 1);
            printf("_%s\n", word->guessed_letters);
        } else {
            printf("Incorrect guess!\n");
            word->attempts--;
        }
        
    }
    if (strcmp(word->guessed_letters, word->word) == 0) {
            printf("Congratulations! You've guessed the word: %s\n", word->word);
        }
    else {
    printf("Game over! The word was: %s\n", word->word);
    }
}

int main(){
    word_list word;
    word.word = "example";
    word.length = strlen(word.word);
    word.attempts = 5;
    word.guessed_letters = (char*)malloc(word.length + 1);
    word.guessed_letters[0] = '\0';
    word.word_description = "A sample word to guess";
    score(&word);
    return 0;
}
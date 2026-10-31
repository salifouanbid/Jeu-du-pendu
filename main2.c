#include <stdio.h>
#include <stdlib.h>
#include <string.h> 
#include "main.h"

void score(word_list* word) {
    while(word->attempts > 0) {
        printf("\nAttempts left: %d\n", word->attempts);
        
        int won = 1;
        for(int i = 0; i < word->length; i++) {
            if(strchr(word->guessed_letters, word->word[i]) != NULL) {
                printf("%c ", word->word[i]);
            } else {
                printf("_ ");
                won = 0;
            }
        }
        if(won) {
            printf("Congratulations! You've guessed the word: %s\n", word->word);
            return;
        }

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

        // Vérifier si la lettre n'a pas déjà été proposée
        if(strchr(word->guessed_letters, guess) != NULL) {
            printf("You already guessed that letter!\n");
            word->attempts--; 
            continue;
        }

        if(found) {
            printf("Correct guess!\n");
            int len = strlen(word->guessed_letters);
            word->guessed_letters[len] = guess;
            word->guessed_letters[len + 1] = '\0';
        } else {
            printf("Incorrect guess!\n");
            word->attempts--;
        }
    }

    printf("Game over! The word was: %s\n", word->word);
}

int main(){
    char input_word[100];
    char input_description[256];

    printf("Welcome to the Word Guessing Game!\n");
    printf("You have 5 attempts to guess the word.\n");
    printf("The first player will give a word and a description and the second player will try to guess it.\n");
    printf("Enter the word to guess: ");
    scanf("%99s", input_word);
    
    // Vider le buffer pour que le fgets suivant fonctionne correctement
    while (getchar() != '\n');

    printf("Enter a description for the word: ");
    fgets(input_description, sizeof(input_description), stdin);
    
    // Supprimer le saut de ligne à la fin de la description si présent
    input_description[strcspn(input_description, "\n")] = 0;

    // Création de la structure avec la fonction dédiée
    word_list* word = create_word_list(input_word, input_description);
    
    score(word);

    // Nettoyage de la mémoire à la fin
    free(word->word);
    free(word->guessed_letters);
    free(word->word_description);
    free(word);

    return 0;
}
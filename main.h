typedef struct {
    char* word; // The word to guess
    int length; // Length of the word
    int attempts; // Number of attempts left
    char* guessed_letters; // Letters that have been guessed
    char* word_description; // A good way to find this word
} word_list;

word_list* create_word_list(const char* word, const char* description) {
    word_list* new_word = (word_list*)malloc(sizeof(word_list));
    new_word->word = strdup(word);
    new_word->length = strlen(word);
    new_word->attempts = 5; // Default number of attempts
    new_word->guessed_letters = (char*)malloc(27); // Enough space for all letters + null terminator
    new_word->guessed_letters[0] = '\0'; // Initialize as empty string
    new_word->word_description = strdup(description);
    return new_word;
}

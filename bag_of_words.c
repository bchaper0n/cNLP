#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

struct bag { // struct for bag of words
    int *count; // 4 bytes
    char *word; // 1 byte
    struct bag *next; // next element
};

bool isLetter(char ch);
char **getWordsFromFile(const int MAX_TOKENS, const int MAX_TOKEN_LEN, const char INPUT_FILE_PATH[]);

int main(){

    // constants
    static const int MAX_TOKENS = 100; // initial size of token array (and how much to increment by when full)
    static const int MAX_TOKEN_LEN = 20; // max length of tokens
    static const char INPUT_FILE_PATH[] = "./input.txt"; // input file name

    char **tokens = getWordsFromFile(MAX_TOKENS, MAX_TOKEN_LEN, INPUT_FILE_PATH);

    int tok_count = 0;
    char *tok;
    while ((tok = *(tokens + tok_count)) != NULL){
        printf("word %i: %s\n", tok_count++, tok);
    }

    return 0;
}

char **getWordsFromFile(const int MAX_TOKENS, const int MAX_TOKEN_LEN, const char INPUT_FILE_PATH[]){
        
    FILE *p_input_file = fopen(INPUT_FILE_PATH, "r"); // open input file
    
    char **tokens = malloc(MAX_TOKENS * sizeof(char*)); // allocate mem for string array 

    char ch; // char from file
    int word_count = -1; // set word to -1 (increments when new word starts, so = 0 for 1st word)
    int letter_count = 0; // current letter in string
    bool prev_was_letter = false; // whether previous character was a letter

    if (p_input_file != NULL){ // check if file exists

        while ((ch = tolower(fgetc(p_input_file))) != EOF && word_count < MAX_TOKENS){ // until last token or until word limit
                if (!isLetter(ch) || letter_count >= MAX_TOKEN_LEN){ // if not a letter or word reached max length
                    prev_was_letter = false; // set previous char as not being a letter
                }
                else { // if letter
                    if (!prev_was_letter){ // if start of new word
                        tokens[++word_count] = malloc(MAX_TOKEN_LEN * sizeof(char)); // allocate memory for string 
                        memset(tokens[word_count], 0, MAX_TOKEN_LEN); // empty content of string's mem address
                        letter_count = 0; // reset char count
                    }
                    tokens[word_count][letter_count++] = ch; // save char in string and 
                    prev_was_letter = true; // set previous char as being a letter
                }
        }
        tokens[++word_count] = NULL; // clear next word's memory
    }
    else {
        printf("File %s does not exist", INPUT_FILE_PATH);
    }

    fclose(p_input_file); // close file

    return tokens;
}

bool isLetter(char ch){
    return (ch >= 'a' && ch <= 'z');
}

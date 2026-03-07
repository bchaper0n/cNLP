#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

struct bag { // struct for bag of words
    int *count; // 4 bytes
    char *word; // 1 byte
    struct bag *next; // next element
};

bool isLetter(char ch);

int main(){

    // constants
    static const int TOKEN_INCR = 100; // initial size of token array (and how much to increment by when full) 
    static const int TOKEN_MAX_LEN = 20; // max length of tokens
    static const char input_file_path[] = "./input.txt"; // input file name
    
    FILE *p_input_file = fopen(input_file_path, "r"); // open input file
    
    char tokens[TOKEN_INCR][TOKEN_MAX_LEN]; // init array for X tokens of max Y chars

    char ch; // char from file
    int word_count = -1; // set word to -1 (increments when new word starts, so = 0 for 1st word)
    int letter_count = 0; // current letter in string
    bool prev_was_letter = false; // whether previous character was a letter

    if (p_input_file != NULL){ // check if file exists

        while ((ch = tolower(fgetc(p_input_file))) != EOF && word_count < TOKEN_INCR){ // until last token or until word limit
                if (!isLetter(ch) || letter_count >= TOKEN_MAX_LEN){ // if not a letter or word reached max length
                    prev_was_letter = false; // set previous char as not being a letter
                }
                else { // if letter
                    if (!prev_was_letter){ // if start of new word
                        word_count++; // set as new word
                        memset(tokens[word_count],0,TOKEN_MAX_LEN); // empty content of string's mem address
                        letter_count = 0; // reset char count
                    }
                    tokens[word_count][letter_count] = ch; // save char in string
                    letter_count++; // increment letter count
                    prev_was_letter = true; // set previous char as being a letter
                }
        }

        // for (int i = 0; i <= word_count; i++){
        //     printf("word %d: %s\n", i, tokens[i]);
        // }
    }
    else {
        printf("File %s does not exist", input_file_path);
    }

    fclose(p_input_file); // close file

    return 0;
}

bool isLetter(char ch){
    return (ch >= 'a' && ch <= 'z');
}

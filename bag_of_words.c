#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <time.h>

struct bag { // struct for bag of words
    int *count; // 4 bytes
    char *word; // 1 byte
    struct bag *next; // next element
};

bool isLetter(char ch);
char **getTokensFromFile(const int MAX_TOKENS, const int MAX_TOKEN_LEN, const char INPUT_FILE_PATH[]);
int getStrArraySize(char **str_array);


int main(){

    clock_t start, end;
    int ms_spent;
    
    start = clock();

    // constants
    static const int MAX_TOKENS = 100; // initial size of token array (and how much to increment by when full)
    static const int MAX_TOKEN_LEN = 20; // max length of tokens
    static const char INPUT_FILE_PATH[] = "./input.txt"; // input file name

    char **tokens = getTokensFromFile(MAX_TOKENS, MAX_TOKEN_LEN, INPUT_FILE_PATH);
    int num_of_toks = getStrArraySize(tokens);

    // for (int i = 0; i < num_of_toks; i++){
    //     printf("tok %i: %s\n", i, tokens[i]);
    // }

    end = clock();
    ms_spent = (((double) (end - start)) / CLOCKS_PER_SEC) * 1000.0;

    printf("tokens: %d\n", num_of_toks);
    printf("time: %dms\n", ms_spent);

    return 0;
}

char **getTokensFromFile(const int MAX_TOKENS, const int MAX_TOKEN_LEN, const char INPUT_FILE_PATH[]){
        
    FILE *p_input_file = fopen(INPUT_FILE_PATH, "r"); // open input file
    
    int curr_max_tokens = MAX_TOKENS; // set token amount to max amount
    char **tokens = (char**) malloc(curr_max_tokens * sizeof(char*)); // allocate mem for string array
    char **temp_tokens_ptr; // temp pointer for reallocating memory

    char ch; // for chars read from file
    int token_count = -1; // set token to -1 (increments when new token starts, so = 0 for 1st token)
    int letter_count = 0; // current letter in string
    bool prev_was_letter = false; // whether previous character was a letter

    if (p_input_file != NULL){ // check if file exists

        while ((ch = tolower(fgetc(p_input_file))) != EOF){ // until last token or until token limit

                if (!isLetter(ch) || letter_count >= MAX_TOKEN_LEN){ // if not a letter or token reached max length
                    prev_was_letter = false; // set previous char as not being a letter
                    letter_count = 0; // reset char count
                }
                else { // if letter
                    if (!prev_was_letter){ // if start of new token
                        if (++token_count == curr_max_tokens){ // if reached max token amount
                            curr_max_tokens += MAX_TOKENS; // increment size of memory to hold more tokens
                            if((temp_tokens_ptr = realloc(tokens, curr_max_tokens * sizeof(char*))) != NULL){ // check if successfully reallocated memory for extra tokens
                                tokens = (char**) temp_tokens_ptr; // point to newly allocated memory
                            }
                            else {
                                printf("Failed to allocate extra memory for tokens.");
                            }
                        }

                        tokens[token_count] = (char*) calloc(MAX_TOKEN_LEN, sizeof(char)); // allocate and clear memory for token string
                        letter_count = 0; // reset char count
                    }
                    tokens[token_count][letter_count++] = ch; // save single char of string 
                    prev_was_letter = true; // set previous char as being a letter
                }
        }
        tokens[++token_count] = NULL; // clear mem address after final token
        if(token_count < curr_max_tokens && (temp_tokens_ptr = realloc(tokens, ++token_count * sizeof(char*))) != NULL){ // reallocate to free remaining memory
            tokens = (char**) temp_tokens_ptr; // point to newly allocated memory
        }
        else {
            printf("Failed to reallocate smaller memory for tokens.");
        }
    }
    else {
        printf("File %s does not exist", INPUT_FILE_PATH);
    }

    fclose(p_input_file); // close file

    return tokens;
}

// check if character is a letter
bool isLetter(char ch){
    return (ch >= 'a' && ch <= 'z');
}

// get size of array of strings (double pointer)
int getStrArraySize(char **str_array){
    int count = 0;
    while (*(str_array + count) != NULL){
        count++;
    }
    return count;
}

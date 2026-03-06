#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

struct bag { // struct for bag of words
    int *count; // 4 bytes
    char *word; // 1 byte
    struct bag *next; // next element
};

void toLowerCase(char *str);

int main(){

    // constants
    static const int TOKEN_INCR = 100; // initial size of token array (and how much to increment by when full) 
    static const int TOKEN_MAX_LEN = 10; // max length of tokens
    static const char DELIMS[] = ",;.?!\" "; // make punctuation token delimiters and ignore them

    char input_file_path[] = "./input.txt"; // input file name
    FILE *p_input_file = fopen(input_file_path, "r"); // 
    
    static const int BUFFER_MAX_CHARS = 100; // max buffer size to read from file
    char buffer[BUFFER_MAX_CHARS]; // create buffer

    char tokens[TOKEN_INCR][TOKEN_MAX_LEN]; // init array for X tokens of max Y chars

    int word_count = 0;
    char *p_last_word;
    bool is_line_done = false;

    if (p_input_file != NULL){ // check if file exists
        
        while (fgets(buffer, BUFFER_MAX_CHARS, p_input_file) != NULL
             && word_count < TOKEN_INCR){ // get until last line or until word limit
            
            if (strchr(buffer, '\n') != NULL) { // check if read whole line
                is_line_done = true; // TODO: dont split words between buffers
            }

            char *p_token = strtok(buffer, DELIMS); // split tokens by spaces

            while (p_token != NULL && word_count < TOKEN_INCR){ // until last token or until word limit
                toLowerCase(p_token); // make all chars lowercase
                strcpy(tokens[word_count], p_token); // copy token to string array
                printf("word %d: %s\n", (word_count + 1), tokens[word_count]);
                p_token = strtok(NULL, DELIMS); //get next token
                word_count++;
            }
            printf("new buff\n");
        }
    }
    else {
        printf("File %s does not exist", input_file_path);
    }

    fclose(p_input_file);

    return 0;
}

// make whole string be lower case
void toLowerCase(char *str){
    for (int i = 0; i < strlen(str); ++i){
        str[i] = tolower(str[i]);
    }
}

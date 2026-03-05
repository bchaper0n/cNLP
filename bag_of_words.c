#include <stdio.h>
#include <string.h>

struct bag { // struct for bag of words
    int *count; // 4 bytes
    char *word; // 1 byte
    struct bag *next; // next element
};

int main(){

    char input_file_path[] = "./input.txt"; // input file name
    FILE *p_input_file = fopen(input_file_path, "r"); // 
    
    int buffer_max_chars = 100; // max buffer size to read from file
    char input_buffer[buffer_max_chars]; // create buffer

    const int token_incr = 30; // initial size of token array (and how much to increment by when full) 
    const int token_max_len = 10; // max length of tokens
    char tokens[token_incr][token_max_len]; // init array for X tokens of max Y chars
    const char delims[] = ",;.?! "; // make punctuation token delimiters and ignore them

    int word_count = 0;

    if (p_input_file != NULL){ // check if file exists
        
        // TODO: dont split words between buffers
        while (fgets(input_buffer, buffer_max_chars, p_input_file) != NULL && word_count < token_incr){ // get until last line and not passed the word limit

            char *p_token = strtok(input_buffer, delims); // split tokens by spaces

            while (p_token != NULL){ // until last token
                strcpy(tokens[word_count], p_token); // copy token to string array
                p_token = strtok(NULL, delims); //get next token
                printf("%s\n", tokens[word_count]);
                word_count++;
            }
        }
    }
    else {
        printf("File %s does not exist", input_file_path);
    }

    fclose(p_input_file);

    return 0;
}

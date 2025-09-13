#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>
#include "mastermind_functions.h"

bool input_check(char* string) {
    int len = strlen(string);
    if (len != 4)
        return false;

    for (int i = 0; string[i] != '\0'; i++) {
        if (!isdigit(string[i]) || string[i] < '0' || string[i] > '8') {
            return false;
        }
    }
    for (int i = 0; string[i] != '\0'; i++) {
        for (int j = 0; string[j] != '\0'; j++) {
            if (string[i] == string[j] && i != j)
                return false;
        }
    }
    return true;
}


char* user_input() {
    int initial_size = 5;
    char* input = malloc(sizeof(char) * initial_size);
    char ch;
    int index = 0;
    
    printf(">");
    fflush(stdout);
    while (read(0, &ch, 1) > 0 && ch != '\n') {
        if(index == initial_size-1){
            initial_size *= 2;
            char* newBuffer = realloc(input, initial_size);
            input = newBuffer;
        }
        input[index++] = ch;
    }
        input[index] = '\0';

    if (input_check(input)) {
        return input;
    }else if(*input == '\0'){ 
        free(input);
        return NULL; 
    }else {
        printf("Wrong input!\n");
        free(input);
        return user_input();  
    }
}


char* random_code() {
    char* randomCode = malloc(sizeof(char) * 5);
    int ind = 0;
    for (int i = 0; i < 4; i++) {
        randomCode[ind++] = rand() % 9 + '0';
    }
        randomCode[ind] = '\0';

    if(input_check(randomCode)) {
        return randomCode;
    }else {
        free(randomCode);
        return random_code();
    }   
}


int wellplaced_p(char* secret_code, char* user_code) {
    int count = 0;
    for (int i = 0; secret_code[i] != '\0'; i++) {
        if (secret_code[i] == user_code[i]) {
            count++;
        }
    }
    return count;
}


int misplaced_p(char* secret_code, char* user_code) {
    int count = 0;
    for (int i = 0; secret_code[i] != '\0'; i++) {
        for (int j = 0; secret_code[j] != '\0'; j++) {
            if (secret_code[i] == user_code[j] && i != j) {
                count++;
                break;
            }
        }
    }
    return count;
}


void body(char* sCode, int attempts) {

    printf("Will you find the secret code?\nPlease enter a valid guess\n");
    char* userInput;
     for (int i = 0; i < attempts; i++) {
        printf("---\nRound %d\n", i);
        userInput = user_input();
            if (userInput == NULL){
                return;
            }else if(strcmp(sCode, userInput) == 0) {
                printf("Congratz! You did it!\n");
                free(userInput);
                exit(0);
            }else {
                printf("Well placed pieces: %d\n", wellplaced_p(sCode, userInput));
                printf("Misplaced pieces: %d\n", misplaced_p(sCode, userInput));
                free(userInput);
        }       
    }
}


void argv_handler(int argc, char** argv) {
    char* secretCode;
    int rounds;
    
    if (argc < 2) {
        secretCode = random_code();
        rounds = 10;

    } else if(argc < 4) {
        if (strcmp(argv[1], "-c") == 0) {
            if(input_check(argv[2])) {
              secretCode = strdup(argv[2]); 
              rounds = 10;
            }else 
              exit(0);

        }else if(strcmp(argv[1], "-t") == 0) {
            secretCode = random_code();
            rounds = atoi(argv[2]);
        }
    } else if(argc < 6) {
        if(strcmp(argv[1], "-c") == 0 && strcmp(argv[3], "-t") == 0){
            if(input_check(argv[2])) {
              secretCode = strdup(argv[2]);
              rounds = atoi(argv[4]);   
            }else
              exit(0);

        }else if(strcmp(argv[1], "-t") == 0 && strcmp(argv[3], "-c") == 0) {
            if(input_check(argv[4])) {
              secretCode = strdup(argv[4]);
              rounds = atoi(argv[2]);
            }else
              exit(0);
        }
    }
     body(secretCode, rounds);
     free(secretCode);
}  


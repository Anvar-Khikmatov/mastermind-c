#ifndef MASTERMIND_H
#define MASTERMIND_H

bool input_check(char* string);
char* user_input();
char* random_code();
int wellplaced_p(char* secret_code, char* user_code);
int misplaced_p(char* secret_code, char* user_code);
void body(char* sCode, int attempts);
void argv_handler(int argc, char** argv);

#endif      
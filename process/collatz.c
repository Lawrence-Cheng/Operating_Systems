#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/wait.h>

bool Valid_Input_Or_Not(int param_cnt, char *argv[]){
    if (param_cnt != 2){
        return false;
    }
    char *endptr;
    long val = strtol(argv[1], &endptr, 10); // endptr is set to the first character that was not converted
    if (*endptr != '\0' || argv[1] == endptr){ // trailing characters such as "12.5", or an empty string
        return false;
    }
    if (val <= 0){
        return false;
    }
    return true;
}
void Print_Collatz_Sequence(int first_num){
    printf("%d", first_num);
    while (first_num != 1){
        if (first_num % 2 == 0){
            first_num /= 2;
        }
        else{
            first_num = 3 * first_num + 1;
        }
        printf(", %d", first_num);
    }
    printf("\n");
}

int main(int argc, char *argv[]){
    //Check Validity of the Input Parameters
    if (!Valid_Input_Or_Not(argc, argv)){
        fprintf(stderr, "Invalid Input\n");
        return 1;
    }
    int first_num;
    first_num = atoi(argv[1]);
        

    pid_t pid;

    pid = fork(); // fork another process
    if (pid < 0){ // error occured
        fprintf(stderr, "Fork Failed\n");
        return 1; // exit(1);
    }
    else if (pid == 0){
        printf ("Child process (PID: %d) generating Collatz sequence for %d:", getpid(), first_num);
        printf ("\n");
        Print_Collatz_Sequence(first_num);
        printf("Child process finished.");
        printf("\n");
    }
    else { // parent process
        printf ("Parent process (PID: %d) waiting for child process (PID: %d) to complete.", getpid(), pid);
        printf("\n");
        wait(NULL);
        printf ("Parent process has been notified that child process finished. Exiting.");
        printf("\n");
    }
    return 0;
}

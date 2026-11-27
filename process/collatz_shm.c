#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/mman.h> // shm_open, mmap
#include <sys/stat.h> // mode constants
#include <fcntl.h>    // O_* flags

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
// Writes the sequence into the shared region and never writes past `size` bytes.
void Write_Collatz_Sequence(int first_num, void *ptr, size_t size){
    char *written_ptr = ptr;
    size_t remaining = size;
    int written;
    written = snprintf(written_ptr, remaining, "%d", first_num);
    written_ptr += written;
    remaining -= (size_t)written;
    while(first_num != 1){
        if (first_num % 2 == 0){
            first_num /= 2;
        }
        else{
            first_num = 3 * first_num + 1;
        }
        written = snprintf(written_ptr, remaining, ", %d", first_num);
        if (written < 0 || (size_t)written >= remaining){
            break; // the region is full
        }
        written_ptr += written;
        remaining -= (size_t)written;
    }
}

int main(int argc, char *argv[]){
    //Check the Validity of the Input Parameters
    if (!Valid_Input_Or_Not(argc, argv)){
        fprintf(stderr, "Invalid Input\n");
        return 1;
    }
    int first_num;
    first_num = atoi(argv[1]);

    const int SIZE = 4096;
    const char *name = "Collatz_Sequence";
    //Establish the shared-memory object
    int shm_fd; //shared memory file descriptor
    void *ptr;
    shm_fd = shm_open(name, O_CREAT | O_RDWR, 0666);
    if (shm_fd == -1){
        perror("shm_open");
        return 1;
    }
    if (ftruncate(shm_fd, SIZE) == -1){
        perror("ftruncate");
        shm_unlink(name);
        return 1;
    }
    ptr = mmap(0, SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (ptr == MAP_FAILED){
        perror("mmap");
        shm_unlink(name);
        return 1;
    }

    pid_t pid;
    pid = fork(); // fork another process
    
    if (pid < 0){ // error occured
        fprintf(stderr, "Fork Failed\n");
        shm_unlink(name);
        return 1;
    }
    else if (pid == 0){
        printf ("Child process (PID: %d) generating Collatz sequence for %d:\n", getpid(), first_num);
        Write_Collatz_Sequence(first_num, ptr, SIZE);
        printf("%s\n",(char *)ptr);
        printf("Child process (PID: %d) finished writing to shared memory.\n", getpid());
    }
    else { // parent process
        printf("Parent process (PID: %d) waiting for child to finish...\n", getpid());
        wait(NULL);
        printf("Parent reading from Shared Memory:\n");
        printf("%s\n",(char *)ptr);
        munmap(ptr, SIZE);
        close(shm_fd);
        shm_unlink(name);
    }
    return 0;
}

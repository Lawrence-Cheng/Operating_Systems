#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define READ_END 0
#define WRITE_END 1

int main(int argc, char *argv[]){
    int fd[2];
    pid_t pid;
    char buffer[BUFFER_SIZE];

    if (argc != 3){
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *file_in = fopen(argv[1], "rb");
    if (file_in == NULL){
        fprintf(stderr, "Error: Cannot open input file '%s'\n", argv[1]);
        return 1;
    }

    if (pipe(fd) == -1){
        fprintf(stderr, "Pipe failed\n");
        fclose(file_in);
        return 1;
    }

    pid = fork();

    if (pid < 0){
        fprintf(stderr, "Fork failed\n");
        fclose(file_in);
        return 1;
    }
    else if (pid == 0){ // child process: read from the pipe and write the output file
        close(fd[WRITE_END]);
        fclose(file_in);

        // "wb" truncates the output file if it already exists
        FILE *file_out = fopen(argv[2], "wb");
        if (file_out == NULL) {
            fprintf(stderr, "Error: Cannot open output file '%s'\n", argv[2]);
            close(fd[READ_END]);
            return 1;
        }
        ssize_t bytes_read;
        while((bytes_read = read(fd[READ_END], buffer, sizeof(buffer))) > 0){
            fwrite(buffer, 1, (size_t)bytes_read, file_out);
        }

        close(fd[READ_END]);
        fclose(file_out);
    }
    else{ // parent process: read the input file and write it into the pipe
        close(fd[READ_END]);

        // The parent writes while the child reads, so a file larger than
        // the pipe buffer does not block.
        size_t bytes;
        while((bytes = fread(buffer, 1, sizeof(buffer), file_in)) > 0){
            if (write(fd[WRITE_END], buffer, bytes) == -1){
                fprintf(stderr, "Write to pipe failed\n");
                break;
            }
        }

        close(fd[WRITE_END]); // signals end-of-file to the child
        fclose(file_in);
        wait(NULL);
    }
    return 0;
}

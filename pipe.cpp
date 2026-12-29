#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
using namespace std;

int main() {
    int pipefd[2];
    char buffer[50];

    // Create pipe
    if (pipe(pipefd) == -1) {
        perror("Pipe failed");
        return 1;
    }

    // Create child
    pid_t pid = fork();

    if (pid == -1) {
        perror("Fork failed");
        return 1;
    }

    if (pid == 0) {
        // Child process
        close(pipefd[1]);

        read(pipefd[0], buffer, sizeof(buffer));

        cout << "Child received: " << buffer << endl;

        close(pipefd[0]);
    }
    else {
        // Parent process
        close(pipefd[0]);

        write(pipefd[1], "Hello Child", 12);

        close(pipefd[1]);

        wait(NULL);
    }

    return 0;
}

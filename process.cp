#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdlib>
using namespace std;

int main() {
    int choice;

    while (true) {
        cout << "\n1. ls -l" << endl;
        cout << "2. date" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 0) {
            cout << "Program ended.";
            break;
        }

        if (choice != 1 && choice != 2) {
            cout << "Invalid choice!" << endl;
            continue;
        }

        pid_t pid = fork();

        if (pid == -1) {
            perror("Fork failed");
            continue;
        }

        if (pid == 0) {
            // Child process
            if (choice == 1) {
                char *args[] = {
                    (char*)"ls", (char*)"-l", NULL
                };
                execvp("ls", args);
            }
            else {
                char *args[] = {
                    (char*)"date", NULL
                };
                execvp("date", args);
            }

            perror("Exec failed");
            exit(1);
        }
        else {
            // Parent process
            int status;

            if (wait(&status) == -1) {
                perror("Wait failed");
                continue;
            }

            if (WIFEXITED(status)) {
                cout << "Child exit status: "
                     << WEXITSTATUS(status) << endl;
            }
        }
    }

    return 0;
}

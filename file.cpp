#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>
#include <cstdio>
using namespace std;

int main() {
    char name[50];
    char reg[30];

    cout << "Enter student name: ";
    cin.getline(name, 50);

    cout << "Enter registration number: ";
    cin.getline(reg, 30);

    // Open file for appending
    int fd = open("students.txt",
                  O_WRONLY | O_CREAT | O_APPEND, 0644);

    if (fd == -1) {
        perror("File opening failed");
        return 1;
    }

    char record[100];

    snprintf(record, sizeof(record),
             "%s - %s\n", name, reg);

    if (write(fd, record, strlen(record)) == -1) {
        perror("Write failed");
        close(fd);
        return 1;
    }

    close(fd);

    // Reopen file for reading
    fd = open("students.txt", O_RDONLY);

    if (fd == -1) {
        perror("Reading failed");
        return 1;
    }

    char buffer[100];
    ssize_t bytes;
    int total = 0;

    cout << "\nStudent Records:\n";

    while ((bytes = read(fd, buffer, sizeof(buffer))) > 0) {
        cout.write(buffer, bytes);
        total += bytes;
    }

    if (bytes == -1) {
        perror("Read failed");
    }
    else {
        cout << "\nTotal bytes read: " << total << endl;
    }

    close(fd);

    return 0;
}

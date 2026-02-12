#include <stdio.h>
#include <stdlib.h>

int main(void) {
    // Open a pipe to run the shell command "ipcs -q"
    FILE *fp = popen("ipcs -q", "r");
    if (fp == NULL) {
        perror("popen");
        exit(EXIT_FAILURE);
    }

    char line[256];  // buffer to hold each line of output

    // Read each line from the command output
    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%s", line);  // print it out
    }

    // Close the pipe and end
    pclose(fp);
    return 0;
}


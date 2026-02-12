#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <utmpx.h>
#include <time.h>
#include <paths.h>
#include <errno.h>

int main(int argc, char *argv[])
{
    const char *filename = _PATH_UTMP;
    struct utmpx *ut;

    if (argc > 1 && strcmp(argv[1], "--help") == 0)
    {
        fprintf(stderr, "Usage: %s [utmpx-path]\n", argv[0]);
        return EXIT_SUCCESS;
    }

    if (argc > 1)
    {
        filename = argv[1];
        if (utmpxname(filename) == -1)
        {
            perror("utmpxname");
            return EXIT_FAILURE;
        }
    }

    setutxent();

    printf("%-10s %-10s %-6s %-15s %s", "USER", "TYPE", "PID", "HOST", "TIME\n");
    printf("---------------------------------------------------------------\n");

    while ((ut = getutxent()) != NULL)
    {
        const char *type =
            (ut->ut_type == EMPTY) ? "EMPTY" :
            (ut->ut_type == RUN_LVL) ? "RUN_LVL" :
            (ut->ut_type == BOOT_TIME) ? "BOOT_TIME" :
            (ut->ut_type == NEW_TIME) ? "NEW_TIME" :
            (ut->ut_type == OLD_TIME) ? "OLD_TIME" :
            (ut->ut_type == INIT_PROCESS) ? "INIT_PR" :
            (ut->ut_type == LOGIN_PROCESS) ? "LOGIN_PR" :
            (ut->ut_type == USER_PROCESS) ? "USER_PR" :
            (ut->ut_type == DEAD_PROCESS) ? "DEAD_PR" : "???";

        printf("%-10s %-10s %-6ld %-15s %s",
               *ut->ut_user ? ut->ut_user : "-",
               type,
               (long) ut->ut_pid,
               *ut->ut_host ? ut->ut_host : "-",
               ctime((const time_t *)&ut->ut_tv.tv_sec));
    }

    endutxent();
    return EXIT_SUCCESS;
}



		

#ifndef BECOME_DAEMON_H
#define BECOME_DAEMON_H

//bitmask values for 'flags' arg of becomeDaemon()

//don't chdir("/")
#define BD_NO_CHDIR		01

//don't close all open files
#define BD_NO_CLOSE_FILES	02

//don't reopen stdin, stdout and stderr to /dev/null
#define BD_NO_REOPEN_STD_FDS	04

//don't do a umask(0)
#define BD_NO_UMASK0		010

//maximum file descriptos to close if sysconf(_SC_OPEN_MAX) 
//is indeterminate
#define BD_MAX_CLOSE		8192


//function prototype: daemonize  the current process
int becomeDaemon(int flags);

#endif



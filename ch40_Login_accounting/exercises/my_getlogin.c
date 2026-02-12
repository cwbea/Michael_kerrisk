#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <utmpx.h>
#include <errno.h>

char *my_getlogin(void)
{
	//find name of controlling terminal
	char *tty = ttyname(STDIN_FILENO);
	if (tty == NULL)
	{
		errno = ENOTTY;
		return NULL;
	}

	printf("Controlling terminal: %s\n", tty);

	//open utmpx database
	if (strncmp(tty, "/dev/", 5) == 0)
		tty += 5;

	struct utmpx *entry;
	setutxent();

	while ((entry = getutxent()) != NULL)
	{
		if (entry->ut_type == USER_PROCESS && 
		   strncmp(entry->ut_line, tty, sizeof(entry->ut_line)) == 0)
		{
			static char user[sizeof(entry->ut_user) + 1];
			strncpy(user, entry->ut_user, sizeof(entry->ut_user));
			user[sizeof(entry->ut_user)] = '\0';
			endutxent();
			return user;
			
		}
	}

	endutxent();
	

	//fallback: check enviroment, if utmp has no entry
	const char *envuser = getenv("LOGNAME");
	if (!envuser)
		envuser = getenv("USER");

	if (envuser)
	{
		return (char *)envuser;
	}

	errno = ENOENT;
	return NULL;
	
}


int main(void)
{
	char *mine = my_getlogin();
	char *real = getlogin();

	printf("my_getlogin(): %s\n", mine ? mine : "(null)");
	printf("getlogin():    %s\n", real ? real : "(null)");
	
	return 0;
}

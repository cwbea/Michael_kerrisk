#define _DEFAULT_SOURCE
#define _XOPEN_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pwd.h>
#include <shadow.h>
#include <errno.h>
#include <sys/capability.h>

static int modifyCap(int capability, int setting)
{
	cap_t caps;
	cap_value_t capList[1];

	caps = cap_get_proc();
	if (caps == NULL)
		return -1;

	capList[0] = capability;
	if (cap_set_flag(caps, CAP_EFFECTIVE, 1, capList, setting) == -1)
	{
		cap_free(caps);
		return -1;
	}

	if (cap_set_proc(caps) == -1)
	{
		cap_free(caps);
		return -1;
	}

	if (cap_free(caps) == -1)
		return -1;

	return 0;
}


static int raiseCap(int capability)
{
	return modifyCap(capability, CAP_SET);
}

static int dropAllCaps(void)
{
	cap_t empty;
	int s;

	empty = cap_init();
	if (empty == NULL)
		return -1;

	s = cap_set_proc(empty);

	if (cap_free(empty) == -1)
		return -1;

	return s;
}


int main()
{
	printf("Step 1: Program started successfully.\n");
	
	long lnmax;
	char *username;
	size_t len;
	struct passwd *pwd;
	char *clear_pwd;
	char *encrypted;
	char *p;

	lnmax = sysconf(_SC_LOGIN_NAME_MAX);
	if (lnmax == -1)
		lnmax = 256;

	username = malloc(lnmax);
	if (username == NULL)
	{
		perror("malloc failed");
		exit(EXIT_FAILURE);
	}

	printf("Username: ");
	fflush(stdout);
	
	if (fgets(username, lnmax, stdin) == NULL)
		exit(EXIT_FAILURE);

	len = strlen(username);
	if (username[len - 1] == '\n')
		username[len - 1] = '\0';

	pwd = getpwnam(username);
	if (pwd == NULL)
	{
		fprintf(stderr, "Could not find user: %s\n", username);
		exit(EXIT_FAILURE);
	}

	//temporarily raise CAP_DAC_READ_SEARCH so we can read /etc/shadow
	if (raiseCap(CAP_DAC_READ_SEARCH) == -1)
	{
		perror("raiseCap");
		exit(EXIT_FAILURE);
	}

	struct spwd *sp = getspnam(username);
	if (sp == NULL && errno == EACCES)
	{
		fprintf(stderr, "No permission to read shadow password file\n");
		dropAllCaps();
		exit(EXIT_FAILURE);
	}

	if (dropAllCaps() == -1)
	{
		perror("dropAllCaps");
		exit(EXIT_FAILURE);
	}

	if (sp != NULL)
	{
		pwd->pw_passwd = sp->sp_pwdp;
	}



	printf("Retrieved password record for UID=%ld\n", (long)pwd->pw_uid);

	
	clear_pwd = getpass("Password: ");
	if (clear_pwd == NULL)
	{
		fprintf(stderr, "Failed to read password\n");

		if (username)
		{
			memset(username, 0, lnmax);
			free(username);
		}

		exit(EXIT_FAILURE);
	}


	encrypted = crypt(clear_pwd, pwd->pw_passwd);
	if (encrypted == NULL)
	{
		perror("crypt");
		exit(EXIT_FAILURE);
	}

	for (p = clear_pwd; *p != '\0'; ++p)
		*p = '\0';

	if (strcmp(encrypted, pwd->pw_passwd) == 0)
	{
		printf("Successfully authenticated: UID=%ld\n", (long) pwd->pw_uid);
	}
	else
	{
		printf("Incorrect password");
		exit(EXIT_FAILURE);
	}

	memset(username, 0, lnmax);
	free(username);
	return 0;
}




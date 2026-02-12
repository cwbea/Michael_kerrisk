#define _DEFAULT_SOURCE
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "tlpi_hdr.h"

int main(int argc, char *argv[])
{
	(void)argc;

	struct hostent *h;		//pointer to store host info
	char **pp;			//pointer-to-pointer for iterating arrays
	char str[INET6_ADDRSTRLEN];	//buffer to store IP address strings

	//argv++ skips program name
	for (argv++; *argv != NULL; argv++)
	{
		//perform DNS lookup for the current hostname
		h = gethostbyname(*argv);
		if (h == NULL)
		{
			fprintf(stderr, "gethostbyname() failed for '%s': %s\n", 
					*argv, hstrerror(h_errno));
			continue;	//skip to next hostname on error
		}

		//display canonical (official) hostname
		printf("Canonical name: %s\n", h->h_name);

		//display all hostname aliases
		printf(" alias(es):	");
		for (pp = h->h_aliases; *pp != NULL; pp++)
			printf(" %s", *pp);
		printf("\n");

		//display address family type (IPV4 or IPV6)
		printf(" address type:  %s\n", 
			(h->h_addrtype == AF_INET) ? "AF_INET" :
		       	(h->h_addrtype == AF_INET6) ? "AF_INET6" : "???");

		//display all IP addresses for this host
		if (h->h_addrtype == AF_INET || h->h_addrtype == AF_INET6)
		{
			printf("  address(es):  ");
			for (pp = h->h_addr_list; *pp != NULL; pp++)
				printf(" %s", 
				     inet_ntop(h->h_addrtype, *pp, str, INET6_ADDRSTRLEN));
			printf("\n");
		}
	}

	exit(EXIT_SUCCESS);
}
		






#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <pwd.h>
#include <grp.h>
#include <sys/acl.h>
#include <acl/libacl.h>

static void usage(const char *progName)
{
	fprintf(stderr, "Usage %s [u|g] name filename\n", progName);
	fprintf(stderr, " u = lookup by user, g = lookup by group\n");
	exit(EXIT_FAILURE);
}

int main(int argc, char *argv[])
{
	if (argc != 4)
	{
		usage(argv[0]);
	}

	char type = argv[1][0];
	char *name = argv[2];
	char *filename = argv[3];

	uid_t uid = -1;
	gid_t gid = -1;

	if (type == 'u')
	{
		struct passwd *pwd = getpwnam(name);
		if (pwd == NULL)
		{
			fprintf(stderr, "No such user: %s\n", name);
			exit(EXIT_FAILURE);
		}

		uid = pwd->pw_uid;
	}

	else if (type == 'g')
	{
		struct group *grp = getgrnam(name);
		if (grp == NULL)
		{
			fprintf(stderr, "No such group: %s\n", name);
			exit(EXIT_FAILURE);
		}

		gid = grp->gr_gid;
	}

	else
	{
		usage(argv[0]);
	}


	acl_t acl = acl_get_file(filename, ACL_TYPE_ACCESS);
	if (acl == NULL)
	{
		perror("acl_get_file");
		exit(EXIT_FAILURE);
	}

	acl_entry_t entry;
	int entryId = ACL_FIRST_ENTRY;

	while (acl_get_entry(acl, entryId, &entry) == 1)
	{
		entryId = ACL_NEXT_ENTRY;

		acl_tag_t tag;
		if (acl_get_tag_type(entry, &tag) == -1)
		{
			perror("acl_get_tag_type");
			exit(EXIT_FAILURE);
		}

		void *qualifier;

		if (type == 'u' && tag == ACL_USER)
		{
			qualifier = acl_get_qualifier(entry);
			if (qualifier == NULL)
			{
				perror("acl_get_qualifier");
				exit(EXIT_FAILURE);
			}

			uid_t entryUid = *(uid_t *)qualifier;
			acl_free(qualifier);

			if (entryUid == uid)
			{
				acl_permset_t permset;
				if (acl_get_permset(entry, &permset) == -1)
				{
					perror("acl_get_permset");
					exit(EXIT_FAILURE);
				}

				printf("Permissions for user %s: ", name);
				printf("%c", acl_get_perm(permset, ACL_READ) ? 'r' : '-');
				printf("%c", acl_get_perm(permset, ACL_WRITE) ? 'w' : '-');
				printf("%c\n", acl_get_perm(permset, ACL_EXECUTE) ? 'x' : '-');
			}
		}

		else if (type == 'g' && tag == ACL_GROUP)
		{
			qualifier = acl_get_qualifier(entry);
			if (qualifier == NULL)
			{
				perror("acl_get_qualifier");
				exit(EXIT_FAILURE);
			}

			gid_t entryGid = *(gid_t *)qualifier;
			acl_free(qualifier);

			if (entryGid == gid)
			{
				acl_permset_t permset;
				if (acl_get_permset(entry, &permset) == -1)
				{
					perror("acl_get_permset");
					exit(EXIT_FAILURE);
				}

				printf("Permissions for group %s: ", name);
				int r = acl_get_perm(permset, ACL_READ);
				int w = acl_get_perm(permset, ACL_WRITE);
				int x = acl_get_perm(permset, ACL_EXECUTE);

				printf("%c%c%c", r ? 'r' : '-', w ? 'w' : '-', x ? 'x' : '-');


				acl_entry_t maskEntry;
				int maskFound = 0;
				acl_permset_t maskset;

				int maskId = ACL_FIRST_ENTRY;
				while (acl_get_entry(acl, maskId, &maskEntry) == 1)
				{
					maskId = ACL_NEXT_ENTRY;
					acl_tag_t maskTag;
					acl_get_tag_type(maskEntry, &maskTag);
					if (maskTag == ACL_MASK)
					{
						if (acl_get_permset(maskEntry, &maskset) == -1)
						{
							perror("acl_get_permset(mask)");
							exit(EXIT_FAILURE);
						}

						maskFound = 1;
						break;
					}
				}

				if (maskFound)
				{
					printf(" (Effective: ");
					printf("%c", (r && acl_get_perm(maskset, ACL_READ))
							? 'r' : '-');

					printf("%c", (w && acl_get_perm(maskset, ACL_WRITE))
							? 'w' : '-');

					printf("%c", (x && acl_get_perm(maskset, ACL_EXECUTE))
							? 'x' : '-');

					printf(")");
				}

				printf("\n");
			}
		}
	}

	acl_free(acl);

	return 0;
}

								



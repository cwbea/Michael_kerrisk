#define _XOPEN_SOURCE 500

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>
#include <sys/inotify.h>
#include <ftw.h>
#include <sys/types.h>
#include <errno.h>
#include <sys/stat.h>

#define BUF_LEN (10 * (sizeof(struct inotify_event) + NAME_MAX + 1))

static int inotifyFd;
static char rootPath[PATH_MAX];

void errExit(const char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

void addWatch(const char *path)
{
	int wd = inotify_add_watch(inotifyFd, path, IN_CREATE | IN_DELETE | IN_MOVED_FROM |
			IN_MOVED_TO);

	if (wd == -1)
	{
		fprintf(stderr, "Could not watch %s: %s\n", path, strerror(errno));
	}
	else
	{
		printf("Now watching directory: %s (wd=%d)\n", path, wd);
	}
}

static int walkTree(const char *fpath, const struct stat *sb, int typeflag, struct FTW *ftwbuf)
{
	if (typeflag == FTW_D)
	{
		addWatch(fpath);
	}

	return 0;
}

void logEvent(struct inotify_event *i)
{
	if (i->mask & IN_CREATE)
	{
		printf("Created: %s\n", i->len ? i->name : " (unknown)");
	}

	if (i->mask & IN_DELETE)
	{
		printf("Deleted: %s\n", i->len ? i->name : "(unknown)");
	}

	if (i->mask & IN_MOVED_FROM)
	{
		printf("Moved from: %s\n", i->len ? i->name : "(unknown)");
	}

	if (i->mask & IN_MOVED_TO)
	{
		printf("Moved to: %s\n", i->len ? i->name : "(unknown)");
	}

	if (i->mask & IN_ATTRIB)
	{
		printf("Moved to: %s\n", i->len ? i->name : "(unknown)");
	}

	if (i->mask & IN_MODIFY)
	{
		printf("Modified: %s\n", i->len ? i->name : "(unknown)");
	}

	if (i->mask & IN_MOVE_SELF)
	{
		printf("Directory moved: self\n");
	}

	if ((i->mask & IN_CREATE) && (i->mask & IN_ISDIR))
	{
		printf("New subdirectory detected: %s\n", i->len ? i->name : "(unknown)");
		
		char fullPath[PATH_MAX];
		snprintf(fullPath, sizeof(fullPath), "%s/%s", rootPath, i->name);

		addWatch(fullPath);
	}
}
		


int main(int argc, char *argv[])
{
	ssize_t numRead;
	char buf[BUF_LEN];
	char *p;
	struct inotify_event *event;

	if (argc != 2)
	{
		fprintf(stderr, "Usage: %s <directory>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	inotifyFd = inotify_init1(0);
	if (inotifyFd == -1)
		errExit("inotify_init");

	if (nftw(argv[1], walkTree, 20, 0) == -1)
		errExit("nftw");

	for (;;)
	{
		numRead = read(inotifyFd, buf, BUF_LEN);

		if (numRead == -1)
			errExit("read");

		for (p = buf; p < buf + numRead; )
		{
			event = (struct inotify_event *) p;

			logEvent(event);

			p += sizeof(struct inotify_event) + event->len;
		}
	}

	close(inotifyFd);
	exit(EXIT_SUCCESS);
}


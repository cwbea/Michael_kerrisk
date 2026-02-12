no timestamps are changed by stat(), because it’s just querying metadata.

atime is only updated when the file data is accessed (e.g., cat file).

mtime is only updated when file contents change.

ctime is only updated when inode metadata changes (chmod, chown, link, unlink, etc.).

stat() does none of these—it’s a pure read of inode info.

so:

No, stat() does not modify any of the file’s timestamps, because it only retrieves information;
it doesn’t access file contents or change metadata.

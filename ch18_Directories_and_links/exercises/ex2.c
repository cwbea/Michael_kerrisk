By POSIX definition, chmod() operates on the target of a symlink, not the symlink itself.

Here, the target is "myfile".

But look carefully: the symlink was created with a relative path ("myfile").

From the parent directory (..), "myfile" does not exist (because myfile is inside test/, not in ..).

So when chmod("../mylink", ...) tries to follow the symlink:

It resolves to ../myfile (from the parent’s perspective).

That file doesn’t exist.

Therefore chmod() fails with ENOENT (“No such file or directory”).

The key points

chmod() always affects the target of the symlink.

To change a symlink’s metadata itself, you would need lchmod() (but that is not portable, and on
Linux, lchmod() is usually not implemented).

Since the symlink points to a relative path, its resolution depends on the directory from which the
symlink is accessed.

In this case, the symlink ../mylink points to ../myfile (which doesn’t exist), so chmod() fails.

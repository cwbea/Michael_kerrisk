(a) owner locked out if owner perms = 0

concept: the kernel checks owner → group → other in that order. 
if you’re the owner, only the owner bits apply, even if group/other allow access

# make a test file
echo "hello" > a.txt

# check default perms (usually 644)
ls -l a.txt

# remove all owner perms
chmod u-rwx a.txt
ls -l a.txt
# expect: ----------rw-r-- a.txt

# now try to read as the owner
cat a.txt
# should say: Permission denied

this shows that owner can't fall back to group/other bits


(b) directory with read but no execute

concept:
r on a directory = list names.
x = traverse/search inside (needed to actually open files).

mkdir bdir
echo "file1" > bdir/f1.txt
chmod 400 bdir          # read-only, no execute
ls bdir                 # lists file names (works)
cat bdir/f1.txt         # Permission denied (can’t access inside)


(c) permissions needed for common operations

1. create a new file

need write + execute on the parent directory (to modify its contents).

file itself doesn’t exist yet, so its perms don’t matter at creation.
mkdir cdir
chmod 300 cdir       # write+execute only
touch cdir/new.txt   # works

2. open a file for reading

need read on the file itself.

need execute on the parent directory (to traverse).
echo hi > cdir/readme
chmod 400 cdir/readme     # file readable
chmod 100 cdir            # dir execute only
cat cdir/readme           # works

3.open a file for writing

need write on the file itself.

need execute on the parent directory.

chmod 200 cdir/readme     # file write-only
echo test > cdir/readme   # works (truncates file)


4. delete a file

deletion depends on the parent directory, not the file.

need write+execute on the parent dir.

file’s own perms don’t matter.

chmod 700 cdir
touch cdir/delme
chmod 000 cdir/delme      # no perms
rm cdir/delme             # still works

5. rename a file

need write+execute on both source and target directories.

touch cdir/oldname
mv cdir/oldname cdir/newname   # works if parent dir has wx

6. if target file already exists

then you also need write permission on the target file itself (to overwrite it).

echo 1 > cdir/t1
echo 2 > cdir/t2
chmod u-w cdir/t2
mv cdir/t1 cdir/t2   # fails (no write on target file)

7. sticky bit on directory (+t)

when set, only the owner of the file, the owner of the directory, or root can delete/rename files.

common on /tmp.

mkdir sticky
chmod 1777 sticky    # world writable + sticky
# user1 creates a file
# user2 can’t delete or rename it, even though dir is 777

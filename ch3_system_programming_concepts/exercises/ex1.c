The reboot() system call can reboot, halt, or power off the system.

This is a very sensitive operation, because an incorrect or accidental call could crash or 
restart the system unexpectedly or the call fails with EINVAL

To prevent accidental execution, Linux requires special constants, called magic numbers, to be
passed as arguments, magic numbers act as safeguard here.

Hexadecimal is easier for humans and programmers to recognize patterns and see “special” constants

The hexadecimal decimal equivalent for LINUX_REBOOT_MAGIC2 is 0x28121969,  which can be 
interpreted as 28-12-1969 (Linux birth date), knowing the significance of this number doubly 
ensures the programmer knows exactly what he is doing.

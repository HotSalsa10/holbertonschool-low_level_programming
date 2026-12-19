# Secure Data Handling Lab

A small in-memory session store in C. The lab is about fixing who owns each piece of memory, so nothing is freed twice, used after free or leaked.

Only session.c and store.c are changed. main.c, the headers and the Makefile are the original ones.

Build with `make` and run `./secure_store`, then type commands like `ADD a1 7 hello`, `GET a1`, `SET a1 bye`, `DEL a1`, `CLEAR`, `EXIT`.

#ifndef MAIN_H
#define MAIN_H

#include <unistd.h>

int _putchar(char c);
ssize_t read_textfile(const char *filename, size_t letters);
int create_file(const char *filename, char *text_content);
int append_text_to_file(const char *filename, char *text_content);
void close_file(int fd);
void copy_content(int fd_from, int fd_to, char *file_from, char *file_to);
void close_elf(int fd);
void print_ident(unsigned char *e_ident);
void print_osabi(unsigned char *e_ident);
void print_type_entry(unsigned int type, unsigned long int entry,
		      unsigned char *e_ident);

#endif

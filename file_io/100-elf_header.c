#include <elf.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "main.h"

/**
 * close_elf - closes a file descriptor
 * @fd: the file descriptor to close
 */
void close_elf(int fd)
{
	if (close(fd) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd);
		exit(98);
	}
}

/**
 * print_ident - prints the magic, class, data and version lines
 * @e_ident: the first 16 bytes of the header
 */
void print_ident(unsigned char *e_ident)
{
	int i;

	printf("  Magic:   ");
	for (i = 0; i < EI_NIDENT; i++)
	{
		printf("%02x", e_ident[i]);
		if (i < EI_NIDENT - 1)
			printf(" ");
	}
	printf("\n");

	printf("  Class:                             ");
	if (e_ident[EI_CLASS] == ELFCLASS32)
		printf("ELF32\n");
	else if (e_ident[EI_CLASS] == ELFCLASS64)
		printf("ELF64\n");
	else if (e_ident[EI_CLASS] == ELFCLASSNONE)
		printf("none\n");
	else
		printf("<unknown: %x>\n", e_ident[EI_CLASS]);

	printf("  Data:                              ");
	if (e_ident[EI_DATA] == ELFDATA2LSB)
		printf("2's complement, little endian\n");
	else if (e_ident[EI_DATA] == ELFDATA2MSB)
		printf("2's complement, big endian\n");
	else if (e_ident[EI_DATA] == ELFDATANONE)
		printf("none\n");
	else
		printf("<unknown: %x>\n", e_ident[EI_DATA]);

	printf("  Version:                           %d", e_ident[EI_VERSION]);
	if (e_ident[EI_VERSION] == EV_CURRENT)
		printf(" (current)");
	printf("\n");
}

/**
 * print_osabi - prints the OS/ABI and ABI Version lines
 * @e_ident: the first 16 bytes of the header
 */
void print_osabi(unsigned char *e_ident)
{
	printf("  OS/ABI:                            ");
	switch (e_ident[EI_OSABI])
	{
	case ELFOSABI_NONE:
		printf("UNIX - System V\n");
		break;
	case ELFOSABI_HPUX:
		printf("UNIX - HP-UX\n");
		break;
	case ELFOSABI_NETBSD:
		printf("UNIX - NetBSD\n");
		break;
	case ELFOSABI_GNU:
		printf("UNIX - GNU\n");
		break;
	case ELFOSABI_SOLARIS:
		printf("UNIX - Solaris\n");
		break;
	case ELFOSABI_IRIX:
		printf("UNIX - IRIX\n");
		break;
	case ELFOSABI_FREEBSD:
		printf("UNIX - FreeBSD\n");
		break;
	case ELFOSABI_TRU64:
		printf("UNIX - TRU64\n");
		break;
	default:
		printf("<unknown: %x>\n", e_ident[EI_OSABI]);
	}
	printf("  ABI Version:                       %d\n",
		e_ident[EI_ABIVERSION]);
}

/**
 * print_type_entry - prints the type and the entry point address
 * @type: the e_type value from the header
 * @entry: the e_entry value from the header
 * @e_ident: the first 16 bytes of the header
 */
void print_type_entry(unsigned int type, unsigned long int entry,
		      unsigned char *e_ident)
{
	unsigned long int res = 0;
	int i, size = 8;

	/* big endian files keep the bytes the other way, so flip them */
	if (e_ident[EI_DATA] == ELFDATA2MSB)
	{
		type = ((type >> 8) | (type << 8)) & 0xffff;
		if (e_ident[EI_CLASS] == ELFCLASS32)
			size = 4;
		for (i = 0; i < size; i++)
		{
			res = (res << 8) | (entry & 0xff);
			entry = entry >> 8;
		}
		entry = res;
	}
	printf("  Type:                              ");
	if (type == ET_NONE)
		printf("NONE (None)\n");
	else if (type == ET_REL)
		printf("REL (Relocatable file)\n");
	else if (type == ET_EXEC)
		printf("EXEC (Executable file)\n");
	else if (type == ET_DYN)
		printf("DYN (Shared object file)\n");
	else if (type == ET_CORE)
		printf("CORE (Core file)\n");
	else
		printf("<unknown>: %x\n", type);
	printf("  Entry point address:               0x%lx\n", entry);
}

/**
 * main - displays the information in the ELF header of a file
 * @argc: number of arguments
 * @argv: the arguments
 *
 * Return: 0 on success, exits with 98 on error
 */
int main(int argc, char *argv[])
{
	Elf64_Ehdr h;
	Elf32_Ehdr *h32 = (Elf32_Ehdr *)&h;
	unsigned long int entry;
	ssize_t r;
	int fd;

	if (argc != 2)
	{
		dprintf(STDERR_FILENO, "Usage: elf_header elf_filename\n");
		exit(98);
	}
	fd = open(argv[1], O_RDONLY);
	r = read(fd, &h, sizeof(h));
	if (fd == -1 || r == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read file %s\n", argv[1]);
		exit(98);
	}
	if (r < EI_NIDENT || h.e_ident[EI_MAG0] != ELFMAG0 ||
	    h.e_ident[EI_MAG1] != ELFMAG1 || h.e_ident[EI_MAG2] != ELFMAG2 ||
	    h.e_ident[EI_MAG3] != ELFMAG3)
	{
		dprintf(STDERR_FILENO, "Error: %s is not an ELF file\n", argv[1]);
		exit(98);
	}
	entry = h.e_entry;
	if (h.e_ident[EI_CLASS] == ELFCLASS32)
		entry = h32->e_entry;
	printf("ELF Header:\n");
	print_ident(h.e_ident);
	print_osabi(h.e_ident);
	print_type_entry(h.e_type, entry, h.e_ident);
	close_elf(fd);
	return (0);
}

#include <stdio.h>
#include <stdlib.h>
#include <sys/utsname.h>
#include <string.h>

#define AMARILLO "\033[1;33m"
#define VERDE    "\033[1;32m"
#define RESET    "\033[0m"

static void mostrar_ayuda(const char *programa)
{
	printf(
		"Usage: %s [OPTION]\n"
		"\n"
		"Show system information in human-readable format using uname.\n"
		"\n"
		"Options:\n"
		"	-h, --help shows this help and exits\n"
		"\n"
		"Sample:\n"
		"	%s\n",
		programa,
		programa
	);
}


int main(int argc, char *argv[])
{
	struct utsname sistema;

	if (argc > 1) {
		if (strcmp(argv[1], "--help") == 0 ||
			strcmp(argv[1], "-h") == 0) {
				mostrar_ayuda(argv[0]);
				return EXIT_SUCCESS;
			}
		fprintf(stderr, "Unknown option: %s\n", argv[1]);
		fprintf(stderr, "Try «%s --help» for more information.\n",
			argv[0]);

		return EXIT_FAILURE;
	} 

	if (uname(&sistema) == -1) {
		perror("error uname");
		return EXIT_FAILURE;
	}

	printf(AMARILLO "Operating system (uname -s):		" VERDE "%s\n" RESET, sistema.sysname);
	printf(AMARILLO "Host name (uname -n):			" VERDE "%s\n" RESET, sistema.nodename);
	printf(AMARILLO "OS release (uname -r):			" VERDE "%s\n" RESET, sistema.release);
	printf(AMARILLO "OS version (uname -v):			" VERDE "%s\n" RESET, sistema.version);
	printf(AMARILLO "Machine architecture (uname -m):	" VERDE "%s\n" RESET, sistema.machine);
	
	return EXIT_SUCCESS;
}

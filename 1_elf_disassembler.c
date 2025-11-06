#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_COMMAND_LEN 512
#define MAX_FILENAME_LEN 256

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <path_to_elf_file>\n", argv[0]);
        return 1;
    }

    char *elf_path = argv[1];

    if (access(elf_path, F_OK) != 0) {
        fprintf(stderr, "Error: File '%s' does not exist\n", elf_path);
        return 1;
    }

    if (access(elf_path, R_OK) != 0) {
        fprintf(stderr, "Error: File '%s' is not readable\n", elf_path);
        return 1;
    }

    char output_filename[MAX_FILENAME_LEN];
    char *base_name = strrchr(elf_path, '/');
    if (base_name) {
        base_name++;
    } else {
        base_name = elf_path;
    }

    snprintf(output_filename, sizeof(output_filename), "%s_disassembly.txt", base_name);

    char command[MAX_COMMAND_LEN];
    snprintf(command, sizeof(command),
             "objdump -d -j .text %s > %s",
             elf_path, output_filename);

    printf("Disassembling '%s'...\n", elf_path);
    printf("Output will be saved to '%s'\n", output_filename);

    int ret = system(command);

    if (ret == -1) {
        fprintf(stderr, "Error: Failed to execute objdump command\n");
        return 1;
    }

    if (WEXITSTATUS(ret) != 0) {
        fprintf(stderr, "Error: objdump returned non-zero status\n");
        fprintf(stderr, "Make sure the file is a valid ELF executable\n");
        return 1;
    }

    printf("Disassembly completed successfully!\n");
    printf("Check '%s' for the disassembled code\n", output_filename);

    return 0;
}

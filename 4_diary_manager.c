#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>
#include "4_libcrypto.h"

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500
#define PASSWORD "1234"

typedef struct {
    char content[MAX_ENTRY_LENGTH];
    int length;
    int is_encrypted;
} DiaryEntry;

DiaryEntry diary_memory[MAX_ENTRIES];
int entry_count = 0;

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int verify_password() {
    char password[50];
    printf("\nEnter password to access diary: ");
    fflush(stdout);
    
    // Hide password input by disabling terminal echo
    struct termios old_term, new_term;
    tcgetattr(STDIN_FILENO, &old_term);  // Save current terminal settings
    new_term = old_term;
    new_term.c_lflag &= ~ECHO;           // Turn off ECHO flag (hide input)
    tcsetattr(STDIN_FILENO, TCSANOW, &new_term);  // Apply new settings

    fgets(password, sizeof(password), stdin);
    
    tcsetattr(STDIN_FILENO, TCSANOW, &old_term);  // Restore original terminal settings
    printf("\n");

    password[strcspn(password, "\n")] = '\0';

    if (strcmp(password, PASSWORD) == 0) {
        printf("Access granted!\n\n");
        return 1;
    } else {
        printf("Access denied! Incorrect password.\n\n");
        return 0;
    }
}

void add_entry() {
    if (entry_count >= MAX_ENTRIES) {
        printf("Diary is full! Cannot add more entries.\n");
        return;
    }

    printf("\nAdd New Diary Entry\n");
    printf("Enter your diary entry (max %d characters):\n", MAX_ENTRY_LENGTH - 1);
    fflush(stdout);
    
    char input[MAX_ENTRY_LENGTH];
    
    if (fgets(input, sizeof(input), stdin) == NULL) {
        printf("Error reading input.\n");
        return;
    }

    input[strcspn(input, "\n")] = '\0';

    int length = strlen(input);

    char encrypted[MAX_ENTRY_LENGTH];
    encrypt_entry(input, encrypted, length);

    memcpy(diary_memory[entry_count].content, encrypted, length + 1);
    diary_memory[entry_count].length = length;
    diary_memory[entry_count].is_encrypted = 1;

    entry_count++;

    printf("\nEntry added and encrypted successfully!\n");
    printf("Total entries in diary: %d\n", entry_count);
}

void view_entries() {
    if (entry_count == 0) {
        printf("\nNo diary entries found.\n");
        return;
    }

    printf("\nVerify Identity to View Entries\n");

    if (!verify_password()) {
        return;
    }

    printf("Your Diary Entries\n\n");

    for (int i = 0; i < entry_count; i++) {
        char decrypted[MAX_ENTRY_LENGTH];

        if (diary_memory[i].is_encrypted) {
            decrypt_entry(diary_memory[i].content, decrypted, diary_memory[i].length);
        } else {
            strcpy(decrypted, diary_memory[i].content);
        }

        printf("Entry #%d:\n", i + 1);
        printf("%s\n", decrypted);
        printf("-----------------------------------\n\n");
    }
}

void display_encrypted_memory() {
    if (entry_count == 0) {
        printf("\nNo diary entries in memory.\n");
        return;
    }

    printf("\nEncrypted Memory Contents\n\n");

    for (int i = 0; i < entry_count; i++) {
        printf("Entry #%d (encrypted, %d bytes):\n", i + 1, diary_memory[i].length);

        for (int j = 0; j < diary_memory[i].length; j++) {
            printf("%02X ", (unsigned char)diary_memory[i].content[j]);
            if ((j + 1) % 16 == 0) {
                printf("\n");
            }
        }
        printf("\n-----------------------------------\n\n");
    }
}

void print_menu() {
    printf("\nDiary Manager\n");
    printf("1. Add new diary entry\n");
    printf("2. View diary entries (requires password)\n");
    printf("3. Show encrypted memory\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
    fflush(stdout);
}

int main() {
    int choice;

    printf("Encrypted Diary Manager v1.0\n");
    printf("\nAll entries are stored encrypted in memory.\n");
    printf("Password verification required to view plain text.\n");
    printf("Default password: %s\n", PASSWORD);

    while (1) {
        print_menu();

        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Invalid input! Please enter a number.\n");
            continue;
        }
        
        clear_input_buffer();

        switch (choice) {
            case 1:
                add_entry();
                break;

            case 2:
                view_entries();
                break;

            case 3:
                display_encrypted_memory();
                break;

            case 4:
                printf("\nExiting diary manager. Your entries remain encrypted in memory.\n");
                printf("Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice! Please enter 1-4.\n");
        }
    }

    return 0;
}

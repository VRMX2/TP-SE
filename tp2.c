#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <errno.h>
#include <stdbool.h>
#include <string.h>

// ═══════════════════════════════════════════════════════════════════════════
//                          ANSI COLOR CODES
// ═══════════════════════════════════════════════════════════════════════════
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"

// ═══════════════════════════════════════════════════════════════════════════
//                          CONSTANTS & MACROS
// ═══════════════════════════════════════════════════════════════════════════
#define MAX_PATH_LEN 256
#define SEM_PERMISSIONS 0666
#define DEFAULT_SEM_COUNT 4

// Error handling macro
#define FATAL_ERROR(msg) do { \
    fprintf(stderr, RED "✗ Fatal: " RESET msg "\n"); \
    exit(EXIT_FAILURE); \
} while(0)

// ═══════════════════════════════════════════════════════════════════════════
//                          SEMAPHORE OPERATIONS
// ═══════════════════════════════════════════════════════════════════════════

/**
 * @brief Creates or retrieves a semaphore set
 * 
 * This function attempts to create a new semaphore set with the given key.
 * If a set with the same key already exists, it retrieves and returns its ID.
 * 
 * @param key  IPC key for identifying the semaphore set
 * @param n    Number of semaphores in the set
 * @return     Semaphore set identifier (semid)
 * 
 * @note Exits on critical errors
 * @see semget(2)
 */
int semcreate(key_t key, int n) {
    if (n <= 0) {
        FATAL_ERROR("Invalid semaphore count (must be > 0)");
    }

    // Attempt to create a new semaphore set exclusively
    int semid = semget(key, n, IPC_CREAT | IPC_EXCL | SEM_PERMISSIONS);
    
    if (semid == -1) {
        if (errno == EEXIST) {
            // Semaphore set already exists - retrieve its ID
            semid = semget(key, n, SEM_PERMISSIONS);
            
            if (semid == -1) {
                perror(RED "✗ Failed to retrieve existing semaphore set" RESET);
                exit(EXIT_FAILURE);
            }
            
            printf(YELLOW "⚠  Semaphore set already exists" RESET " (ID: " BOLD "%d" RESET ")\n", semid);
        } else {
            // Critical error occurred
            perror(RED "✗ Failed to create semaphore set" RESET);
            exit(EXIT_FAILURE);
        }
    } else {
        printf(GREEN "✓ New semaphore set created" RESET " (ID: " BOLD "%d" RESET ")\n", semid);
    }
    
    return semid;
}

// ═══════════════════════════════════════════════════════════════════════════
//                          UTILITY FUNCTIONS
// ═══════════════════════════════════════════════════════════════════════════

/**
 * @brief Generates an IPC key using ftok
 * 
 * @param path     File path for key generation
 * @param proj_id  Project identifier
 * @return         Generated IPC key
 */
key_t generate_ipc_key(const char *path, int proj_id) {
    key_t key = ftok(path, proj_id);
    
    if (key == -1) {
        perror(RED "✗ ftok() failed" RESET);
        exit(EXIT_FAILURE);
    }
    
    return key;
}

/**
 * @brief Prints a formatted header
 */
void print_header(const char *title) {
    printf("\n");
    printf(CYAN BOLD "╔════════════════════════════════════════════════════════════╗\n" RESET);
    printf(CYAN BOLD "║" RESET "  %-56s  " CYAN BOLD "║\n" RESET, title);
    printf(CYAN BOLD "╚════════════════════════════════════════════════════════════╝\n" RESET);
    printf("\n");
}

/**
 * @brief Prints semaphore information
 */
void print_semaphore_info(int semid, key_t key, int count) {
    printf(BLUE "┌─ Semaphore Set Details ─────────────────────────────────┐\n" RESET);
    printf(BLUE "│" RESET " " BOLD "Semaphore ID:" RESET "  %d\n", semid);
    printf(BLUE "│" RESET " " BOLD "IPC Key:     " RESET "  0x%08x (%d)\n", key, key);
    printf(BLUE "│" RESET " " BOLD "Count:       " RESET "  %d semaphore%s\n", count, count > 1 ? "s" : "");
    printf(BLUE "└──────────────────────────────────────────────────────────┘\n" RESET);
}

/**
 * @brief Prints usage instructions
 */
void print_usage_info(int semid) {
    printf("\n" MAGENTA "► Useful Commands:\n" RESET);
    printf("  " BOLD "View all semaphores:" RESET "    ipcs -s\n");
    printf("  " BOLD "View specific set:  " RESET "    ipcs -s -i %d\n", semid);
    printf("  " BOLD "Remove semaphore:   " RESET "    ipcrm -s %d\n", semid);
    printf("\n");
}

/**
 * @brief Reads a string input with validation
 */
bool read_string(const char *prompt, char *buffer, size_t size) {
    printf(WHITE "%s" RESET, prompt);
    if (scanf("%255s", buffer) != 1) {
        fprintf(stderr, RED "✗ Invalid input\n" RESET);
        return false;
    }
    return true;
}

/**
 * @brief Reads an integer input with validation
 */
bool read_int(const char *prompt, int *value) {
    printf(WHITE "%s" RESET, prompt);
    if (scanf("%d", value) != 1) {
        fprintf(stderr, RED "✗ Invalid input\n" RESET);
        return false;
    }
    return true;
}

// ═══════════════════════════════════════════════════════════════════════════
//                          MAIN PROGRAM
// ═══════════════════════════════════════════════════════════════════════════

int main(void) {
    char path[MAX_PATH_LEN];
    int proj_id;
    key_t key;
    int semid;
    
    // Print header
    print_header("SEMAPHORE SET CREATION UTILITY");
    
    // Get user input
    if (!read_string("📁 Path for ftok (e.g., /tmp or .): ", path, MAX_PATH_LEN)) {
        return EXIT_FAILURE;
    }
    
    if (!read_int("🔢 Project ID (integer, e.g., 65): ", &proj_id)) {
        return EXIT_FAILURE;
    }
    
    // Generate IPC key
    printf("\n" CYAN "⚙  Generating IPC key..." RESET "\n");
    key = generate_ipc_key(path, proj_id);
    printf(GREEN "✓ Key generated: " RESET BOLD "0x%08x" RESET " (%d)\n", key, key);
    
    // Create semaphore set with n=4
    printf("\n" CYAN "⚙  Creating semaphore set (n=%d)..." RESET "\n", DEFAULT_SEM_COUNT);
    semid = semcreate(key, DEFAULT_SEM_COUNT);
    
    // Display results
    printf("\n");
    print_semaphore_info(semid, key, DEFAULT_SEM_COUNT);
    print_usage_info(semid);
    
    printf(GREEN BOLD "✓ Operation completed successfully!\n" RESET);
    
    return EXIT_SUCCESS;
}
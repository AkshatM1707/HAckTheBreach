#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

// Forward declarations
unsigned char* reconstruct_flag(int *length);
void process_flag(char *dest, const unsigned char *src, int len);
void display_greeting(const char *username);

int parse_value(char c) {
    if ('0' <= c && c <= '9') return c - '0';
    if ('a' <= c && c <= 'f') return c - 'a' + 10;
    if ('A' <= c && c <= 'F') return c - 'A' + 10;
    return -1;
}

int main() {
    char username[50], password[50];
    
    // Seed the random number generator
    srand(time(NULL));

    // Decoys to show in `strings`
    puts("HTB{take_the_red_pill}");
    puts("HTB{this_is_not_the_flag}");
    puts("HTB{there_is_no_spoon}");
    puts("HTB{knock_knock}");

    printf("Welcome, human. Who are you? ");
    printf(
"  __  __       _        _           ___   \n"
" |  \\/  | __ _| |_ _ __(_)_ __     / _ \\__\n"
" | |\\/| |/ _` | __| '__| | '_ \\   | | | (_)\n"
" | |  | | (_| | |_| |  | | | | |  | |_| |_\n"
" |_|  |_|\\__,_|\\__|_|  |_|_| |_|___\\___/(_)\n"
"                             |_____|       \n"
"   Welcome to the Matrix — Only the One escapes.\n\n"
);

    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = 0;

    if (strcmp(username, "neo") != 0) {
        puts("Wrong identity.");
        return 1;
    }

    printf("Prove it. Enter the password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0;

    if (strcmp(password, "thereisnospoon") != 0) {
        const char *roasts[] = {
            "You call that hacking?",
            "Even Bro would've facepalmed.",
            "Perhaps try 'password123' next time?",
            "Is that your final answer?",
            "Matrix glitch? Nope. Just you being wrong."
        };
        puts(roasts[rand() % 5]);
        return 1;
    }

    display_greeting(username);
    
    // Get the encrypted flag and its length
    int flag_length = 0;
    unsigned char *encrypted_flag = reconstruct_flag(&flag_length);
    
    if (!encrypted_flag) {
        puts("System failure.");
        return 1;
    }
    
    // Process the flag
    char decrypted[64] = {0};
    process_flag(decrypted, encrypted_flag, flag_length);
    
    // Display the flag
    printf("Flag: HTB{%s}\n", decrypted);
    
    free(encrypted_flag);
    return 0;
}

// Display welcome message
void display_greeting(const char *username) {
    printf("Welcome to the real world, %s.\n", username);
}

// This function reconstructs the encrypted flag from individually calculated bytes
unsigned char* reconstruct_flag(int *length) {
    // The flag is 26 bytes long after reconstruction
    *length = 26;
    unsigned char *flag = (unsigned char*)malloc(*length);
    
    if (!flag) return NULL;
    
    // This is the encrypted flag "r34l_h4ck3rs_3sc4p3_m4tr1x" with key "matrix"
    // Each byte is calculated individually to avoid string detection
    flag[0] = 'r' ^ 'm';  // Part of "r34l_"
    flag[1] = '3' ^ 'a';
    flag[2] = '4' ^ 't';
    flag[3] = 'l' ^ 'r';
    flag[4] = '_' ^ 'i';
    
    flag[5] = 'h' ^ 'x';  // Part of "h4ck3r"
    flag[6] = '4' ^ 'm';
    flag[7] = 'c' ^ 'a';
    flag[8] = 'k' ^ 't';
    flag[9] = '3' ^ 'r';
    flag[10] = 'r' ^ 'i';
    
    flag[11] = 's' ^ 'x'; // Part of "s_3"
    flag[12] = '_' ^ 'm';
    flag[13] = '3' ^ 'a';
    
    flag[14] = 's' ^ 't'; // Part of "sc4p3"
    flag[15] = 'c' ^ 'r';
    flag[16] = '4' ^ 'i';
    flag[17] = 'p' ^ 'x';
    flag[18] = '3' ^ 'm';
    
    flag[19] = '_' ^ 'a'; // Part of "_m4tr"
    flag[20] = 'm' ^ 't';
    flag[21] = '4' ^ 'r';
    flag[22] = 't' ^ 'i';
    flag[23] = 'r' ^ 'x';
    
    flag[24] = '1' ^ 'm'; // Part of "1x"
    flag[25] = 'x' ^ 'a';
    
    return flag;
}

// This function processes the flag by XORing with a key
void process_flag(char *dest, const unsigned char *src, int len) {
    // Reconstructing the key at runtime
    char key[7];
    key[0] = 109; // 'm' in ASCII
    key[1] = 97;  // 'a'
    key[2] = 116; // 't'
    key[3] = 114; // 'r'
    key[4] = 105; // 'i'
    key[5] = 120; // 'x'
    key[6] = 0;   // null terminator
    
    // Decryption
    for (int i = 0; i < len; i++) {
        dest[i] = src[i] ^ key[i % 6];
    }
    dest[len] = '\0';
}
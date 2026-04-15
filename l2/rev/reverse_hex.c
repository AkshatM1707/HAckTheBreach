#include <stdio.h>
#include <string.h>

int main() {
    char input[50];
    char correct_password[] = "reversethis";
    
    // The flag in hex: HTB{hex_decoded_flag}
    char *hidden_flag = "4854427b776f775f796f755f6b6e6f775f7570787d";

    printf("Enter the password: ");
    scanf("%s", input);

    if (strcmp(input, correct_password) == 0) {
        printf("Access granted. You found the correct password!\n");
    } else {
        printf("Access denied. Try again.\n");
    }

    return 0;
}

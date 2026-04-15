#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define K "CSUCKS" 
#define UNUSED(x) (void)(x) 

void decrypt(unsigned char *data, int len, char *key) {
    for (int i = 0; i < len; i++) {
        data[i] ^= key[i % strlen(key)];
    }
}

int main() {
    unsigned char enc[] = { 0x0b, 0x07, 0x17, 0x38, 0x12, 0x63, 0x36, 0x0c, 0x33, 0x2a, 0x33, 0x60, 
                            0x27, 0x0c, 0x21, 0x2b, 0x78, 0x0c, 0x20, 0x63, 0x31, 0x70, 0x36 }; // Correct encrypted flag
    
    int length = sizeof(enc) / sizeof(enc[0]);
    char *key = K;
    
    decrypt(enc, length, key);
    
    printf("The correct flag is : %s\n", enc);
    
    return 0;
}

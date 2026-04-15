#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>


char *flag = "\x49\x40\x42\x4a\x55\x49\x44\x43\x53\x44\x40\x42\x49\x48\x52\x47\x54\x4f";


char *real_flag = "\x69\x75\x63\x5a\x78\x4e\x54\x7e\x4d\x44\x40\x53\x4f\x55\x7e\x49\x4e\x56\x7e\x55\x4e\x7e\x53\x44\x57\x44\x53\x52\x44\x7e\x44\x4f\x46\x48\x4f\x44\x44\x53\x5c";

typedef int32_t i32;

i32 axor(int a, int b){
    i32 res = 0;
    for(i32 i = 31; i >= 0; i--){
        bool b1 = a & (1 << i);
        bool b2 = b & (1 << i);

        bool xbit = (b1 & b2) ? 0 : (b1 | b2);
        res <<= 1;
        res |= xbit;
    }
    return res;
}

int main(void){
    char key[40];
    printf("enter the password:> ");
    scanf("%40s", key);

    int m = 0;
    for (int i = 0; i < 18; i++){ 
        m |= axor(
            axor(key[i], 0x21),
            flag[i]
        );
    }

    if (m == 0){
        puts("Correct password!");
        
        
        printf("Flag: ");
        for (int i = 0; real_flag[i] != '\0'; i++){
            printf("%c", axor(real_flag[i], 0x21)); 
        }
        printf("\n");
    } else {
        puts("Wrong password");
    }

    return 0;
}

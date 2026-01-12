#include <stdio.h>

// Null-free shellcode targeting IP:PORT via nc path
unsigned char sc[] = 
// Insert shellcode here

int main() {
    printf("Shellcode Length: %d\n", (int)sizeof(sc)-1);
    int (*ret)() = (int (*)())sc;
    ret();
    return 0;
}

#include <stdlib.h>
#define SYS_write 1
#define SYS_exit 60

long syscall1(long number, long arg1){
    long result;

    __asm__ __volatile__(
        "syscall"
        : "=a" (result)
        : "a" (number), "D" (arg1)
        : "rcx", "r11", "memory"
    );
    return result;
}

int add(long num1, long num2){
    
}

int parse_int(char *raw_int){
    int result = 0;

    char *cursor = raw_int;

    while(*cursor >= '0' && *cursor <= '9'){
        result = result * 10 + (*cursor - '0');
        cursor++;
    }
    return result;
}
    
int main(int argc, char *argv[]){
    if (argc != 2){
        printf("Usage: Add 2 Numbers\n");
        return 1;
    }

    char *raw_num1 = argv[1];
    long num1 = parse_int(raw_num1);

    char *raw_num2 = argv[2];
    long num2 = parse_int(raw_num2);
    
    return 0;
}

__attribute__((noreturn)) void exit(int code){
    syscall1(SYS_exit, code);
    __builtin_unreachable();
}

__attribute__((naked)) void _start(){
    __asm__ __volatile__(
        "xor %ebp, %ebp\n"
        "mov (%rsp). %rdi\n"
        "lea 8(%rsp), %rsi\n"
        "and $-16, %rsp\n"
        "call main\n"
        "mov %rax, %rdi\n"
        "call exit\n"
    );
}

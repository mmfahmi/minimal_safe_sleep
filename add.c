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

long syscall2(long number, long arg1, long arg2, long arg3){
    long result;

    __asm__ __volatile__(
        "syscall"
        : "=a" (result)
        : "a" (number), "D" (arg1), "S" (arg2), "d" (arg3)
        : "rcx", "r11", "memory"
    );

    return result;
}

long add(long num1, long num2){
    long result = 0;
    __asm__ __volatile__(
        "mov %1, %%rax\n"
        "add %2, %%rax\n"
        "mov %%rax, %0\n"
        : "=r" (result)
        : "r" (num1), "r" (num2)
        : "%rax"
    );

    return result;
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

long unsigned strlen(char *string){
    char *cursor = string;
    while (*cursor){
        cursor++;
    }

    long unsigned result =  cursor - string;
    return result;
}

void print(char *string){
    syscall2(SYS_write, 1, (long)string, strlen(string));
}

void print_int(long num){
    char buffer[32];
    int i = 31;
    buffer[i--] = '\0';

    int neg = num < 0;
    if (neg) num = -num;

    do {
        buffer[i--] = '0' + (num % 10);
        num /=10;
    } while (num);

    if (neg) buffer[i--] = '-';
    print(&buffer[i+1]);
}
    
int main(int argc, char *argv[]){
    if (argc != 3){
        print("Usage: add <num1> <num2>\n");
        return 1;
    }

    char *raw_num1 = argv[1];
    long num1 = parse_int(raw_num1);

    char *raw_num2 = argv[2];
    long num2 = parse_int(raw_num2);
    
    long sum = add(num1, num2);
    
    print(raw_num1);
    print(" + ");
    print(raw_num2);
    print(" = ");
    print_int(sum);
    print("\n");
    return 0;
}

__attribute__((noreturn)) void exit(int code){
    syscall1(SYS_exit, code);
    __builtin_unreachable();
}

__attribute__((naked)) void _start(){
    __asm__ __volatile__(
        "xor %ebp, %ebp\n"
        "mov (%rsp), %rdi\n"
        "lea 8(%rsp), %rsi\n"
        "and $-16, %rsp\n"
        "call main\n"
        "mov %rax, %rdi\n"
        "call exit\n"
    );
}

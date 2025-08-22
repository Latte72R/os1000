
#include "user.h"

extern char __stack_top[];

int syscall(int sysno, int arg0, int arg1, int arg2) {
    register int a0 __asm__("a0") = arg0;
    register int a1 __asm__("a1") = arg1;
    register int a2 __asm__("a2") = arg2;
    register int a3 __asm__("a3") = sysno;

    __asm__ __volatile__("ecall"
                         : "=r"(a0)
                         : "r"(a0), "r"(a1), "r"(a2), "r"(a3)
                         : "memory");

    return a0;
}

//2つの数値を交換する関数
void swap(char *x, char *y) {
    char t = *x; *x = *y; *y = t;
}
 
//`buffer[i…j]`を逆にする関数
char* reverse(char *buffer, int i, int j) {
    while (i < j) {
        swap(&buffer[i++], &buffer[j--]);
    }
    return buffer;
}
 
//Cで`itoa()`関数を実装するための反復関数
char* itoa(int value, char* buffer, int base){
    // 無効入力
    if (base != 2 && base != 8 && base != 10 && base != 16) {
        return buffer;
    }
 
    //数値の絶対値を考慮します
    int n;
    if (value < 0) {
        n = -value;
    } else {
        n = value;
    }
 
    int i = 0;
    while (n) {
        int r = n % base;
        if (r >= 10) {
            buffer[i++] = 65 + (r - 10);
        } else {
            buffer[i++] = 48 + r;
        }
        n = n / base;
    }
 
    //番号が0の場合
    if (i == 0) {
        buffer[i++] = '0';
    }

    //前にマイナス記号(-)を付ける
    if (value < 0) {
        buffer[i++] = '-';
    }
 
    buffer[i] = '\0'; //null終了文字列
 
    //文字列を逆にして返します
    return reverse(buffer, 0, i - 1);
}

void putchar(char ch) {
    syscall(SYS_PUTCHAR, ch, 0, 0);
}

int getchar(void) {
    return syscall(SYS_GETCHAR, 0, 0, 0);
}

void delay(int ms) {
    int start = __builtin_readcyclecounter();
    for (int i = 0; i < 10000; i++) {
        __asm__ __volatile__("nop");
    }
    int end = __builtin_readcyclecounter();
    char buffer[16];
    printf("%s\n", itoa((int)(end - start), buffer, 10));
}

__attribute__((noreturn)) void exit(void) {
    syscall(SYS_EXIT, 0, 0, 0);
    for (;;); // 念のため
}

__attribute__((section(".text.start")))
__attribute__((naked))
void start(void) {
    __asm__ __volatile__(
        "mv sp, %[stack_top]\n"
        "call main\n"
        "call exit\n" ::[stack_top] "r"(__stack_top));
}

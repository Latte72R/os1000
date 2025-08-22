#include "user.h"

void main(void) {
    while (true) {
prompt:
        printf("\x1b[33m> \x1b[37m");
        char cmdline[128];
        for (int i = 0; i < 128; i++) {
            cmdline[i] = '\0';
        }
        int i = 0;
        while (true) {
            char ch = getchar();
            if ((ch == '\x7f') && (cmdline[0] != '\0')) {
                putchar('\b');
                putchar(' ');
                putchar('\b');
                i--;
                cmdline[i] = '\0';
                continue;
            }
            putchar(ch);
            if (i == sizeof(cmdline) - 1) {
                printf("command line too long\n");
                goto prompt;
            } else if (ch == '\r') {
                printf("\n");
                cmdline[i] = '\0';
                break;
            } else {
                cmdline[i] = ch;
            }
            i++;
        }

        if (strcmp(cmdline, "hello") == 0) {
            printf("\x1b[36mHello world from shell!\n\x1b[37m");
        } else if (strcmp(cmdline, "exit") == 0) {
            exit();
        } else {
            printf("\x1b[31mUnknown command: %s\n\x1b[37m", cmdline);
        }
        
        delay(10000);
    }
}
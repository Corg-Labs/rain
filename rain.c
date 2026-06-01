/* rain.c - Matrix-style digital rain in the terminal.
 * Pure C, no dependencies. Press Ctrl-C to quit. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <signal.h>

#define W 80
#define H 40

static volatile int running = 1;
static void stop(int s){ (void)s; running = 0; }

int main(void){
    int drop[W];
    int len[W];
    signal(SIGINT, stop);
    srand((unsigned)time(NULL));
    for (int x = 0; x < W; x++){ drop[x] = rand() % H; len[x] = 5 + rand() % 15; }

    printf("\033[2J\033[?25l");           /* clear + hide cursor */
    const char *glyphs = "01<>|/\\=*+-#$@%&";
    int gn = (int)strlen(glyphs);

    while (running){
        printf("\033[H");                  /* home */
        for (int y = 0; y < H; y++){
            for (int x = 0; x < W; x++){
                int head = drop[x];
                int d = head - y;
                char c = glyphs[rand() % gn];
                if (d == 0)        printf("\033[97m%c", c);          /* white head */
                else if (d > 0 && d < len[x]) printf("\033[32m%c", c); /* green tail */
                else if (d == len[x]) printf("\033[2;32m%c", c);
                else printf(" ");
            }
            printf("\n");
        }
        for (int x = 0; x < W; x++){
            drop[x]++;
            if (drop[x] - len[x] > H){ drop[x] = 0; len[x] = 5 + rand() % 15; }
        }
        fflush(stdout);
        usleep(60000);
    }
    printf("\033[0m\033[?25h\033[2J\033[H");
    return 0;
}

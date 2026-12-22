#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <unistd.h>
#include <termios.h>
#include <sys/select.h>
#endif
#define W 30
#define H 15
#define MAX (W*H)
int x[MAX], y[MAX], length, fx, fy, dx, dy, score;
#ifndef _WIN32
struct termios old;
void restore(void) { tcsetattr(STDIN_FILENO,TCSANOW,&old); }
#endif
int key(void) {
#ifdef _WIN32
    return _kbhit() ? _getch() : -1;
#else
    fd_set f; struct timeval t={0,0}; unsigned char c;
    FD_ZERO(&f); FD_SET(STDIN_FILENO,&f);
    return select(1,&f,NULL,NULL,&t)>0 && read(0,&c,1)==1 ? c : -1;
#endif
}
int occupied(int a,int b,int n) {
    for(int i=0;i<n;i++) if(x[i]==a && y[i]==b) return 1;
    return 0;
}
void food(void) {
    do { fx=rand()%W; fy=rand()%H; } while(occupied(fx,fy,length));
}
void draw(void) {
#ifdef _WIN32
    COORD p={0,0}; SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE),p);
#else
    printf("\033[H");
#endif
    printf("SNAKE GAME | Score: %-5d\n",score);
    for(int r=-1;r<=H;r++) {
        for(int c=-1;c<=W;c++) {
            char ch=' ';
            if(r==-1||r==H||c==-1||c==W) ch='#';
            else if(c==x[0]&&r==y[0]) ch='O';
            else if(occupied(c,r,length)) ch='o';
            else if(c==fx&&r==fy) ch='*';
            putchar(ch);
        }
        putchar('\n');
    }
    puts("W A S D: Move | Q: Quit"); fflush(stdout);
}
int main(void) {
    srand((unsigned)time(NULL));
#ifndef _WIN32
    struct termios raw;
    if(tcgetattr(0,&old)!=0) { puts("Run in an interactive terminal."); return 1; }
    raw=old; raw.c_lflag &= ~(ICANON|ECHO); tcsetattr(0,TCSANOW,&raw); atexit(restore);
    printf("\033[2J");
#else
    system("cls");
#endif
    length=3; dx=1; dy=0; score=0;
    for(int i=0;i<length;i++){x[i]=W/2-i;y[i]=H/2;}
    food(); draw();
    int won=0, quit=0;
    while(1) {
#ifdef _WIN32
        Sleep(150);
#else
        struct timeval delay={0,150000}; select(0,NULL,NULL,NULL,&delay);
#endif
        int k=key();
        if(k=='q'||k=='Q'){quit=1;break;}
        if((k=='w'||k=='W')&&dy==0){dx=0;dy=-1;}
        if((k=='s'||k=='S')&&dy==0){dx=0;dy=1;}
        if((k=='a'||k=='A')&&dx==0){dx=-1;dy=0;}
        if((k=='d'||k=='D')&&dx==0){dx=1;dy=0;}
        int nx=x[0]+dx, ny=y[0]+dy;
        int eat=nx==fx&&ny==fy;
        if(nx<0||nx>=W||ny<0||ny>=H||occupied(nx,ny,length-!eat)) break;
        if(eat){length++;score+=10;}
        for(int i=length-1;i>0;i--){x[i]=x[i-1];y[i]=y[i-1];}
        x[0]=nx;y[0]=ny;
        if(length==MAX){won=1;draw();break;}
        if(eat)food();
        draw();
    }
    printf("%s Final score: %d\n",won?"You win!":quit?"Game ended.":"Game over!",score);
    return 0;
}

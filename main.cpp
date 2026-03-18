
#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#ifndef ORANGE
#define ORANGE 14
#endif
#define outtext_s(x,y,s) outtextxy((x),(y),(char*)(s))

/* ============ HANG SO ============ */
#define SW 800
#define SH 600
#define MAX_EN  8
#define MAX_BU  12

/* ============ CAU TRUC ============ */
typedef struct { int x,y,lives,score,cool; } Player;
typedef struct { int x,y,speed,active,frame; } Enemy;
typedef struct { int x,y,speed,active,fromP; } Bullet;

/* ============ BIEN TOAN CUC ============ */
Player    plr;
Enemy     en[MAX_EN];
Bullet    bu[MAX_BU];
int frameC=0, state=0, level=1, killed=0;

/* ============================================================
   VE MAY BAY NGUOI CHOI
   Nhin tu tren xuong: mui len tren, canh ngang, duoi xuong
   ============================================================ */
void drawPlayer(int cx, int cy) {
    /* Than chinh */
    setfillstyle(SOLID_FILL, CYAN);
    setcolor(WHITE);
    fillellipse(cx, cy, 10, 32);

    /* Mui nhon */
    setfillstyle(SOLID_FILL, WHITE);
    int nose[6] = { cx, cy-44,  cx-8, cy-28,  cx+8, cy-28 };//3 cap toa do cua tam giac 
    fillpoly(3, nose);

    /* Canh chinh trai */
    setfillstyle(SOLID_FILL, CYAN);
    int wL[10] = {
        cx-8,  cy-5,
        cx-42, cy+8,
        cx-38, cy+18,
        cx-10, cy+12,
        cx-8,  cy+2
    };
    fillpoly(5, wL);
    /* Canh chinh phai */
    int wR[10] = {
        cx+8,  cy-5,
        cx+42, cy+8,
        cx+38, cy+18,
        cx+10, cy+12,
        cx+8,  cy+2
    };
    fillpoly(5, wR);

    /* Canh duoi nho trai */
    setfillstyle(SOLID_FILL, LIGHTBLUE);
    int tL[8] = { cx-6, cy+20,  cx-20, cy+30,  cx-16, cy+36,  cx-6, cy+28 };
    fillpoly(4, tL);
    /* Canh duoi nho phai */
    int tR[8] = { cx+6, cy+20,  cx+20, cy+30,  cx+16, cy+36,  cx+6, cy+28 };
    fillpoly(4, tR);

    /* Buong lai */
    setfillstyle(SOLID_FILL, YELLOW);
    setcolor(DARKGRAY);
    fillellipse(cx, cy-14, 6, 9);

    /* Vien than */
    setcolor(WHITE);
    ellipse(cx, cy, 0, 360, 10, 32);
}

/* ============================================================
   VE MAY BAY DICH  (mui huong xuong)
   ============================================================ */
void drawEnemy(Enemy *e) {
    int cx=e->x, cy=e->y;

    /* Than */
    setfillstyle(SOLID_FILL, RED);
    setcolor(DARKGRAY);
    fillellipse(cx, cy, 10, 28);

    /* Mui huong xuong */
    setfillstyle(SOLID_FILL, DARKGRAY);
    int nose[6] = { cx, cy+40,  cx-7, cy+24,  cx+7, cy+24 };
    fillpoly(3, nose);

    /* Canh chinh trai */
    setfillstyle(SOLID_FILL, RED);
    int wL[10] = {
        cx-8,  cy+5,
        cx-40, cy-5,
        cx-36, cy-16,
        cx-10, cy-10,
        cx-8,  cy-2
    };
    fillpoly(5, wL);
    /* Canh chinh phai */
    int wR[10] = {
        cx+8,  cy+5,
        cx+40, cy-5,
        cx+36, cy-16,
        cx+10, cy-10,
        cx+8,  cy-2
    };
    fillpoly(5, wR);

    /* Canh duoi nho */
    setfillstyle(SOLID_FILL, LIGHTRED);
    int tL[8] = { cx-6, cy-18,  cx-18, cy-28,  cx-14, cy-34,  cx-5, cy-24 };
    fillpoly(4, tL);
    int tR[8] = { cx+6, cy-18,  cx+18, cy-28,  cx+14, cy-34,  cx+5, cy-24 };
    fillpoly(4, tR);

    /* Buong lai */
    setfillstyle(SOLID_FILL, YELLOW);
    fillellipse(cx, cy+10, 6, 8);

    setcolor(DARKGRAY);
    ellipse(cx, cy, 0, 360, 10, 28);
}

/* Dan nguoi choi */
void drawPBullet(int x, int y) {
    setfillstyle(SOLID_FILL, YELLOW);
    setcolor(WHITE);
    fillellipse(x, y, 3, 7);
}

/* Dan dich */
void drawEBullet(int x, int y) {
    setfillstyle(SOLID_FILL, RED);
    setcolor(DARKGRAY);
    fillellipse(x, y, 3, 6);
}


/* ============ HUD ============ */
void drawHUD() {
    char buf[64];
    setfillstyle(SOLID_FILL, DARKGRAY);
    bar(0, 0, SW, 34);
    setcolor(CYAN);
    rectangle(0, 0, SW-1, 34);

    settextstyle(BOLD_FONT, HORIZ_DIR, 2);
    setcolor(CYAN);
    outtext_s(8, 7, "BAN MAY BAY");

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    setcolor(YELLOW);
    sprintf(buf, "DIEM:%d", plr.score);
    outtextxy(230, 9, buf);

    setcolor(LIGHTGREEN);
    sprintf(buf, "CAP:%d", level);
    outtextxy(420, 9, buf);

    setcolor(WHITE);
    outtext_s(545, 9, "MANG:");
    for (int i=0; i<plr.lives; i++) {
        setfillstyle(SOLID_FILL, RED);
        setcolor(RED);
        fillellipse(640+i*26, 17, 8, 6);
        int h[6]={ 640+i*26, 10,  632+i*26, 18,  648+i*26, 18 };
        fillpoly(3, h);
    }
    setcolor(CYAN);
    line(0, 34, SW, 34);
}

/* ============ MAN HINH MENU ============ */
void drawMenu() {
    cleardevice();
    settextstyle(BOLD_FONT, HORIZ_DIR, 4);
    setcolor(CYAN);
    outtext_s(160, 60, "BAN MAY BAY");

    setcolor(WHITE);
    line(120, 130, 680, 130);

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    setcolor(LIGHTGREEN);
    outtext_s(200, 160, "DIEU KHIEN:");
    outtext_s(200, 182, "  MUI TEN : Di chuyen");
    outtext_s(200, 204, "  SPACE   : Ban");
    outtext_s(200, 226, "  ESC     : Thoat");

    setcolor(YELLOW);
    outtext_s(220, 268, "Diet 20 may bay de chien thang!");

    /* Minh hoa 2 may bay */
    drawPlayer(250, 440);
    Enemy eDemo; eDemo.x=550; eDemo.y=400; eDemo.frame=0; eDemo.active=1;
    drawEnemy(&eDemo);

    setcolor(LIGHTGRAY);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    outtext_s(205, 490, "Ban (xanh)");
    outtext_s(500, 490, "Dich (do)");

    if (frameC%30 < 20) {
        setcolor(YELLOW);
        outtext_s(285, 540, "Nhan ENTER de bat dau");
    }
}

/* ============ GAME OVER ============ */
void drawGameOver() {
    cleardevice();
    settextstyle(BOLD_FONT, HORIZ_DIR, 4);
    setcolor(RED);
    outtext_s(220, 160, "GAME OVER");

    char buf[64];
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    setcolor(YELLOW);
    sprintf(buf, "DIEM: %d", plr.score);
    outtextxy(300, 270, buf);
    setcolor(WHITE);
    sprintf(buf, "DA DIET: %d may bay", killed);
    outtextxy(270, 310, buf);

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    setcolor(LIGHTGREEN);
    outtext_s(260, 420, "ENTER: Choi lai    ESC: Thoat");
}

/* ============ CHIEN THANG ============ */
void drawWin() {
    cleardevice();
    settextstyle(BOLD_FONT, HORIZ_DIR, 4);
    setcolor(YELLOW);
    outtext_s(200, 150, "CHIEN THANG!");

    char buf[64];
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    setcolor(WHITE);
    sprintf(buf, "DIEM CUOI: %d", plr.score);
    outtextxy(290, 270, buf);

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    setcolor(LIGHTGREEN);
    outtext_s(260, 420, "ENTER: Choi lai    ESC: Thoat");
}

/* ============ KHOI TAO ============ */
void initGame() {
    plr.x=SW/2; plr.y=SH-80; plr.lives=3; plr.score=0; plr.cool=0;
    for (int i=0;i<MAX_BU;i++) bu[i].active=0;
    frameC=0; level=1; killed=0; state=1;
}

void spawnEnemy() {
    for (int i=0;i<MAX_EN;i++) {
        if (!en[i].active) {
            en[i].x = 60 + rand()%(SW-120);
            en[i].y = 45;
            en[i].speed = 1 + rand()%(level+1);
            en[i].active=1; en[i].frame=0;
            break;
        }
    }
}

/* ============ CAP NHAT ============ */
void handleInput() {
    if (GetAsyncKeyState(VK_LEFT)  & 0x8000) { plr.x-=5; if(plr.x<45) plr.x=45; }
    if (GetAsyncKeyState(VK_RIGHT) & 0x8000) { plr.x+=5; if(plr.x>SW-45) plr.x=SW-45; }
    if (GetAsyncKeyState(VK_UP)    & 0x8000) { plr.y-=4; if(plr.y<80) plr.y=80; }
    if (GetAsyncKeyState(VK_DOWN)  & 0x8000) { plr.y+=4; if(plr.y>SH-55) plr.y=SH-55; }

    if ((GetAsyncKeyState(VK_SPACE)&0x8000) && plr.cool==0) {
        for (int i=0;i<MAX_BU;i++) {
            if (!bu[i].active) {
                bu[i].x=plr.x; bu[i].y=plr.y-45;
                bu[i].speed=10; bu[i].active=1; bu[i].fromP=1;
                plr.cool=10; break;
            }
        }
    }
    if (plr.cool>0) plr.cool--;
}

void updateBullets() {
    for (int i=0;i<MAX_BU;i++) {
        if (!bu[i].active) continue;
        bu[i].y += bu[i].fromP ? -bu[i].speed : bu[i].speed;
        if (bu[i].y<35 || bu[i].y>SH) bu[i].active=0;
    }
}

void updateEnemies() {
    int interval = 60 - level*5;
    if (interval<15) interval=15;
    if (frameC%interval==0) spawnEnemy();
//may bay dich tu dong roi xuong 
    for (int i=0;i<MAX_EN;i++) {
        if (!en[i].active) continue;
        en[i].y += en[i].speed;
        en[i].frame++;
        if (en[i].y > SH+40) {
            en[i].active=0;
            plr.lives--;
            if (plr.lives<=0) state=2;
            continue;
        }
        if (rand()%130==0) {
            for (int j=0;j<MAX_BU;j++) {
                if (!bu[j].active) {
                    bu[j].x=en[i].x; bu[j].y=en[i].y+35;
                    bu[j].speed=4+level; bu[j].active=1; bu[j].fromP=0;
                    break;
                }
            }
        }
    }
}

void checkCollisions() {
    for (int b=0;b<MAX_BU;b++) {
        if (!bu[b].active) continue;
        if (bu[b].fromP) {
            for (int e=0;e<MAX_EN;e++) {
                if (!en[e].active) continue;
                if (abs(bu[b].x-en[e].x)<26 && abs(bu[b].y-en[e].y)<32) {
                    bu[b].active=0; en[e].active=0;
                    plr.score+=10*level; killed++;
                    if (killed%5==0 && level<5) level++;
                    if (killed>=20) state=3;
                    break;
                }
            }
        } else {
            if (abs(bu[b].x-plr.x)<18 && abs(bu[b].y-plr.y)<30) {
                bu[b].active=0; plr.lives--;
                if (plr.lives<=0) state=2;
            }
        }
    }
    for (int e=0;e<MAX_EN;e++) {
        if (!en[e].active) continue;
        if (abs(en[e].x-plr.x)<36 && abs(en[e].y-plr.y)<42) {
            en[e].active=0;
            plr.lives--;
            if (plr.lives<=0) state=2;
        }
    }
}

/* ============ VE GAME ============ */
void drawGame() {
    cleardevice();
    for (int i=0;i<MAX_BU;i++) {
        if (!bu[i].active) continue;
        if (bu[i].fromP) drawPBullet(bu[i].x, bu[i].y);
        else drawEBullet(bu[i].x, bu[i].y);
    }
    for (int i=0;i<MAX_EN;i++)
        if (en[i].active) drawEnemy(&en[i]);
    drawPlayer(plr.x, plr.y);
    drawHUD();
}

/* ============ MAIN ============ */
int main() {
    initwindow(SW, SH, (char*)"Ban May Bay");
    srand((unsigned int)time(NULL));
    state=0;

    while (1) {
        frameC++;
        if (GetAsyncKeyState(VK_ESCAPE)&0x8000) break;

        if (state==0) {
            drawMenu();
            if (GetAsyncKeyState(VK_RETURN)&0x8000) { initGame(); delay(200); }
        } else if (state==1) {
            handleInput();
            updateBullets();
            updateEnemies();
            checkCollisions();
            drawGame();
        } else if (state==2) {
            drawGameOver();
            if (GetAsyncKeyState(VK_RETURN)&0x8000) { initGame(); delay(200); }
        } else if (state==3) {
            drawWin();
            if (GetAsyncKeyState(VK_RETURN)&0x8000) { initGame(); delay(200); }
        }
        delay(16);
    }
    closegraph();
    return 0;
}

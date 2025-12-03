#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BULLETS 10

// Player position
int px = 5, py = 10;

// Enemy position
int ex = 40, ey = 10;

// Bullets
int bx[MAX_BULLETS], by[MAX_BULLETS], bflag[MAX_BULLETS];

// Boss
int bossX = 70, bossY = 8, bossHP = 3, bossOn = 0;

// Game stats
int score = 0, lives = 3, over = 0;

void moveCursor(int x, int y) {
    COORD c;
    c.X = x;
    c.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void draw() {
    system("cls");
    printf("Score: %d   Lives: %d\n\n", score, lives);

    // Player
    moveCursor(px, py);
    printf("<^>");

    // Enemy
    moveCursor(ex, ey);
    printf("[-X-]");

    // Bullets
    for(int i=0; i<MAX_BULLETS; i++){
        if(bflag[i]){
            moveCursor(bx[i], by[i]);
            printf("-->");
        }
    }

    // Boss
    if(bossOn){
        moveCursor(bossX, bossY);
        printf("[BOSS] HP:%d", bossHP);
    }
}

void resetEnemy(){
    ex = 40;
    ey = (rand()%15)+4;
}

void spawnBoss(){
    bossOn = 1;
    bossHP = 3;
    bossX = 70;
    bossY = (rand()%10)+5;
}

void updateBullets(){
    for(int i=0; i<MAX_BULLETS; i++){
        if(bflag[i]){
            bx[i]++;
            if(bx[i] > 100) bflag[i] = 0;

            // Hit enemy
            if(bx[i]==ex && by[i]==ey){
                score++;
                resetEnemy();
                bflag[i]=0;
            }

            // Hit boss
            if(bossOn && bx[i]>=bossX && by[i]==bossY){
                bossHP--;
                bflag[i]=0;
                if(bossHP<=0){
                    bossOn=0;
                    score+=5;
                }
            }
        }
    }
}

void updateEnemy(){
    ex--;
    if(rand()%3==0) ey += (rand()%3)-1;
    if(ex<=0){
        score++;
        resetEnemy();
    }

    if(bossOn){
        bossX--;
        if(rand()%2==0) bossY += (rand()%3)-1;
        if(bossX<=0) bossOn=0;
    }
}

void checkCollision(){
    if(px==ex && py==ey){
        lives--;
        resetEnemy();
    }
    if(bossOn && px==bossX && py==bossY){
        lives--;
        bossOn=0;
    }
    if(lives<=0) over=1;
}

void playGame(){
    resetEnemy();
    score=0; lives=3; over=0;
    for(int i=0;i<MAX_BULLETS;i++) bflag[i]=0;

    while(!over){
        draw();
        updateBullets();
        updateEnemy();
        checkCollision();

        Sleep(100);

        if(kbhit()){
            char key=getch();
            if(key=='w' && py>3) py--;
            if(key=='s' && py<20) py++;
            if(key==' '){
                for(int i=0;i<MAX_BULLETS;i++){
                    if(!bflag[i]){
                        bflag[i]=1;
                        bx[i]=px+3;
                        by[i]=py;
                        break;
                    }
                }
            }
        }

        if(score>=10 && !bossOn) spawnBoss();
    }

    system("cls");
    printf("\nGAME OVER!\nYour Score: %d\n", score);
}

int main(){
    playGame();
    return 0;
}

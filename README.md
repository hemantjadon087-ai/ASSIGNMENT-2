# Console (SHOOTER GAME) ->C PROJECT{ASSIGNMENT} 

## About the Project
This project is my customized version of the console game we were asked to improve.  
The original game was very basic: only one obstacle and instant game over.  
I tried to make it more engaging by adding extra features and making the gameplay less predictable.

---

## Improvements I Added
Here are the main changes I worked on:

### ✔ Score System
- Every time the player avoids an obstacle, the score increases.
- The score is displayed during the game.

### ✔ Player Lives
- Instead of game over on the first hit, the player now has 3 lives.
- Lives decrease when you collide with an obstacle.

### ✔ Restart Option
- After game over, you can press **R** to restart without closing the program.

---

## Game Controls
- **← / →** : Move left or right  
- **R** : Restart after game over  

---

## What I Learned
While modifying the game, I practiced:
- Using variables for score and lives
- Handling loops for restart option
- Basic collision detection
- Writing cleaner console output

---

## How to Run
#. Compile the code using GCC in Windows:
   ```bash
   gcc game.c -o game.exe -lwinmm

MADE BY->HEMANT JADON

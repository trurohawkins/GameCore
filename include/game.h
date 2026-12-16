#ifndef GAME
#define GAME

#include <stdint.h>
#include <ctype.h>

#include <GameCore.h>

extern bool quickExit;
extern void (*gameLoop)(float);
extern void (*resizeScreen)(int, int);
extern void (*pauseFunc)(bool);

void initGameCore();
bool initGame(Subsystem *sys);
//void *runGame(void *data);
void *updateGame(void *s);
void exitGame(Subsystem *game);
//void closeGame();
void gameSimulation(PollHandler *handler);
void simulateStep(float delta);
void receiveEvent(PollHandler *gameHandler);
void addRenderFunction(void (*func)(void));

void setNewRender();

void toggleGamePause();
void setGamePause(bool state);
bool getPaused();
#endif

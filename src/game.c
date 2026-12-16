#define _GNU_SOURCE
#include "game.h"
#include "OIB.h"

#include "timeWizard.h"
#include "player.h"
#include "inputMap.h"
#include "playerManager.h"
#include "actor.h"
#include "actorList.h"
#include "menu.h"
/*
PollSystem gamePoll = {
	.pfd = -1,
	.handler = {
		.fd = -1,
	},
};
*/

PollHandler gameTimer = {
	.fd = -1
};

Subsystem gameSystem = {
	.name = "GAME",
	.mode = SUBSYSTEM_MODE_MANUAL,

	.init = initGame,
	//.update = updateGame,
	.exit = exitGame,
};

TimeWizard gameWiz;
int ticksPerSecond = 60;
bool gameRunning = true;
bool paused = false;
bool renderNewShot = true;
int numActorLists = 1;

void (*gameLoop)(float) = 0;
linkedList *renderFuncs = 0;
//void (*renderFunc)(void) = 0;
void (*resizeScreen)(int, int) = 0;
void (*pauseFunc)(bool) = 0;

void initGameCore() {
	registerSubsystem(&gameSystem);
}

bool initGame(Subsystem *sys) {
	initTimerFd(&gameTimer, ticksPerSecond, &gameSimulation);
	/*
	sys->userData = calloc(1, sizeof(PollSystem));
	initPollSystem(sys->userData, &receiveEvent);
	PollSystem *gamePoll = sys->userData;
	setCurProcess(gamePoll->handler.fd);
	setCoreBlocking(false);
	addFdToPoll(&gameTimer, gamePoll->pfd);
	*/
	//setCoreBlocking(false);

	addFdToCore(&gameTimer);

	initTimeWizard(&gameWiz, ticksPerSecond);

	initActorLists(numActorLists);
	makePlayerManager();

	return true;
}

void *updateGame(void *s) {
	/*
	Subsystem *sys = s;
	if (!atomic_load_explicit(&sys->stopRequest, memory_order_acquire)) {
		runPolls(sys->userData, 16, -1);
	}
	*/
	return NULL;
}
/*

void *runGame(void *data) {
	pthread_setname_np(pthread_self(), "Game");
	while (gameRunning) {
		runPolls(gamePoll.pfd, gamePoll.polls, 16);
	}
	return NULL;
}

void exitGame() {
	gameRunning = false;
	exitCoreLoop();
}
*/

void exitGame(Subsystem *game) {
	if (gameTimer.fd != -1) {
		close (gameTimer.fd);
	}
	//closePoll(game->userData);
	freePlayerManager();
	deleteActorLists();
}

void setNewRender() {
	renderNewShot = true;
}

void gameSimulation(PollHandler *handler) {
	//printf("game simulation\n");
	// used for draining fd
	uint64_t drain;
	if (read(handler->fd, &drain, sizeof(drain)) == -1) {
		perror("readding timer fd for simulations");
		return;
	}
	updateTimeWizard(&gameWiz);

	int steps = consumeTicks(&gameWiz);
	if (!paused) {
		for (int i = 0; i < steps; i++) {
			actorListDo(gameWiz.dt);
			if (gameLoop) {
				gameLoop(gameWiz.dt);
			}
		}
	}
	if (renderFuncs && renderNewShot) {
		startRendering();
		for (linkedList *cur = renderFuncs; cur; cur = cur->next) {
			void (*renderFunc)(void) = cur->data;
			renderFunc();
		}
		sendRenderFrame();
		renderNewShot = false;
	}
}

void addRenderFunction(void (*func)(void)) {
	addToList(&renderFuncs, func);
}

void receiveEvent(PollHandler *handler) {
	// drain event fd
	uint64_t count;
	if (read(handler->fd, &count, sizeof(count)) == -1) {
		perror("read event fd");
		return;
	}

	// read events in queue
	SystemEvent se;
	while (popEvent(&se)) {
		if (se.type == STDIN_FILENO) {
			KeyEvent ke;
			memcpy(&ke, se.data, se.size);
			if (!checkQuickExit(ke)) {
				// sends input to player manager
				makeKeyInput(ke.key, ke.val);
			}
		} else if (se.type == 1) {
			int data[2];
			memcpy(&data, se.data, se.size);
			updateScreenSize(data[0], data[1]);
			// optinal resize logic can be added
			if (resizeScreen) {
				resizeScreen(data[0], data[1]);
				renderNewShot = true;
			}
		}
	}
}

void toggleGamePause() {
	setGamePause(!paused);
}

void setGamePause(bool state) {
	paused = state;
	if (pauseFunc) {
		pauseFunc(paused);
	}
}

bool getPaused() {
	return paused;
}

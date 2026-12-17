#include "GameCore.h"
#include "TUI.h"

bool runGraphics = true;

#include "controlMenu.c"
#include "game/maze.c"

int main() {
	srand(time(NULL));
	initDirections();
	initCore(receiveEvent);
	initGameCore();
	initTermInput();
	if (runGraphics) {
		initTUI();
	}
	addRenderFunction(renderButts);
	Maze *maze = makeMaze();
	renderMenu = maze->map;
	Player *god = addPlayer(maze->map);

	addControl(god, "K0W", pressUp);
	addControl(god, "K0A", pressLeft);
	addControl(god, "K0S", pressDown);
	addControl(god, "K0D", pressRight);
	addControl(god, "K0 ", pressAccept);
	while (checkRunning()) {
		updateCore();
	}

	exitCore();
	exitTermInput();
	freeMaze(maze);
	return 0;
}

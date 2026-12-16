#include "GameCore.h"
#include "TUI.h"

bool runGraphics = true;

#include "controlMenu.c"
#include "game/maze.c"

int main() {
	srand(time(NULL));
	initDirections();
	initCore();
	initGameCore();
	initTermInput();
	if (runGraphics) {
		initScreen();
	}
	addRenderFunction(renderButts);
	/*
	pthread_t gameThread = createThread(runGame, NULL, false);
	pthread_t outputThread = 0;
	if (runGraphics > 0) {
		 outputThread = createThread(outputLoop, NULL, false);
	}
	*/
	/*
	Menu *menu = makeMenu(2, 2, 12, 5);
	setMenuSpacing(menu, 20, 10);
	menu->pos[0] = 0.5f;
	menu->pos[1] = 0.5f;
	Button *butt = getButton(menu, 1, 1);
	TextBox *tBox = getTextBox(butt->textBox);
	fillText(tBox->text, "fish");
	//memcpy(tBox->text->string, "fish", 5);
	butt->func = &exitGame;
	renderMenu = menu;
	Player *god = addPlayer(menu);
	*/
	/*
	Maze *maze = makeMaze();
	renderMenu = maze->map;
	Player *god = addPlayer(maze->map);

	addControl(god, "K0W", pressUp);
	addControl(god, "K0A", pressLeft);
	addControl(god, "K0S", pressDown);
	addControl(god, "K0D", pressRight);
	addControl(god, "K0 ", pressAccept);
	coreLoop();
	*/
	while (checkRunning()) {
		updateCore();
		updateSubsystems();
	}

	/*
	pthread_join(gameThread, NULL);
	if (runGraphics > 0) {
		pthread_join(outputThread, NULL);
	}
	*/
	exitCore();
	//closeGame();
	exitTermInput();
	if (runGraphics > 0) {
		exitScreen();
	}
	//deleteMenu(menu);
	//freeMaze(maze);
	return 0;
}

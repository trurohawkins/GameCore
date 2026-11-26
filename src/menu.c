#include "menu.h"

Menu *initMenu() {
	Menu *menu = calloc(1, sizeof(Menu));
	menu->butts = 0;//calloc(1, sizeof(Graph));
	return menu;
}

Graph *addNode(Menu **m, Graph **start, int dir, void *data) {
	Menu *menu = *m;
	if (!start) {
		// set root of menu
		Graph * poo = menu->butts;
		menu->butts = makeGraph(4);
		menu->butts->data = data;
		return menu->butts;
	} else if (dir >= 0 && dir < 4) {
		Graph *newNode = makeGraph(4);
		connectNodes(start, &newNode, dir);
		newNode->data = data;
		return newNode;
	}
}

bool connectNodes(Graph **start, Graph **end, int dir) {
	int neigh = (*start)->maxNeighbors;
	if (neigh == (*end)->maxNeighbors) {
		if (dir >= 0 && dir < neigh) {
			(*start)->neighbors[dir] = *end;
			(*end)->neighbors[(dir + (neigh / 2)) % neigh] = *start;
			return true;
		}
	}
	return false;
}

Menu *makeMenu(int columns, int rows, int boxX, int boxY) {
	Graph *butts[columns * rows];// = calloc(columns * rows, sizeof(Graph));
	for (int x = 0; x < columns; x++) {
		for (int y = 0; y < rows; y++) {
			//Graph *cur = butts[(y * columns) + x];
			Button *butt = calloc(1, sizeof(Button));
			butt->textBox = createTextBox(boxX, boxY, "");
			butt->pos[0] = x;// * spacingX;
			butt->pos[1] = y;// * spacingY;
			Graph *cur = makeGraph(4);
			cur->data = butt;
			butts[(y * columns) + x] = cur;
		}
	}
	for (int i = 0; i < columns * rows; i++) {
		Graph *cur = butts[i];
		Button *butt = cur->data;
		int x = butt->pos[0];
		int y = butt->pos[1];
		for (int j = 0; j < 4; j++) {
			int *d = getDir4(j);
			int xp = ((x + d[0]) % columns + columns) % columns;
			int yp = ((y + d[1] % rows + rows) % rows);
			//int pos[2] = {(x + d[0]) % columns, (y + d[1]) % rows};
			if (xp >= 0 && yp >= 0 && xp < columns && yp < rows) {
				cur->neighbors[j] = butts[(yp * columns) + xp];
			}
		}
	}
	Menu *menu = calloc(1, sizeof(Menu));
	menu->butts = butts[0];
	menu->selected = butts[0];
	menu->spacing[0] = boxX + 3;
	menu->spacing[1] = boxY + 3;
	Button *b = menu->selected->data;
	b->selected = true;
	return menu;
}

void setMenuSpacing(Menu *m, int spacingX, int spacingY) {
	m->spacing[0] = spacingX;
	m->spacing[1] = spacingY;
}

void menuMoveCursor(Menu *m, int dir) {
	if (m) {
		Graph *neighbor = m->selected->neighbors[dir];
		if (neighbor) {
			Button *butt = m->selected->data;
			butt->selected = false;
			m->selected = neighbor;
			butt = neighbor->data;
			butt->selected = true;
			setNewRender();
		}
	}
}

void pressButton(Menu *m) {
	Button *butt = m->selected->data;
	if (butt->func) {
		butt->func();
	}
}

Button *getButton(Menu *m, int xp, int yp) {
	Graph *cur = getGraph(m, xp, yp);
	return cur->data;
}

void selectButton(Menu *m, int xp, int yp) {
	Graph *new = getGraph(m, xp, yp);
	if (new) {
		Button *old = m->selected->data;
		old->selected = false;
		m->selected = new;
		((Button*)new->data)->selected = true;
	}
}

void deselectButton(Menu *m) {
	Button *old = m->selected->data;
	old->selected = false;
}

Graph *getGraph(Menu *m, int xp, int yp) {
	Graph *cur = m->butts;
	if (xp != 0) {
		int xd = 3;
		if (xp < 0) {
			xd = 1;
		}
		for (int i = 0; i < abs(xp); i++) {
			if (cur->neighbors[xd]) {
				cur = cur->neighbors[xd];
			}
		}
	}
	if (yp != 0) {
		int yd = 0;
		if (yp < 0) {
			yd = 2;
		}
		for (int i = 0; i < abs(yp); i++) {
			if (cur->neighbors[yd]) {
				cur = cur->neighbors[yd];
			}
		}
	}
	return cur;
}

//should check if running, only do this if not running
//   otherwsie send render command
void nameButton(Button *butt, char *name) {
	TextBox *tBox = getTextBox(butt->textBox);
	if (tBox) {
		fillText(tBox->text, name);
		//memcpy(tBox->text->string, name, strlen(name));
	}
}

void addMenu(Menu *m) {
	if (m->butts) {
		drawGraph(m->butts, m, m->pos[0] * screenX, m->pos[1] * screenY, m->butts->lastVisit + 1);
	}
}

void deleteMenu(Menu *m) {
	if (m->butts) {
		freeGraph(m->butts, m->butts->lastVisit + 1);
	}
	free(m);
}

void drawGraph(Graph *g, Menu *m, int xp, int yp, int visit) {
	if (!g || g->lastVisit == visit) {
		return;
	}
	g->lastVisit = visit;
	Button *butt = g->data;
	//addUI(butt->textBox, xp + butt->pos[0], yp + butt->pos[1]);
	RenderCommand reco = {
		.type = 1,
		.index = butt->textBox,
		.layer = 10,
		.cmd = 1,
		.pos = {
			.x = xp + (butt->pos[0] * m->spacing[0]),
			.y = yp + (butt->pos[1] * m->spacing[1]),
		}
	};
	if (butt->selected) {
		uint8_t color[3] = {255, 255, 0};
		memcpy(reco.data, color, sizeof(uint8_t) * 3);
	} else {
		uint8_t color[3] = {255, 255, 255};
		memcpy(reco.data, color, sizeof(uint8_t) * 3);
	}
	addRenderCommand(reco);
	reco.cmd = 0;
	//memcpy(reco.data, &pos, sizeof(Pos));
	addRenderCommand(reco);
	for (int i = 0; i < g->maxNeighbors; i++) {
		drawGraph(g->neighbors[i], m, xp, yp, visit);
	}
}

void freeGraph(Graph *g, int visit) {
	if (!g || g->lastVisit == visit) {
		return;	
	}
	g->lastVisit = visit;
	for (int i = 0; i < g->maxNeighbors; i++) {
		if (g->neighbors[i]) {
			Graph *neighbor = g->neighbors[i];
			freeGraph(neighbor, visit);
		}
	}
	free(g->data);
	for (int i = 0; i < g->maxNeighbors; i++) {
		if (g->neighbors[i]) {
			Graph *neighbor = g->neighbors[i];
			for (int k = 0; k < neighbor->maxNeighbors; k++) {
				if (neighbor->neighbors[k] == g) {
					neighbor->neighbors[k] = 0;
				}
			}
		}
	}
	free(g->neighbors);
	free(g);
}

#ifndef ACTORLIST
#define ACTORLIST

typedef struct {
	linkedList **lists;
	int numLists;
	int curList;
	bool deleteMe;
	bool doing;
} ActorLists;
/* keep track of actor IDs
	when someone needs an actor they can query by ID
		create if not there
	this way when actions are being created the ycan easily be attached to the proper actor
	Actor *actor = makeActor(-1);//access univarsally by various actions that need no specific self from the actor or share general info through actor data
		
*/
/*
	 ActorList
	 	Actors
			self
				general organizational struct
				high level info
				coordination between actions
			Actions
				data
					data needed by action
					used to make Actions more universal
					plug one in and it has everything it needs
						modular
						reusable
*/
bool initActorLists(int num);
void addActor(Actor *a);
void removeActor(Actor *a);
void deleteActorLists();
void actorListDo(float delta);

#endif

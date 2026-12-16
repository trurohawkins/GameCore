TARGET = maze
.DEFAULT_GOAL := dev

LIBDIR = lib/
INCDIR = include/
SRCDIR = src/
OBJDIR = build/

RENDERER = TUI
RENDERDIR = ../$(RENDERER)/
RENDERLIB = $(RENDERDIR)lib/
RENDERINC = $(RENDERDIR)include/

HELPERDIR = ../HelperFuncs/
HELPERINC = $(HELPERDIR)include/
HELPERLIB = $(HELPERDIR)lib/

COREDIR = ../MOLTN/
COREINC = $(COREDIR)include/
CORELIB = $(COREDIR)lib/

OIBDIR = ../OIB/
OIBINC = $(OIBDIR)include/
OIBLIB = $(OIBDIR)lib/

DEV_CFLAGS = -g -fsanitize=address,undefined -fno-omit-frame-pointer
DEV_LDFLAGS = -fsanitize=address,undefined

TSAN_CFLAGS = -g -O1 -fsanitize=thread -fno-omit-frame-pointer
TSAN_LDFLAGS = -fsanitize=thread

PROD_CFLAGS = -O2
PROD_LDFLAGS =

CFLAGS = -MMD -MP -I$(HELPERINC) -I$(COREINC) -I$(OIBINC) -I$(RENDERINC) -I$(INCDIR) -I$(SRCDIR)
LDFLAGS =

dev: CFLAGS += $(DEV_CFLAGS)
dev: LDFLAGS += $(DEV_LDFLAGS)
dev: $(TARGET)

tsan: CFLAGS += $(TSAN_CFLAGS)
tsan: LDFLAGS += $(TSAN_LDFLAGS)
tsan: $(TARGET)

prod: CFLAGS += $(PROD_CFLAGS)
prod: LDFLAGS += $(PROD_LDFLAGS)
prod: $(TARGET)

# Linking
$(TARGET): renderer core $(RENDERLIB)lib$(RENDERER).a $(RENDERINC)$(RENDERER).h $(INCDIR)GameCore.h $(LIBDIR)libGameCore.a $(OIBINC)OIB.h $(OIBLIB)libOIB.a $(CORELIB)libMoltnCore.a $(COREINC)MoltnCore.h $(HELPERLIB)libHelper.a  $(HELPERINC)helper.h $(OBJDIR)main.o
	gcc $(OBJDIR)main.o -o $@ $(LDFLAGS) $(LIBDIR)libGameCore.a -L$(RENDERLIB) -l$(RENDERER) -L$(OIBLIB) -lOIB -L$(CORELIB) -lMoltnCore -L$(HELPERLIB) -lHelper -lm

core:
	$(MAKE) -C $(COREDIR)

$(CORELIB)libMoltnCore.a: core

renderer:
	$(MAKE) -C $(RENDERDIR)

$(RENDERLIB)lib$(RENDERER).a: renderer

$(OIBLIB)libOIB.a:
	$(MAKE) -C $(OIBDIR)

# Static lib
$(LIBDIR)libGameCore.a: $(OBJDIR)game.o $(OBJDIR)timeWizard.o $(OBJDIR)player.o $(OBJDIR)inputMap.o $(OBJDIR)actor.o $(OBJDIR)menu.o | core renderer $(LIBDIR)
	ar rs $@ $^

# Compiling
$(OBJDIR)main.o: main.c controlMenu.c game/maze.c game/maze.h | $(OBJDIR) 
	gcc $(CFLAGS) -c main.c -o $@

#GAME
$(OBJDIR)game.o: $(SRCDIR)game.c $(INCDIR)game.h | $(OBJDIR) 
	gcc $(CFLAGS) -c $< -o $@

$(OBJDIR)timeWizard.o: $(SRCDIR)timeWizard.c $(INCDIR)timeWizard.h | $(OBJDIR) 
	gcc $(CFLAGS) -c $< -o $@

$(OBJDIR)player.o: $(SRCDIR)player.c $(INCDIR)player.h $(SRCDIR)playerManager.c $(INCDIR)playerManager.h | $(OBJDIR) 
	gcc $(CFLAGS) -c $< -o $@

$(OBJDIR)inputMap.o: $(SRCDIR)inputMap.c $(INCDIR)inputMap.h | $(OBJDIR) 
	gcc $(CFLAGS) -c $< -o $@

$(OBJDIR)actor.o: $(SRCDIR)actor.c $(INCDIR)actor.h $(SRCDIR)actorList.c $(INCDIR)actorList.h | $(OBJDIR) 
	gcc $(CFLAGS) -c $< -o $@

$(OBJDIR)menu.o: $(SRCDIR)menu.c $(INCDIR)menu.h | $(OBJDIR) 
	gcc $(CFLAGS) -c $< -o $@

# Directories
$(OBJDIR):
	mkdir -p $(OBJDIR)

$(LIBDIR):
	mkdir -p $(LIBDIR)

# tools
clean:
	rm -rf $(OBJDIR)
	$(MAKE) -C $(COREDIR) clean
	$(MAKE) -C $(RENDERDIR) clean

fclean: clean
	rm -f $(TARGET) $(LIBDIR)libGameCore.a 
	$(MAKE) -C $(COREDIR) fclean
	$(MAKE) -C $(RENDERDIR) fclean

# merges .d files into dependency graph
-include $(wildcard $(OBJDIR)*.d)

.PHONY: clean fclean dev tsan prod core renderer

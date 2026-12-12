CC := gcc
CXX := g++
LINKER := g++
ASM := nasm
SRCDIR := ./Source
BINDIR := ./objs
EXE := $(BINDIR)/blackshades

#Pinned explicitly: the first target in an -include'd file becomes the default
#goal, so the dependency files pulled in at the bottom would otherwise steal it.
.DEFAULT_GOAL := all

#-MMD writes a .d dependency file next to each object, -MP emits a phony rule
#per header so deleting one doesn't break the build with "No rule to make target".
CFLAGS := -O2 -Wall -g $(shell sdl-config --cflags) -I$(SRCDIR) -include Source/Support.h -MMD -MP
CXXFLAGS := $(CFLAGS)
LDFLAGS := $(shell sdl-config --libs) -lGL -lGLU -lalut -lopenal -lSDL_image

LDFLAGS += -lvorbisfile -lvorbis

SRCS := Camera.cpp \
        Decals.cpp \
        Fog.cpp \
        Frustum.cpp \
        GameDraw.cpp \
	GameInitDispose.cpp \
	GameLoop.cpp \
	GameTick.cpp \
        Globals.cpp \
	Main.cpp \
        Maths.cpp \
	Models.cpp \
	Person.cpp \
        Quaternions.cpp \
	Serialize.cpp \
	Skeleton.cpp \
        Sprites.cpp \
	Support.cpp \
        Text.cpp \
	Timer.cpp \
	Textures.cpp

OBJS1 := $(SRCS:.c=.o)
OBJS2 := $(OBJS1:.cpp=.o)
OBJS3 := $(OBJS2:.asm=.o)
OBJS := $(foreach f,$(OBJS3),$(BINDIR)/$(f))
SRCS := $(foreach f,$(SRCS),$(SRCDIR)/$(f))

CLEANUP = $(wildcard *.exe) $(wildcard *.obj) \
          $(wildcard $(BINDIR)/*.exe) $(wildcard $(BINDIR)/*.obj) \
          $(wildcard *~) $(wildcard *.err) \
          $(wildcard .\#*) core $(EXE)


# Rules for compiling individual source files...

$(BINDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) -c -o $@ $< $(CXXFLAGS)

$(BINDIR)/%.o: $(SRCDIR)/%.c
	$(CC) -c -o $@ $< $(CFLAGS)

$(BINDIR)/%.o: $(SRCDIR)/%.asm
	$(ASM) $(ASMFLAGS) -o $@ $<

.PHONY: all bindir blackshades
all: $(EXE)

$(EXE): $(BINDIR) $(OBJS)
	$(LINKER) -o $(EXE) $(OBJS) $(LDFLAGS)

$(BINDIR) :
	$(MAKE) bindir

bindir:
	mkdir -p $(BINDIR)

distclean: clean

clean:
	rm -f $(CLEANUP)
	rm -rf $(BINDIR)

#Header dependencies recorded by -MMD next to each object. The leading '-' keeps
#the first build working, when no .d files exist yet; compiling creates them and
#every later build reads them. Must stay below every target: a target defined in
#an included makefile would otherwise become the default goal.
#
#clean removes objs/ wholesale, so these need no separate cleanup rule.
DEPFILES := $(OBJS:.o=.d)
-include $(DEPFILES)

# end of Makefile.



#ifndef SUPPORT_H
#define SUPPORT_H

#include <stdio.h>
#include <unistd.h>

// Force-included into every translation unit by the build (-include), so this
// is what makes SDLK_* and the SDL mouse calls below visible everywhere.
#include <SDL2/SDL.h>

#include <AL/al.h>
#include <AL/alc.h>

typedef struct Point
{
	int x;
	int y;
} Point;

/* Letterboxed display mapping.

   The game draws everything in a fixed logical resolution (screenwidth x
   screenheight from config.txt). The window itself can be any size --
   fullscreen, or a resized windowed mode -- so the scene is scaled into a
   centered rectangle (gView*) that preserves the logical aspect ratio, and
   mouse coordinates are mapped back from window pixels into logical space.
   In a same-size window this is all the identity transform. */
extern int gWindowW, gWindowH;    /* current drawable size, in pixels */
extern int gViewX, gViewY;        /* view rect origin inside the drawable */
extern int gViewW, gViewH;        /* view rect size, never zero */
extern int gLogicalW, gLogicalH;  /* logical resolution being rendered */

/* Recompute the view rect for a given drawable size. Called at startup and on
   every SDL_WINDOWEVENT_SIZE_CHANGED (window resize or fullscreen toggle). */
void UpdateViewRect(int winW, int winH, int logW, int logH);

int Random();
void GetMouse(Point *p);
void GetMouseRel(Point *p);
int Button(void);
void MoveMouse(int xcoord, int ycoord, Point *mouseloc);
void LoadOGG_CFH(char *filename, ALenum *format, void **wave, 
	unsigned int *size, ALsizei *freq);
void FreeOGG(ALenum format, void *wave, unsigned int size, 
	ALsizei freq);

#endif
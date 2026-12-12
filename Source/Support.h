#ifndef SUPPORT_H
#define SUPPORT_H

#include <stdio.h>
#include <unistd.h>

// Force-included into every translation unit by the Makefile (-include), so this
// is what makes SDLK_* and the SDL mouse calls below visible everywhere.
#include <SDL/SDL.h>

#include <AL/al.h>
#include <AL/alut.h>

typedef struct Point
{
	int x;
	int y;
} Point;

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
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#include <SDL2/SDL.h>

#include "Support.h"
#include "Files.h"

int Random()
{
#if RAND_MAX >= 65535
	return (rand() % 65535) - 32767;
#else
#error please fix this for your platform
#endif
}

/* See Support.h for what the view rect is and why it exists. */
int gWindowW = 640, gWindowH = 480;
int gViewX = 0, gViewY = 0;
int gViewW = 640, gViewH = 480;
int gLogicalW = 640, gLogicalH = 480;

void UpdateViewRect(int winW, int winH, int logW, int logH)
{
	if (winW < 1) winW = 1;
	if (winH < 1) winH = 1;
	gWindowW = winW;
	gWindowH = winH;
	gLogicalW = logW > 0 ? logW : 1;
	gLogicalH = logH > 0 ? logH : 1;

	/* Largest integer-scaled fit of the logical aspect ratio, centered. */
	double scale = (double)winW / gLogicalW;
	double alt   = (double)winH / gLogicalH;
	if (alt < scale) scale = alt;

	gViewW = (int)(gLogicalW * scale);
	gViewH = (int)(gLogicalH * scale);
	if (gViewW < 1) gViewW = 1;
	if (gViewH < 1) gViewH = 1;
	gViewX = (winW - gViewW) / 2;
	gViewY = (winH - gViewH) / 2;
}

void GetMouse(Point *p)
{
	int x;
	int y;
	
	SDL_GetMouseState(&x, &y);
	
	/* Map window pixels into the logical space all game logic uses. */
	p->x = (int)((x - gViewX) * (double)gLogicalW / gViewW);
	p->y = (int)((y - gViewY) * (double)gLogicalH / gViewH);
}

void GetMouseRel(Point *p)
{
	int x;
	int y;
	
	SDL_GetRelativeMouseState(&x, &y);
	
	/* Scale deltas too, so look speed does not depend on window size. */
	p->x = (int)(x * (double)gLogicalW / gViewW);
	p->y = (int)(y * (double)gLogicalH / gViewH);
}
int Button(void)
{
	return (SDL_GetMouseState(NULL, NULL) & SDL_BUTTON(1));
}

void MoveMouse(int xcoord, int ycoord, Point *mouseloc)
{
	GetMouse(mouseloc);
}

#ifndef O_BINARY
#define O_BINARY 0
#endif

int Files::OpenFile(char *Name)
{
	sFile = open(Name, O_RDONLY | O_BINARY);
	return sFile;
}

void Files::EndLoad()
{
	if (sFile != -1) {
		close( sFile );
	}
	
	sFile = -1;
}

#include <vorbis/vorbisfile.h>

/*
Read the requested OGG file into memory, and extract the information required
by OpenAL
*/
void LoadOGG_CFH(char *filename, ALenum *format, void **wave,
	unsigned int *size, ALsizei *freq)
{
	ALsizei format1, size1, freq1;
	void *wave1;
	OggVorbis_File vf;
	vorbis_info *vi;
	FILE *fp;
	int current_section;
	char *buf;
	int asize;
	int err;
	int eof;

#if BYTE_ORDER == BIG_ENDIAN
	const int endian = 1;
#else
	const int endian = 0;
#endif

	/* open it for reading */
	fp = fopen(filename, "rb");
	if (fp == NULL) {
		fprintf(stderr, "ERROR: unable to open %s\n", filename);
		exit(EXIT_FAILURE);
	}
	
	/* open it up */
	err = ov_open(fp, &vf, NULL, 0);	
	if (err < 0) {
		fprintf(stderr, "ERROR: vorbis error %d opening %s\n", -err, filename);
		exit(EXIT_FAILURE);
	}
	
	/* get the ogg information */
	vi = ov_info(&vf, -1);
	if (vi == NULL) {
		fprintf(stderr, "ERROR: vorbis error opening %s (ov_info failed)\n", filename);
		exit(EXIT_FAILURE);
	}
	
	/* calculate the byte size */
	size1 = vi->channels * 2 * ov_pcm_total(&vf, -1);

	/* hack around some possible ogg vorbis weirdness */
	asize = ((size1 + 2047) / 2048 + 1) * 2048;
	
	/* allocate our buffer */	
	wave1 = malloc(asize);
	
	if (wave1 == NULL) {
		fprintf(stderr, "ERROR: could not allocate %d bytes while loading %s\n", size1, filename);
		exit(EXIT_FAILURE);
	}

	/* read it in */
	eof = 0;
	buf = (char *)wave1;
	
	while(!eof) {
		long ret = ov_read(&vf, buf, 1024, endian, 2, 1, 
			&current_section);
		
		if (ret == 0) {
			/* end of file */
			eof = 1;
		} else if (ret < 0) {
			fprintf(stderr, "ERROR: vorbis read error %ld in %s\n", ret, filename);
			break;
		} else {
			buf += ret;
		}
	}

	/* get the rest of the information */
	if (vi->channels == 1) {
		format1 = AL_FORMAT_MONO16;
	} else if (vi->channels == 2) {
		format1 = AL_FORMAT_STEREO16;
	} else {
		fprintf(stderr, "ERROR: ogg %s has %d channels\n", filename, vi->channels);
		exit(EXIT_FAILURE);
	}
	
	freq1 = vi->rate;

	/* we are done with the ogg, so free it */
	ov_clear(&vf);
	
	/* finall, give the values to the caller */	
	*format = format1;
	*size = size1;
	*freq = freq1;
	*wave = wave1;
}

/*
Free the OGG buffer
*/
void FreeOGG(ALenum format, void *wave, unsigned int size,
	ALsizei freq)
{
	free(wave);
}

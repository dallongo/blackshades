#ifndef _HANDLES_H_
#define _HANDLES_H_

#include <SDL2/SDL.h>
#include <AL/alc.h>
#include <stdio.h>

/* Owns the process-lifetime graphics and audio handles that Game::InitGL()
   creates and Game::Dispose() releases.

   Deliberately NOT self-destructing RAII: `Game game` in Main.cpp has static
   storage duration, so a real destructor would run SDL/ALC teardown during
   static destruction on every exit path -- including the quit paths that skip
   Dispose() on purpose (see GameLoop.cpp). Teardown against a dead X
   connection can wedge the process (the InstallQuitSignals comment in
   GameInitDispose.cpp records a verified hang with atexit(SDL_Quit)), and the
   OS reclaims all of this at process exit anyway. So release() is explicit
   and idempotent, called only from Dispose().

   What the handle objects buy over bare pointers: the teardown order lives in
   one place per resource pair, the GL context pointer is actually held (the
   old Dispose() deleted SDL_GL_GetCurrentContext() -- whatever happened to be
   current), and the members default-initialize to null instead of being
   indeterminate until InitGL() runs. */

class GLWindowHandle
{
	SDL_Window *window = nullptr;
	SDL_GLContext context = nullptr;

public:
	/* Two-phase on purpose: InitGL() must make the OpenAL context current
	   between these two steps, matching what alutInit() used to do (AL and GL
	   contexts both current on this thread). */
	bool createWindow(int width, int height, const char *title)
	{
		window = SDL_CreateWindow(title,
			SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
			width, height, SDL_WINDOW_SHOWN | SDL_WINDOW_OPENGL);
		if (window == NULL) {
			fprintf(stderr, "(OpenGL) SDL_CreateWindow failed: %s\n", SDL_GetError());
			return false;
		}
		return true;
	}

	bool createContext()
	{
		context = SDL_GL_CreateContext(window);
		if (context == NULL) {
			fprintf(stderr, "(OpenGL) SDL_GL_CreateContext failed: %s\n", SDL_GetError());
			return false;
		}
		return true;
	}

	// Idempotent. GL context first, then the window that owns it.
	void release()
	{
		if (context) {
			SDL_GL_DeleteContext(context);
			context = nullptr;
		}
		if (window) {
			SDL_DestroyWindow(window);
			window = nullptr;
		}
	}

	SDL_Window *get() const { return window; }
};

class OpenALHandle
{
	ALCdevice *device = nullptr;
	ALCcontext *context = nullptr;

public:
	// Opens the default device and makes a new context current -- exactly what
	// the deprecated alutInit(NULL, 0) used to do implicitly.
	bool create()
	{
		device = alcOpenDevice(NULL);
		if (device == NULL) {
			fprintf(stderr, "(OpenAL) alcOpenDevice failed\n");
			return false;
		}
		context = alcCreateContext(device, NULL);
		if (context == NULL || !alcMakeContextCurrent(context)) {
			fprintf(stderr, "(OpenAL) alcCreateContext failed\n");
			return false;
		}
		return true;
	}

	// Idempotent. Uncurrent, then context, then device.
	void release()
	{
		if (context) {
			alcMakeContextCurrent(NULL);
			alcDestroyContext(context);
			context = nullptr;
		}
		if (device) {
			alcCloseDevice(device);
			device = nullptr;
		}
	}
};

#endif
#include "Game.h"	

#include <signal.h>

extern double multiplier;
extern int visions;
extern unsigned int gSourceID[100];
extern unsigned int gSampleSet[100];
extern Camera camera;
extern float rad2deg;
extern Fog fog;
extern int environment;
extern int slomo;
/********************> HandleKeyDown() <*****/
void	Game::HandleKeyDown( char theChar )
{
	XYZ facing;

	if(!mainmenu){
	switch( theChar )
	{
		case 'l': 
		        if(!lasersight==1){lasersight=1;}else{lasersight=0;} 
			break;
		case 'k':
			if(debug)timeremaining=0;
			break;

		case 'b':
			if(debug){
			alSourcePlay(gSourceID[soulinsound]);
			if(!slomo)slomo=1;
			else slomo=0;}
			if(slomo){
				alSourcef(gSourceID[knifesong], AL_PITCH, (ALfloat)(.5));
				alSourcef(gSourceID[shootsong], AL_PITCH, (ALfloat)(.5));
				alSourcef(gSourceID[zombiesong], AL_PITCH, (ALfloat)(.5));
			}
			if(!slomo){
				alSourcef(gSourceID[knifesong], AL_PITCH, (ALfloat)(1));
				alSourcef(gSourceID[shootsong], AL_PITCH, (ALfloat)(1));
				alSourcef(gSourceID[zombiesong], AL_PITCH, (ALfloat)(1));
			}
			break;
		case 'B':
			if(debug){
			alSourcePlay(gSourceID[soulinsound]);
			paused=1-paused;}
			break;
		case 'f':
			if(debug){
			alSourcePlay(gSourceID[souloutsound]);
			//Facing
			facing=0;
			facing.z=-1;

			facing=DoRotation(facing,-camera.rotation2,0,0);
			facing=DoRotation(facing,0,0-camera.rotation,0);
			for(int i=1;i<numpeople;i++){				
				if(person[i].skeleton.free!=1){
				if(findDistancefast(person[i].playercoords,person[0].playercoords)<1000){
				person[i].skeleton.free=1;
				person[i].longdead=1;
				for(int j=0;j<person[i].skeleton.num_joints;j++){
					person[i].skeleton.joints[j].position=DoRotation(person[i].skeleton.joints[j].position,0,person[i].playerrotation,0);
					person[i].skeleton.joints[j].position+=person[i].playercoords;
					person[i].skeleton.joints[j].realoldposition=person[i].skeleton.joints[j].position;
					person[i].skeleton.joints[j].velocity=DoRotation(person[i].skeleton.joints[j].velocity,0,person[i].playerrotation,0);
					person[i].skeleton.joints[j].velocity+=person[i].velocity;
					person[i].skeleton.joints[j].velocity+=facing*50;
					person[i].skeleton.joints[j].velocity.x+=abs(Random()%20)-10;
					person[i].skeleton.joints[j].velocity.y+=abs(Random()%20)-10;
					person[i].skeleton.joints[j].velocity.z+=abs(Random()%20)-10;
				}}}
			}}
			break;
		case 'X':
			if(debug){
			if(person[0].grenphase==0){
				person[0].ammo=-1;
				person[0].whichgun++;
				person[0].grenphase=0;
				person[0].reloads[person[0].whichgun]=3;
				if(person[0].whichgun>7)person[0].whichgun=0;
			}}
			break;
	}
	}
}

/********************> DoEvent() <*****/

/* SIGTERM and SIGINT set this, and EventLoop checks it once per frame.

   SDL installs handlers for both signals itself, but they only reach the game as
   an SDL_QUIT event, and building that event needs a working X connection. Once
   the display is gone -- which is exactly what happens when timeout(1) signals a
   whole process group, taking Xvfb down with it -- nothing can deliver SDL_QUIT,
   so the game kept rendering into a dead connection at full CPU and only SIGKILL
   stopped it. SIGKILL also skips the high score save. A flag read from the main
   loop needs no display, so it works in both cases. */
static volatile sig_atomic_t quitrequested = 0;

static void RequestQuit( int signo )
{
	(void)signo;
	quitrequested = 1;	/* async-signal-safe: a sig_atomic_t store is all this does */
}

void	Game::InstallQuitSignals()
{
	struct sigaction sa;

	sa.sa_handler = RequestQuit;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;	/* no SA_RESTART: let a blocked call fail rather than resume */

	sigaction(SIGTERM, &sa, NULL);
	sigaction(SIGINT, &sa, NULL);
}

/* Both exits that end the process for good go through here, so neither can start
   dropping the score. */
static void SaveHighscore( Game *g )
{
	if (g->score > g->highscore) {
		g->highscore = g->score;
		ofstream opstream("Data/Highscore");
		opstream << g->highscore;
		opstream << "\n";
		opstream << g->beatgame;
		opstream.close();
	}
}

static void DoSDLKey(Game *g, SDL_Event *event)
{
	/* Press/release state now comes straight from SDL_GetKeyState(), so the only
	   thing left to do here is hand printable characters to the debug hooks. */
	if (event->key.keysym.unicode && 
		!(event->key.keysym.unicode & 0xFF80)) {

		/* hey, at least it was aleady public */
		g->HandleKeyDown(event->key.keysym.unicode);
	}
}

static void ProcessSDLEvents(Game *g)
{
	SDL_Event event;
	
	if (SDL_PollEvent(&event)) {
		do {
			switch(event.type) {
				case SDL_KEYDOWN:
				if (event.key.keysym.sym == SDLK_RETURN &&
					event.key.keysym.mod & KMOD_ALT)
				{
					SDL_WM_ToggleFullScreen (SDL_GetVideoSurface ());
					break;
				}
				if (event.key.keysym.sym == SDLK_g &&
					event.key.keysym.mod & KMOD_CTRL)
				{
					if (SDL_WM_GrabInput (SDL_GRAB_QUERY) == SDL_GRAB_OFF)
					{
						SDL_WM_GrabInput (SDL_GRAB_ON);
						SDL_ShowCursor (SDL_DISABLE);
					}
					else
					{
						SDL_WM_GrabInput (SDL_GRAB_OFF);
						SDL_ShowCursor (SDL_ENABLE);
					}
					break;
				}
				/* Not Alt+Enter or Ctrl+G: hand the key event to DoSDLKey,
				   which dispatches on event->type (press vs release). */
				[[fallthrough]];
				case SDL_KEYUP:
					DoSDLKey(g, &event);
					break;
				case SDL_QUIT:
					/* Closing the window used to throw the score away. Save it the way the
					   menu's Quit path does, before the process goes. */
					SaveHighscore(g);
					exit(0);
			}
		} while (SDL_PollEvent(&event));
	}
}	


/********************> EventLoop() <*****/
void	Game::EventLoop( void )
{
	const Uint8	*keys;
	int colaccuracy,i;
	GLfloat oldmult;
	TimerInit(&theTimer);
	gQuit = false;
	while ( gQuit == false )
	{
		if (quitrequested) {
			SaveHighscore(this);
			exit(0);
		}

		ProcessSDLEvents(this);

		start=TimerGetTime(&theTimer);

		colaccuracy=sps/framespersecond+1;
		if(colaccuracy>sps){colaccuracy=sps;}

		oldmult=multiplier;
		multiplier/=colaccuracy;
		for(i=0;i<(int)(colaccuracy+.5);i++){
			Tick();
		}
		multiplier=oldmult;

		if ( DrawGLScene())
                        SDL_GL_SwapBuffers();
		else
			gQuit = true;
		oldmult=multiplier;	

		end=TimerGetTime(&theTimer);
		timetaken=end-start;
		framespersecond=600000000/timetaken;
		while(framespersecond>maxfps){
			end=TimerGetTime(&theTimer);
			timetaken=end-start;
			framespersecond=600000000/timetaken;
		}
		multiplier5=multiplier4;
		multiplier4=multiplier3;
		multiplier3=multiplier2;
		multiplier2=1/framespersecond;
		multiplier=(multiplier2+multiplier3+multiplier4+multiplier5)/4;
		if(multiplier>1)multiplier=1;
		if(multiplier<.00001)multiplier=.00001;
		if(visions==1&&mainmenu==0)multiplier/=3;
		if(slomo)multiplier*=.2;
		if(paused)multiplier=0;
		keys = SDL_GetKeyState(NULL);
		if ( keys[SDLK_ESCAPE] ){
			alSourcePause(gSourceID[rainsound]);

			mainmenu=1;
			alSourcePlay(gSourceID[souloutsound]);
			flashamount=1;
			flashr=1;flashg=1;flashb=1;
			alSourceStop(gSourceID[visionsound]);
			whichsong=mainmenusong;
			alSourceStop(gSourceID[knifesong]);
			alSourceStop(gSourceID[shootsong]);
			alSourceStop(gSourceID[zombiesong]);
			alSourceStop(gSourceID[mainmenusong]);
			alSourcef(gSourceID[knifesong], AL_MIN_GAIN, 0);
			alSourcef(gSourceID[shootsong], AL_MIN_GAIN, 0);
			alSourcef(gSourceID[zombiesong], AL_MIN_GAIN, 0);
			alSourcef(gSourceID[mainmenusong], AL_MIN_GAIN, 0);
			alSourcePlay(gSourceID[whichsong]);
			alSourcef(gSourceID[whichsong], AL_MIN_GAIN, 1);
		}
	}
}

/**> HEADER FILES <**/
#include <string.h>
#include "Timer.h"				
#include "Support.h"


/********************> Timer <*****/
void TimerInit(timer* theTimer)
{
	unsigned long	ms;								

	ms = SDL_GetTicks() * 1000;
	 
	memset(theTimer, 0, sizeof(timer));						

	theTimer->mm_timer_start	= ms;						
	theTimer->mm_timer_elapsed	= theTimer->mm_timer_start;			
}

float TimerGetTime(timer* theTimer)
{
	unsigned long	ms;
	
	ms = SDL_GetTicks() * 1000;
	
	
	return( (float) (ms - theTimer->mm_timer_start) * 1000.0f);
}

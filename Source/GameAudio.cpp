/* Audio subsystem: decodes every OGG in Data/Sounds into OpenAL buffers and
   configures the source slots (SoundID indexes). Split out of
   GameInitDispose.cpp; called once from Game::InitGame(). */

#include "GameAudio.h"
#include "Game.h"
#include "Globals.h"

void LoadSounds(bool musictoggle)
{
	char *pBuffer1;
	long lBuffer1Len;
	ALenum formatBuffer1;
	ALsizei freqBuffer1;
	int iNumSources, iNumSampleSets;
	// OpenAL device/context are created in InitGL() (alcOpenDevice +
	// alcMakeContextCurrent); alutInit() used to do this implicitly and is gone.

	// load up some audio data...
	// generate ten OpenAL sample sets and two sources
	iNumSources = 37;
	iNumSampleSets = 37;
	alGenSources(iNumSources, &gSourceID[0]);
	alGenBuffers(iNumSampleSets, &gSampleSet[0]);
	LoadOGG_CFH((char *)"Data/Sounds/underwater.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[visionsound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[visionsound], AL_BUFFER, gSampleSet[visionsound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/SoulIn.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[soulinsound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[soulinsound], AL_BUFFER, gSampleSet[soulinsound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/SoulOut.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[souloutsound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[souloutsound], AL_BUFFER, gSampleSet[souloutsound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/footstep1.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[footstepsound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[footstepsound], AL_BUFFER, gSampleSet[footstepsound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1); 

	LoadOGG_CFH((char *)"Data/Sounds/footstep2.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[footstepsound+1], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[footstepsound+1], AL_BUFFER, gSampleSet[footstepsound+1]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/footstep3.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[footstepsound+2], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[footstepsound+2], AL_BUFFER, gSampleSet[footstepsound+2]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/footstep4.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[footstepsound+3], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[footstepsound+3], AL_BUFFER, gSampleSet[footstepsound+3]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/footstep5.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[footstepsound+4], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[footstepsound+4], AL_BUFFER, gSampleSet[footstepsound+4]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/bodyland.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[bodylandsound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[bodylandsound], AL_BUFFER, gSampleSet[bodylandsound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/headland.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[headlandsound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[headlandsound], AL_BUFFER, gSampleSet[headlandsound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/sniperrifle.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[riflesound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[riflesound], AL_BUFFER, gSampleSet[riflesound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/BodyHit.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[bodyhitsound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[bodyhitsound], AL_BUFFER, gSampleSet[bodyhitsound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/WallHit.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[wallhitsound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[wallhitsound], AL_BUFFER, gSampleSet[wallhitsound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/machinegun.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[machinegunsound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[machinegunsound], AL_BUFFER, gSampleSet[machinegunsound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/Nearbullet.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[nearbulletsound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[nearbulletsound], AL_BUFFER, gSampleSet[nearbulletsound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/riflewhack.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[headwhacksound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[headwhacksound], AL_BUFFER, gSampleSet[headwhacksound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/headshot.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[headshotsound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[headshotsound], AL_BUFFER, gSampleSet[headshotsound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/reload.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[reloadsound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[reloadsound], AL_BUFFER, gSampleSet[reloadsound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/click.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[clicksound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[clicksound], AL_BUFFER, gSampleSet[clicksound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/SW.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[pistol1sound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[pistol1sound], AL_BUFFER, gSampleSet[pistol1sound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/glock.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[pistol2sound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[pistol2sound], AL_BUFFER, gSampleSet[pistol2sound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/pinpull.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[pinpullsound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[pinpullsound], AL_BUFFER, gSampleSet[pinpullsound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/pinreplace.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[pinreplacesound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[pinreplacesound], AL_BUFFER, gSampleSet[pinreplacesound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/handlerelease.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[grenadethrowsound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[grenadethrowsound], AL_BUFFER, gSampleSet[grenadethrowsound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/bounce.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[bouncesound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[bouncesound], AL_BUFFER, gSampleSet[bouncesound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/bounce2.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[bounce2sound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[bounce2sound], AL_BUFFER, gSampleSet[bounce2sound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/explosion.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[explosionsound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[explosionsound], AL_BUFFER, gSampleSet[explosionsound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/headland.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[bodywhacksound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[bodywhacksound], AL_BUFFER, gSampleSet[bodywhacksound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/rain.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[rainsound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[rainsound], AL_BUFFER, gSampleSet[rainsound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/Lose.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[losesound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[losesound], AL_BUFFER, gSampleSet[losesound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/DisguiseKill.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[disguisekillsound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[disguisekillsound], AL_BUFFER, gSampleSet[disguisekillsound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/knifeslash.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[knifeslashsound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[knifeslashsound], AL_BUFFER, gSampleSet[knifeslashsound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/shotgun.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[shotgunsound], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[shotgunsound], AL_BUFFER, gSampleSet[shotgunsound]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	if(musictoggle){
	LoadOGG_CFH((char *)"Data/Sounds/mainmenusong.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[mainmenusong], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[mainmenusong], AL_BUFFER, gSampleSet[mainmenusong]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/shootsong.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[shootsong], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[shootsong], AL_BUFFER, gSampleSet[shootsong]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/zombiesong.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[zombiesong], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[zombiesong], AL_BUFFER, gSampleSet[zombiesong]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);

	LoadOGG_CFH((char *)"Data/Sounds/knifesong.ogg",&formatBuffer1, (void **) &pBuffer1,(unsigned int *)&lBuffer1Len,&freqBuffer1);
	alBufferData(gSampleSet[knifesong], formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	alSourcei(gSourceID[knifesong], AL_BUFFER, gSampleSet[knifesong]);
	FreeOGG(formatBuffer1, pBuffer1, lBuffer1Len, freqBuffer1);
	}


	float gLoc[3];

	gLoc[0]=0;
	gLoc[1]=0;
	gLoc[2]=0;

	alSourcefv(gSourceID[visionsound], AL_POSITION, gLoc);
	alSourcei(gSourceID[visionsound], AL_LOOPING, 1);
	alSourcef(gSourceID[visionsound], AL_MIN_GAIN, 1);

	alSourcefv(gSourceID[soulinsound], AL_POSITION, gLoc);
	alSourcei(gSourceID[soulinsound], AL_LOOPING, 0);
	alSourcef(gSourceID[soulinsound], AL_MIN_GAIN, 1);

	alSourcefv(gSourceID[souloutsound], AL_POSITION, gLoc);
	alSourcei(gSourceID[souloutsound], AL_LOOPING, 0);
	alSourcef(gSourceID[souloutsound], AL_MIN_GAIN, 1);

	for(int i=0;i<5;i++){
		alSourcefv(gSourceID[footstepsound+i], AL_POSITION, gLoc);
		alSourcei(gSourceID[footstepsound+i], AL_LOOPING, 0);
		alSourcef(gSourceID[footstepsound+i], AL_MIN_GAIN, 0);
	}	

	alSourcefv(gSourceID[bodylandsound], AL_POSITION, gLoc);
	alSourcei(gSourceID[bodylandsound], AL_LOOPING, 0);
	alSourcef(gSourceID[bodylandsound], AL_MIN_GAIN, 0);

	alSourcefv(gSourceID[headlandsound], AL_POSITION, gLoc);
	alSourcei(gSourceID[headlandsound], AL_LOOPING, 0);
	alSourcef(gSourceID[headlandsound], AL_MIN_GAIN, 0);

	alSourcefv(gSourceID[riflesound], AL_POSITION, gLoc);
	alSourcei(gSourceID[riflesound], AL_LOOPING, 0);
	alSourcef(gSourceID[riflesound], AL_MIN_GAIN, 0);

	alSourcefv(gSourceID[bodyhitsound], AL_POSITION, gLoc);
	alSourcei(gSourceID[bodyhitsound], AL_LOOPING, 0);
	alSourcef(gSourceID[bodyhitsound], AL_MIN_GAIN, .1);

	alSourcefv(gSourceID[wallhitsound], AL_POSITION, gLoc);
	alSourcei(gSourceID[wallhitsound], AL_LOOPING, 0);
	alSourcef(gSourceID[wallhitsound], AL_MIN_GAIN, 0);
	alSourcef(gSourceID[wallhitsound], AL_MAX_GAIN, .6);

	alSourcefv(gSourceID[machinegunsound], AL_POSITION, gLoc);
	alSourcei(gSourceID[machinegunsound], AL_LOOPING, 0);
	alSourcef(gSourceID[machinegunsound], AL_MIN_GAIN,0);

	alSourcefv(gSourceID[nearbulletsound], AL_POSITION, gLoc);
	alSourcei(gSourceID[nearbulletsound], AL_LOOPING, 0);
	alSourcef(gSourceID[nearbulletsound], AL_MIN_GAIN,0);

	alSourcefv(gSourceID[headwhacksound], AL_POSITION, gLoc);
	alSourcei(gSourceID[headwhacksound], AL_LOOPING, 0);
	alSourcef(gSourceID[headwhacksound], AL_MIN_GAIN,0);

	alSourcefv(gSourceID[headshotsound], AL_POSITION, gLoc);
	alSourcei(gSourceID[headshotsound], AL_LOOPING, 0);
	alSourcef(gSourceID[headshotsound], AL_MIN_GAIN, 0);

	alSourcefv(gSourceID[reloadsound], AL_POSITION, gLoc);
	alSourcei(gSourceID[reloadsound], AL_LOOPING, 0);
	alSourcef(gSourceID[reloadsound], AL_MIN_GAIN, 0);

	alSourcefv(gSourceID[clicksound], AL_POSITION, gLoc);
	alSourcei(gSourceID[clicksound], AL_LOOPING, 0);
	alSourcef(gSourceID[clicksound], AL_MIN_GAIN, 0);

	alSourcefv(gSourceID[pistol1sound], AL_POSITION, gLoc);
	alSourcei(gSourceID[pistol1sound], AL_LOOPING, 0);
	alSourcef(gSourceID[pistol1sound], AL_MIN_GAIN, 0);

	alSourcefv(gSourceID[pistol2sound], AL_POSITION, gLoc);
	alSourcei(gSourceID[pistol2sound], AL_LOOPING, 0);
	alSourcef(gSourceID[pistol2sound], AL_MIN_GAIN, 0);

	alSourcefv(gSourceID[pinpullsound], AL_POSITION, gLoc);
	alSourcei(gSourceID[pinpullsound], AL_LOOPING, 0);
	alSourcef(gSourceID[pinpullsound], AL_MIN_GAIN,0);

	alSourcefv(gSourceID[pinreplacesound], AL_POSITION, gLoc);
	alSourcei(gSourceID[pinreplacesound], AL_LOOPING, 0);
	alSourcef(gSourceID[pinreplacesound], AL_MIN_GAIN,0);

	alSourcefv(gSourceID[grenadethrowsound], AL_POSITION, gLoc);
	alSourcei(gSourceID[grenadethrowsound], AL_LOOPING, 0);
	alSourcef(gSourceID[grenadethrowsound], AL_MIN_GAIN,0);

	alSourcefv(gSourceID[bouncesound], AL_POSITION, gLoc);
	alSourcei(gSourceID[bouncesound], AL_LOOPING, 0);
	alSourcef(gSourceID[bouncesound], AL_MIN_GAIN,0);

	alSourcefv(gSourceID[bounce2sound], AL_POSITION, gLoc);
	alSourcei(gSourceID[bounce2sound], AL_LOOPING, 0);
	alSourcef(gSourceID[bounce2sound], AL_MIN_GAIN,0);

	alSourcefv(gSourceID[explosionsound], AL_POSITION, gLoc);
	alSourcei(gSourceID[explosionsound], AL_LOOPING, 0);
	alSourcef(gSourceID[explosionsound], AL_MIN_GAIN,0);

	alSourcefv(gSourceID[bodywhacksound], AL_POSITION, gLoc);
	alSourcei(gSourceID[bodywhacksound], AL_LOOPING, 0);
	alSourcef(gSourceID[bodywhacksound], AL_MIN_GAIN, 0);

	alSourcefv(gSourceID[rainsound], AL_POSITION, gLoc);
	alSourcei(gSourceID[rainsound], AL_LOOPING, 1);
	alSourcef(gSourceID[rainsound], AL_MIN_GAIN, .3);

	alSourcefv(gSourceID[losesound], AL_POSITION, gLoc);
	alSourcei(gSourceID[losesound], AL_LOOPING, 0);
	alSourcef(gSourceID[losesound], AL_MIN_GAIN, 1);

	alSourcefv(gSourceID[disguisekillsound], AL_POSITION, gLoc);
	alSourcei(gSourceID[disguisekillsound], AL_LOOPING, 0);
	alSourcef(gSourceID[disguisekillsound], AL_MIN_GAIN, 1);

	alSourcefv(gSourceID[knifeslashsound], AL_POSITION, gLoc);
	alSourcei(gSourceID[knifeslashsound], AL_LOOPING, 0);
	alSourcef(gSourceID[knifeslashsound], AL_MIN_GAIN,0);

	alSourcefv(gSourceID[shotgunsound], AL_POSITION, gLoc);
	alSourcei(gSourceID[shotgunsound], AL_LOOPING, 0);
	alSourcef(gSourceID[shotgunsound], AL_MIN_GAIN, 0);

	alSourcefv(gSourceID[knifesong], AL_POSITION, gLoc);
	alSourcei(gSourceID[knifesong], AL_LOOPING, 1);
	alSourcef(gSourceID[knifesong], AL_MIN_GAIN, 1);

	alSourcefv(gSourceID[mainmenusong], AL_POSITION, gLoc);
	alSourcei(gSourceID[mainmenusong], AL_LOOPING, 1);
	alSourcef(gSourceID[mainmenusong], AL_MIN_GAIN, 1);

	alSourcefv(gSourceID[zombiesong], AL_POSITION, gLoc);
	alSourcei(gSourceID[zombiesong], AL_LOOPING, 1);
	alSourcef(gSourceID[zombiesong], AL_MIN_GAIN, 1);

	alSourcefv(gSourceID[shootsong], AL_POSITION, gLoc);
	alSourcei(gSourceID[shootsong], AL_LOOPING, 1);
	alSourcef(gSourceID[shootsong], AL_MIN_GAIN, 1);

}

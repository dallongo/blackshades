#include <ctype.h>
#include "Textures.h"
#include <time.h>
#include "Game.h"	

#include "Globals.h"


#include "GameAudio.h"

void LoadPersonSpriteTexture(const char *fileName, GLuint *textureid);
void LoadPersonSpriteTexture(const char *fileName, GLuint *textureid)
{
	*textureid = loadTexture(fileName);
	glBindTexture(GL_TEXTURE_2D, *textureid);
	glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
}

/*********************> InitGame()<*****/
void Game::InitGame()										
{
	//Setup loading screen
	float loadingscreenamount=0;
	float loadingscreenamounttotal=200;
	if(initialized)loadingscreenamounttotal=20;

	if(!initialized)LoadingScreen(loadingscreenamount/loadingscreenamounttotal*100);

	//Set up rain and snow
	precipitationhorz=60;
	precipitationvert=40;
	precipitationdensity=25;

	//Bodyguard stats
	person[0].playercoords=camera.position;
	person[0].oldplayercoords=person[0].playercoords;
	person[0].type=playertype;
	person[0].existing=1;
	for(int i=0;i<10;i++){
		person[0].reloads[i]=0;
	}

	//Level setup
	killedinnocent=0; //Haven't shot any civilians yet...

	if(customlevels){ //Load custom levels
		nummissions=1; //Default level in case of load failure
		type=randomshoot_type;
		possiblegun[0]=handgun1;
		possiblegun[1]=handgun2;
		possiblegun[2]=shotgun;
		numpossibleguns=3;
		evilprobability=6;
		person[0].whichgun=knife;
		person[0].reloads[person[0].whichgun]=6;	
		if(!gameinprogress)score=0;
		timeremaining=50;
		difficulty=.8;
		std::ifstream ipstream("Data/customlevels.txt");
	    if(!ipstream) {
	        customlevels=0;
	    }
		if(ipstream){
			ipstream.ignore(256,'\n');//ignore descriptive text
		    ipstream >> nummissions;
		    for(int j=0;j<mission+1;j++){
		    ipstream.ignore(256,'\n');
		    ipstream.ignore(256,'\n');
		    ipstream >> type;
		    ipstream.ignore(256,'\n');
		    ipstream.ignore(256,'\n');
		    ipstream >> environment;		
		    ipstream.ignore(256,'\n');
		    ipstream.ignore(256,'\n');
		    ipstream >> numpossibleguns;
		    ipstream.ignore(256,'\n');
		    ipstream.ignore(256,'\n');
		    for(int i=0;i<numpossibleguns;i++){
		    ipstream >> possiblegun[i];
		    }
		    ipstream.ignore(256,'\n');
		    ipstream.ignore(256,'\n');
		    ipstream >> evilprobability;
		    ipstream.ignore(256,'\n');
		    ipstream.ignore(256,'\n');
		    ipstream >> person[0].whichgun;
		    ipstream.ignore(256,'\n');
		    ipstream.ignore(256,'\n');
		    ipstream >> person[0].reloads[person[0].whichgun];
		    ipstream.ignore(256,'\n');
		    ipstream.ignore(256,'\n');
		    ipstream >> timeremaining;
		    ipstream.ignore(256,'\n');
		    ipstream.ignore(256,'\n');
		    ipstream >> difficulty;
		    ipstream.ignore(256,'\n');
		    }
		    ipstream.close();
		}
	}

	if(!customlevels){ //Setup hardcoded default levels
	if(mission==0){		
		environment=sunny_environment;
		type=randomshoot_type;
		possiblegun[0]=handgun1;
		possiblegun[1]=handgun2;
		possiblegun[2]=shotgun;
		numpossibleguns=3;
		evilprobability=6;
		person[0].whichgun=assaultrifle;
		person[0].reloads[person[0].whichgun]=6;	
		if(!gameinprogress)score=0;
		timeremaining=50;
		difficulty=.6;
	}
	if(mission==1){		
		environment=snowy_environment;
		type=randomshoot_type;
		possiblegun[0]=knife;
		possiblegun[1]=assaultrifle;
		numpossibleguns=2;
		evilprobability=5;
		person[0].whichgun=handgun2;
		person[0].reloads[person[0].whichgun]=3;	
		if(!gameinprogress)score=0;
		timeremaining=40;
		difficulty=.6;
	}
	if(mission==2){		
		environment=foggy_environment;
		type=randomshoot_type;
		possiblegun[0]=sniperrifle;
		numpossibleguns=1;
		evilprobability=5;
		person[0].whichgun=sniperrifle;
		person[0].reloads[person[0].whichgun]=4;	
		if(!gameinprogress)score=0;
		timeremaining=50;
		difficulty=0.9;
	}
	if(mission==3){		
		environment=firey_environment;
		type=zombie_type;
		numpossibleguns=0;
		evilprobability=5;
		person[0].whichgun=shotgun;
		person[0].reloads[person[0].whichgun]=5;	
		if(!gameinprogress)score=0;
		timeremaining=35;
		difficulty=.7;
	}
	if(mission==4){	
		environment=snowy_environment;
		type=randomshoot_type;
		possiblegun[0]=sniperrifle;
		possiblegun[1]=assaultrifle;
		numpossibleguns=2;
		evilprobability=5;
		person[0].whichgun=grenade;
		person[0].reloads[person[0].whichgun]=20;	
		if(!gameinprogress)score=0;
		timeremaining=30;
		difficulty=.5;
	}
	if(mission==5){	
		environment=rainy_environment;
		type=randomshoot_type;
		possiblegun[0]=handgun1;
		possiblegun[1]=shotgun;
		possiblegun[2]=assaultrifle;
		numpossibleguns=3;
		evilprobability=6;
		person[0].whichgun=knife;
		person[0].reloads[person[0].whichgun]=3;	
		if(!gameinprogress)score=0;
		timeremaining=40;
		difficulty=.8;
	}
	if(mission==6){		
		environment=night_environment;
		type=randomshoot_type;
		possiblegun[1]=handgun1;
		possiblegun[2]=handgun2;
		possiblegun[3]=shotgun;
		numpossibleguns=3;
		evilprobability=5;
		person[0].whichgun=handgun1;
		person[0].reloads[person[0].whichgun]=4;	
		if(!gameinprogress)score=0;
		timeremaining=30;
		difficulty=1;
	}
	if(mission==7){		
		environment=firey_environment;
		type=zombie_type;
		person[0].whichgun=assaultrifle;
		person[0].reloads[person[0].whichgun]=5;	
		if(!gameinprogress)score=0;
		timeremaining=30;
		difficulty=1;
	}
	if(mission==8){		
		environment=rainy_environment;
		type=randomshoot_type;
		possiblegun[0]=handgun1;
		possiblegun[1]=handgun2;
		possiblegun[2]=shotgun;
		possiblegun[3]=sniperrifle;
		possiblegun[4]=assaultrifle;
		numpossibleguns=5;
		evilprobability=5;
		person[0].whichgun=nogun;
		person[0].reloads[person[0].whichgun]=3;	
		if(!gameinprogress)score=0;
		timeremaining=40;
		difficulty=.8;
	}
	if(mission==9){		
		environment=snowy_environment;
		type=randomshoot_type;
		possiblegun[0]=knife;
		possiblegun[1]=handgun1;
		possiblegun[2]=handgun2;
		possiblegun[3]=shotgun;
		possiblegun[4]=sniperrifle;
		possiblegun[5]=assaultrifle;
		numpossibleguns=6;
		evilprobability=4;
		person[0].whichgun=handgun1;
		person[0].reloads[person[0].whichgun]=3;	
		if(!gameinprogress)score=0;
		timeremaining=90;
		difficulty=1;
	}
	if(mission==10){		
		environment=night_environment;
		type=randomshoot_type;
		possiblegun[0]=sniperrifle;
		numpossibleguns=1;
		evilprobability=5;
		person[0].whichgun=sniperrifle;
		person[0].reloads[person[0].whichgun]=4;	
		if(!gameinprogress)score=0;
		timeremaining=30;
		difficulty=1.3;
	}
	if(mission==11){		
		environment=sunny_environment;
		type=randomshoot_type;
		possiblegun[0]=knife;
		possiblegun[1]=sniperrifle;
		numpossibleguns=2;
		evilprobability=4;
		person[0].whichgun=knife;
		if(!gameinprogress)score=0;
		timeremaining=30;
		difficulty=1.5;
	}
	if(mission==12){		
		environment=firey_environment;
		type=zombie_type;
		possiblegun[0]=knife;
		possiblegun[1]=sniperrifle;
		person[0].whichgun=handgun2;
		person[0].reloads[person[0].whichgun]=10;	
		if(!gameinprogress)score=0;
		timeremaining=60;
		difficulty=1.5;
	}

	nummissions=13;
	}

	//Setup fast radian to degree conversion
	rad2deg= 56.54866776;
	visions=0;

	//Setup bounding cylinder model
	float boundingscale=3;

	if(!initialized){		
		boundingpoints[0]=0;
		boundingpoints[0].z=boundingscale;
		boundingpoints[0].y=0;
		for(int i=1;i<8;i++){
			boundingpoints[i]=DoRotation(boundingpoints[0],0,i*360/7,0);
		}
	}
	civkills=0;
	badkills=0;
	goodkills=0;
	enemystate=2;

	if(!initialized){
		/* SDL2 keyboard state is indexed by scancode (physical key position),
		   not by the SDLK_* keycode SDL1 used -- mixing the two reads the wrong
		   array slot, and non-printing SDL2 keycodes carry a 1<<30 flag that
		   walks straight off the end of the state array.

		   Scancode input is layout-independent: the old AZERTY remap existed
		   because SDL1 reported produced characters, and its "AZERTY" positions
		   (Z at W's spot, Q at A's spot...) were the same physical keys as the
		   QWERTY map. Both branches therefore collapse to one mapping; the
		   config option is kept so existing config.txt files still parse. */
		forwardskey=SDL_SCANCODE_W;
		backwardskey=SDL_SCANCODE_S;
		leftkey=SDL_SCANCODE_A;
		rightkey=SDL_SCANCODE_D;
		aimkey=SDL_SCANCODE_Q;
		psychicaimkey=SDL_SCANCODE_E;
		psychickey=SDL_SCANCODE_Z;

		soundscalefactor=soundscalefactordefault; //Setup sound falloff

		gQuit=false;

		//Sounds
		LoadSounds(musictoggle);
		//Play correct song
		if(environment==rainy_environment)alSourcePlay(gSourceID[rainsound]);
		if(environment!=rainy_environment)alSourcePause(gSourceID[rainsound]);
		alSourceStop(gSourceID[whichsong]);
		alSourcef(gSourceID[whichsong], AL_MIN_GAIN, 0);
		alSourcef(gSourceID[whichsong], AL_MAX_GAIN, 0);
		whichsong=mainmenusong;
		alSourceStop(gSourceID[whichsong]);
		alSourcef(gSourceID[whichsong], AL_PITCH, 1);
		alSourcePlay(gSourceID[whichsong]);
		alSourcef(gSourceID[whichsong], AL_MIN_GAIN, 1);
		alSourcef(gSourceID[whichsong], AL_MAX_GAIN, 1);	
	}

	loadingscreenamount+=5;
	if(!initialized)LoadingScreen(loadingscreenamount/loadingscreenamounttotal*100);

	//Setup random seed
	srand(time(NULL));
	gamespeed=1;

	//Setup camera
	camera.position=0;
	camera.position.x=num_blocks/2*block_spacing+block_spacing/2;
	camera.position.z=num_blocks/2*block_spacing+block_spacing/2;
	camera.position.y=30;
	camera.oldposition=camera.position;
	numpeople=1;

	//Setup path to walk around blocks
	path.load((char *)"Data/Models/Path.solid");
	path.Rotate(90,0,0);
	path.Scale(.8,.8,.8);
	path.CalculateNormals();

	loadingscreenamount+=5;
	if(!initialized)LoadingScreen(loadingscreenamount/loadingscreenamounttotal*100);

	person[0].speedmult=1.3;

	//Add vip	
	person[numpeople].playerrotation=0;

	person[numpeople].whichcostume=vipcostume; 

	person[numpeople].whichblockx=((person[0].playercoords.x+block_spacing/2)/block_spacing);
	person[numpeople].whichblocky=((person[0].playercoords.x+block_spacing/2)/block_spacing);

	person[numpeople].pathnum=-1;
	person[numpeople].oldpathnum=-1;
	person[numpeople].oldoldpathnum=-1;
	person[numpeople].oldoldoldpathnum=-1;
	while(person[numpeople].pathnum<0||person[numpeople].pathnum>=path.vertexNum||person[numpeople].pathnum==1){
		person[numpeople].pathnum=Random()%path.vertexNum;
	}
	person[numpeople].pathtarget.x=path.vertex[person[numpeople].pathnum].x;
	person[numpeople].pathtarget.z=path.vertex[person[numpeople].pathnum].z;			
	person[numpeople].pathsize=.98+float(abs(Random()%20))/400;
	person[numpeople].pathtarget*=person[numpeople].pathsize;
	person[numpeople].pathtarget.x+=person[numpeople].whichblockx*block_spacing;
	person[numpeople].pathtarget.z+=person[numpeople].whichblocky*block_spacing;

	person[numpeople].playercoords=person[numpeople].pathtarget;
	person[numpeople].oldplayercoords=person[numpeople].playercoords;

	person[0].playercoords=person[numpeople].playercoords;
	person[0].playercoords.x+=1;
	person[0].playercoords.z+=1;
	person[0].oldplayercoords=person[0].playercoords;

	person[numpeople].skeleton.free=0;

	person[numpeople].targetanimation=walkanim;
	person[numpeople].speed=1;
	person[numpeople].existing=0;
	person[numpeople].speedmult=1;
	if(type==zombie_type)person[numpeople].speedmult=.8;
	person[numpeople].health=100;	
	person[numpeople].playerrotation2=0;//20;

	person[numpeople].lastdistancevictim=200000;

	if(person[numpeople].skeleton.broken)person[numpeople].skeleton.Load((char *)"Data/Skeleton/Basic Figure");

	person[numpeople].type=viptype;
	person[numpeople].whichgun=nogun; person[numpeople].aiming=0; person[numpeople].killtarget=-1;
	person[numpeople].existing=1;

	citypeoplenum[person[numpeople].whichblockx][person[numpeople].whichblocky]++;
	numpeople++;
	spawndelay=.1;

	XYZ vipdistance;
	vipdistance=0;
	vipdistance.x=10000000;
	vipgoal=person[1].playercoords+DoRotation(vipdistance,0,Random()%360,0);

	//Setup block models	
	if(!initialized){
		blocks[0].load((char *)"Data/Models/Block1.solid");
		blocks[0].Rotate(90,0,0);
		blocks[0].Scale(.8,.8,.8);
		blocks[0].CalculateNormals();

		blocks[1].load((char *)"Data/Models/Block2.solid");
		blocks[1].Rotate(90,0,0);
		blocks[1].Scale(.8,.8,.8);
		blocks[1].CalculateNormals();

		loadingscreenamount+=5;
		if(!initialized)LoadingScreen(loadingscreenamount/loadingscreenamounttotal*100);

		blocks[2].load((char *)"Data/Models/Block3.solid");
		blocks[2].Rotate(90,0,0);
		blocks[2].Scale(.8,.8,.8);
		blocks[2].CalculateNormals();

		blocks[3].load((char *)"Data/Models/Block4.solid");
		blocks[3].Rotate(90,0,0);
		blocks[3].Scale(.8,.8,.8);
		blocks[3].CalculateNormals();

		loadingscreenamount+=5;
		if(!initialized)LoadingScreen(loadingscreenamount/loadingscreenamounttotal*100);

		sidewalkcollide.load((char *)"Data/Models/Lowheightcollide.solid");
		sidewalkcollide.Rotate(90,0,0);
		sidewalkcollide.Scale(.8,.8,.8);
		sidewalkcollide.CalculateNormals();

		blockwalls[0].load((char *)"Data/Models/Block1collide.solid");
		blockwalls[0].Rotate(90,0,0);
		blockwalls[0].Scale(.8,.75,.8);
		blockwalls[0].CalculateNormals();

		blockwalls[1].load((char *)"Data/Models/Block2collide.solid");
		blockwalls[1].Rotate(90,0,0);
		blockwalls[1].Scale(.8,.75,.8);
		blockwalls[1].CalculateNormals();

		blockwalls[2].load((char *)"Data/Models/Block3collide.solid");
		blockwalls[2].Rotate(90,0,0);
		blockwalls[2].Scale(.8,.75,.8);
		blockwalls[2].CalculateNormals();

		blockwalls[3].load((char *)"Data/Models/Block4collide.solid");
		blockwalls[3].Rotate(90,0,0);
		blockwalls[3].Scale(.8,.75,.8);
		blockwalls[3].CalculateNormals();

		loadingscreenamount+=5;
		if(!initialized)LoadingScreen(loadingscreenamount/loadingscreenamounttotal*100);

		blockroofs[0].load((char *)"Data/Models/Highblock1collide.solid");
		blockroofs[0].Rotate(90,0,0);
		blockroofs[0].Scale(.8,.8,.8);
		blockroofs[0].CalculateNormals();

		blockroofs[1].load((char *)"Data/Models/Highblock2collide.solid");
		blockroofs[1].Rotate(90,0,0);
		blockroofs[1].Scale(.8,.8,.8);
		blockroofs[1].CalculateNormals();

		blockroofs[2].load((char *)"Data/Models/Highblock3collide.solid");
		blockroofs[2].Rotate(90,0,0);
		blockroofs[2].Scale(.8,.8,.8);
		blockroofs[2].CalculateNormals();

		blockroofs[3].load((char *)"Data/Models/Highblock4collide.solid");
		blockroofs[3].Rotate(90,0,0);
		blockroofs[3].Scale(.8,.8,.8);
		blockroofs[3].CalculateNormals();

		blockcollide[0].load((char *)"Data/Models/Block1complete.solid");
		blockcollide[0].Rotate(90,0,0);
		blockcollide[0].Scale(.8,.8,.8);
		blockcollide[0].CalculateNormals();

		blockcollide[1].load((char *)"Data/Models/Block2complete.solid");
		blockcollide[1].Rotate(90,0,0);
		blockcollide[1].Scale(.8,.8,.8);
		blockcollide[1].CalculateNormals();

		blockcollide[2].load((char *)"Data/Models/Block3complete.solid");
		blockcollide[2].Rotate(90,0,0);
		blockcollide[2].Scale(.8,.8,.8);
		blockcollide[2].CalculateNormals();

		blockcollide[3].load((char *)"Data/Models/Block4complete.solid");
		blockcollide[3].Rotate(90,0,0);
		blockcollide[3].Scale(.8,.8,.8);
		blockcollide[3].CalculateNormals();

		loadingscreenamount+=5;
		if(!initialized)LoadingScreen(loadingscreenamount/loadingscreenamounttotal*100);

		blocksimplecollide[0].load((char *)"Data/Models/lowsimplecollide1.solid");
		blocksimplecollide[0].Rotate(90,0,0);
		blocksimplecollide[0].Scale(.8,.8,.8);
		blocksimplecollide[0].CalculateNormals();

		blocksimplecollide[1].load((char *)"Data/Models/lowsimplecollide2.solid");
		blocksimplecollide[1].Rotate(90,0,0);
		blocksimplecollide[1].Scale(.8,.8,.8);
		blocksimplecollide[1].CalculateNormals();

		blocksimplecollide[2].load((char *)"Data/Models/lowsimplecollide3.solid");
		blocksimplecollide[2].Rotate(90,0,0);
		blocksimplecollide[2].Scale(.8,.8,.8);
		blocksimplecollide[2].CalculateNormals();

		blocksimplecollide[3].load((char *)"Data/Models/lowsimplecollide4.solid");
		blocksimplecollide[3].Rotate(90,0,0);
		blocksimplecollide[3].Scale(.8,.8,.8);
		blocksimplecollide[3].CalculateNormals();

		loadingscreenamount+=5;
		if(!initialized)LoadingScreen(loadingscreenamount/loadingscreenamounttotal*100);

		blockocclude.load((char *)"Data/Models/BlockOcclude.solid");
		blockocclude.Rotate(90,0,0);
		blockocclude.Scale(.8,.8,.8);
		blockocclude.CalculateNormals();

		blocksimple.load((char *)"Data/Models/Blocksimple.solid");
		blocksimple.Rotate(90,0,0);
		blocksimple.Scale(.8,2,.8);
		blocksimple.CalculateNormals();

		street.load((char *)"Data/Models/streetsubdivided2.solid");
		street.Rotate(90,0,0);
		street.Scale(.01,.01,.01);
		street.CalculateNormals();

		Bigstreet=street;
		Bigstreet.Scale(10000,10000,10000);

		loadingscreenamount+=5;
		if(!initialized)LoadingScreen(loadingscreenamount/loadingscreenamounttotal*100);

		path.load((char *)"Data/Models/Path.solid");
		path.Rotate(90,0,0);
		path.Scale(.8,.8,.8);
		path.CalculateNormals();

		//Fix block radius
		for(int i=0;i<4;i++){
			blocks[i].boundingspherecenter.x=0;
			blocks[i].boundingspherecenter.z=0;
			blocks[i].boundingsphereradius=0;
			for(int x=0;i<blocks[x].vertexNum;x++){
				if(findDistancefast(blocks[i].boundingspherecenter,blocks[i].vertex[x])>blocks[i].boundingsphereradius)blocks[i].boundingsphereradius=findDistancefast(blocks[i].boundingspherecenter,blocks[i].vertex[x]);
			}
			blocks[i].boundingsphereradius=std::sqrt(blocks[i].boundingsphereradius);
		}
	}	
	mousesensitivity=1;

	//init city block rotations
	for(int i=0;i<num_blocks;i++){
		for(int j=0;j<num_blocks;j++){
			cityrotation[i][j]=Random()%4;
			citytype[i][j]=Random()%4;
			citypeoplenum[i][j]=0;
			if(citytype[i][j]<0)citytype[i][j]=0;
			if(citytype[i][j]>3)citytype[i][j]=3;
		}
	}

		if(!initialized){
		//Load player model
		skeletonmodels[0].load((char *)"Data/Models/Head.solid");
		skeletonmodels[0].Rotate(90,0,0);
		skeletonmodels[0].Scale(.02,.02,.02);
		skeletonmodels[0].CalculateNormals();

		skeletonmodels[1].load((char *)"Data/Models/Chest.solid");
		skeletonmodels[1].Rotate(90,0,0);
		skeletonmodels[1].Scale(.02,.02,.02);
		skeletonmodels[1].CalculateNormals();

		skeletonmodels[2].load((char *)"Data/Models/Abdomen.solid");
		skeletonmodels[2].Rotate(90,0,0);
		skeletonmodels[2].Scale(.02,.02,.02);
		skeletonmodels[2].CalculateNormals();

		skeletonmodels[3].load((char *)"Data/Models/Upper arm.solid");
		skeletonmodels[3].Rotate(90,0,0);
		skeletonmodels[3].Scale(.02,.02,.02);
		skeletonmodels[3].CalculateNormals();

		skeletonmodels[4].load((char *)"Data/Models/Lower arm.solid");
		skeletonmodels[4].Rotate(90,0,0);
		skeletonmodels[4].Scale(.02,.02,.02);
		skeletonmodels[4].CalculateNormals();

		skeletonmodels[5].load((char *)"Data/Models/Hand.solid");
		skeletonmodels[5].Rotate(90,0,0);
		skeletonmodels[5].Scale(.02,.02,.02);
		skeletonmodels[5].CalculateNormals();

		skeletonmodels[6].load((char *)"Data/Models/Upper leg.solid");
		skeletonmodels[6].Rotate(90,0,0);
		skeletonmodels[6].Scale(.02,.02,.02);
		skeletonmodels[6].CalculateNormals();

		skeletonmodels[7].load((char *)"Data/Models/Lower leg.solid");
		skeletonmodels[7].Rotate(90,0,0);
		skeletonmodels[7].Scale(.02,.02,.02);
		skeletonmodels[7].CalculateNormals();

		skeletonmodels[8].load((char *)"Data/Models/Foot.solid");
		skeletonmodels[8].Rotate(90,0,0);
		skeletonmodels[8].Scale(.02,.02,.02);
		skeletonmodels[8].CalculateNormals();

		skeletonmodels[9].load((char *)"Data/Models/Shades.solid");
		skeletonmodels[9].Rotate(90,0,0);
		skeletonmodels[9].Scale(.02,.02,.02);
		skeletonmodels[9].CalculateNormals();

		//Load gun models
		loadingscreenamount+=5;
		if(!initialized)LoadingScreen(loadingscreenamount/loadingscreenamounttotal*100);

		gunmodels[sniperriflemodel].load((char *)"Data/Models/sniperrifle.solid");
		gunmodels[sniperriflemodel].Rotate(0,0,90);
		gunmodels[sniperriflemodel].Scale(.001,.001,.001);
		gunmodels[sniperriflemodel].CalculateNormals();

		gunmodels[assaultriflemodel].load((char *)"Data/Models/AssaultRifle.solid");
		gunmodels[assaultriflemodel].Rotate(0,0,90);
		gunmodels[assaultriflemodel].Scale(.01,.01,.01);
		gunmodels[assaultriflemodel].CalculateNormals();

		gunmodels[handgunbasemodel].load((char *)"Data/Models/Handgunbase.solid");
		gunmodels[handgunbasemodel].Rotate(0,0,90);
		gunmodels[handgunbasemodel].Rotate(180,0,0);
		gunmodels[handgunbasemodel].Scale(.014,.014,.014);
		gunmodels[handgunbasemodel].CalculateNormals();
		gunmodels[handgunbasemodel].MultColor(.6);
		loadingscreenamount+=5;
		if(!initialized)LoadingScreen(loadingscreenamount/loadingscreenamounttotal*100);

		gunmodels[handgunslidemodel].load((char *)"Data/Models/Handgunslide.solid");
		gunmodels[handgunslidemodel].Rotate(0,0,90);
		gunmodels[handgunslidemodel].Rotate(180,0,0);
		gunmodels[handgunslidemodel].Scale(.014,.014,.014);
		gunmodels[handgunslidemodel].CalculateNormals();
		gunmodels[handgunslidemodel].MultColor(.6);

		gunmodels[handgun2basemodel].load((char *)"Data/Models/Glockbase.solid");
		gunmodels[handgun2basemodel].Rotate(0,0,90);
		gunmodels[handgun2basemodel].Rotate(180,0,0);
		gunmodels[handgun2basemodel].Scale(.014,.014,.014);
		gunmodels[handgun2basemodel].CalculateNormals();
		gunmodels[handgun2basemodel].MultColor(.6);

		gunmodels[handgun2slidemodel].load((char *)"Data/Models/Glockslide.solid");
		gunmodels[handgun2slidemodel].Rotate(0,0,90);
		gunmodels[handgun2slidemodel].Rotate(180,0,0);
		gunmodels[handgun2slidemodel].Scale(.014,.014,.014);
		gunmodels[handgun2slidemodel].CalculateNormals();
		gunmodels[handgun2slidemodel].MultColor(.6);
		loadingscreenamount+=5;
		if(!initialized)LoadingScreen(loadingscreenamount/loadingscreenamounttotal*100);

		gunmodels[grenadebasemodel].load((char *)"Data/Models/Grenadebase.solid");
		gunmodels[grenadebasemodel].Rotate(0,0,90);
		gunmodels[grenadebasemodel].Rotate(180,0,0);
		gunmodels[grenadebasemodel].Scale(.014,.014,.014);
		gunmodels[grenadebasemodel].CalculateNormals();

		gunmodels[grenadepinmodel].load((char *)"Data/Models/Grenadepin.solid");
		gunmodels[grenadepinmodel].Rotate(0,0,90);
		gunmodels[grenadepinmodel].Rotate(180,0,0);
		gunmodels[grenadepinmodel].Scale(.014,.014,.014);
		gunmodels[grenadepinmodel].CalculateNormals();

		gunmodels[grenadespoonmodel].load((char *)"Data/Models/Grenadespoon.solid");
		gunmodels[grenadespoonmodel].Rotate(0,0,90);
		gunmodels[grenadespoonmodel].Rotate(180,0,0);
		gunmodels[grenadespoonmodel].Scale(.014,.014,.014);
		gunmodels[grenadespoonmodel].CalculateNormals();

		gunmodels[knifemodel].load((char *)"Data/Models/Knife.solid");
		gunmodels[knifemodel].Rotate(0,0,90);
		gunmodels[knifemodel].Rotate(180,0,0);
		gunmodels[knifemodel].Scale(.014,.014,.014);
		gunmodels[knifemodel].CalculateNormals();

		gunmodels[shotgunmodel].load((char *)"Data/Models/Shotgun.solid");
		gunmodels[shotgunmodel].Rotate(0,0,90);
		gunmodels[shotgunmodel].Scale(.001,.001,.001);
		gunmodels[shotgunmodel].CalculateNormals();
		gunmodels[shotgunmodel].MultColor(.6);
		}

		loadingscreenamount+=5;
		if(!initialized)LoadingScreen(loadingscreenamount/loadingscreenamounttotal*100);

		//Setup costumes
		float headcolor[3];
		float footcolor[3];
		float handcolor[3];
		float topcolor[3];
		float bottomcolor[3];
		//Police
		headcolor[0]=(float)240/255;
		headcolor[1]=(float)183/255;
		headcolor[2]=(float)132/255;

		footcolor[0]=(float)119/255;
		footcolor[1]=(float)68/255;
		footcolor[2]=(float)18/255;

		handcolor[0]=(float)240/255;
		handcolor[1]=(float)183/255;
		handcolor[2]=(float)132/255;

		topcolor[0]=(float)14/255;
		topcolor[1]=(float)18/255;
		topcolor[2]=(float)195/255;

		bottomcolor[0]=(float)14/255;
		bottomcolor[1]=(float)18/255;
		bottomcolor[2]=(float)195/255;

		//Greenish skin if zombies
		if(type==zombie_type){
			headcolor[0]=(float)223/255;
			headcolor[1]=(float)243/255;
			headcolor[2]=(float)197/255;

			handcolor[0]=(float)223/255;
			handcolor[1]=(float)243/255;
			handcolor[2]=(float)197/255;
		}

		costume[policecostume].headcolor[0]=headcolor[0];
		costume[policecostume].headcolor[1]=headcolor[1];
		costume[policecostume].headcolor[2]=headcolor[2];

		costume[policecostume].handcolor[0]=handcolor[0];
		costume[policecostume].handcolor[1]=handcolor[1];
		costume[policecostume].handcolor[2]=handcolor[2];

		costume[policecostume].chestcolor[0]=topcolor[0];
		costume[policecostume].chestcolor[1]=topcolor[1];
		costume[policecostume].chestcolor[2]=topcolor[2];

		costume[policecostume].abdomencolor[0]=topcolor[0];
		costume[policecostume].abdomencolor[1]=topcolor[1];
		costume[policecostume].abdomencolor[2]=topcolor[2];

		costume[policecostume].upperarmcolor[0]=topcolor[0];
		costume[policecostume].upperarmcolor[1]=topcolor[1];
		costume[policecostume].upperarmcolor[2]=topcolor[2];

		costume[policecostume].lowerarmcolor[0]=topcolor[0];
		costume[policecostume].lowerarmcolor[1]=topcolor[1];
		costume[policecostume].lowerarmcolor[2]=topcolor[2];

		costume[policecostume].upperlegcolor[0]=bottomcolor[0];
		costume[policecostume].upperlegcolor[1]=bottomcolor[1];
		costume[policecostume].upperlegcolor[2]=bottomcolor[2];

		costume[policecostume].lowerlegcolor[0]=bottomcolor[0];
		costume[policecostume].lowerlegcolor[1]=bottomcolor[1];
		costume[policecostume].lowerlegcolor[2]=bottomcolor[2];

		costume[policecostume].footcolor[0]=footcolor[0];
		costume[policecostume].footcolor[1]=footcolor[1];
		costume[policecostume].footcolor[2]=footcolor[2];

		//casual
		topcolor[0]=(float)14/255;
		topcolor[1]=(float)200/255;
		topcolor[2]=(float)30/255;

		bottomcolor[0]=(float)14/255;
		bottomcolor[1]=(float)18/255;
		bottomcolor[2]=(float)195/255;

		costume[casualcostumes].headcolor[0]=headcolor[0];
		costume[casualcostumes].headcolor[1]=headcolor[1];
		costume[casualcostumes].headcolor[2]=headcolor[2];

		costume[casualcostumes].handcolor[0]=handcolor[0];
		costume[casualcostumes].handcolor[1]=handcolor[1];
		costume[casualcostumes].handcolor[2]=handcolor[2];

		costume[casualcostumes].chestcolor[0]=topcolor[0];
		costume[casualcostumes].chestcolor[1]=topcolor[1];
		costume[casualcostumes].chestcolor[2]=topcolor[2];

		costume[casualcostumes].abdomencolor[0]=topcolor[0];
		costume[casualcostumes].abdomencolor[1]=topcolor[1];
		costume[casualcostumes].abdomencolor[2]=topcolor[2];

		costume[casualcostumes].upperarmcolor[0]=topcolor[0];
		costume[casualcostumes].upperarmcolor[1]=topcolor[1];
		costume[casualcostumes].upperarmcolor[2]=topcolor[2];

		costume[casualcostumes].lowerarmcolor[0]=handcolor[0];
		costume[casualcostumes].lowerarmcolor[1]=handcolor[1];
		costume[casualcostumes].lowerarmcolor[2]=handcolor[2];

		costume[casualcostumes].upperlegcolor[0]=bottomcolor[0];
		costume[casualcostumes].upperlegcolor[1]=bottomcolor[1];
		costume[casualcostumes].upperlegcolor[2]=bottomcolor[2];

		costume[casualcostumes].lowerlegcolor[0]=bottomcolor[0];
		costume[casualcostumes].lowerlegcolor[1]=bottomcolor[1];
		costume[casualcostumes].lowerlegcolor[2]=bottomcolor[2];

		costume[casualcostumes].footcolor[0]=footcolor[0];
		costume[casualcostumes].footcolor[1]=footcolor[1];
		costume[casualcostumes].footcolor[2]=footcolor[2];

		//casual 2
		topcolor[0]=(float)140/255;
		topcolor[1]=(float)55/255;
		topcolor[2]=(float)4/255;

		bottomcolor[0]=(float)14/255;
		bottomcolor[1]=(float)18/255;
		bottomcolor[2]=(float)135/255;

		costume[casualcostumes+1].headcolor[0]=headcolor[0];
		costume[casualcostumes+1].headcolor[1]=headcolor[1];
		costume[casualcostumes+1].headcolor[2]=headcolor[2];

		costume[casualcostumes+1].handcolor[0]=handcolor[0];
		costume[casualcostumes+1].handcolor[1]=handcolor[1];
		costume[casualcostumes+1].handcolor[2]=handcolor[2];

		costume[casualcostumes+1].chestcolor[0]=topcolor[0];
		costume[casualcostumes+1].chestcolor[1]=topcolor[1];
		costume[casualcostumes+1].chestcolor[2]=topcolor[2];

		costume[casualcostumes+1].abdomencolor[0]=topcolor[0];
		costume[casualcostumes+1].abdomencolor[1]=topcolor[1];
		costume[casualcostumes+1].abdomencolor[2]=topcolor[2];

		costume[casualcostumes+1].upperarmcolor[0]=topcolor[0];
		costume[casualcostumes+1].upperarmcolor[1]=topcolor[1];
		costume[casualcostumes+1].upperarmcolor[2]=topcolor[2];

		costume[casualcostumes+1].lowerarmcolor[0]=topcolor[0];
		costume[casualcostumes+1].lowerarmcolor[1]=topcolor[1];
		costume[casualcostumes+1].lowerarmcolor[2]=topcolor[2];

		costume[casualcostumes+1].upperlegcolor[0]=bottomcolor[0];
		costume[casualcostumes+1].upperlegcolor[1]=bottomcolor[1];
		costume[casualcostumes+1].upperlegcolor[2]=bottomcolor[2];

		costume[casualcostumes+1].lowerlegcolor[0]=bottomcolor[0];
		costume[casualcostumes+1].lowerlegcolor[1]=bottomcolor[1];
		costume[casualcostumes+1].lowerlegcolor[2]=bottomcolor[2];

		costume[casualcostumes+1].footcolor[0]=footcolor[0];
		costume[casualcostumes+1].footcolor[1]=footcolor[1];
		costume[casualcostumes+1].footcolor[2]=footcolor[2];

		//casual 3
		topcolor[0]=(float)134/255;
		topcolor[1]=(float)80/255;
		topcolor[2]=(float)3/255;

		bottomcolor[0]=(float)30/255;
		bottomcolor[1]=(float)30/255;
		bottomcolor[2]=(float)30/255;

		footcolor[0]=(float)20/255;
		footcolor[1]=(float)20/255;
		footcolor[2]=(float)20/255;

		costume[casualcostumes+2].headcolor[0]=headcolor[0];
		costume[casualcostumes+2].headcolor[1]=headcolor[1];
		costume[casualcostumes+2].headcolor[2]=headcolor[2];

		costume[casualcostumes+2].handcolor[0]=handcolor[0];
		costume[casualcostumes+2].handcolor[1]=handcolor[1];
		costume[casualcostumes+2].handcolor[2]=handcolor[2];

		costume[casualcostumes+2].chestcolor[0]=topcolor[0];
		costume[casualcostumes+2].chestcolor[1]=topcolor[1];
		costume[casualcostumes+2].chestcolor[2]=topcolor[2];

		costume[casualcostumes+2].abdomencolor[0]=topcolor[0];
		costume[casualcostumes+2].abdomencolor[1]=topcolor[1];
		costume[casualcostumes+2].abdomencolor[2]=topcolor[2];

		costume[casualcostumes+2].upperarmcolor[0]=topcolor[0];
		costume[casualcostumes+2].upperarmcolor[1]=topcolor[1];
		costume[casualcostumes+2].upperarmcolor[2]=topcolor[2];

		costume[casualcostumes+2].lowerarmcolor[0]=topcolor[0];
		costume[casualcostumes+2].lowerarmcolor[1]=topcolor[1];
		costume[casualcostumes+2].lowerarmcolor[2]=topcolor[2];

		costume[casualcostumes+2].upperlegcolor[0]=bottomcolor[0];
		costume[casualcostumes+2].upperlegcolor[1]=bottomcolor[1];
		costume[casualcostumes+2].upperlegcolor[2]=bottomcolor[2];

		costume[casualcostumes+2].lowerlegcolor[0]=bottomcolor[0];
		costume[casualcostumes+2].lowerlegcolor[1]=bottomcolor[1];
		costume[casualcostumes+2].lowerlegcolor[2]=bottomcolor[2];

		costume[casualcostumes+2].footcolor[0]=footcolor[0];
		costume[casualcostumes+2].footcolor[1]=footcolor[1];
		costume[casualcostumes+2].footcolor[2]=footcolor[2];

		//casual 4
		topcolor[0]=(float)228/255;
		topcolor[1]=(float)220/255;
		topcolor[2]=(float)0/255;

		bottomcolor[0]=(float)20/255;
		bottomcolor[1]=(float)20/255;
		bottomcolor[2]=(float)20/255;

		footcolor[0]=(float)119/255;
		footcolor[1]=(float)68/255;
		footcolor[2]=(float)18/255;

		costume[casualcostumes+3].headcolor[0]=headcolor[0];
		costume[casualcostumes+3].headcolor[1]=headcolor[1];
		costume[casualcostumes+3].headcolor[2]=headcolor[2];

		costume[casualcostumes+3].handcolor[0]=handcolor[0];
		costume[casualcostumes+3].handcolor[1]=handcolor[1];
		costume[casualcostumes+3].handcolor[2]=handcolor[2];

		costume[casualcostumes+3].chestcolor[0]=topcolor[0];
		costume[casualcostumes+3].chestcolor[1]=topcolor[1];
		costume[casualcostumes+3].chestcolor[2]=topcolor[2];

		costume[casualcostumes+3].abdomencolor[0]=topcolor[0];
		costume[casualcostumes+3].abdomencolor[1]=topcolor[1];
		costume[casualcostumes+3].abdomencolor[2]=topcolor[2];

		costume[casualcostumes+3].upperarmcolor[0]=topcolor[0];
		costume[casualcostumes+3].upperarmcolor[1]=topcolor[1];
		costume[casualcostumes+3].upperarmcolor[2]=topcolor[2];

		costume[casualcostumes+3].lowerarmcolor[0]=handcolor[0];
		costume[casualcostumes+3].lowerarmcolor[1]=handcolor[1];
		costume[casualcostumes+3].lowerarmcolor[2]=handcolor[2];

		costume[casualcostumes+3].upperlegcolor[0]=bottomcolor[0];
		costume[casualcostumes+3].upperlegcolor[1]=bottomcolor[1];
		costume[casualcostumes+3].upperlegcolor[2]=bottomcolor[2];

		costume[casualcostumes+3].lowerlegcolor[0]=bottomcolor[0];
		costume[casualcostumes+3].lowerlegcolor[1]=bottomcolor[1];
		costume[casualcostumes+3].lowerlegcolor[2]=bottomcolor[2];

		costume[casualcostumes+3].footcolor[0]=footcolor[0];
		costume[casualcostumes+3].footcolor[1]=footcolor[1];
		costume[casualcostumes+3].footcolor[2]=footcolor[2];

		if(!initialized){
		//vip
		topcolor[0]=(float)235/255;
		topcolor[1]=(float)235/255;
		topcolor[2]=(float)235/255;

		bottomcolor[0]=(float)200/255;
		bottomcolor[1]=(float)200/255;
		bottomcolor[2]=(float)200/255;

		footcolor[0]=(float)119/255;
		footcolor[1]=(float)68/255;
		footcolor[2]=(float)18/255;

		headcolor[0]=(float)240/255;
		headcolor[1]=(float)183/255;
		headcolor[2]=(float)132/255;

		footcolor[0]=(float)119/255;
		footcolor[1]=(float)68/255;
		footcolor[2]=(float)18/255;

		handcolor[0]=(float)240/255;
		handcolor[1]=(float)183/255;
		handcolor[2]=(float)132/255;

		costume[vipcostume].headcolor[0]=headcolor[0];
		costume[vipcostume].headcolor[1]=headcolor[1];
		costume[vipcostume].headcolor[2]=headcolor[2];

		costume[vipcostume].handcolor[0]=handcolor[0];
		costume[vipcostume].handcolor[1]=handcolor[1];
		costume[vipcostume].handcolor[2]=handcolor[2];

		costume[vipcostume].chestcolor[0]=topcolor[0];
		costume[vipcostume].chestcolor[1]=topcolor[1];
		costume[vipcostume].chestcolor[2]=topcolor[2];

		costume[vipcostume].abdomencolor[0]=topcolor[0];
		costume[vipcostume].abdomencolor[1]=topcolor[1];
		costume[vipcostume].abdomencolor[2]=topcolor[2];

		costume[vipcostume].upperarmcolor[0]=topcolor[0];
		costume[vipcostume].upperarmcolor[1]=topcolor[1];
		costume[vipcostume].upperarmcolor[2]=topcolor[2];

		costume[vipcostume].lowerarmcolor[0]=topcolor[0];
		costume[vipcostume].lowerarmcolor[1]=topcolor[1];
		costume[vipcostume].lowerarmcolor[2]=topcolor[2];

		costume[vipcostume].upperlegcolor[0]=bottomcolor[0];
		costume[vipcostume].upperlegcolor[1]=bottomcolor[1];
		costume[vipcostume].upperlegcolor[2]=bottomcolor[2];

		costume[vipcostume].lowerlegcolor[0]=bottomcolor[0];
		costume[vipcostume].lowerlegcolor[1]=bottomcolor[1];
		costume[vipcostume].lowerlegcolor[2]=bottomcolor[2];

		costume[vipcostume].footcolor[0]=footcolor[0];
		costume[vipcostume].footcolor[1]=footcolor[1];
		costume[vipcostume].footcolor[2]=footcolor[2];

		//Bodyguard
		topcolor[0]=(float)50/255;
		topcolor[1]=(float)50/255;
		topcolor[2]=(float)50/255;

		bottomcolor[0]=(float)30/255;
		bottomcolor[1]=(float)30/255;
		bottomcolor[2]=(float)30/255;

		footcolor[0]=(float)20/255;
		footcolor[1]=(float)20/255;
		footcolor[2]=(float)20/255;

		costume[bodyguardcostume].headcolor[0]=headcolor[0];
		costume[bodyguardcostume].headcolor[1]=headcolor[1];
		costume[bodyguardcostume].headcolor[2]=headcolor[2];

		costume[bodyguardcostume].handcolor[0]=handcolor[0];
		costume[bodyguardcostume].handcolor[1]=handcolor[1];
		costume[bodyguardcostume].handcolor[2]=handcolor[2];

		costume[bodyguardcostume].chestcolor[0]=topcolor[0];
		costume[bodyguardcostume].chestcolor[1]=topcolor[1];
		costume[bodyguardcostume].chestcolor[2]=topcolor[2];

		costume[bodyguardcostume].abdomencolor[0]=topcolor[0];
		costume[bodyguardcostume].abdomencolor[1]=topcolor[1];
		costume[bodyguardcostume].abdomencolor[2]=topcolor[2];

		costume[bodyguardcostume].upperarmcolor[0]=topcolor[0];
		costume[bodyguardcostume].upperarmcolor[1]=topcolor[1];
		costume[bodyguardcostume].upperarmcolor[2]=topcolor[2];

		costume[bodyguardcostume].lowerarmcolor[0]=topcolor[0];
		costume[bodyguardcostume].lowerarmcolor[1]=topcolor[1];
		costume[bodyguardcostume].lowerarmcolor[2]=topcolor[2];

		costume[bodyguardcostume].upperlegcolor[0]=bottomcolor[0];
		costume[bodyguardcostume].upperlegcolor[1]=bottomcolor[1];
		costume[bodyguardcostume].upperlegcolor[2]=bottomcolor[2];

		costume[bodyguardcostume].lowerlegcolor[0]=bottomcolor[0];
		costume[bodyguardcostume].lowerlegcolor[1]=bottomcolor[1];
		costume[bodyguardcostume].lowerlegcolor[2]=bottomcolor[2];

		costume[bodyguardcostume].footcolor[0]=footcolor[0];
		costume[bodyguardcostume].footcolor[1]=footcolor[1];
		costume[bodyguardcostume].footcolor[2]=footcolor[2];

		//Load animations
		loadingscreenamount+=5;
		if(!initialized)LoadingScreen(loadingscreenamount/loadingscreenamounttotal*100);

		testskeleton.Load((char *)"Data/Skeleton/Basic Figure");
		animation[idleanim].Load((char *)"Data/Animations/Breathe");
		animation[joganim].Load((char *)"Data/Animations/Run");
		animation[pistolaimanim].Load((char *)"Data/Animations/PistolAim");
		loadingscreenamount+=5;
		if(!initialized)LoadingScreen(loadingscreenamount/loadingscreenamounttotal*100);
		animation[walkanim].Load((char *)"Data/Animations/Walk");
		animation[rifleholdanim].Load((char *)"Data/Animations/Riflehold");
		animation[rifleaimanim].Load((char *)"Data/Animations/Rifleaim");
		animation[assaultrifleaimanim].Load((char *)"Data/Animations/Assaultrifleaim");
		animation[crouchanim].Load((char *)"Data/Animations/Crouch");
		loadingscreenamount+=5;
		if(!initialized)LoadingScreen(loadingscreenamount/loadingscreenamounttotal*100);
		animation[headpainanim].Load((char *)"Data/Animations/Headshot");
		animation[chestpainanim].Load((char *)"Data/Animations/Chestshot");
		animation[stomachpainanim].Load((char *)"Data/Animations/Stomachshot");
		animation[rightarmpainanim].Load((char *)"Data/Animations/Rightarmshot");
		animation[leftarmpainanim].Load((char *)"Data/Animations/Leftarmshot");
		loadingscreenamount+=5;
		if(!initialized)LoadingScreen(loadingscreenamount/loadingscreenamounttotal*100);
		animation[rightlegpainanim].Load((char *)"Data/Animations/Rightlegshot");
		animation[leftlegpainanim].Load((char *)"Data/Animations/Leftlegshot");
		animation[riflehitanim].Load((char *)"Data/Animations/Riflehit");
		animation[grenadeaimanim].Load((char *)"Data/Animations/Grenadeaim");
		animation[grenadechargeanim].Load((char *)"Data/Animations/grenadecharge");
		loadingscreenamount+=5;
		if(!initialized)LoadingScreen(loadingscreenamount/loadingscreenamounttotal*100);
		animation[grenadethrowanim].Load((char *)"Data/Animations/Grenadethrow");
		animation[zombieeatanim].Load((char *)"Data/Animations/Zombiemunch");
		animation[zombiejoganim].Load((char *)"Data/Animations/ZombieRun");
		animation[zombiewalkanim].Load((char *)"Data/Animations/Zombiewalk");
		loadingscreenamount+=5;
		if(!initialized)LoadingScreen(loadingscreenamount/loadingscreenamounttotal*100);
		animation[getupfrontanim].Load((char *)"Data/Animations/Getupfromfront");
		animation[getupbackanim].Load((char *)"Data/Animations/Getupfromback",180);
		animation[diveanim].Load((char *)"Data/Animations/Dive");
		animation[throwanim].Load((char *)"Data/Animations/Aikidothrow");
		animation[thrownanim].Load((char *)"Data/Animations/Aikidothrown");
	}

	//Setup people
	for(int i=0;i<max_people;i++){
		if(i==0){
			person[i].whichcostume=bodyguardcostume;
		}		

		if(i>1){
			person[i].whichcostume=casualcostumes+abs(Random())%numcasual;
		}	
		person[i].dead=0;
		person[i].health=100;
		person[i].skeleton.free=0;
		person[i].ammo=0;
		person[i].velocity=0;
		//Load skeleton structure
		if(!initialized)person[i].skeleton.Load((char *)"Data/Skeleton/Basic Figure");

		if(i%5==0){
			loadingscreenamount+=5;
			if(!initialized)LoadingScreen(loadingscreenamount/loadingscreenamounttotal*100);
		}
	}

	loadingscreenamount+=5;
	if(!initialized)LoadingScreen(loadingscreenamount/loadingscreenamounttotal*100);

	if(initialized)person[0].skeleton.Load((char *)"Data/Skeleton/Basic Figure");

	person[0].attackframe=-1;

	spawndelay=0;

	fog.SetFog(fogcolorr,fogcolorg,fogcolorb,0,viewdistance*.8,.1);

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//light
	GLfloat LightAmbient[]=		{ .3, .3, .3, 1.0f};
	GLfloat LightDiffuse[]=		{ 1, 1, 1, 1.0f };

	glLightfv(GL_LIGHT0, GL_AMBIENT, LightAmbient);		
	glLightfv(GL_LIGHT0, GL_DIFFUSE, LightDiffuse);		
	glEnable(GL_LIGHT0);	

	loadingscreenamount+=5;

	//Load some textures
	if(!initialized){
		LoadingScreen(loadingscreenamount/loadingscreenamounttotal*100);

		LoadPersonSpriteTexture("Data/Textures/Personsprite.png",&personspritetextureptr);
		LoadPersonSpriteTexture("Data/Textures/DeadPersonsprite.png",&deadpersonspritetextureptr);
		LoadPersonSpriteTexture("Data/Textures/Scope.png",&scopetextureptr);
		LoadPersonSpriteTexture("Data/Textures/Flare.png",&flaretextureptr);

		sprites.LoadFlareTexture("Data/Textures/HitFlash.png");
		sprites.LoadMuzzleFlareTexture("Data/Textures/MuzzleFlash.png");
		sprites.LoadSmokeTexture("Data/Textures/Smoke.png");
		sprites.LoadBloodTexture("Data/Textures/Blood.png");
		sprites.LoadRainTexture("Data/Textures/rain.png");
		sprites.LoadSnowTexture("Data/Textures/snow.png");
		decals.LoadBulletHoleTexture("Data/Textures/BulletHole.png");
		decals.LoadCraterTexture("Data/Textures/Crater.png");
		decals.LoadBloodTexture("Data/Textures/Blood/Blood1.png",0);
		decals.LoadBloodTexture("Data/Textures/Blood/Blood2.png",1);
		decals.LoadBloodTexture("Data/Textures/Blood/Blood3.png",2);
		decals.LoadBloodTexture("Data/Textures/Blood/Blood4.png",3);
		decals.LoadBloodTexture("Data/Textures/Blood/Blood5.png",4);
		decals.LoadBloodTexture("Data/Textures/Blood/Blood6.png",5);
		decals.LoadBloodTexture("Data/Textures/Blood/Blood7.png",6);
		decals.LoadBloodTexture("Data/Textures/Blood/Blood8.png",7);
		decals.LoadBloodTexture("Data/Textures/Blood/Blood9.png",8);
		decals.LoadBloodTexture("Data/Textures/Blood/Blood10.png",9);
		decals.LoadBloodTexture("Data/Textures/Blood/Blood11.png",10);
	}

	//Setup clip plane equation
	eqn[0]=0;
	eqn[1]=1;
	eqn[2]=0;
	eqn[3]=0;

	glClearColor(fogcolorr,fogcolorg,fogcolorb,1);

	//Draw city one frame to fix evil menu bug
	if(!initialized)mainmenu=2;

	if(!initialized){
		LoadingScreen(loadingscreenamount/loadingscreenamounttotal*100);
		flashamount=1;
		flashr=1;flashg=1;flashb=1;
		alSourcePlay(gSourceID[soulinsound]);
	}

	initialized=1;

	loadingscreenamount+=5;

	//Sync to refresh rate
	if(vblsync){	

	}
	/*
	for(int i=0;i<sprites.howmanysprites;i++){
		sprites.DeleteSprite(0);
	}

	for(int i=0;i<decals.howmanydecals;i++){
		decals.DeleteDecal(0);
	}*/
	decals.howmanydecals=0;
	sprites.howmanysprites=0;

	losedelay=1;

	oldscore=score;
}

/*********************> InitGL() <*****/

int Game::InitGL(void)										
{
	//Config
	if(!initialized){
		//Default config in case config is not found	
		screenwidth = 640;
		screenheight = 480;
		usermousesensitivity=.7;
		debug=0;
		vblsync=1;
		blood = 1;
		blurness = 0;
		mainmenuness=1;
	    customlevels=0;
	    musictoggle=1;

		//If no config, write one
		std::ifstream ipstream("config.txt");
	    if(!ipstream) {
	        std::ofstream opstream("config.txt"); 
	        opstream << "Screenwidth:\n";
	        opstream << screenwidth;
	        opstream << "\nScreenheight:\n";
		    opstream << screenheight;
		    opstream << "\nMouse sensitivity:\n";
		    opstream << usermousesensitivity;
		    opstream << "\ndebug:\n";
		    opstream << debug;
		    opstream << "\nVBL sync:\n";
		    opstream << vblsync;
		    opstream << "\nBlood:\n";
		    opstream << blood;
		    opstream << "\nBlur:\n";
		    opstream << blurness;
			opstream << "\nMain Menu:\n";
		    opstream << mainmenuness;
		    opstream << "\nCustom levels:\n";
		    opstream << customlevels;
			opstream << "\nMusic:\n";
		    opstream << musictoggle;
			opstream << "\nazerty keyboard:\n";
		    opstream << azertykeyboard << "\n";
			opstream.close();
	    }
	    //Read config
		if(ipstream){
			ipstream.ignore(256,'\n');
		    ipstream >> screenwidth;
		    ipstream.ignore(256,'\n');
		    ipstream.ignore(256,'\n');
		    ipstream >> screenheight;
		    ipstream.ignore(256,'\n');
		    ipstream.ignore(256,'\n');
		    ipstream >> usermousesensitivity;
		    ipstream.ignore(256,'\n');
		    ipstream.ignore(256,'\n');
		    ipstream >> debug;
		    ipstream.ignore(256,'\n');
		    ipstream.ignore(256,'\n');
		    ipstream >> vblsync;
		    ipstream.ignore(256,'\n');
		    ipstream.ignore(256,'\n');
		    ipstream >> blood;
		    ipstream.ignore(256,'\n');
		    ipstream.ignore(256,'\n');
		    ipstream >> blurness;
		    ipstream.ignore(256,'\n');
		    ipstream.ignore(256,'\n');
		    ipstream >> mainmenuness;
		    ipstream.ignore(256,'\n');
		    ipstream.ignore(256,'\n');
		    ipstream >> customlevels;
		    ipstream.ignore(256,'\n');
		    ipstream.ignore(256,'\n');
		    ipstream >> musictoggle;
		    ipstream.ignore(256,'\n');
		    ipstream.ignore(256,'\n');
		    ipstream >> azertykeyboard;
		    ipstream.close();
		}

		//Read high score
		std::ifstream ipstream2("Data/Highscore");
	    if(!ipstream2) {
	    	highscore=0;
	        beatgame=0;
		std::ofstream opstream("Data/Highscore");
	        opstream << highscore;
			opstream << "\n";
	        opstream << beatgame;
			opstream.close();
	    }
		if(ipstream2){
		    ipstream2 >> highscore;
		    ipstream2.ignore(256,'\n');
		    ipstream2 >> beatgame;
		    ipstream2.close();
		}

		sps=40;
		maxfps=90;

		disttest=1;
		cubetest=1;
	}

	//Setup screen
        if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) == -1) {
		fprintf(stderr, "SDL Init Video failed: %s\n", SDL_GetError());
		exit(EXIT_FAILURE);
        }
	/* No atexit(SDL_Quit) here, deliberately.

	   When the X connection breaks, Xlib's IO error handler prints "X connection
	   to ... broken" and calls exit(1). That runs the atexit chain, and SDL_Quit()
	   then tries to tear down a connection that is already gone and never comes
	   back: the process sat spinning at full CPU with the main thread runnable,
	   unreachable by anything -- not even SIGTERM, since the event loop that would
	   have turned it into SDL_QUIT no longer exists. Only SIGKILL stopped it, which
	   also threw the high score away.

	   Nothing is lost by dropping it. Every exit path here ends the process anyway,
	   and Dispose()/~Game() already release what needs releasing; the OS reclaims
	   the rest. Verified against a minimal SDL program: with atexit(SDL_Quit)
	   registered it wedges on X death, without it, it exits. */
	InstallQuitSignals();
	SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 5);
        SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 5);
        SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 5);
        SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 16);
        SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
	if(screenwidth<640||screenheight<480) {
		screenwidth = 640;
		screenheight = 480;
	}

	/* SDL2: a real window owns the GL context instead of SDL1's implicit
	   "video mode" surface. The title replaces SDL_WM_SetCaption, and
	   SDL_EnableUNICODE is gone because key events always carry unicode.
	   Handles.h documents why creation/release live on handle objects. */
	if (!glWindow.createWindow(screenwidth, screenheight, "Black Shades")) {
		exit(EXIT_FAILURE);
	}

	/* OpenAL used to be initialized by alutInit(), which is deprecated and gone
	   from modern OpenAL distributions. Create the device and context by hand;
	   making it current before the GL context leaves both AL and GL contexts
	   current on this thread, exactly as alutInit used to -- hence the order. */
	if (!alc.create()) {
		exit(EXIT_FAILURE);
	}

	if (!glWindow.createContext()) {
		exit(EXIT_FAILURE);
	}

	/* Initial letterbox view rect; resize/fullscreen events keep it current
	   (see ProcessSDLEvents in GameLoop.cpp). */
	{
		int dw, dh;
		SDL_GL_GetDrawableSize(glWindow.get(), &dw, &dh);
		UpdateViewRect(dw, dh, screenwidth, screenheight);
	}

	text.LoadFontTexture("Data/Textures/Font.png");
	text.BuildFont();
	glAlphaFunc(GL_GREATER, 0.01);
	glDepthFunc(GL_LESS);

	glPolygonOffset(-8,0);
	glPolygonMode( GL_FRONT_AND_BACK, GL_FILL );

	return true;
}

//***************> Dispose() <******/
void Game::Dispose()										
{

	//Delete sound sources
	alDeleteSources(100, gSourceID);

	/* Tear down what InitGL() created. Only reached on the normal exit path --
	   the quit-requested and SDL_QUIT paths call exit() directly (see GameLoop.cpp),
	   so nothing here can run against a dead X connection. The handles never
	   self-destruct for that same reason (see Handles.h). */
	glWindow.release();
	alc.release();

}


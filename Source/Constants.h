#ifndef _CONSTANTS_H_
#define _CONSTANTS_H_

/* Shared constant identifiers.

   These were #define macros; they are now unscoped enumerations and
   constexpr ints with the exact same values, so every existing use site
   (array indexing, int comparisons, varargs) keeps working unchanged.
   Unscoped on purpose: enum class would force casts at hundreds of call
   sites for no behavioral gain in this codebase's style. Enumerator names
   stay visible project-wide, exactly like the old macros. */

// Skeleton/muscle array bounds and world gravity
enum Limits
{
	max_joints = 50,
	max_frames = 50,
	max_muscles = 100
};
constexpr int gravity = -25;

// Decal kinds
enum DecalType
{
	bullethole = 0,
	crater = 1,
	bloodpool = 2
};

// Skeleton animation ids (used to index per-person animation state).
// AnimID, not Animation: Skeleton.h declares "class Animation".
enum AnimID
{
	idleanim = 0,
	joganim = 1,
	pistolaimanim = 2,
	walkanim = 3,
	rifleholdanim = 4,
	rifleaimanim = 5,
	assaultrifleaimanim = 6,
	crouchanim = 7,
	headpainanim = 8,
	chestpainanim = 9,
	stomachpainanim = 10,
	rightarmpainanim = 11,
	leftarmpainanim = 12,
	rightlegpainanim = 13,
	leftlegpainanim = 14,
	riflehitanim = 15,
	grenadeaimanim = 16,
	grenadechargeanim = 17,
	grenadethrowanim = 18,
	zombieeatanim = 19,
	zombiejoganim = 20,
	zombiewalkanim = 21,
	getupfrontanim = 22,
	getupbackanim = 23,
	lyinganim = 24,
	diveanim = 25,
	throwanim = 26,
	thrownanim = 27
};

// Weapon slots (person[who].whichgun)
enum GunType
{
	nogun = 0,
	sniperrifle = 1,
	assaultrifle = 2,
	handgun1 = 3,
	handgun2 = 4,
	grenade = 5,
	knife = 6,
	shotgun = 7
};

// Weapon model part ids (first-person viewmodel assembly)
enum ModelID
{
	sniperriflemodel = 0,
	assaultriflemodel = 1,
	handgunbasemodel = 2,
	handgunslidemodel = 3,
	handgun2basemodel = 4,
	handgun2slidemodel = 5,
	grenadebasemodel = 6,
	grenadepinmodel = 7,
	grenadespoonmodel = 8,
	knifemodel = 9,
	shotgunmodel = 10
};

// OpenAL source slots. Values are sparse on purpose: 4-7 were retired and
// must not be reused, saved configs and sprite data reference these ids.
enum SoundID
{
	visionsound = 0,
	soulinsound = 1,
	souloutsound = 2,
	footstepsound = 3,
	bodylandsound = 8,
	headlandsound = 9,
	riflesound = 10,
	bodyhitsound = 11,
	wallhitsound = 12,
	machinegunsound = 13,
	nearbulletsound = 14,
	headwhacksound = 15,
	headshotsound = 16,
	reloadsound = 17,
	clicksound = 18,
	pistol1sound = 19,
	pistol2sound = 20,
	pinpullsound = 21,
	pinreplacesound = 22,
	grenadethrowsound = 23,
	bouncesound = 24,
	bounce2sound = 25,
	explosionsound = 26,
	bodywhacksound = 27,
	rainsound = 28,
	losesound = 29,
	disguisekillsound = 30,
	knifeslashsound = 31,
	shotgunsound = 32,
	mainmenusong = 33,
	shootsong = 34,
	knifesong = 35,
	zombiesong = 36
};

// Level environments (select fog, sky and ambient behavior)
enum Environment
{
	sunny_environment = 0,
	foggy_environment = 1,
	snowy_environment = 2,
	rainy_environment = 3,
	firey_environment = 4,
	night_environment = 5
};

// Sprite actor kinds
enum SpriteType
{
	randomshoot_type = 0,
	zombie_type = 1
};

constexpr int shotdelayamount = 3;

// Torso hit-zone model ids (bullet impact resolution)
enum BodyPart
{
	headmodel = 0,
	chestmodel = 1,
	abdomenmodel = 2
};

// NPC costumes. Sparse: 3-5 are unused and vipcostume must stay 6.
// CostumeID, not Costume: Person.h declares "class Costume".
enum CostumeID
{
	policecostume = 0,
	bodyguardcostume = 1,
	casualcostumes = 2,
	vipcostume = 6
};

constexpr int numcasual = 4;

constexpr int soundscalefactordefault = 10;

#endif
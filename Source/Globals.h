#ifndef _GLOBALS_H_
#define _GLOBALS_H_

/* Single source of truth for the globals shared between translation units.

   Every definition lives in Globals.cpp; this header declares them once,
   grouped by concern. Previously each .cpp carried its own copy-pasted
   extern block (~174 declarations across 10 files), and two had drifted out
   of sync with the definitions -- gunmodels was declared [10] but defined
   [11] (index 10, shotgunmodel, is a real use), and costume was declared
   [2] in one place but defined [10]. Both now match the definitions; if a
   definition ever drifts again, Globals.cpp includes this header and the
   compiler will reject the mismatch.

   Not here: the view-rect globals in Support.h (self-contained with their
   accessor), and Game's own members -- an earlier "extern int cycle" in
   Person.cpp referred to neither; the real cycle is Game::cycle. */

#include "Quaternions.h"  // XYZ
#include "Models.h"       // Model
#include "Skeleton.h"     // Animation, Skeleton
#include "Person.h"       // Costume
#include "Sprites.h"      // Sprites
#include "Decals.h"       // Decals
#include "Camera.h"       // Camera
#include "Fog.h"          // Fog

// ---- Frame pacing / time -------------------------------------------------
extern double multiplier;    // per-tick speed factor (slomo, pause scale it)
extern float sinefluct;      // oscillating effect driver (menu pulses, fog)
extern float sinefluctprog;  // phase progression of sinefluct

// ---- World / level state --------------------------------------------------
extern int environment;      // Environment value of the current level
extern int visions;          // psychic-visions mode flag
extern int thirdperson;      // camera mode cycled with TAB (2 freezes camera)
extern int nocolors;         // render color mode: 0 normal, 1 visions mono,
                             // 2/3 highlight evil/VIP actors in visions
extern int slomo;            // slow-motion flag (psychic aim); drives multiplier
extern bool blood;           // gore toggle, persisted with the save/config stream
extern float snowdelay;      // precipitation timing
extern float camerashake;    // current camera shake amount

// ---- Audio ----------------------------------------------------------------
extern unsigned int gSourceID[100];   // OpenAL source slots (SoundID indexes)
extern unsigned int gSampleSet[100];  // OpenAL buffer slots
extern float soundscalefactor;        // sound falloff scale (config-driven)

// ---- Fog / atmosphere rendering -------------------------------------------
extern Fog fog;
extern float fogcolorr, fogcolorg, fogcolorb;
extern float precipitationhorz, precipitationvert, precipitationdensity;
extern float rad2deg;         // radians->degrees factor (set in InitGame)

// ---- Shared scene data ----------------------------------------------------
extern Animation animation[30];   // loaded skeleton animation data
extern Model skeletonmodels[10];
extern Model gunmodels[11];       // NB: 11 entries, shotgunmodel is index 10
extern Costume costume[10];
extern Sprites sprites;
extern Decals decals;
extern Camera camera;
extern Skeleton testskeleton;     // standalone skeleton used by physics/cloth code

// ---- Configurable key map (scancodes; set from config.txt in InitGame) ----
extern int forwardskey, backwardskey, leftkey, rightkey;
extern int aimkey, psychicaimkey, psychickey;

// ---- Cloth / physics scratch (used mainly by Skeleton.cpp) ----------------
extern XYZ vel;
extern XYZ midp;
extern XYZ newpoint1, newpoint2;
extern float oldlength;
extern float relaxlength;
extern float friction;
extern int numrepeats;
extern float groundlevel;
extern float offset;
extern XYZ impact;
extern XYZ overpoint;
extern XYZ underpoint;
extern int whichtri;
extern XYZ normalrotated;

#endif
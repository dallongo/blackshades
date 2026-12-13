#ifndef _GAMEAUDIO_H_
#define _GAMEAUDIO_H_

/* Loads all OGG sound data into OpenAL buffers and configures source gain,
   pitch and looping. musictoggle selects between the menu/mission song sets. */
void LoadSounds(bool musictoggle);

#endif

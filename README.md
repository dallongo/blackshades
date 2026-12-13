# blackshades

A fork of `Black Shades` that is updated to build on Linux. Original game was created by [Wolfire Games](http://www.wolfire.com).

This codebase is a modernized and enhanced version of the game.

Coding on this repo is assisted by [Qwen3.8-Flash-Next](https://huggingface.co/StillDeadcode/qwen3.8-next-flash-uncensored-iqr-v4) and [Qwen4-35B-A3B](https://huggingface.co/StillDeadcode/qwen4-35b-a3b-iqr-v4) served locally with [Radiance](https://codeberg.org/stilldeadcode/radiance).

## Gameplay
Keep your VIP (the guy in white) alive as long as possible. Assassins will try to shoot or stab him. The VIP has absolute confidence in your abilities and will completely ignore all assassins. When an assassin is aiming at your VIP with a gun, you will psychically see a line of sight extending from him to your VIP. This line will narrow and redden until it disappears and the assassin fires. Depending on the situation, it may be best just to shoot the assassin(s), or to dive and tackle the VIP to the ground to avoid the bullet. Unfortunately, your psychic powers do not show the line of sight of knife-wielding assassins.

You can use psychic aiming to temporarily speed up your thought processes and aim your shots better. If there are no visible enemies, release your soul to look for nearby enemies: the VIP pulsates between blue and red, civilians between black and red, and assassins are solid red.

You are a psychic bodyguard, so you can see small distances into the future. If you or your VIP die, the level restarts: the failure only occurred in a possible future which you are now going to avoid.

You can edit levels by setting "Custom levels" to 1 in `config.txt` and editing `customlevels.txt` in the data folder.

### Controls
<ul>
  <li>WASD = walk</li>
  <li>shift = run</li>
  <li>mouse = look</li>
  <li>control = crouch/zoom</li>
  <li>click = fire (while aiming) or smash (while running) or pick up gun (while crouching over a body and not aiming) or disarm (while not aiming)</li>
  <li>q = aim or un-aim (important for picking up guns)</li>
  <li>r = reload</li>
  <li>e = psychic aim</li>
  <li>z = toggle soul release</li>
  <li>space = dive (while running forwards)</li>
  <li>tab = toggle third-person view</li>
</ul>

keys for debug mode:

<ul>
  <li>tab (again) = freeze the camera where you stand, for inspecting levels and AI</li>
  <li>f = Force Push&trade;</li>
  <li>shift-x = switch weapons</li>
</ul>

### Scoring
The scoring system consists of:
<ul>
  <li>150 points for a successful disarm</li>
  <li>300 points for destroying a zombie (by blowing its head off)</li>
  <li>100+50x points for completing a mission, where x is the mission number (i.e. mission 3 pays 250, and so on).</li>
  <li>75 points for incapacitating an assassin</li>
    <ul>
      <li>+50 if he had a knife</li>
    </ul>
  <li>-300 points for hurting a civilian</li>
  <li>-200 points for allowing the VIP to die. This penalty is halved (-100) if you killed the assassin. Note that failing also wipes out all points earned during the current run, in addition to the penalty.</li>
  <li>-20 points each time you activate psychic aim</li>
</ul>

### Weapons:
<ul>
  <li>Bare Hands: Smack people with them. Or if you want to be nice, walk or stand (don't run) near somebody with a gun and take it away.</li>
  <li>Knife: Like bare hands, but deadly and with longer range. Look out for knife-wielding assassins, they are the most dangerous.</li>
  <li>Handgun: One shot with this should be enough to incapacitate any human target, but they may remain conscious for a second (this can be bad if they are about to stab your VIP, aim for the head)</li>
  <li>Magnum:  Not as much ammo as the vanilla handgun, but one shot is an instantaneous kill</li>
  <li>Assault Rifle: This weapon has quite a kick and is bigger and more unwieldy than the handguns, but it has a large magazine and can fire quickly if necessary</li>
  <li>Sniper Rifle: A bit more powerful than the magnum, with a scope. Very difficult to aim unless you are zoomed in (zoom by holding the control key)</li>
  <li>Shotgun: Aim and shoot. Very powerful but somewhat inaccurate.</li>
  <li>Grenade: Hold down the mouse button to take out the pin, release the button to throw it. Crouch to change your mind and put
the pin back in. You can knock people out if you hit them in the head, or  of course you can just blow them to pieces.</li>
</ul>

## Building
Only tested on Linux.

### Requirements

<ul>
  <li>CMake (3.17+)</li>
  <li>SDL2</li>
  <li>SDL2_image</li>
  <li>OpenAL</li>
  <li>libvorbisfile</li>
  <li>OpenGL / GLU</li>
</ul>

### Linux

Build with CMake (out-of-source — everything is in `build/`):

```
cmake -S . -B build
cmake --build build
```

Stage a self-contained copy in the build tree and run from there:

```
cmake --build build --target run
```

That populates `build/dist/blackshades/` (binary + `Data/` + `config.txt`) and runs the game with that directory as the working directory. High scores, settings and custom levels are written there; the source tree stays clean.

To build the same layout without running it, or pack it into a tarball:

```
cmake --build build --target dist      # stage build/dist/blackshades/
cmake --build build --target tarball   # pack build/blackshades.tar.gz
```

Don't run `./build/blackshades` from the project root, it will dirty the tracked files.

## Acknowledgments
Forked from [dslm4515's fork](https://github.com/dslm4515/BlackShades) of [fjolnir's port](https://github.com/fjolnir/Blackshades).

Notes from the original author, David Rosen:
<ul>
  <li>Main menu music is included with permission from musician John Graham, Copyright 2002.</li>
  <li>Due to legal difficulties all other music is composed by me at the last minute based on some nice loops made by Carlos Camacho, hence the 'programmer music'.</li>
  <li>Also many thanks to my other friends and beta testers, and to artist David Drew for modeling the assault rifle, sniper rifle, handgun, shotgun and grenade.</li>
  <li>Known bugs:</li>
    <ul>
      <li>Occasional collision detection issues</li>
    </ul>
</ul>

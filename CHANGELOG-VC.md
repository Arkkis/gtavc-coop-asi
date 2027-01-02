# Changelog: Vice City co-op, original-exe plugin

What changed for players of the Vice City co-op plugin (the ASI for the original exe), newest first.
Changes not yet in a release wait under Unreleased.

## Unreleased

## 0.26.9

- Links with 0.20.0 to 0.26.8
- The joined player can ask to skip a cutscene: the skip key shows the host who wants to skip, and the host skips it for everyone (Enter) or keeps watching (N). Both players need this version for that

## 0.26.8

- Links with 0.20.0 to 0.26.7
- When a join is refused because the two games are not the same, the message now names the game file that differs, or says that it is the key. Both players need this version for that
- A crash report now lists the code that led to the crash when the game crashed inside Windows or another mod; until now it listed the crash handler's own
- The log no longer fills with the same line about the driving of two cars the guest's game runs
- The weapons and tools that missions unlock in Ammu-Nation and the hardware stores are now for sale again: in co-op the shops forgot every unlock. A save that already lost them gets them back when you link
- Either player can pick up the next passenger of a mission while an earlier one rides with the other player
- The guest can drive into the mall on a bike and into the mansion, and back out, as the host always could. The other player on board comes along, whoever drives
- At the doors where a bike stays outside (the Malibu, the strip club, the hotel, the bank and others) both players on the bike now go in on foot, and the bike waits at the door
- The guest sees the name of a place at a door (Vice Point, North Point Mall) in the same handwriting font as the host

## 0.26.7

- Links with 0.20.0 to 0.26.6
- The crash window no longer opens after a normal quit because of an error that Windows itself had caught while a game was starting, and a real crash later in such a session is now in the report

## 0.26.6

- Links with 0.20.0 to 0.26.5
- With a version of the game that co-op does not support nothing of co-op runs any more, not even its crash reports and update check. Only the window that says co-op is off still opens, and one line goes into the log

## 0.26.5

- Links with 0.20.0 to 0.26.4
- When one of the game's own model files is missing or in use, the game now says which file it is and closes, instead of crashing
- A model file that a mod lists but that cannot be opened no longer crashes the game: it is skipped and named in the log
- Fixed a possible crash of the joining player when a very long text from a mod or a translation was cut off in the middle of a colour or key code
- A text with a broken colour or key code no longer makes the font read past the end of the text, which could crash the game
- The game no longer asks for a crash report because of a harmless error at the start
- The log no longer holds the name you play with, and it now says that a crash dump file can hold names and addresses

## 0.26.4

- Links with 0.20.0 to 0.26.3
- Fixed a crash of the host right after a remote control mission (Demolition Man) when the remote vehicle was already gone
- Fixed a crash when the game unloads an animation while someone is still using it, such as the dancers in the strip club
- The log now names the mod that raised an error before the main menu appeared
- When co-op cannot start because of the game's version or another mod, a window now says why and what to do, and the crash window says it too

## 0.26.3

- Links with 0.20.0 to 0.26.2
- The co-op text on the screen follows the HUD size set in the newest version of ThirteenAG's widescreen fix (Fusion Fix)

## 0.26.2

- Links with 0.20.0 to 0.26.1
- With PLAYERS set to 3 or more and Open Limit Adjuster installed, the host's game no longer crashes when someone joins

## 0.26.1

- Links with 0.20.0 to 0.26.0, but both players should update
- A car door that a fleeing driver leaves open no longer starts to close on the other player's screen (both players need this version)
- People bumped by someone running past no longer stumble on the second player's screen only

## 0.26.0

- Links with 0.20.0 to 0.25.1, but both players should update
- The joining player's melee weapons now damage the host's cars and their doors, for both players (both players need this version)
- Someone who changes weapon in the middle of an attack no longer keeps the old weapon's movement on the other player's screen
- People and police no longer flinch on one player's screen from shots that did not hit them
- People no longer play a fall or a bump into a wall on one player's screen that they do not play on the other's
- People no longer stop to scratch their head or look up and down the road on one player's screen only
- A punch thrown on the move by someone with bare hands now shows on the other player's screen too
- People no longer stay in a fighting stance on one player's screen after the fight has stopped

## 0.25.1

- Links with 0.20.0 to 0.25.0
- Someone getting out of a damaged car that has no doors (a Caddy, for example) no longer crashes the guest's game
- A mod's armour cheat that fills the armour all the time no longer floods the link and the log

## 0.25.0

- Links with 0.20.0 to 0.24.0, but both players should update
- REVIVE now also works outside missions: a player killed on foot goes down instead of dying, and the other player can get them up
- REVIVE is on by default (CO-OP > GAME > REVIVE, the host's choice). If you ever switched it yourself, your choice stays
- A downed player's health now drains while they bleed out, over 30 seconds, with the seconds left on the screen
- A downed player who does not want to wait can hold the enter-car key for a second and a half to give up
- With more than two players: any player still standing can revive any downed one, and a downed player dies at once only when nobody is left standing
- Both players should update for these: with an older version on either side, reviving still works, but in a game for more than two only between the host and a guest
- A vehicle a mod makes in the guest's game (a trainer such as ZMenu) now appears in the host's game too, with the guest in its seat. Both players need this version
- Objects and people a mod spawns in the guest's game (a trainer such as ZMenu) now appear in the host's game too: objects follow when they are moved and go when they are removed, people keep their weapon and what they were told to do. Both players need this version
- The chat key is now F5 instead of T: T got in the way of typing cheats. A key you set yourself stays, and CO-OP > KEYS changes it
- Spawning an object that has no collision shape (ZMenu's `wheel_rim`) with a mod such as ZMenu no longer crashes the game: it appears, and nothing collides with it

## 0.24.0

- Links with 0.20.0 to 0.23.1, but both players should update
- More than two players (experimental): the host sets how many on the new row CO-OP > GAME > PLAYERS. It starts at 2, and with 2 nothing changes. For more, everyone needs this version, and every guest links to the host. The host's upload grows by about 35 KB/s for each guest
- With more than two players: name tags of players in the same car are smaller and side by side, and a player who wants a ride gets in as a passenger instead of taking the car from another guest
- With ZMenu installed, the CO-OP row and the texts on its menu pages are no longer blank
- When a player changes their model with another mod (ZMenu's model list, for example), the other player now sees it. Both players need this version; a model a mod adds shows only when both have it
- Changing to one of ZMenu's special models as the host no longer changes the other player too
- No more second person in the host's seat when the host drives in another ped model
- CO-OP > PLAYER > PLAYER now also offers the game's own characters: story characters, gangs, police and people of the street, 139 of them, beside DEFAULT and your own skins in `players`. The other player sees the one you pick, with no files to install. Both players need this version
- Choosing on that row is new: left and right (or the mouse wheel, or the pad) change the character at once, without Enter; hold the key to go through the list, press a letter to jump to the next name that starts with it
- The lawyer no longer moves his arms the wrong way round (his model file lists the arms in another order than the others). Kent Paul wears his body from the cutscenes: the game's own street version of him is the lawyer's body in textures that do not fit it
- The CO-OP menu is sorted into sub-menus, in the main and pause menus: PLAYER (skin, name, tag), GAME (CO-OP: ON/OFF, FRAME RATE, REVIVE, MOUSE SMOOTHING), KEYS, and NETWORK AND UPDATES (NET MTU, UPDATES, UPDATE CHANNEL, CRASH REPORTS)
- CO-OP > KEYS: Backspace on the CHAT KEY row turns the chat key off. Until now only `coopvc.ini` could
- CO-OP > KEYS: the key rows take the new key in the pause menu too (they waited for it for good there), and in the main menu they show your own keys, not the defaults
- The other player's remote car bomb (8-Ball's, the kind with a detonator) goes off at their own detonator. Theirs was never handed out, and the host's button could set off their car
- A car bomb the other player armed counts as theirs: its wanted level and kills no longer go to the host
- The other player's own crimes are now read out on their own police radio
- In missions, the other player's character also turns to and looks at the person a mission points the player at, as the host's does
- Mods with their own story script (total conversions) no longer get Vice City's side job, race, shop and interior rules forced on them: free roam and the mod's missions run linked, the host starts the side jobs, and the 100% checklist is off
- Adrenaline pills: the slow motion now starts and ends the same for both players, whoever took the pill
- Fixed: with very many pickups near the players, such as after a big gunfight, the farthest ones vanished and came back on the guest's screen
- Fixed: police and other chasing cars could take the wrong one of two roads above each other, on bridges and ramps (a fault of the original game)
- Fixed: people fleeing from a car could stay stuck in the middle of getting out (a fault of the original game)
- Fixed: crashes when the game runs out of room for people, cars or objects, when a script stops a sound that never started, and when a character tries to use a door the car does not have (faults of the original game)
- Fixed: a mission script that asked for a player's car just as they got out could crash the host's game
- Works with Open Limit Adjuster 2: the player who joined saw no cars or people, and the other player sitting in mid-air. With more than 4096 objects allowed, knocked over lamp posts were also sent again all the time
- Sound effects no longer stay silent after switching to another window from the fullscreen game during co-op: only the music came back, until the game was restarted

## 0.23.1

- Links with 0.20.0 to 0.23.0, but both players should update
- Drive-by from the back seat: the bullets now start at the back seat. They came from the front seat
- The driver can drive-by with the other player in the car: out of both sides, but only out of the left while the other player sits beside them. Until now the driver couldn't shoot at all with the other player aboard

## 0.23.0

- Links with 0.20.0 to 0.22.8, but both players should update: the chat needs 0.23.0 on both sides
- The tag over the other player now also shows their wanted level, as a row of stars above the name
- Text chat: press T, type and press Enter, and both players see the line with your name in your colour. Esc closes it without sending, Up brings back what you sent before, Page Up and the mouse wheel scroll. It fades away after 10 seconds without a new line
- CO-OP > SETTINGS has a CHAT KEY row, and `chat=` in `coopvc.ini` sets the key (left empty: no chat)

## 0.22.8

- Links with 0.20.0 to 0.22.7, but both players should update: the helicopter's light and ropes match only when both run 0.22.8
- The police helicopter's searchlight now shines on the same spot for both players
- The glare of the police helicopter's searchlight now sits on its nose: the original game draws it in the air a few metres ahead
- SWAT coming down from a police helicopter now slide down its ropes on both screens
- The host's game no longer crashes when the other player gets into a car while a CLEO script (a cheat script, for example) asks which car the player is in

## 0.22.7

- Links with 0.20.0 to 0.22.6
- Riding as a passenger in the other player's car is smoother: when the connection was uneven, the car turned in small jerks on the passenger's screen

## 0.22.6

- Links with 0.20.0 to 0.22.5
- The tag over the other player gets smaller and fades out as you get farther apart: it starts to fade at about 20 metres and is gone at 35, where before it showed up to 80
- The weapon icon in that tag is the right way up

## 0.22.5

- Links with 0.20.0 to 0.22.4
- Fixed a crash when a cutscene or mission changed a player's clothes while they sat on a bike
- Fixed a crash when the other player tuned the car radio to the MP3 station and you have no MP3 files of your own
- Fixed a crash when a mission changed the player's clothes and the outfit had not loaded, seen with modloader: it is loaded again, or the outfit worn before stays on
- Fixed a freeze when a word on the screen was wider than its line, which mods that change the text size can cause

## 0.22.4

- Links with 0.20.0 to 0.22.3
- A refused screen resolution on a display with no usable 640x480: the game now tries every other full screen resolution the display lists
- If none of them works, the game shows its message and closes instead of crashing, also with an old version of the WindowedMode mod

## 0.22.3

- Links with 0.20.0 to 0.22.2
- A screen resolution the display refuses no longer ends the game with an error or a crash: the game goes to 640x480 instead, and you can pick another one in the display settings
- Crash reports name the plugin's version and the other mods even when the game stops before the menu

## 0.22.2

- Links with 0.20.0 to 0.22.1. Both players should update
- Fixed a freeze and crash, mostly on the friend's screen: a fault of the original game could give a player or pedestrian standing exactly in line with an upright surface a height that is no number, and the camera then kept it for good
- A player whose position still goes wrong is put back where they last stood, with the camera, before it can stop the game
- Fixed: the host walking through an interior's door while the friend rode a bike anywhere on the map could be left on a black screen for good, and the friend's bike was deleted under them and they were moved to the door. In the friend's dirt bike trial that also failed the trial. The host needs the update for this
- Two players on one bike at an interior's door: the host goes in alone, and the friend keeps the bike
- A black screen in linked play that nothing ends now comes back by itself after 12 seconds, and Esc brings it back at once and opens the pause menu
- Fixed: a player who had once ridden on the back of a bike died when that bike blew up, wherever they were by then
- Fixed: taking the other player's bike while standing right beside it left them riding on by themselves on their own screen; they are now put off the bike at once
- Fixed: holding the key to take the other player's seat threw the thief straight back out if the key was still down when they sat
- Fixed: a player's fare or drop-off marker could go off the map when the other player ended a taxi job of their own
- Fixed: the mission icons on the map stayed hidden for a player with no taxi job as long as the other one drove a taxi. They stay now; a mission itself can start once the other's taxi job is over, and the game says so at the contact
- Fixed: the pause menu's map on the host showed the fare and drop-off of the friend's own taxi job
- Fixed: the host's taxi job went on when the friend took the cab from them. It ends now
- Fixed: the last seconds of one player's taxi clock ticked on the other player's game too
- Taxi texts are each player's own: one player's message no longer cuts the other's short or takes its place, and ending a job no longer clears a help text on the other screen
- Fixed: the cab of the first player on a taxi job could be cleared away like traffic once the other player had started a job
- The reward for 100 taxi customers in all is announced to both players
- With REVIVE on, a player with no taxi job of their own is no longer left lying down to wait for help while the other one drives a taxi
- Fixed: a traffic bike could ride on through the streets with nobody on it, on both screens, after the joined player ran into it and its rider fell off. It now stays where it stopped. The host needs the update for this
- Fixed: the rider of a bike in the distance could be invisible to the joined player. The joined player needs the update for this
- Phnom Penh '86: both players now shoot from the same side of the helicopter, the joined player from the door behind the host's. From the other side there was nobody to shoot: the helicopter keeps its left side to the island for the whole flight. Both players need this version
- Fixed, Supply & Demand: the joined player fell off the boat as soon as the first enemy boat came close in the shooting. They now stay on it until the mission takes the host's player off
- Fixed, Supply & Demand: Tommy and Lance shook on the joined player's screen during their talk in the boat
- Fixed: the host taking a lift to a rooftop (the Vice City News tower and the two other downtown towers) faded the friend's screen too and turned their camera. A lift is now for the player who steps in it, as the interior doors are: a friend standing beside the host stays where they are and can take the lift themselves
- Fixed: the friend could not get onto such a rooftop: still running, they were taken straight back down and up again, over and over, and the host's camera turned each time. The friend now goes up and down alone, with a fade of their own, and the host notices nothing

## 0.22.1

- Links with 0.20.0 to 0.22.0. The host needs the update
- Fixed: a taxi customer could ask for a place no car can reach. The three Leaf Links destinations are now on the roads around the golf course, and the two inside Starfish Island come up only once the story has opened the island

## 0.22.0

- Links with 0.20.0 to 0.21.1. Both players should update: the player tag and the counter labels need it on both games
- New: over the other player's head a small tag shows their name, armour, health and weapon (over the car while they sit in one). Set your name in the game: menu, CO-OP, PLAYER NAME, type it and press Enter; without one it says PLAYER 1 (host) or PLAYER 2. Each player turns it on or off for themselves: pause menu, CO-OP, PLAYER TAG. It is on by default
- What a mission does reaches the other player sooner: camera cuts, sounds, texts, fades and map markers went out up to a tenth of a second late
- The other player and the traffic are shown closer to where they really are
- The ping shown no longer includes a frame of waiting: it read about 30 ms too high at 30 fps
- The host saving the game at a save point no longer stops the friend: their controls stay free and their screen no longer fades
- A lost packet no longer holds up what happened in it: hits, pickups taken, explosions and broken windows go twice at once
- Lamp posts, bins and other street objects break, cars show their damage, and pickups and effects appear on the other screen sooner
- A pedestrian's line is no longer lost when a packet is
- A mission's counters and clocks change on the friend's screen at once
- The bars at the top and bottom of the screen during the host's own stunt jump or shop visit stay off the friend's screen
- The sounds and screen effects of a private taxi job stay with the player who drives it, for both taxis
- A mission that sets a car's health or damage protection no longer changes another car the friend has just got into
- The host going through an interior door or into a clothes shop no longer makes the friend's game stop to load, or moves their camera
- Food stands heal only the player who bought the food, and the weapons a door takes away and gives back stay with the player who used it
- The blades of a helicopter flown by a pedestrian or a mission turn on the friend's screen again: they stood still since 0.18.0
- The friend's shots at a mission's targets and objects count in the host's game again: they did nothing since 0.18.0
- Fixed a crash on the friend's screen: a modded four-door car only the host has is shown as a two-door one there, and a rear door left swinging had nothing to draw
- Fixed: FRAME RATE at 60 ran at 30 beside a 2026 version of ThirteenAG's widescreen fix, linked or not
- Fixed a rare freeze while loading: a fault of the original game that could stop it for good on the loading screen
- Taxi jobs are each player's own now: one player failing or ending theirs no longer ends the other's, and each has their own fares, money and clock
- Fixed: a taxi job's fare or drop-off marker could stay on the map for good after the job had ended
- Fixed: the friend saw only the number of a mission's counter or clock, not its label (FARES in the taxi, the pizzas left on the pizza run)
- Pizza Boy: each player has their own pizzas. Fetching more fills only the one who fetches, each sees their own count, and a player who runs out gets the way back to the shop on their own map

## 0.21.1

- Links with 0.20.0 to 0.21.0
- The second player in a story cutscene no longer jumps about the room: the places are chosen for the whole scene together, the player stays put while the scene stays near, and walks to a new place instead of appearing there. In a close-up they stay where they are and are hidden only when they would block the picture
- Nobody walks through the second player in the yacht scene of The Party: every guest on the deck is kept clear of, for the whole scene
- The joining player sees the two women on the deck in The Party move as they should: they stood without their animation
- The second player is in the picture in many more cutscene shots: they were often placed outside it, or stayed hidden for the rest of a scene that had moved on
- Fixed: after a new game or a loaded save while connected, a player with a chosen skin was shown as the standard Tommy
- The second player in a cutscene looks at whoever is speaking, and turns the body only when the talk has moved well round them

## 0.21.0

- Links with 0.20.0 to 0.20.10. The host needs the update.
- HOST and HOST ONLINE on the main menu's CO-OP page now ask what to host: a new game or one of the save slots. A loaded save waits for the friend before it goes on, ENTER starts without them
- Save slots show the completion percentage behind the last mission's name, on the game's own load, save and delete pages too
- Fixed: the host's screen could stay black after walking into a mission's marker (the hotel lobby, for one) when another mission had begun during the fade
- FRAME RATE on the CO-OP page now applies from the moment the game starts, in the main menu too, not only once the players are connected. A connected friend still runs at the host's rate, and with co-op switched off the game keeps its own
- When the connection ends, a friend who joined from the main menu is no longer thrown into a new game of their own. They stay where they are and join again by themselves when the host is back. To play alone they load a save or start a new game from the pause menu, and the game then no longer rejoins by itself
- Fixed: a wrecked car could become whole again on the other screen and blow up a second time after its driver died in it
- Fixed: a car door that had fallen off could still show on the other player's screen

## 0.20.10

- Links with 0.20.0 to 0.20.9. Each player gets the fix by updating their own game.
- Fixed: the game could crash when a character whose model has more bones than the normal ones (a replaced model from another mod) was animated

## 0.20.9

- Links with 0.20.0 to 0.20.8. Both players should update: each game knocks down and runs over the pedestrians it controls itself.
- Fixed: a fire truck's water jet went through pedestrians, most of all along a straight street: everyone the water reaches is now knocked down, on both screens
- PCJ Playground has its full 2 minutes in co-op again: both players start at the same place, so a second rider saves little time
- Fixed: pressing Alt or F10 could stop the game until the next key or click, and the other player lost the connection
- Fixed: someone walking up to drag the friend out of a moving car walked through it unharmed: they can now be run over

## 0.20.8

- Links with 0.20.0 to 0.20.7. Both players should update: the gun shop fix works in the host's game, and the legs turn only when both have this version.
- Fixed: the friend could buy a weapon only once in a gun shop, and later nothing at all: the shop took their ammo for full
- Fixed: the game could crash when a save was loaded or a new game started after a long session (no room left for street objects)
- The mouse aims a fire truck's water cannon, for the driver while spraying and for a passenger at any time, and the camera turns with it
- Fixed: a player walking diagonally seemed to slide on the other player's screen: the legs now turn to the walking direction there too

## 0.20.7

- Links with 0.20.0 to 0.20.6. Both players should update: the freeze fix works in the host's game, the Vigilante fix in the friend's.
- Fixed: the host's game could freeze when a pedestrian ended up in the exact middle of a computer-driven car
- Fixed: a Vigilante target's car that the friend had rammed and blown up far from the host left the criminals in it alive

## 0.20.6

- Links with 0.20.0 to 0.20.5. Both players should update: the crash and radar fixes work in the host's game, the gun fix in the gunner's.
- Fixed: in Demolition Man, dropping the first bomb took the targets off the radar while the other player was still carrying one
- Fixed: the host's game crashed in Vigilante when one player got out of the police car while the other sat in one
- Fixed: a passenger could not fire a fire truck's water cannon or a Rhino's gun

## 0.20.5

- Links with 0.20.0 to 0.20.4. Both players should update: the stunt jump fix works in the host's game, the camera fix in the passenger's.
- Stunt jumps: when one of two players on the same bike falls off during the jump, the camera no longer stays stuck at the jump.
- Car passengers: the camera only turns out of the window while you aim with the right mouse button. Before, holding an SMG was enough.

## 0.20.4

- Links with 0.20.0 to 0.20.3, but both players should update.
- Rampages: the friend's kills count when they shoot out of the car as your passenger. Many of them were lost before.
- Cutscenes: a character of a scene can no longer be thrown out on the friend's screen while the scene still plays there.
- Cutscenes: Tommy wears the same clothes on both screens, those of the player he stands for. The friend's screen showed the friend's own.

## 0.20.3

- Links with 0.20.0 to 0.20.2. Update if your game said that co-op unlocks after the first mission.
- Hosting and joining work from the start of the game: passing a mission first is no longer needed.

## 0.20.2

- Links with 0.20.0 and 0.20.1, but both players should update.
- RC races: the friend's RC car no longer stops answering in the middle of the race when the two RC cars drive side by side.
- Rampages: when the friend picks up the skull while the host sits in a car or on a bike, the host gets unlimited ammo too, instead of a single clip (one molotov).
- Gang members on the street that are after the player go for the friend too: in a rampage they ignored the friend until shot at.

## 0.20.1

- Links with 0.20.0, but both players should update.
- The game no longer crashes right after joining when the two games' mods differ by a long list: the warning about it was longer than the game can show.

## 0.20.0

- Links with 0.19.0 and 0.19.1, but both players should update: a cutscene shows the second player, and the same player in the lead, only when both run 0.20.0.
- Story cutscenes show both players: the one in Tommy's clothes plays the scene's part; the other is placed shot by shot from the scene's own camera and actor paths, worked out when the scene starts: standing on the real floor where the camera sees them for most of the shot, clear of walls, props and the actors and never between the camera and the people talking, walking beside or behind the lead only when the lead walks off, standing near the lead when it sits, and left out only of close-ups, rides and shots with no floor, so they no longer drift, stand outside the set or turn like a robot. Standing, they look about as people do: mostly at the others in the scene, now and then aside.
- In cutscenes set inside a building away from the host's player (The Party's lawyer office), the friend no longer sees parts of the room plain white.
- When the driver gets out and leaves their door swinging, a player riding as passenger no longer reaches across to pull the driver's door shut over and over: only the driver closes it.
- A friend knocked off a bike just as a mission's scene begins (the outfit change before it) no longer stays stuck getting up with no control afterwards.

## 0.19.1

- Links with 0.19.0: the host and the friend do not need to update at the same time.
- With the completionist mod loaded, its checklist page in the pause menu shows again: co-op's CO-OP > SETTINGS page moved to a menu slot no other mod uses.
- When the driver turns the radio off, or tunes to an internet station from the music track mod, the passenger's game now turns its own station off too, instead of playing the old station on (under the driver's internet station).

## 0.19.0

- **Both players must update: 0.19.0 cannot link with 0.18.0 or older.** The host and the joining friend need the same version.
- A revived player now gets up once, instead of getting up, falling again and getting up a second time.
- While a friend is linked, each Pizza Boy restaurant has the game's own scooter with a second one beside it, so both players can ride: the second no longer kept the game's own from appearing, which left only one.
- When the other player gets into a car, you no longer see them sitting beside it for a moment before they appear in the seat.
- When the guest gets into or carjacks a car, its door no longer snaps shut on the guest's screen as soon as it opens: it stays open until they close it from the seat.
- A car the other player carjacks now stops while they open its door, instead of driving on with them hanging at the door while the door swung shut.
- A cop arresting a player who sits in a stopped car now walks to the car's door and pulls them out there, instead of walking through the car.
- A car door no longer flaps open and shut while someone gets in or out of a car the other player drives or a cop pulls them out of it.
- The other player no longer stays drawn on a vehicle the host pulled them off of (seen after they died and respawned): they follow their real position again within a moment.
- On a connection that loses packets (more than about 3 %), the other player is drawn a little further back in time (one packet more) so they move smoothly instead of jumping; once the connection has been clean for 5 seconds the delay goes back to normal.
- Hosting online now also opens the port on routers that have UPnP off but PCP or NAT-PMP on (many Apple, OpenWrt and pfSense routers): the co-op status then reads "ONLINE (PCP)" or "ONLINE (NAT-PMP)" with the address your friend joins. The mapping is renewed while you host and removed when you stop.
- When the other player disconnects, quits the game or loads a save, the link ends at once ("CO-OP PLAYER LEFT."), not after 5 seconds of silence.
- On a laggy connection, hits, pickups and other events are no longer sent again before their receipt could have come back: less upload wasted.
- The host's upload for the other cars and people is about a quarter smaller: what rarely changes (model, colours, who sits where, health) now goes only when it changes and twice a second, their movement as before; the host sends about 15 % less in all, and a slow connection has to cut less. Both players need this build.
- On a slow or congested connection the host now sends the other cars and people less often, the ones near you and in cutscenes first, instead of letting its upload queue up and the whole game fall behind; it goes back to the full rate once the connection clears. The log's round-trip line now also shows lost and out-of-order packets and jitter both ways.
- New: free aim from a car's passenger seat, as from the back of a bike. With an SMG, hold the right mouse button: the mouse turns the camera, a steady crosshair shows where the shots go, and you lean out of your own window (left in the rear left seat, right in the others). The aim stays on your window's side; fire alone still does the usual look-left or look-right drive-by. The other player sees you lean out and shoot. Not in a Rhino or fire truck (their gun stays).
- Shooting from the back of a bike: the crosshair stays still on screen (it shook with the bike's bounce), and shots go where it points.
- New: REVIVE (CO-OP > SETTINGS > REVIVE, the host's choice, off by default; `[coop] revive=on` in the ini). During a mission or side job, a player killed on foot goes down instead: they lie knocked out with 30 seconds to bleed out, and cops and peds leave them alone. The other player kneels beside them and holds Sprint for 3 seconds of CPR (both screens show it); the downed player gets up with a quarter of their health. The mission still fails as before when the timer runs out, both players are down, the downed player drowns or is blown up, the link drops, or a player dies in a vehicle. Both players need this build.
- A mission failed while the guest was dead or arrested during its opening cutscene no longer fails the next attempt at the same mission the moment it starts.
- REPORT BUG: your friend's game is asked for its log only once you press Send (Don't send no longer tells your friend you reported a bug), also when the upload fails and the report is saved to a file, and never a different friend who linked while the report window was open.
- The "Both players must be together" check for a mission's marker now looks at every marker the trigger checks for the player, not only the first one (and no other coordinates in the script), so a marker that checks something else first is no longer skipped or refused wrongly.
- On the host, a place name or mission title on screen no longer vanishes when the guest's own big text is shown on the guest's screen.
- The guest's radar blips no longer flicker double or missing for a moment when the host's blips change, and mission arrows no longer restart their bobbing then.
- With `[net] mtu 576` in the ini, garage doors and the host's game state (story progress, saves, phones) no longer go missing for the guest: those packets were too big for it and are now sent in smaller pieces.
- Cone Crazy started by the guest: the parked cars on the car park roof are cleared at the start, as in single player.
- A story mission can now only be started with both players together (within 30 m, in the same place): otherwise both screens say "Both players must be together to start a story mission." Everything else starts with the players apart: side jobs, odd jobs, the stadium's evening events, races, RC toys, property purchases, save points and phone calls.
- Quitting the game while hosting (after the guest had joined) no longer crashes on the way out.
- REPORT BUG (CO-OP page) no longer asks you to type in the game: it opens the crash reporter's window on your desktop, showing exactly what will be sent and a box for what went wrong, with Send and Don't send. The game keeps running behind it and comes back to the front when you close the window. It now works the same from the main menu (which used to send without a note).
- Riding on the back of the guest's bike, the host now falls off with the guest when the bike crashes (the host stayed on a riderless bike).
- Dropping out while on the shooting range's stand gives the guest its own weapon back (a later range no longer brings back an old copy).
- The other player's helicopter keeps its rotor turning on the host's screen too.
- While co-op runs with the game window in the background, the game no longer pulls the mouse cursor into its window (the menu's centring waits).
- A friend's bug report is joined by your REPORT BUG only within 5 minutes and while still linked; later, a REPORT BUG is a report of its own.
- A guest far from the host is no longer reloaded at the host's mission scene just because the guest's own shop or garage camera is on.
- The joined player's other stuck-state fixes keep running while a host cutscene waits for its data.
- If the guest drops while the host is in its own Pay 'n' Spray, the host keeps its garage controls until the respray ends.
- UPnP: a lease renewal that overlaps stopping the hosting no longer leaves the router port open.
- With a small net MTU (`[net] mtu`) the game events (hits, pickups, texts) are no longer starved: a packet too small for everything now alternates and still carries them.
- When the guest is wasted or busted while the host's mission cutscene plays, the mission now fails once the cutscene ends, even if the guest has respawned by then (it used to carry on as if nothing happened).
- The guest's own grenade, molotov or rocket that goes off right where a host explosion just happened now shows on the host too.
- A guest whose network address changes mid-game is only taken back from the new address if the packet really comes from that guest's game, not just any game with the same version.
- The pause menu's CO-OP page has a SETTINGS page now: the plugin's `coopvc.ini` settings in the game. Key bindings (host, join, online, paste — pick a row and press the key), mouse smoothing (off/8/16/24/33 ms), net MTU, update check and channel, and crash reports. Key bindings and mouse smoothing apply at once, the net MTU at the next host or join, the rest at the next game start. A key already used by another co-op action is refused, and moving to another row cancels a key change.
- Mouse smoothing: a mouse whose reports fall unevenly between frames no longer moves the camera in uneven steps. Set `smoothing` under `[mouse]` in `coopvc.ini` to the milliseconds of movement averaged (16 default, about a frame at 60 fps; 0 = off). Turning it off and on again in the menu no longer makes the cursor or camera jump. The smoothed movement now reaches the camera in fractions of a count, so slow movement (most of all up and down) no longer steps and skips.
- A passenger (host or guest) no longer keeps a car door banging open and shut: a seated player's door is only shared while getting in or out, so the two games stop fighting over a door that is not that player's own.
- When the host is wasted or busted near the guest, the people and cars around the guest no longer vanish as the host is taken to the hospital or police station.
- Stars a place gives (walking behind the police station desk, robbing a shop) now go only to the player who did it; a story mission's stars still reach both players.
- A place's name shown at a door (VCPD HQ) no longer stays on screen for good when the player goes back out within a few seconds.
- The guest no longer gets two stars just for walking into the police station and back out: only going past the lobby out of uniform gives them, as in single player.
- Fixed a host freeze and crash when the guest drove fast (seen on the Pizza Boy mission): the guest's vehicle on the host could shift up past its top gear.
- Paramedic and Pizza Boy start with two patients or customers on level 1 when a friend is linked, so both players have one from the start; level 2 onward is as before, and the job still has 12 (paramedic) or 10 (pizza) levels.
- When the guest takes over a car that was driving somewhere for the host (to a set point, along a route), it now just cruises on through traffic instead of driving off towards a stale destination; cars that were cruising, ramming or blocking a player keep doing so.
- Hardening: car damage, bike tyres, car variations, driving styles, ped tasks and investigate events coming from the other player are now kept inside the game's own limits, so a corrupt value can no longer reach the engine.

## 0.18.0

- **Both players must update: 0.18.0 cannot link with 0.17.0 or older.** The host and the joining friend need the same version.
- Fixed a host crash during rampages and street fights when a fleeing pedestrian returned to host control.
- Fixed a guest crash after losing connection or disconnecting from a menu-joined game when mirrored host garages remained over the garage limit.
- Walking through an interior door (such as Ocean View Hotel) now shows the interior or street name only to the player entering or leaving that interior, instead of both screens.
- Crash reporting now catches user-callback (`0xC000041D`), heap corruption, stack buffer overrun, wild-jump, and `abort()` crashes reliably, flushes the crash lines immediately, waits cleanly even when the game exits quickly, and no longer mislabels the next session with an earlier session's crash line.
- Extra sunny, hurricane, and interior weather now sync to the joined player instead of resetting to sunny.
- Repairing a car at Pay 'n' Spray now restores its missing doors, panels, and bumpers on the other player's screen too.
- Flying a helicopter or Skimmer past the edge of the map now nudges it back inside instead of pinning it flat in place.
- Dropping the link as the guest now cleanly clears any active host rampage, looping mission audio, cellphone stance, garage control lock, extra HUD counters, and timer freeze; restarting a game while linked no longer carries over the previous session's player state.
- Pressing F9–F11 while in the pause or main menu no longer triggers co-op hosting or joining while rebinding keys, and typing the `IWANTBIGTITS` outfit cheat now stays local to the player who typed it.
- Installing the game in a folder with non-ASCII characters now reads the original exe cleanly when chaining hooks with other mods, and the built-in updater only downloads over HTTPS.
- The joined player now keeps unlimited ammo on all rampages, including drive-by Uzi rampages and rampages started while sitting in a vehicle.
- At the Leaf Links golf club entrance, each player now sees only their own security camera view instead of taking over the other player's screen.
- Your partner's cars, bikes, boats and helicopters now keep their engine running, throttle pedals and gear shifting updated for audio when riding as a passenger or nearby.
- Riding pillion on a bike with a gun in hand no longer keeps the camera stuck behind the bike during a cutscene or scripted scene, and starting a mission that swaps outfits no longer crashes the host while your partner sits on a bike.
- A passenger in a car's right seat (front or back) now leans out to shoot the way the driver does on the left, mirrored, with the gun in hand by the window. For the other player's passenger too; bikes and boats are unchanged.
- Linked play now runs at 30 fps by default, the frame rate the game was made for. FRAME RATE on the CO-OP page of the menu switches between 30 and 60; the host's choice is the one both players run at, so the joined player's row shows the host's rate while linked. The choice is kept in the plugin's .ini ([coop] fps=30 or 60).
- A friend who joins after another left in the middle of a shop or save-point visit is no longer stuck frozen until the host loads a save.
- After a long stutter or a run of lost packets during a busy cutscene or scripted scene, the joined player now picks the scene up again from what is left instead of silently missing its steps (the camera, controls or a weapon given).
- A boat the joined player drives (Predator, Speeder, Skimmer and the rest) now blows up on the host's screen too when it blows up for them, as does a bike or boat they control without riding it.
- When both players spend the same money at the same moment, both purchases are paid: what the wallet could not cover is taken from the next money either of you gets, instead of one purchase being free.
- Co-op now works beside Rainbomizer's weapon randomizer: the other player's avatar, the host's copies of people and the guest's mission weapons hold the gun they should. Beside it, the avatar kept its fists or its old gun whatever the other player held, the host's people on the guest's side kept theirs, and a player's own weapon switch could land on another slot.
- The host's game no longer crashes when the joined player's outfit changes while they ride a bike, as Rainbomizer's player randomizer does at a fade: the host's copy of them now keeps its outfit until it is on foot.
- Beside Rainbomizer, the rest works in co-op with these differences, each player's own: parked cars, traffic and people far from the host, pickups far from the host, HUD, marker and light colours, cutscene and mission voice lines, and the credits. The missions, their cars and people and the cars' colours are the host's on both screens.
- A joined player busted inside an interior (the Malibu, the hotel, the strip club, the mansion) now comes back at the police station with the street drawn round them and the doors working, instead of standing in an empty void.
- When the host's mission loads its scene somewhere else, a joined player far away no longer sees everything round them vanish and stream back in; it loads for them only when they are with the host or watch the host's cutscene.
- While the host drives an RC car, the ground under a joined player far away now stays loaded: cars and people round them no longer fall through the map or freeze.
- A car the joined player rides in as a passenger now burns out and blows up when it catches fire, instead of burning on and then exploding beside both players the moment they get out.
- A joined player who starts the shooting range, a payphone hit, an RC job or the ice-cream van job is no longer frozen for the whole job and after it.
- On mounted-gun rides (Bar Brawl, Phnom Penh '86, Trojan Voodoo) the joined player can now aim their gun: the view no longer flips back and forth every frame.
- Your fire button no longer fires the other player's Hunter or Sea Sparrow, and a passenger's horn key no longer sounds the driver's car or switches its siren on the passenger's screen.
- A second skin folder in players/ no longer crashes the game at startup: skin models that do not fit are left out (the log names them) and the player wears the game's own model for those.
- The joined player's sprint or accelerate key no longer counts as the host's buy or skip key: the host's Ammu-Nation visit no longer buys on its own every moment while the friend runs or drives, and mission intros are no longer skipped by it. It still skips a scene both players watch.
- Pay 'n' Spray now repairs the guest's bike too, not only cars.
- Missions that tell you to lose the cops first (Bank Job, Phil's, Sergio's and others) now check the guest's stars too, not only the host's.
- A mission started while the guest is still wasted or busted no longer breaks the game's script engine; it fails cleanly a moment later.
- If the guest dies or gets busted while the host's screen is faded out (a mission's start), the screens now fade back in instead of staying black.
- With a co-op skin on, missions that check your outfit now see it: Cop Land carries on after the cop uniform, and the Four Iron golf club no longer turns hostile in the golf outfit.
- The guest's flamethrower now hurts what it sets alight on the host's side and counts as the guest's kills and crimes.
- The guest can't start a mission while the host is in the pause or save menu, so a save can no longer catch a mission half-started.
- If the guest is killed or busted during a mission cutscene, the mission now fails after the cutscene instead of locking both players in it.
- After playing as the guest, your own game refuses to save until you load a save or start a new game, so the host's progress can't end up in your save.
- Fixed a host crash from a bad object number sent by the guest's game.
- Fixed the other player's voice line reading outside the sound table on a bad value.
- Script armour top-ups no longer cut the guest's armour to 100 when they have the 150 armour reward.
- Missions the guest starts now open with the same fade and widescreen on both screens, and no second mission can start during that fade.
- Riding as a passenger, you're no longer thrown out of the host's car when a mission teleports it or it lags at high speed.
- On a helicopter's door gun the guest now faces out of their own door instead of into the cabin.
- Fixed getting stuck in an instant replay when a co-op link came up while it was playing.
- Closing the REPORT BUG note box no longer frees a player the mission (or the co-op hold) had frozen.
- Fixed mission phone dialogue following the wrong player after the one answering the phone died, got busted or the link dropped mid-call.
- If the link drops while the host's screen is faded out, the guest's screen now fades back in.
- While one player is on a payphone call, the other can no longer start a contact mission.
- Riding pillion on the other player's bike no longer steers it on your own screen.
- Turning the radio off in your car now carries over to the other player riding with you.
- A guest who joins or reconnects mid-mission now gets that mission's text, instead of blank labels.
- The hang watch no longer risks freezing the game for good when a load takes over 20 seconds.
- An unreadable guest profile is now kept aside as a .bad file instead of being overwritten.
- A full entity pool no longer crashes object, car and bike creation where the code already checked for it.
- Co-op race prompts (both players at the marker, 5th place) now show text instead of blanks.
- The guest's star cap now follows the host's (no more 4 stars shown while chased at 5-6), set once, and the guest's own cap comes back at link loss.
- The guest's typed wanted cheats now raise or clear the guest's own stars instead of the host's.
- A guest who joins late now gets the host's lasting odd-job rewards (infinite sprint).
- The log is capped: past 256 MB its first part is set aside as coop-asi.cut.log and a fresh log goes on, so a long session no longer fills the disk.
- Hosting online for more than 2 hours: the router's port mapping is now renewed every hour, so a dropped guest can still get back in.
- When your friend uses REPORT BUG, your log is no longer sent without asking: you're told, and your own REPORT BUG joins their report. Friend's typed hostname is now scrubbed from reports.
- Quitting from the taskbar after the game sat in the background no longer shows the "game froze" report.
- The host's save no longer keeps the co-op friend blip, so a loaded save shows no stray blip or second arrow.
- A guest who joined from the main menu's co-op new game now gets its own story back after the link drops (missions and saving work alone).
- Positions from the other game are now kept inside the map, so a bad or far-off position can no longer crash the world's sector placement.
- The guest's detonator no longer sets off the host's own bomb-shop car bomb outside missions.
- The guest's own grenade, molotov or rocket now damages the car the guest is driving.
- Robbing the bank vault outside a mission now gives 4 stars only to the player standing in the vault.
- A player whose fire went out (water, time) is no longer set alight again by the flames still burning on their figure on the other screen.
- A link lost while the host's cutscene had the guest's player changed into its cutscene outfit no longer leaves the guest invisible and out of the world.
- A barrel or petrol pump the host blows up no longer explodes a second time, credited to the guest.
- With a mod that fills the game's ped model list, the other player's figure now wears the player model instead of corrupting memory.
- The shooting range no longer swaps the guest's own pistol for the host's: the guest gets its own pistol and ammo back after the range.
- When a mission ends (passed or failed), the guest's drunk blur and steering, camera overlays, HUD flash and muted player voice now switch off too; script-ended drunkenness also clears the blur.
- When the host's game blows up the car the guest is driving (a bomb, a blast, a mission script), the guest's own car now blows up too instead of the guest dying in a whole car.
- Saving while wearing a co-op skin now saves the player's outfit, so the save loads fine without that skin installed and keeps the outfit.
- After a lag spike, the other player's car no longer creeps ahead and snaps back or rams things: its speed fades out while no new position arrives.
- A mission that moves, turns or sets the status of the car the guest drives now moves the guest's car too, and mission checks for 'player on any bike' (Poker Game, The Party) now count the guest.
- When the guest's network address changes mid-session (a router rebinding its port), the host now keeps the link and talks to the new address instead of dropping the guest.

## 0.17.0

- **Both players must update: 0.17.0 cannot link with 0.16.0 or older.** The host and the joining friend need the same version.
- Player skins are part of co-op: put a skin in the game folder as players/<name>/ (its .dff and .txd) and pick it with the PLAYER row in the CO-OP menu (kept for the next start). Your player wears it, solo too, and the other player sees it when they have the same folder; without it they see the game's own player model. Skins are never sent between players. A skin can have its own outfits: players/<name>/<outfit>.dff and .txd (such as player2) are worn when the story changes the player's clothes. A skin's voice.sdt and voice.raw, when it has them, are its voice for the player's lines.
- A new co-op panel in the bottom right replaces the long line of text in the bottom left, which sat over the radar: a coloured tag says what co-op is doing (CO-OP, HOSTING, JOIN, JOINING, LINKED), the code or address is shown large, and only the keys that work right now are listed. The ready panel shows for 15 seconds once the game is on screen, and LINKED shows for 5 seconds.
- Co-op can be switched off: CO-OP: ON/OFF on the CO-OP page of the menu. Off, no co-op panel is shown and the co-op keys do nothing, so they are free for other mods; the choice is kept in the plugin's .ini ([ui] coop=off). Picking HOST or JOIN in the menu switches co-op on again.
- A hidden invite code or address now shows as XXXX-XXXX until F7, in place of stars.

## 0.16.0

- **Both players must update: 0.16.0 cannot link with 0.15.0 or older.** The host and the joining friend need the same version.
- A game that starts and ends normally no longer sends a crash report: a fault Windows' own movie player raises and handles itself while the intro plays was logged as a crash.
- Join by invite code: a host that hosts online gets a short code like K7QM-4XPA on its HUD (the crash server keeps it while the host hosts; when that server cannot be reached, the HUD shows the long code like 3JR0E-43PK9-NBSQQ-G28T5 instead, which works without it), shown as stars until F7; Ctrl+C copies it, and the friend pastes it into the F10 box with Ctrl+V (a whole chat line holding it pastes as the code alone) or types it (an address still works there too). The code finds the host through the router when it can, and on the same network it finds the host directly (the HUD also shows the LAN address). The code is never written to a log. A router that changes ports for each destination is named on screen, since a friend may not get in by code then.
- REPORT BUG on the CO-OP page: either player can send a bug report with a short note, and both games send their logs (names, paths and addresses taken out) to the crash server under one id. SEND LOGS is gone, and this version links only with the same version.
- Smaller network packets: no packet is larger than 1200 bytes, so co-op works over VPNs, mobile links and routers that drop large packets.

## 0.15.0

The first release.

### Known issues

- Not yet checked in co-op: bus fares, map changes and gates opening, the adrenaline slow motion, screen tint, blur and game speed changes, the restart points a mission sets, and the song position of the radio.

### Changes

- A store holdup now gives its wanted stars only to the player who held up the clerk, and to both players when both hold up the same store: the stars of one player's holdup went to both, wherever the other player was.
- The security desks at the golf club and the airport now take only the weapons of the player who walks through and lay them out for that player alone: the joined player's weapons were taken but never shown, so they were lost, and each player now sees only their own weapons there.
- Each player now keeps the interior they stand in when the other walks in or out: with both in the Ocean View hotel after loading a save, the host walking out unloaded the hotel round the joined player too.
- The joined player now sees the people a mission's scripted scene shows far from the players, such as the target and his bodyguards golfing in Four Iron: only the scenes from cutscene files brought them before.
- The host now sees the weapon in the joined player's hand after the joined player gets out of a car: grenades, molotovs and every other weapon stayed out of sight until the joined player switched weapons.
- The mission's name now shows on the joined player's screen when a mission starts, at the same moment as on the host's, also when the joined player walked into the marker: it was mostly missed, as the game shows it only for an instant before the opening cutscene.
- The joined player now hears every line of a phone call and of a mission's spoken lines: a line that was still loading on their side when the host's game started it stayed silent, so about half of a call they answered went unheard while its subtitles still showed.
- A parked police car with nobody in it no longer drives after the joined player when they get a wanted level (stealing a police car from the station yard set the empty car beside it chasing them): only police cars with an officer at the wheel give chase.
- The joining player can now stop a join that is still connecting with F8: they play on alone (from the main menu's co-op join, their own story starts), and F10 joins again later. Addresses on the co-op waiting screens, the joining player's and the host's own, are hidden by default; F7 shows or hides them.
- When a newer version of co-op is out, the game asks at start whether to install it, shows what changed, and on Install downloads it from GitHub, checks it against the release's checksum and starts again with it. Not now asks again next time; Skip this version stops asking about that one. Without a network the game starts as before. Turn it off with `check=off` under `[update]` in coopvc.ini.
- The joined player who presses to get out of a car that cannot let them out yet (a blocked door, a car still rocking) stays in it on the host's screen too: the host had them out at once, and the two games disagreed until the car settled.
- When the game crashes or freezes, a window now shows the crash report and asks whether to send it to the developer. It shows every word that would be sent: your name, your computer's name, folders and network addresses are taken out first, and nothing is sent unless you press Send. It catches every way the game can end badly, not only crashes in the co-op code. Turn it off with `report=off` under `[crash]` in coopvc.ini.
- The host's game no longer crashes when a mission clears an area holding a car that blew up with people inside: those people were removed twice. It showed after 7 to 12 minutes of play with the joined player far from the host.
- Cars and pedestrians near either player no longer vanish when that player turns away: a sharp turn by the joined player made the traffic and people around them disappear. Only those far from both players are cleared, and the streets stay as busy as in the single-player game.
- Walking into a mission marker now walks only the player who stepped in: when the joined player started a mission, the host's character took the short walk instead.
- The joined player no longer starts with 200 health after the host loads a save: they get the same health the host's character gets.
- The joined player now keeps the black bars and the hidden HUD and radar through a mission's scripted scenes as long as the host has them: a mission's cutscene ending on their side, or the bars switched off and on in quick succession, left them in the scene with the full HUD on screen. The bars go as soon as the host's do, so they no longer stay on after a scene the host has left.
- Hosting from the pause menu (or the host key) while a story runs now waits for the friend: the world pauses on a waiting screen until they have joined, and ENTER starts without them. Hosting a co-op new game from the main menu already waited this way.
- After the host loads a save made inside an interior (the Ocean View hotel room), the joined player now arrives inside it too: they were left outside the interior beside the host, saw no room and could not move.
- The joined player's game no longer crashes now and then in a mission cutscene (seen in The Party's party scene) when a cutscene character's animation is missing on its side.
- Cars, pedestrians and parked cars no longer appear right in front of one player because the other is near: with the joined player driving some way behind the host, traffic was made on the road just ahead of the host. Nothing is made where either player would see it appear up close.
- Riding as a passenger while the other player drives is smoother: the car no longer twitches with every late or uneven packet (the shake per frame fell to about a quarter, less on a slow connection). The other player's car seen from the street moves more evenly too.
- The host uploads less in traffic: the list of traffic cars is about 30 % smaller (the host's whole upload about a fifth), and on a narrow uplink the other player's view lags less.
- A stutter of either game no longer makes the car you ride in, or the other player's car you watch, jump forward: it catches up over a few frames.
- A boat the joined player wrecks far from the host (with an RC plane's bombs, say) burns and blows up as it should: an empty boat over 150 m from the host was held still and a damaged one only burned near the host's camera, so the boats of Bombs Away! never sank and the mission could not be passed.

- The joined player's game no longer crashes when an RC mission hands out the next RC toy on the spot of the last one (the planes of Bombs Away!): the old toy is left for the game to clear away.
- Lamp posts, bins and hydrants knocked over on the host fall on the joined player's screen too (none was sent at all), and one the joined player's own car hits topples in front of it instead of being thrown into the car.
- A police helicopter's searchlight shines on the joined player's screen, on the player nearer to the helicopter.
- A story mission that moves the host while it sits in a car no longer takes the car along: the host leaves it behind (and the joined player's car stays where it is).
- The replay key does nothing while linked (it played a recording over the other player's world), and nothing is recorded for it.
- A mine the joined player drives onto goes off once, where the host's game puts it (it could go off twice, once on each side).
- A fireman on his way to a fire stays the host's: the joined player could be handed him and he left the fire.
- A mission that puts the host into a car while the exit key is still held (the key that also skips the cutscene) keeps the host in the car until the key is let go: the host got straight back out.
- The host walking out of an interior while the joined player stays inside comes out on the street: the host was pulled back into the interior and walked the pavement inside it, still seeing the joined player there.
- The joined player cannot save or load a game while linked, whatever asks for it (also another mod, such as an autosave): the game says so instead. Its own co-op progress is still kept when the host saves.
- The vice squad comes for a joined player with enough stars while the host has none: its cars no longer wait, often for minutes, until the squad's officers happen to load.
- A follower of the joined player keeps fighting the joined player's attacker when one of the joined player's punches lands on the follower by mistake (it stood by for the rest of the fight).
- The joined player alone in the bank meets the bank's people (it stayed empty), and an interior no longer fills with more people in co-op than in the single-player game.
- In co-op the streets have as many pedestrians as in the single-player game: co-op no longer raises the number on its own while two players are linked.
- With mods that use up every character model slot, the other player's character wears your own character's look instead of overwriting one of the game's models.
- The game no longer saves by itself after each mission in co-op (an extra the original game does not have; it may come back as a separate plugin). Save at a safehouse as usual.
- Fixed rare crashes and wrong removals on the joined side: riding as a passenger in a car the host drives could overrun a log line, a garbled network packet could point at a vehicle or person that does not exist, and when the host's fires, smoke or mission objects went away the game could delete another one that had taken their place in memory.
- Pulling someone out of a back seat past the fourth (a bus or a coach) pulls out the person in that seat, not someone else.
- The co-op log is one file for the whole session, coop-asi.log in the game folder (it moved to logs\last.log once the game had started), and it no longer writes every line to disk the moment it is printed, which could stall the game. The logs of the two sessions before are kept beside it as coop-asi.prev.log and coop-asi.prev2.log, and SEND LOGS TO HOST sends all three.
- The joined player sees the pictures a mission script loads on the host (the picture file's name was lost on the way).
- After a new game or a loaded save without restarting the game, the joined player gets the weapons and armour of their co-op profile again when joining.
- Moving objects (gates, doors, lifts) move on the joined player's screen right after joining another host; they could stand still for a long time.
- Hosting when another program already uses the co-op port says so on screen (press the host key to try again); an automatic re-host after the other player left was lost without a word.
- A stray short network packet no longer shows a false CO-OP VERSION MISMATCH message.
- SEND LOGS TO HOST finishes with a log over 64 MB: its last 64 MB are sent (the host refused it and the sending never ended).
- The other player no longer stands beside the player in the host's cutscenes (an extra the original game has no counterpart for); both players still see the same cutscene. Both players need this version: the network packet lost its skin field.
- The joined player's copy of the host's mission sounds no longer uses up the game's sound slots; the radio sync on the joined side now works on the game's music player (it wrote to the wrong place in memory).
- A warning on both screens when the two players run different mods or mod settings, naming them (a mod on one side only can stop the joined player from entering cars).
- No more host crash when the game runs out of room for street objects (seen at a cutscene with the joined player elsewhere).

- The host's flamethrower burns the joined player: it caught fire but lost no health.

- The joined player can no longer skip the host's cutscenes; the host's skip still ends them for both.
- Both players stay visible to each other after a mission hides the player for a cutscene (the Ocean View hotel).
- Each player's model is the one it really wears, also when another mod (Rainbomizer) picks it: the other player sees that model.
- A CO-OP page in the main menu and the pause menu: HOST, HOST ONLINE, JOIN and DISCONNECT (F9 and F10 still work).
- The other player shows on the radar as an arrow pointing the way they face, not a dot.
- The joined player's pause menu refuses New Game and Load Game while linked: disconnect from the host first.
- The host starting a new game or loading a save while linked no longer crashes: the link is made again.
- On-screen texts, help boxes and big messages show on the screen of the player they belong to.
- A prostitute comes to the joined player's car, pedestrians react to its horn, its flamethrower sets fires, the vice squad comes for it, and a script-flown helicopter's blades turn on its screen.
- Clothes shops show their help to the joined player, a safehouse save by the joined player holds its controls, and a mission it starts fades both screens.
- An interior around a lone joined player holds at most 40 people (the mansion overfilled).
- The race clock and counters show for the partner, its own race checkpoints and taxi fare stay on its radar, and mission blips are removed when the mission removes them.
- The joined player standing on a save spot or a mission contact is recognised as such even when another script checked an area meanwhile.
- The joined player can hold up a store: aiming at the clerk with the mouse crosshair counts, as in singleplayer.
- The game now checks the road from a new street car to the player rather than the other way round: on one-way streets it had kept mostly cars driving away, and dropped them.
- The mall and the mansion fill with up to 40 people around a joined player alone inside (the mall held about 16).
- A joined player in a car that blows up now dies with it (it drove on in the wreck).
- A police helicopter the joined player shoots down with bullets is its kill and its crime.
- Shakedown, Autocide and Demolition Man brief the halved time while linked, as their clocks run.
- Fixed a crash of the joined game when some mission cutscenes start.
- Fixed a crash with a crowd around the joined player (the game ran out of room in its map lists).

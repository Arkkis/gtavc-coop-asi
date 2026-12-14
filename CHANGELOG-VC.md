# Changelog: Vice City co-op, original-exe plugin

What changed for players of the Vice City co-op plugin (the ASI for the original exe), newest first.
Changes not yet in a release wait under Unreleased.

## Unreleased

- Co-op now works beside Rainbomizer's weapon randomizer: the other player's avatar, the host's copies of people and the guest's mission weapons hold the gun they should. Beside it, the avatar kept its fists or its old gun whatever the other player held, the host's people on the guest's side kept theirs, and a player's own weapon switch could land on another slot.
- The host's game no longer crashes when the joined player's outfit changes while they ride a bike, as Rainbomizer's player randomizer does at a fade: the host's copy of them now keeps its outfit until it is on foot.
- Beside Rainbomizer, the rest works in co-op with these differences, each player's own: parked cars, traffic and people far from the host, pickups far from the host, HUD, marker and light colours, cutscene and mission voice lines, and the credits. The missions, their cars and people and the cars' colours are the host's on both screens.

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

# Changelog: Vice City co-op, original-exe plugin

What changed for players of the Vice City co-op plugin (the ASI for the original exe), newest first.
Changes not yet in a release wait under Unreleased.

## Unreleased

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

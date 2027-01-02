# Vice City co-op, original-exe plugin (coopvc.asi): what is synced

What `SYNC-VC.md` lists, checked on the plugin. Each item below "Verified" passed its scenarios on the 2026-12-03/04 builds
(`ASI_GAME=vc core/tools/asi-scn.sh`, Wine, no sound; one rerun alone for the ones that failed with two pairs). The extras
singleplayer lacks (skins, noclip, rear mirror, package and stunt hints) are not in the plugin by design.

## Verified

### Connection
- REPORT BUG (the CO-OP page, either player): both games' logs reach the crash server under one id (`report_bug`)
- Host / join (the CO-OP page in the main and pause menus, or F9 / F10; from the main menu HOST and HOST ONLINE take a new game or a save slot, each slot with its completion percentage), disconnect from that page, online hosting through the router, session key
- Version check (game, data file sizes, session key) and a protocol handshake (core `docs/WIRE.md`): builds whose protocols overlap link, optional pieces (the player's spoken lines) go only when both builds have them (`wire_player_line`, `wire_older_features`, `wire_too_old`); different data files allowed with a warning; a model the other game lacks shows as a stock one; different mods or mod settings (other plugins, their .ini/.cfg/.toml) warn on both screens, naming them (`mods_differ`)
- Shared frame rate (30 / 60): each game runs at its own FRAME RATE setting from the main menu on, a linked guest at the host's
- A save loaded or a new game started by the host while linked: the link is made again; the guest's pause menu refuses both until it disconnects
- A lost link: the host plays on and hosts again; the guest stays in the world and joins again by itself, its own new game (a join from the main menu) stays asleep. A save or new game picked meanwhile ends the rejoining
- A linked guest writes no game save and loads no saved game, whoever asks (its menu, a save point, another mod calling the game's save or setting the menu's load flags): refused with a word on screen; its co-op profile still saves when the host saves; after the link both work again (`vc_guest_no_save`, `guest_kill_save`)

### Players
- The tag over the other player: wanted stars, name, armour, health and the weapon's icon, drawn on foot and over a car, hidden behind a building; the PLAYER TAG switch of each player (on by default) hides it and holds after a restart. The numbers go in the vitals block, the name in the name block (core `docs/WIRE.md`) (pair runs looked at, 2026-12-27)
- The player's model picked from the game's own characters (CO-OP > PLAYER > PLAYER; the list is `shared/vc/coop_peds_game.cpp`): each game shows the other player's pick, also when both pick the same one (pair runs looked at, 2026-12-29: Tommy's place taken by a special model and by a street ped)
- The text chat: a line typed by either player shows on both screens with the name of who wrote it
- CO-OP > PLAYER > PLAYER NAME in the main and pause menus: typed into the row, Enter saves it, Esc keeps the old one; the other game's tag shows it within a second, also after a restart; an empty one is PLAYER 1 or PLAYER 2; a cheat typed as a name (ASPIRINE) does nothing (pair runs looked at, 2026-12-27)
- The other player on the radar: an arrow turned the way it faces
- A mission hiding the player for a cutscene: shown again for both when the scene shows it
- Cutscenes: the host skips them; a guest's skip key asks the host, who sees who asks and skips (Enter) or not (N) (`cutscene_guest_skip`, `cutscene_guest_skip_no`); the scene's Tommy wears the clothes of the player he stands for, on both screens
- The player model another mod loads (Rainbomizer): the other player sees it
- A vehicle another mod makes in the guest's game (a trainer such as ZMenu): the host's game gets the real one, with the guest in its seat; at most 16 at a time for each guest, and not a train, a plane or the police helicopter (`local_car_driven`)
- An object or a ped another mod makes in the guest's game: the host's game gets the real one. An object's later moves and its removal follow; its scale does not. A ped keeps running on the guest, with the weapon and orders the mod gave it. At most 64 objects and 16 peds at a time for each guest; a ped made inside a vehicle is shared once it is on foot (`local_entities`)
- Every animation of the people in the street, on foot and in cars, and of both players: the same ones on both sides, compared by `anims_clips_1` to `anims_clips_6` (each clip of the game), `anims_street`, `anims_panic` and `anims_fight`. A copy's own flinches, falls, wall bumps and waits that its original does not play are taken off at once
- Position, speed, heading, gait, animations, the legs' turn when walking diagonally (the other player's avatar)
- Where the player looks and aims (lock-on: the exe has no free aim); throw strength
- Controls held for both while the host's scene runs (cutscene, phone call)
- The guest's ammo, for a mission's ammo checks
- Health, armour, being on fire, hidden, drunk, held in place by a script
- Weapons, aim, shots, thrown grenades, molotovs, tear gas, remote grenades (own detonator); the weapon in the avatar's hand, also after a car
- Chainsaw and minigun sounds; hit reactions to blades, clubs, laser sniper, M60, minigun
- Hits on either player, applied in the player's own game
- The guest's punches on the host's peds (they react and flee; a mission ped punched dead)
- Rockets in flight (seen on the other screen, not only their blast)
- What a mission gives the player: weapons, ammo, health, armour, infinite sprint, free jail and hospital
- Death and arrest: own fade, own hospital or police station, arena return point, the taxi back to a failed mission
- Wanted level, the guest's own crimes (also read out on its police scanner: `ReportCrime`, `vc/veh.cpp`), vice squad (its Cheetah and the cycle's two officers held loaded while the guest's stars need them, released when nobody's do: `vc_law_guest_vice`); the police set pieces (the cop cars of an alley ambush) made by the host for a wanted guest in their trigger area (`vc_setpiece_guest`)
- Rewards: extra health, armour, fireproof, free health care, the taxi's jump

### Interiors
- Which interior each player is in: its people drawn only inside it, shots do not pass its walls
- Interior people for a guest inside alone: Malibu with bouncers; the mall, the police station, the bank and the mansion, at the game's own interior cap (scenarios `vc_pop_in_<interior>_<solo|host|guest|both>`, `vc_pop_in_split_*`)
- The guest walks into the mall through its door
- Doors driven through, either player driving, the other aboard or not: a bike or a caddy rides into the mall and the mansion's side door, any vehicle through the mansion's front; at the other doors the riders go in on foot and the bike stays outside (`ride_mall_*`, `vc_door_host_on_guest_bike`, `vc_door_host_bike_guest_pillion`)
- Interior doors, colours, the way out (Ocean View, police stations, strip club, the mall)
- The rooftop lifts of the three downtown towers: the ride, its fade and its camera are the player's who steps in; the other stays. A guest set down by one rides back 2 s later at the earliest, and only after it was off the spot that leads back (verified in two linked games on one PC, 2026-12-28; not on a bike)
- Army base and golf club react to either player
- The golf club's and the airport's security desks take only the weapons of the player who walks through, and lay them out for that player alone (each sees only their own): `tools/missions/spare/vc-golf-security.sh` (`golf_guest`, `golf_host`); each player sees only their own Leaf Links golf entrance security camera

### Vehicles
- The guest's own vehicle: steering, pedals, bike lean, damage, dents, lost parts, lights; how smoothly it rides on the host
- Doors, bonnet, boot, horn, siren, engine (and remote gear shifting/pedals for audio), alarm, tyres (flat on both screens)
- The guest's melee weapons on a car: dents, doors, health; bare hands do nothing to a car in Vice City, the host's neither (`guest_melee_car`, 2026-12-30)
- Seats: driver, passengers, pillion (including cutscenes started while riding pillion), steal by holding the key (also from a rider holding the throttle: `bike_steal_throttle`), carjacks, boarding from a pier; an old pillion is not hurt by the bike's blast (`pillion_blast_seated`, `pillion_blast_on`)
- How smoothly the other player's car moves: riding in it (`ride_host_drives`, `ride_guest_drives`, `ride_guest_drives_traffic`), watched from the street (`watch_host_drives`, `watch_guest_drives`)
- Colours, variation parts, AI steering of mirrored vehicles
- A fallen bike picked up rises on both screens
- Fire truck cannon, police boat guns, Hunter rockets and gun, Sea Sparrow gun, helicopter guns, Voodoo hydraulics; a passenger works the fire truck cannon and the Rhino gun (the gunner's mouse aims the fire truck's, its camera follows); the water jet knocks down every ped it reaches, on the side that runs the ped
- Drive-by from cars (any seat, the driver too: left side only while the other player sits beside it), bike handlebars and boats
- Wheelies, stoppies, two wheels, insane stunts, unique stunt jumps (for the player who did them; both riding: the camera comes back to both, also to one who fell off)
- Radio station
- RC toys (each player's own)
- A vehicle a script moves, turns, freezes, weighs down, anchors or pushes

### World
- Host's pedestrians and traffic within range of either player
- Street life around a guest far from the host (the host populates both places); each player's people and moving traffic within 60 m checked against a floor from one player alone at the same spot (`pop_*`, `vc_pop_*`)
- Nothing is made where the other player would see it appear up close: traffic, people and parked cars made for one player are checked against the other's view
- Peds flee from the guest; the guest's own police chase it
- Peds' weapons in hand, shots, fire, burns, their lines, walk styles of mission characters, walking to and into cars
- Mirrored cars' lights, taxi light, reverse lights, burning, scorched, wrecked
- A car the guest took over by ramming it blows up on the host too, with the people in it (a side job's targets)
- Boats near the guest and far from the host: an empty one keeps moving, a damaged one burns and blows up (`mission_hat_2_guest`)
- Cars the guest's car rams, its own and the host's; street traffic it hits
- Street car spawning's road test the right way round (the exe's spawn route test turned round)
- Peds react to the guest's horn
- Script objects (doors, the broken bridge): position, collision, visibility, flashing
- Peds and vehicles the guest's game runs (handed over and back), with their state kept; a fireman stays the host's while a fire burns (`own_fireman_stays`)
- Dead peds stay dead; a dropped weapon once
- Passengers in vehicles (all seats), their talk; a ped holding a mobile phone
- Clock, weather, rain, lightning
- Traffic lights, airport planes, script-flown helicopters' blades
- Pickups (first player to take one), fires, smoke, effects, explosions, breakables, loose objects; a lamp post the guest's own car topples falls in its own game (`breakables_guestcar`, `breakables_host_passenger`)
- Mines: one a guest's car touches goes off once, the host's (`mine_guest`)
- Angled garages
- Cheats typed on the keyboard (shared; a cheat vehicle appears by whoever typed it)
- Broken windows
- Gunmen shooting from cars (gangs, police, mission gunners)
- A mission's letterbox and camera cleared on both; the guest's letterbox (and hidden HUD) follows the host camera's own: kept after the guest's cutscene ends while the host has it, gone when the host's is
- Prostitutes come to the guest's car

### Police
- Police near each player; one chase size for players together, own chases when apart
- Police helicopters (seen, the host's own searchlight `vc_heli_gun_light`, shots), the ropes that hang from the host's helicopter and the SWAT on them (the host's until they land), script SWAT ropes `vc_swat_rope`, spike strips, police ambushes
- Ramming a police car gives a star

### Missions and scripts
- Story missions run on the host; checks about "the player" pass for either player, a chain of checks asks one player
- Either player can start a mission at its marker; the fade shows on both screens
- Cutscenes, scripted cameras, mission gunships, muzzle flashes, helicopter dust. A scripted camera brings the people, cars and pickups around it to the guest as a cutscene does, however far they are from the players (Four Iron's golfers 330 m off: `tools/missions/spare/vc-tex1-scene.sh`)
- On-screen texts, help boxes, subtitles, big messages, each shown to the player it belongs to; timer texts. A text that comes or goes is sent that frame (the mission title at a contact's marker lives about 90 ms before the opening cutscene; checked with a throw-away scenario: the title reaches the guest and both HUDs show it over the same second)
- Radar blips, markers, arrows over targets, checkpoint cylinders and lights
- Supply & Demand: the guest rides the boat's gun beside the host until the script lets the host go (the enemy gunmen it lets go one by one do not count); the boat of the talk before it stands still for both
- Mission clocks and up to three counters; timers that assume one player halved (PCJ Playground's is kept whole)
- Mission companions and followers (follow the nearer player; get into the driver's car; defend the guest, also after a blow of the guest landed on one of them)
- Mission commands that turn the player to a character or have it look at one (`CUT_TURN_PLAYER_TO_CHAR`, `CUT_PLAYER_LOOK_AT_CHAR`, `CUT_STOP_PLAYER_LOOKING`)
- Mission settings for the player: radar off, forced rain, health
- Phnom Penh '86: the guest rides Lance's helicopter, at the rear door on the host's side (every gunman is on that side)
- Cellphone: either player answers; every voice line of the call plays on the guest (a play arriving before its stream loaded is asked again: scn `cell_guest`)
- Photos taken with the camera count (Martha's Mug Shot)
- The guest's kills kept in a save
- The guest's own money, weapons, armour and stats, saved on its side when the host saves
- A save point reached by the guest opens no save menu (the guest cannot save or load a game while linked)
- No replay while linked, on either side (`vc_replay_linked`)
- Garages: Pay 'n' Spray, bomb shop, hideouts (their camera and repair for the guest too)
- Car bombs: the remote one goes off at the detonator of the player who had it fitted, and a blast counts for the player who armed it (`vc/veh.cpp`, group "garages")
- Shops: Ammu-Nation, hardware stores, clothes shops for either player; what the visit does (camera, fade, letterbox, health of a food stand) is the visitor's alone
- What the missions put on sale in the shops (shared by all shops; a save that lost it gets it back from the passed missions)
- Store holdups by the guest (its mouse-camera crosshair counts as aiming: the exe raises no arm); a holdup's stars go to the player who held up the clerk, to both when both do
- Mission sounds, music, the mission-passed jingle, script radio channel, credits
- Script particle effects, camera shake, controller rumble, on-screen pictures a mission draws
- Hidden packages and unique stunt jumps found (the host's count)
- A car a script locks stays locked
- Stats page (host's story stats), 100% checklist
- A failure fails both players

### Side jobs and odd jobs
Only with the original `main.scm` (`GameScriptKnown`, `shared/vc/coop_game.cpp`); with another one the host alone starts them and they run as the host's. The same goes for
everything that reads the script's globals or stands in for its places: interior doors, shop visits, the RC missions' bombs, the cellphone, the arenas, the checklist.

- Taxi: one taxi each, each its own job: fares, money, clock and its sound, markers, texts and end (one ending leaves the other running); the mission icons stay for a player with no job
- Paramedic: patients shared, either ambulance picks up and delivers, one level and timer
- Fire truck: one target fire; passenger cannon or the partner's own truck
- Vigilante: one target, either player's kill counts; either player may get out of the police car while the other sits in one (the job goes on with that car)
- Street races, RC races, Alloy Wheels of Steel, The Driver, Hotring: each player its own checkpoints and place
- Pizza Boy: one job, level and clock; each player its own pizzas, filled by its own visit to the shop
- Odd jobs (pizza, ice cream, checkpoint jobs, chopper checkpoints with a second helicopter, the shooting range)
- Rampages: shared (unlimited ammo for both, including drive-by Uzi and a start while either sits in a vehicle); the guest's kills count by the weapon it used, its drive-by for any submachine gun rampage; either player's death fails it; hostile street gangs go for the guest as for the host
- Either player's death or arrest fails the job for both

### Money and assets
- One wallet for both players
- Property prices, money waiting at owned businesses (one amount, whoever collects it); the guest buys a property at its own pickup (`buy_lnkvbuy_guest`)

## Not verified: no scenario on the plugin
- The other player shown beside the player in a story cutscene: made and planned by each game alike, nothing sent; in the chosen skin, after a restart while linked too (watched as pictures: `core/tools/cutfollow-review.sh`)
- Bus fares
- Map changes, gates and doors
- Tint, blur, game speed
- Restart points a mission sets
- The song position of the radio and audible playback of the other player's vehicle motor (test games run without sound)
- Cars and people near either player are not removed while out of view (a sharp turn made them vanish around the joined player); the street counts stay at the game's own level (`vc_pop_*` pass, none checks the removal itself)

## Not in the plugin
- Skins and outfits from another image, a skin's voice lines
- Controller cheats (the PC exe has none)
- Free aim (the exe aims with a lock-on only)
- The other player's car radio heard on foot beside it (`radio_outside`, n/a): an extra singleplayer lacks
- The autosave after each mission: an extra singleplayer lacks (taken out 2026-12-07)

---
id: emulation
title: "Ghidra Emulation Diagnostics"
sidebar_label: "Ghidra Emulation Diagnostics"
slug: /indexes/emulation
---

# Ghidra Emulation Diagnostics

> **Looking for an emulator to play games?** Use [Mesen 2](https://github.com/SourMesen/Mesen2), [Ares](https://ares-emu.net/), or RetroArch. This page compares Ghidra's built-in reverse-engineering emulator against Mesen 2 for static analysis diagnostics.

The [extension's built-in emulator](/guides/emulator) runs game code during analysis. These comparisons start each cartridge in that emulator and in Mesen 2 with scheduled START and A presses, then compare which code each runs in the first 1,500 frames. Matching code paths in this short sample do not establish that the game works throughout. Different paths may reflect timing, initial save contents or hardware details; the last column gives a possible cause when one was identified. These are diagnostic observations, not a compatibility rating.

## Method

- **Reference:** Mesen 2 at [commit b9fa69d](https://github.com/SourMesen/Mesen2/tree/b9fa69ddc6d0a331fb103fdb5eef6904305703c2), the recorded build used for these captures; no numbered release was recorded.
- **Duration:** 1,500 frames per cartridge version, from power-on.
- **Timing:** the ghidra-wonderswan emulator used instruction-budget timing, not its optional cycle-timed mode. Mesen 2 uses hardware timing. Instructions per frame were calibrated separately for each cartridge: the integer part of Mesen's recorded instruction count divided by 1,500, rather than either tool's default budget.
- **Input, with frame numbers starting at 0:** no buttons before frame 100. From frame 100, START is held when `frame % 40` is 0–2 and A when it is 20–22; all other buttons are released. Both sides use this schedule.
- **Comparison:** sets of unique executed CPU addresses, not identical instruction order, screen output or a full-game playthrough. Different banks can share a CPU address, so address overlap alone also does not prove identical banked code.

Of 204 compared versions, 26 had identical executed address sets and 178 diverged on at least one path during the 1,500-frame sample.

| Game | Observation in the short sample | Possible cause of different paths |
|---|---|---|
| [Alchemist Marie & Elie: Futari no Atelier](/titles/alchemist-marie-and-elie-futari-no-atelier) | The emulators took different code paths in this sample. | not identified |
| [Anchorz Field](/titles/anchorz-field) | The emulators took different code paths in this sample. | interrupt timing |
| [Another Heaven: Memory of Those Days](/titles/another-heaven-memory-of-those-days) | The emulators took different code paths in this sample. | not identified |
| [Arc the Lad: Kishin Fukkatsu](/titles/arc-the-lad-kishin-fukkatsu) | The emulators took different code paths in this sample. | not identified |
| [Armored Unit](/titles/armored-unit) | The emulators took different code paths in this sample. | not identified |
| [Bakusou Dekotora Densetsu for WonderSwan](/titles/bakusou-dekotora-densetsu-for-wonderswan) | The emulators took different code paths in this sample. | interrupt timing |
| [Battle Spirit: Digimon Frontier](/titles/battle-spirit-digimon-frontier) | The emulators took different code paths in this sample. | not identified |
| [beatmania for WonderSwan](/titles/beatmania-for-wonderswan) | The emulators took different code paths in this sample. | not identified |
| [Blue Wing Blitz](/titles/blue-wing-blitz) | Both emulators ran the same code in this sample. | not identified |
| [Buffers Evolution](/titles/buffers-evolution) | The emulators took different code paths in this sample. | save-memory contents at power-on |
| [Cardcaptor Sakura: Sakura to Fushigi na Clow Card](/titles/cardcaptor-sakura-sakura-to-fushigi-na-clow-card) | The emulators took different code paths in this sample. | not identified |
| [Chaos Gear: Michibikareshi Mono](/titles/chaos-gear-michibikareshi-mono) | Both emulators ran the same code in this sample. | not identified |
| [Chocobo no Fushigi na Dungeon for WonderSwan](/titles/chocobo-no-fushigi-na-dungeon-for-wonderswan) | The emulators took different code paths in this sample. | not identified |
| [Chou Aniki: Otoko no Tamafuda](/titles/chou-aniki-otoko-no-tamafuda) | The emulators took different code paths in this sample. | not identified |
| [Chou Denki Card Battle: Youfu Makai](/titles/chou-denki-card-battle-youfu-makai) | The emulators took different code paths in this sample. Stopped early. | interrupt timing |
| [Clock Tower for WonderSwan](/titles/clock-tower-for-wonderswan) | The emulators took different code paths in this sample. | not identified |
| [Crazy Climber](/titles/crazy-climber) | The emulators took different code paths in this sample. | interrupt timing |
| [D's Garage 21 Koubo Game: Tane o Maku Tori](/titles/ds-garage-21-koubo-game-tane-o-maku-tori) | The emulators took different code paths in this sample. | not identified |
| [Dark Eyes: Battle Gate](/titles/dark-eyes-battle-gate) | The emulators took different code paths in this sample. | not identified |
| [Densha de Go!](/titles/densha-de-go) | The emulators took different code paths in this sample. | not identified |
| [Densha de Go! 2](/titles/densha-de-go-2) | The emulators took different code paths in this sample. Stopped early. | a hardware detail our emulator does not model yet |
| [Dicing Knight.](/titles/dicing-knight) | The emulators took different code paths in this sample. | not identified |
| [Digimon Adventure (Campaign Limited Version)](/titles/digimon-adventure-campaign-limited-version) | Both emulators ran the same code in this sample. | not identified |
| [Digimon Adventure 02: D1 Tamers](/titles/digimon-adventure-02-d1-tamers) | Both emulators ran the same code in this sample. | not identified |
| [Digimon Adventure 02: Tag Tamers](/titles/digimon-adventure-02-tag-tamers) | Both emulators ran the same code in this sample. | not identified |
| [Digimon Adventure: Anode Tamer](/titles/digimon-adventure-anode-tamer) | Both emulators ran the same code in this sample. | not identified |
| [Digimon Adventure: Cathode Tamer](/titles/digimon-adventure-cathode-tamer) | Both emulators ran the same code in this sample. | not identified |
| [Digimon Anode/Cathode Tamer: Veedramon Version](/titles/digimon-anode-cathode-tamer-veedramon-version) | Both emulators ran the same code in this sample. | not identified |
| [Digimon Tamers: Battle Spirit](/titles/digimon-tamers-battle-spirit) | The emulators took different code paths in this sample. | a hardware detail our emulator does not model yet |
| [Digimon Tamers: Battle Spirit Ver. 1.5](/titles/digimon-tamers-battle-spirit-ver-1-5) | The emulators took different code paths in this sample. | a hardware detail our emulator does not model yet |
| [Digimon Tamers: Brave Tamer](/titles/digimon-tamers-brave-tamer) | Both emulators ran the same code in this sample. | not identified |
| [Digimon Tamers: Digimon Medley](/titles/digimon-tamers-digimon-medley) | The emulators took different code paths in this sample. | not identified |
| [Digimon Ver. WonderSwan](/titles/digimon-ver-wonderswan) | Both emulators ran the same code in this sample. | not identified |
| [Digital Monster Card Game Ver. WonderSwan Color](/titles/digital-monster-card-game-ver-wonderswan-color) | The emulators took different code paths in this sample. | not identified |
| [Digital Monster Ver. WonderSwan](/titles/digital-monster-ver-wonderswan) | Both emulators ran the same code in this sample. | not identified |
| [Digital Monster: D-Project](/titles/digital-monster-d-project) | The emulators took different code paths in this sample. | not identified |
| [Digital Partner](/titles/digital-partner) | The emulators took different code paths in this sample. | not identified |
| [Dokodemo Hamster](/titles/dokodemo-hamster) | The emulators took different code paths in this sample. | not identified |
| [Dokodemo Hamster 3](/titles/dokodemo-hamster-3) | The emulators took different code paths in this sample. | not identified |
| [Dragon Ball](/titles/dragon-ball) | The emulators took different code paths in this sample. | a hardware detail our emulator does not model yet |
| [Engacho! for WonderSwan](/titles/engacho-for-wonderswan) | The emulators took different code paths in this sample. | not identified |
| [Fever: Sankyo Koushiki Pachinko Simulation for WonderSwan](/titles/fever-sankyo-koushiki-pachinko-simulation-for-wonderswan) | The emulators took different code paths in this sample. | not identified |
| [Final Fantasy](/titles/final-fantasy) | The emulators took different code paths in this sample. | not identified |
| [Final Fantasy II](/titles/final-fantasy-ii) | The emulators took different code paths in this sample. | not identified |
| [Final Fantasy IV](/titles/final-fantasy-iv) | Both emulators ran the same code in this sample. | not identified |
| [Final Lap 2000](/titles/final-lap-2000) | The emulators took different code paths in this sample. | not identified |
| [Final Lap Special](/titles/final-lap-special) | The emulators took different code paths in this sample. | not identified |
| [Fire Pro Wrestling for WonderSwan](/titles/fire-pro-wrestling-for-wonderswan) | The emulators took different code paths in this sample. Stopped early. | interrupt timing |
| [Fishing Freaks: Bass Rise for WonderSwan](/titles/fishing-freaks-bass-rise-for-wonderswan) | Both emulators ran the same code in this sample. | not identified |
| [Flash Koibito-kun](/titles/flash-koibito-kun) | The emulators took different code paths in this sample. | save-memory contents at power-on |
| [Front Mission](/titles/front-mission) | The emulators took different code paths in this sample. | interrupt timing |
| [Ganso Jajamaru-kun](/titles/ganso-jajamaru-kun) | The emulators took different code paths in this sample. | timing |
| [Gekitou! Crush Gear Turbo: Gear Champion League](/titles/gekitou-crush-gear-turbo-gear-champion-league) | The emulators took different code paths in this sample. | interrupt timing |
| [Gensoumaden Saiyuki Retribution: Hi no Ataru Basho de](/titles/gensoumaden-saiyuki-retribution-hi-no-ataru-basho-de) | The emulators took different code paths in this sample. | not identified |
| [Glocal Hexcite](/titles/glocal-hexcite) | The emulators took different code paths in this sample. | not identified |
| [Golden Axe](/titles/golden-axe) | The emulators took different code paths in this sample. | not identified |
| [Gomoku Narabe & Reversi Touryuumon](/titles/gomoku-narabe-and-reversi-touryuumon) | Both emulators ran the same code in this sample. | not identified |
| [Gorakuou Tango!](/titles/gorakuou-tango) | The emulators took different code paths in this sample. | timing |
| [Gransta Chronicle](/titles/gransta-chronicle) | The emulators took different code paths in this sample. | not identified |
| [Guilty Gear Petit](/titles/guilty-gear-petit) | The emulators took different code paths in this sample. | interrupt timing |
| [Guilty Gear Petit 2](/titles/guilty-gear-petit-2) | The emulators took different code paths in this sample. | interrupt timing |
| [Gunpey](/titles/gunpey) | The emulators took different code paths in this sample. | timing |
| [Gunpey EX](/titles/gunpey-ex) | The emulators took different code paths in this sample. | not identified |
| [Hanafuda Shiyouyo](/titles/hanafuda-shiyouyo) | Both emulators ran the same code in this sample. | not identified |
| [Hanjuku Hero: Aa, Sekai yo Hanjuku Nare...!!](/titles/hanjuku-hero-aa-sekai-yo-hanjuku-nare) | The emulators took different code paths in this sample. | not identified |
| [Harobots](/titles/harobots) | The emulators took different code paths in this sample. | timing |
| [Hataraku Chocobo](/titles/hataraku-chocobo) | Both emulators ran the same code in this sample. | not identified |
| [Hunter × Hunter: Greed Island](/titles/hunter-x-hunter-greed-island) | The emulators took different code paths in this sample. | not identified |
| [Hunter × Hunter: Ishi o Tsugu Mono](/titles/hunter-x-hunter-ishi-o-tsugu-mono) | The emulators took different code paths in this sample. | not identified |
| [Hunter × Hunter: Michibikareshi Mono](/titles/hunter-x-hunter-michibikareshi-mono) | The emulators took different code paths in this sample. | not identified |
| [Hunter × Hunter: Sorezore no Ketsui](/titles/hunter-x-hunter-sorezore-no-ketsui) | The emulators took different code paths in this sample. | not identified |
| [Inuyasha: Fuuun Emaki](/titles/inuyasha-fuuun-emaki) | The emulators took different code paths in this sample. | interrupt timing |
| [Inuyasha: Kagome no Sengoku Nikki](/titles/inuyasha-kagome-no-sengoku-nikki) | The emulators took different code paths in this sample. | interrupt timing |
| [Inuyasha: Kagome no Yume Nikki](/titles/inuyasha-kagome-no-yume-nikki) | The emulators took different code paths in this sample. | save-memory contents at power-on |
| [Judgement Silversword: Rebirth Edition](/titles/judgement-silversword-rebirth-edition) | The emulators took different code paths in this sample. | not identified |
| [Kakutou Ryouri Densetsu Bistro Recipe: Wonder Battle Hen](/titles/kakutou-ryouri-densetsu-bistro-recipe-wonder-battle-hen) | Both emulators ran the same code in this sample. | not identified |
| [Kaze no Klonoa: Moonlight Museum](/titles/kaze-no-klonoa-moonlight-museum) | The emulators took different code paths in this sample. | interrupt timing |
| [Keiba Yosou Shien Soft: Yosou Shinkaron](/titles/keiba-yosou-shien-soft-yosou-shinkaron) | Both emulators ran the same code in this sample. | not identified |
| [Kidou Senshi Gundam SEED](/titles/kidou-senshi-gundam-seed) | The emulators took different code paths in this sample. | timing |
| [Kidou Senshi Gundam Vol. 1: Side 7](/titles/kidou-senshi-gundam-vol-1-side-7) | The emulators took different code paths in this sample. | not identified |
| [Kidou Senshi Gundam Vol. 2: Jaburo](/titles/kidou-senshi-gundam-vol-2-jaburo) | Both emulators ran the same code in this sample. | not identified |
| [Kidou Senshi Gundam Vol. 3: A Baoa Qu](/titles/kidou-senshi-gundam-vol-3-a-baoa-qu) | The emulators took different code paths in this sample. | not identified |
| [Kidou Senshi Gundam: Giren no Yabou Tokubetsu Hen: Aoki Hoshi no Hasha](/titles/kidou-senshi-gundam-giren-no-yabou-tokubetsu-hen-aoki-hoshi-no-hasha) | The emulators took different code paths in this sample. | interrupt timing |
| [Kinnikuman Nisei: Choujin Seisenshi](/titles/kinnikuman-nisei-choujin-seisenshi) | The emulators took different code paths in this sample. | a hardware detail our emulator does not model yet |
| [Kinnikuman Nisei: Dream Tag Match](/titles/kinnikuman-nisei-dream-tag-match) | The emulators took different code paths in this sample. | a hardware detail our emulator does not model yet |
| [Kiss yori...: Seaside Serenade](/titles/kiss-yori-seaside-serenade) | The emulators took different code paths in this sample. | not identified |
| [Kosodate Quiz: Dokodemo My Angel](/titles/kosodate-quiz-dokodemo-my-angel) | The emulators took different code paths in this sample. | not identified |
| [Kurupara](/titles/kurupara) | The emulators took different code paths in this sample. | not identified |
| [Kyousouba Ikusei Simulation: Keiba](/titles/kyousouba-ikusei-simulation-keiba) | The emulators took different code paths in this sample. | not identified |
| [Langrisser Millennium WS: The Last Century](/titles/langrisser-millennium-ws-the-last-century) | The emulators took different code paths in this sample. | not identified |
| [Last Alive](/titles/last-alive) | The emulators took different code paths in this sample. | not identified |
| [Last Stand](/titles/last-stand) | The emulators took different code paths in this sample. | not identified |
| [Lode Runner for WonderSwan](/titles/lode-runner-for-wonderswan) | The emulators took different code paths in this sample. | not identified |
| [Macross: True Love Song](/titles/macross-true-love-song) | The emulators took different code paths in this sample. | not identified |
| [Magical Drop for WonderSwan](/titles/magical-drop-for-wonderswan) | Both emulators ran the same code in this sample. | not identified |
| [Mahjong Touryuumon](/titles/mahjong-touryuumon) | The emulators took different code paths in this sample. | not identified |
| [Makai Toushi SaGa](/titles/makai-toushi-saga) | The emulators took different code paths in this sample. | not identified |
| [Makaimura for WonderSwan](/titles/makaimura-for-wonderswan) | The emulators took different code paths in this sample. | not identified |
| [Medarot Perfect Edition: Kabuto Version](/titles/medarot-perfect-edition-kabuto-version) | The emulators took different code paths in this sample. | not identified |
| [Medarot Perfect Edition: Kuwagata Version](/titles/medarot-perfect-edition-kuwagata-version) | The emulators took different code paths in this sample. | not identified |
| [Meitantei Conan: Majutsushi no Chousenjou!](/titles/meitantei-conan-majutsushi-no-chousenjou) | The emulators took different code paths in this sample. | not identified |
| [Meitantei Conan: Nishi no Meitantei Saidai no Kiki!?](/titles/meitantei-conan-nishi-no-meitantei-saidai-no-kiki) | The emulators took different code paths in this sample. Stopped early. | ROM bank switching |
| [Meitantei Conan: Yuugure no Oujo](/titles/meitantei-conan-yuugure-no-oujo) | The emulators took different code paths in this sample. | not identified |
| [Memories Off Festa](/titles/memories-off-festa) | The emulators took different code paths in this sample. | not identified |
| [Metakomi Therapy: Nee Kiite!](/titles/metakomi-therapy-nee-kiite) | Both emulators ran the same code in this sample. | not identified |
| [Mikeneko Holmes: Ghost Panic](/titles/mikeneko-holmes-ghost-panic) | The emulators took different code paths in this sample. | a hardware detail our emulator does not model yet |
| [Mingle Magnet](/titles/mingle-magnet) | The emulators took different code paths in this sample. | not identified |
| [Mobile Suit Gundam MSVS](/titles/mobile-suit-gundam-msvs) | Both emulators ran the same code in this sample. | not identified |
| [Mobile WonderGate](/titles/mobile-wondergate) | The emulators took different code paths in this sample. Stopped early. | an instruction our emulator could not decode |
| [Moero!! Pro Yakyuu Rookies](/titles/moero-pro-yakyuu-rookies) | The emulators took different code paths in this sample. Stopped early. | interrupt timing |
| [Morita Shougi for WonderSwan](/titles/morita-shougi-for-wonderswan) | The emulators took different code paths in this sample. | a hardware detail our emulator does not model yet |
| [Mr. Driller](/titles/mr-driller) | The emulators took different code paths in this sample. | not identified |
| [Namco Super Wars](/titles/namco-super-wars) | The emulators took different code paths in this sample. | a hardware detail our emulator does not model yet |
| [Naruto: Konoha Ninpouchou](/titles/naruto-konoha-ninpouchou) | The emulators took different code paths in this sample. | not identified |
| [Nazo-Ou Pocket](/titles/nazo-ou-pocket) | The emulators took different code paths in this sample. | not identified |
| [Neon Genesis Evangelion: Shito Ikusei](/titles/neon-genesis-evangelion-shito-ikusei) | The emulators took different code paths in this sample. | not identified |
| [Nice On](/titles/nice-on) | The emulators took different code paths in this sample. | not identified |
| [Nihon Pro Mahjong Renmei Kounin: Tetsuman](/titles/nihon-pro-mahjong-renmei-kounin-tetsuman) | The emulators took different code paths in this sample. | interrupt timing |
| [Nobunaga no Yabou for WonderSwan](/titles/nobunaga-no-yabou-for-wonderswan) | The emulators took different code paths in this sample. | a hardware detail our emulator does not model yet |
| [O-chan no Oekaki Logic](/titles/o-chan-no-oekaki-logic) | The emulators took different code paths in this sample. | not identified |
| [One Piece: Chopper no Daibouken](/titles/one-piece-chopper-no-daibouken) | The emulators took different code paths in this sample. | not identified |
| [One Piece: Grand Battle Swan Colosseum](/titles/one-piece-grand-battle-swan-colosseum) | The emulators took different code paths in this sample. | not identified |
| [One Piece: Mezase Kaizoku Ou!](/titles/one-piece-mezase-kaizoku-ou) | The emulators took different code paths in this sample. | not identified |
| [One Piece: Niji no Shima Densetsu](/titles/one-piece-niji-no-shima-densetsu) | The emulators took different code paths in this sample. | timing |
| [One Piece: Treasure Wars](/titles/one-piece-treasure-wars) | The emulators took different code paths in this sample. | a hardware detail our emulator does not model yet |
| [One Piece: Treasure Wars 2: Buggy Land e Youkoso](/titles/one-piece-treasure-wars-2-buggy-land-e-youkoso) | The emulators took different code paths in this sample. | not identified |
| [Pocket Fighter](/titles/pocket-fighter) | The emulators took different code paths in this sample. | not identified |
| [Pocket no Naka no Doraemon](/titles/pocket-no-naka-no-doraemon) | The emulators took different code paths in this sample. | not identified |
| [Pro Mahjong Kiwame for WonderSwan](/titles/pro-mahjong-kiwame-for-wonderswan) | The emulators took different code paths in this sample. | not identified |
| [Puyo Puyo Tsuu](/titles/puyo-puyo-tsuu) | The emulators took different code paths in this sample. | not identified |
| [Puzzle Bobble](/titles/puzzle-bobble) | The emulators took different code paths in this sample. | save-memory contents at power-on |
| [Rainbow Islands: Putty's Party](/titles/rainbow-islands-puttys-party) | The emulators took different code paths in this sample. | not identified |
| [Raku Jongg](/titles/raku-jongg) | Both emulators ran the same code in this sample. | not identified |
| [Rhyme Rider Kerorican](/titles/rhyme-rider-kerorican) | The emulators took different code paths in this sample. | timing |
| [Ring Infinity](/titles/ring-infinity) | The emulators took different code paths in this sample. | not identified |
| [Riviera: The Promised Land](/titles/riviera-the-promised-land) | Both emulators ran the same code in this sample. | not identified |
| [Robot Works](/titles/robot-works) | The emulators took different code paths in this sample. | not identified |
| [Rockman & Forte: Mirai kara no Chousensha](/titles/rockman-and-forte-mirai-kara-no-chousensha) | The emulators took different code paths in this sample. | not identified |
| [Rockman EXE N1 Battle](/titles/rockman-exe-n1-battle) | The emulators took different code paths in this sample. | not identified |
| [Rockman EXE WS](/titles/rockman-exe-ws) | The emulators took different code paths in this sample. | timing |
| [Romancing SaGa](/titles/romancing-saga) | The emulators took different code paths in this sample. | not identified |
| [Run=Dim: Return to Earth](/titles/run-dim-return-to-earth) | The emulators took different code paths in this sample. | DMA timing |
| [Saint Seiya: Ougon Densetsu Hen Perfect Edition](/titles/saint-seiya-ougon-densetsu-hen-perfect-edition) | The emulators took different code paths in this sample. | timing |
| [Sangokushi for WonderSwan](/titles/sangokushi-for-wonderswan) | The emulators took different code paths in this sample. | a hardware detail our emulator does not model yet |
| [Sangokushi II for WonderSwan](/titles/sangokushi-ii-for-wonderswan) | The emulators took different code paths in this sample. | interrupt timing |
| [SD Gundam Eiyuuden: Kishi Densetsu](/titles/sd-gundam-eiyuuden-kishi-densetsu) | The emulators took different code paths in this sample. | timing |
| [SD Gundam Eiyuuden: Musha Densetsu](/titles/sd-gundam-eiyuuden-musha-densetsu) | The emulators took different code paths in this sample. | timing |
| [SD Gundam G Generation: Gather Beat](/titles/sd-gundam-g-generation-gather-beat) | The emulators took different code paths in this sample. | not identified |
| [SD Gundam G Generation: Gather Beat 2](/titles/sd-gundam-g-generation-gather-beat-2) | The emulators took different code paths in this sample. | not identified |
| [SD Gundam G Generation: Mono-Eye Gundams](/titles/sd-gundam-g-generation-mono-eye-gundams) | The emulators took different code paths in this sample. | interrupt timing |
| [SD Gundam Gashapon Senki: Episode One](/titles/sd-gundam-gashapon-senki-episode-one) | The emulators took different code paths in this sample. | not identified |
| [SD Gundam: Emotional Jam](/titles/sd-gundam-emotional-jam) | The emulators took different code paths in this sample. | not identified |
| [SD Gundam: Operation U.C.](/titles/sd-gundam-operation-u-c) | The emulators took different code paths in this sample. | not identified |
| [Senkaiden Ni: TV Animation Senkaiden Houshin Engi Yori](/titles/senkaiden-ni-tv-animation-senkaiden-houshin-engi-yori) | The emulators took different code paths in this sample. | interrupt timing |
| [Senkaiden: TV Animation Senkaiden Houshin Engi Yori](/titles/senkaiden-tv-animation-senkaiden-houshin-engi-yori) | Both emulators ran the same code in this sample. | not identified |
| [Sennou Millennium](/titles/sennou-millennium) | The emulators took different code paths in this sample. | not identified |
| [Shaman King: Asu e no Ishi](/titles/shaman-king-asu-e-no-ishi) | The emulators took different code paths in this sample. | not identified |
| [Shanghai Pocket](/titles/shanghai-pocket) | The emulators took different code paths in this sample. | timing |
| [Shin Nihon Pro Wrestling: Toukon Retsuden](/titles/shin-nihon-pro-wrestling-toukon-retsuden) | The emulators took different code paths in this sample. | timing |
| [Shougi Touryuumon](/titles/shougi-touryuumon) | The emulators took different code paths in this sample. | not identified |
| [Side Pocket for WonderSwan](/titles/side-pocket-for-wonderswan) | The emulators took different code paths in this sample. | not identified |
| [Slither Link](/titles/slither-link) | The emulators took different code paths in this sample. | not identified |
| [Soccer Yarou!: Challenge the World](/titles/soccer-yarou-challenge-the-world) | The emulators took different code paths in this sample. | not identified |
| [Sorobang](/titles/sorobang) | The emulators took different code paths in this sample. | a hardware detail our emulator does not model yet |
| [Sotsugyou for WonderSwan](/titles/sotsugyou-for-wonderswan) | The emulators took different code paths in this sample. | not identified |
| [Space Invaders](/titles/space-invaders) | The emulators took different code paths in this sample. | not identified |
| [Star Hearts: Hoshi to Daichi no Shisha](/titles/star-hearts-hoshi-to-daichi-no-shisha) | The emulators took different code paths in this sample. | not identified |
| [Super Robot Taisen Compact](/titles/super-robot-taisen-compact) | The emulators took different code paths in this sample. | timing |
| [Super Robot Taisen Compact 2 Dai-1-bu: Chijou Gekidou Hen](/titles/super-robot-taisen-compact-2-dai-1-bu-chijou-gekidou-hen) | The emulators took different code paths in this sample. | timing |
| [Super Robot Taisen Compact 2 Dai-2-bu: Uchuu Gekishin Hen](/titles/super-robot-taisen-compact-2-dai-2-bu-uchuu-gekishin-hen) | The emulators took different code paths in this sample. | timing |
| [Super Robot Taisen Compact 2 Dai-3-bu: Ginga Kessen Hen](/titles/super-robot-taisen-compact-2-dai-3-bu-ginga-kessen-hen) | The emulators took different code paths in this sample. | timing |
| [Super Robot Taisen Compact 3](/titles/super-robot-taisen-compact-3) | The emulators took different code paths in this sample. | a hardware detail our emulator does not model yet |
| [Super Robot Taisen Compact for WonderSwan Color](/titles/super-robot-taisen-compact-for-wonderswan-color) | The emulators took different code paths in this sample. | a hardware detail our emulator does not model yet |
| [Taikyoku Igo: Heisei Kiin](/titles/taikyoku-igo-heisei-kiin) | The emulators took different code paths in this sample. | not identified |
| [Tanjou Debut for WonderSwan](/titles/tanjou-debut-for-wonderswan) | The emulators took different code paths in this sample. | not identified |
| [Tare Panda no Gunpey](/titles/tare-panda-no-gunpey) | The emulators took different code paths in this sample. | not identified |
| [Tekken Card Challenge](/titles/tekken-card-challenge) | The emulators took different code paths in this sample. | not identified |
| [Tenori-on](/titles/tenori-on) | The emulators took different code paths in this sample. | not identified |
| [Terrors](/titles/terrors) | The emulators took different code paths in this sample. | not identified |
| [Terrors 2](/titles/terrors-2) | The emulators took different code paths in this sample. | a hardware detail our emulator does not model yet |
| [Tetris](/titles/tetris) | The emulators took different code paths in this sample. | not identified |
| [Tetsujin 28-gou](/titles/tetsujin-28-gou) | The emulators took different code paths in this sample. | not identified |
| [Time Bokan Series: Bokan Densetsu: Buta mo Odaterya Doronboo](/titles/time-bokan-series-bokan-densetsu-buta-mo-odaterya-doronboo) | Both emulators ran the same code in this sample. | not identified |
| [Tokyo Majin Gakuen: Fuju Houroku](/titles/tokyo-majin-gakuen-fuju-houroku) | The emulators took different code paths in this sample. | not identified |
| [Tonpuusou](/titles/tonpuusou) | The emulators took different code paths in this sample. | a hardware detail our emulator does not model yet |
| [Trump Collection 2: Bottom-Up Teki Sekai Isshuu no Tabi](/titles/trump-collection-2-bottom-up-teki-sekai-isshuu-no-tabi) | The emulators took different code paths in this sample. | not identified |
| [Trump Collection: Bottom-Up Teki Trump Seikatsu](/titles/trump-collection-bottom-up-teki-trump-seikatsu) | The emulators took different code paths in this sample. | not identified |
| [Turntablist: DJ Battle](/titles/turntablist-dj-battle) | The emulators took different code paths in this sample. | interrupt timing |
| [Uchuu Senkan Yamato](/titles/uchuu-senkan-yamato) | The emulators took different code paths in this sample. | not identified |
| [Ultraman: Hikari no Kuni no Shisha](/titles/ultraman-hikari-no-kuni-no-shisha) | The emulators took different code paths in this sample. | interrupt timing |
| [Umizuri ni Ikou!](/titles/umizuri-ni-ikou) | The emulators took different code paths in this sample. | not identified |
| [Uzumaki: Denshi Kaiki Hen](/titles/uzumaki-denshi-kaiki-hen) | The emulators took different code paths in this sample. | not identified |
| [Uzumaki: Noroi Simulation](/titles/uzumaki-noroi-simulation) | The emulators took different code paths in this sample. | not identified |
| [Vaitz Blade](/titles/vaitz-blade) | The emulators took different code paths in this sample. | not identified |
| [Wasabi Produce: Street Dancer](/titles/wasabi-produce-street-dancer) | The emulators took different code paths in this sample. | not identified |
| [Wild Card](/titles/wild-card) | The emulators took different code paths in this sample. | not identified |
| [With You: Mitsumete Itai](/titles/with-you-mitsumete-itai) | The emulators took different code paths in this sample. | not identified |
| [Wizardry Scenario 1: Proving Grounds of the Mad Overlord](/titles/wizardry-scenario-1-proving-grounds-of-the-mad-overlord) | The emulators took different code paths in this sample. | not identified |
| [Wonder Classic](/titles/wonder-classic) | The emulators took different code paths in this sample. | not identified |
| [Wonder Stadium](/titles/wonder-stadium) | The emulators took different code paths in this sample. | not identified |
| [Wonder Stadium '99](/titles/wonder-stadium-99) | The emulators took different code paths in this sample. | not identified |
| [WonderSwan Handy Sonar](/titles/wonderswan-handy-sonar) | The emulators took different code paths in this sample. | not identified |
| [X: Card of Fate](/titles/x-card-of-fate) | The emulators took different code paths in this sample. | not identified |
| [XI [sai] Little](/titles/xi-sai-little) | The emulators took different code paths in this sample. | a hardware detail our emulator does not model yet |

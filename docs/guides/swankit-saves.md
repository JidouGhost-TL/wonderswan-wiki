---
id: swankit-saves
title: "Read and check saves with Swankit"
sidebar_label: "Read and check saves; tested edits"
slug: /guides/swankit-saves
---

# Read and check saves with Swankit

This reference covers the **Swankit CLI** save commands (`detect`, `save decode`, `save set`, and `save fix`). Browse [Save data](/guides/save-data) for each game's layout and [Tested edits](#tested-edits) for the fields checked in-game.

:::warning Save compatibility in v0.2.8
For the public samples of Engacho!, Lode Runner, Mobile WonderGate, Gather Beat, Neon Genesis Evangelion, Romancing SaGa, Shaman King and Terrors, use [Swankit v0.1.3](https://github.com/JidouGhost-TL/swankit/releases/tag/v0.1.3) to reproduce the edits below. The v0.2.8 CLI rejects these samples. Keep an untouched backup. Do not use v0.2.8 `save fix` to bypass a refusal. It can make a working Gather Beat save unloadable.
:::

:::tip Prefer a visual save editor?
If you want to inspect, edit, or repair saves without running CLI commands, open the **[Browser Workbench](/workbench)** and drop your `.sram`, `.eeprom`, or `.ieep` file directly in your browser (100% local via WebAssembly). For a step-by-step CLI walkthrough with before/after screenshots, see [How to mod saves](/guides/how-to-mod-saves).
:::

## Choose and inspect a definition

Use the emulator's save settings or the export record to identify the game's cartridge save and the console's internal EEPROM. Keep the two backups separate. They can have the same file size. If the origin is unclear, make a fresh export of the save medium listed on the game's save page.

Use `detect` to see possible save media and definitions. It checks file size and the definitions' validity rules. Even one eligible match can belong to a different game or medium. `auto` uses a single eligible definition and refuses if there are none or several. For a file size shared by cartridge and console EEPROM, use the confirmed definition by name for `save set` and `save fix`.

Choose the definition for the confirmed game and save medium. Replace `DEFINITION` with that bundled ID or definition file, and `INPUT` with a copy of the confirmed backup. Decode the copy before editing.

```text
swankit detect "INPUT" --json
swankit save decode "DEFINITION" "INPUT" --json
```

Some definitions require explicit lookup tables or companion files supplied with `--context`.

## Tested edits

Each row records an edit tested on a specific save and build. After a cold boot the game showed the change, and restoring the backup restored the original state. **WRAM diff** and **Visual diff** indicate whether the test compared working memory or rendered frames. A different save may already contain the target value or use a different active slot.

Use the field index with `--field`, the value shown with `--value`, and the matching bundled definition. Some fields require a JSON list of bytes for the entire field, such as `[0]` or `[1,0]`. Other values, records and edits are untested.

| Game | Value | Field | Tested change | Give as `--value` | Option | Notes |
|---|---|---|---|---|---|---|
| [Another Heaven: Memory of Those Days](/titles/another-heaven-memory-of-those-days#save-data) | Notebook entry 1 play time | 16 | 0:10 to 0:42 | `42` (and `42` for field 5) | – | Change field 5 (the overall play clock) to the same time as well; only the two edits together were tested. |
| [Armored Unit](/titles/armored-unit#save-data) | Music (BGM) | 3 | on (1) to off (0) | `[0]` | – | Restore from your backup: reversing the edit after the game has saved again does not undo the game's other changes. |
| [Battle Spirit: Digimon Frontier](/titles/battle-spirit-digimon-frontier#save-data) | Difficulty | 17 | Normal (1) to Hard (2) | `2` | – | – |
| [Engacho! for WonderSwan](/titles/engacho-for-wonderswan#save-data) | Computer level | 10 | 0 to 2 | `2` | – | Earlier builds showed value 2 as unknown. |
| [Gekitou! Crush Gear Turbo: Gear Champion League](/titles/gekitou-crush-gear-turbo-gear-champion-league#save-data) | Club money (current record) | 16 | 3400 to 3500 | `3500` | – | – |
| [Gunpey EX](/titles/gunpey-ex#save-data) | Suspended game scene | 40 | 5 to 10 | `10` | – | Use a cartridge EEPROM backup and name the definition: Confirm the medium first — same-size console EEPROM files can match the size check. Continuing uses up the suspend save. |
| [Kinnikuman Nisei: Dream Tag Match](/titles/kinnikuman-nisei-dream-tag-match#save-data) | AUTO SAVE option | 4 | OFF (0) to ON (2) | `[2]` | – | – |
| [Kurupara](/titles/kurupara#save-data) | Problem progress | 8 | 2 to 1 | `[1,0]` | – | – |
| [Lode Runner for WonderSwan](/titles/lode-runner-for-wonderswan#save-data) | MAP 2 tiles | 12 | one tile (row 2, column 4) from 0 to 5 | a JSON array of all 504 MAP 2 bytes, with item 60 (row 2, column 4) set to `5` | – | – |
| [Makaimura for WonderSwan](/titles/makaimura-for-wonderswan#save-data) | Option level | 7 | 1 to 2 | `2` | – | – |
| [Mobile WonderGate](/titles/mobile-wondergate#save-data) | Text encoding | 14 | Automatic (2) to S-JIS (0) | `0` | `--no-repair` | With the default repair, the game resets the setting to Automatic. |
| [One Piece: Niji no Shima Densetsu](/titles/one-piece-niji-no-shima-densetsu#save-data) | First voyage log name (slot 1) | 5 | アアアイ to イアアイ | `[91,0,90,0,90,0,91,0]` | – | – |
| [Robot Works](/titles/robot-works#save-data) | FILE 01 name | 3 | first two characters swapped | the 8 name bytes as a JSON array with the first two swapped; for the sample save `[115,80,115,115,115,115,115,115]` | – | – |
| [SD Gundam G Generation: Gather Beat](/titles/sd-gundam-g-generation-gather-beat#save-data) | Supply points, slot 1 | 5 | 0 to 34567 | `34567` | – | Stay at or below 999999. |
| [Shanghai Pocket](/titles/shanghai-pocket#save-data) | Shanghai difficulty (LEVEL) | 5 | Hard (2) to Easy (0) | `0` | – | – |
| [Shougi Touryuumon](/titles/shougi-touryuumon#save-data) | Standard shogi move count | 15 | 4 to 6 | `6` | – | – |
| [Taikyoku Igo: Heisei Kiin](/titles/taikyoku-igo-heisei-kiin#save-data) | Black's clock in the suspended game | 33 | 7 to 4507 ticks | `4507` | – | Continuing uses up the suspend save. |
| [Tetris](/titles/tetris#save-data) | Ghost Piece setting | 0 | ON (0) to OFF (1) | `1` | – | Use only `0` (ON) or `1` (OFF); other values are unused by the game. |
| [Uzumaki: Denshi Kaiki Hen](/titles/uzumaki-denshi-kaiki-hen#save-data) | Background brightness | 10 | Light (0) to Dark (1) | `1` | – | – |
| [Alchemist Marie & Elie: Futari no Atelier](/titles/alchemist-marie-and-elie-futari-no-atelier#save-data) | slot.money | 14 | 5000 to 5100 | `5100` | – | WRAM diff |
| [Arc the Lad: Kishin Fukkatsu](/titles/arc-the-lad-kishin-fukkatsu#save-data) | current music | 5 | byte[0]=0x0c to byte[0]=0x0d | `[13,0]` | – | WRAM diff |
| [Bakusou Dekotora Densetsu for WonderSwan](/titles/bakusou-dekotora-densetsu-for-wonderswan#save-data) | route leg | 8 | 1 to 0 | `0` | – | WRAM diff |
| [beatmania for WonderSwan](/titles/beatmania-for-wonderswan#save-data) | practice_progress | 11 | 0 to 2 | `2` | – | WRAM diff |
| [Cardcaptor Sakura: Sakura to Fushigi na Clow Card](/titles/cardcaptor-sakura-sakura-to-fushigi-na-clow-card#save-data) | title menu level | 27 | 1 to 2 | `2` | – | WRAM diff |
| [Chaos Gear: Michibikareshi Mono](/titles/chaos-gear-michibikareshi-mono#save-data) | phase | 24 | 0 to 1 | `1` | – | WRAM diff |
| [Digimon Anode/Cathode Tamer: Veedramon Version](/titles/digimon-anode-cathode-tamer-veedramon-version#save-data) | record: UP current | 22 | 0 to 8 | `8` | – | Visual diff |
| [Digimon Tamers: Battle Spirit Ver. 1.5](/titles/digimon-tamers-battle-spirit-ver-1-5#save-data) | cleared_mask | 1 | 0 to 15 | `15` | – | WRAM diff |
| [Digimon Tamers: Brave Tamer](/titles/digimon-tamers-brave-tamer#save-data) | map_id | 21 | 0 to 5 | `5` | – | Visual diff |
| [Digimon Ver. WonderSwan](/titles/digimon-ver-wonderswan#save-data) | clock: hours | 12 | 12 to 13 | `13` | – | Visual diff |
| [Digital Monster Card Game Ver. WonderSwan Color](/titles/digital-monster-card-game-ver-wonderswan-color#save-data) | story_chapter | 23 | 0 to 1 | `1` | – | WRAM diff |
| [Digital Monster Ver. WonderSwan](/titles/digital-monster-ver-wonderswan#save-data) | record state +00 | 21 | 0 to 5 | `5` | – | Visual diff |
| [Digital Monster: D-Project](/titles/digital-monster-d-project#save-data) | time of day | 6 | 0 to 1 | `1` | – | WRAM diff |
| [Dokodemo Hamster](/titles/dokodemo-hamster#save-data) | mail_pending | 27 | 1 to 0 | `0` | – | WRAM diff |
| [Fever: Sankyo Koushiki Pachinko Simulation for WonderSwan](/titles/fever-sankyo-koushiki-pachinko-simulation-for-wonderswan#save-data) | load_count | 2 | 8 to 9 | `9` | – | WRAM diff |
| [Final Fantasy](/titles/final-fantasy#save-data) | steps | 22 | 53 to 333333 | `333333` | – | Visual diff |
| [Final Fantasy IV](/titles/final-fantasy-iv#save-data) | play time hours | 11 | 0 to 1 | `1` | – | Visual diff |
| [Flash Koibito-kun](/titles/flash-koibito-kun#save-data) | last chosen hero | 5 | 1 to 2 | `2` | – | Visual diff |
| [Front Mission](/titles/front-mission#save-data) | suspend: turn number | 3 | 4 to 0 | `0` | – | WRAM diff |
| [Gomoku Narabe & Reversi Touryuumon](/titles/gomoku-narabe-and-reversi-touryuumon#save-data) | background music | 1 | 1 to 0 | `[0]` | – | WRAM diff |
| [Hanjuku Hero: Aa, Sekai yo Hanjuku Nare...!!](/titles/hanjuku-hero-aa-sekai-yo-hanjuku-nare#save-data) | resume_flag | 51 | 0 to 1 | `1` | – | WRAM diff |
| [Hunter × Hunter: Greed Island](/titles/hunter-x-hunter-greed-island#save-data) | new-game flag byte | 3 | 16 to 17 | `[17]` | – | WRAM diff |
| [Kaze no Klonoa: Moonlight Museum](/titles/kaze-no-klonoa-moonlight-museum#save-data) | in-vision flag | 17 | 0 to 255 | `255` | – | Visual diff |
| [Keiba Yosou Shien Soft: Yosou Shinkaron](/titles/keiba-yosou-shien-soft-yosou-shinkaron#save-data) | active_logic_slot | 1 | 0 to 1 | `1` | – | WRAM diff |
| [Kidou Senshi Gundam SEED](/titles/kidou-senshi-gundam-seed#save-data) | bonus rank | 5 | 0 to 1 | `1` | – | WRAM diff |
| [Kidou Senshi Gundam Vol. 1: Side 7](/titles/kidou-senshi-gundam-vol-1-side-7#save-data) | episode | 3 | 2 to 3 | `3` | – | Visual diff |
| [Kidou Senshi Gundam Vol. 2: Jaburo](/titles/kidou-senshi-gundam-vol-2-jaburo#save-data) | current episode | 3 | 16 to 17 | `17` | – | Visual diff |
| [Kidou Senshi Gundam: Giren no Yabou Tokubetsu Hen: Aoki Hoshi no Hasha](/titles/kidou-senshi-gundam-giren-no-yabou-tokubetsu-hen-aoki-hoshi-no-hasha#save-data) | AP | 10 | 2000 to 2100 | `2100` | – | WRAM diff |
| [Kiss yori...: Seaside Serenade](/titles/kiss-yori-seaside-serenade#save-data) | profile: blood type | 17 | 1 to 2 | `2` | – | WRAM diff |
| [Kosodate Quiz: Dokodemo My Angel](/titles/kosodate-quiz-dokodemo-my-angel#save-data) | missed_count | 31 | 5 to 0 | `0` | – | WRAM diff |
| [Kyousouba Ikusei Simulation: Keiba](/titles/kyousouba-ikusei-simulation-keiba#save-data) | Funds (low word) | 8 | 320万 to 321万 | `[65,1]` | `--all-copies` | Requires the paired funds test build. Swankit v0.2.8 lacks this copy group. Select Continue on the sample save. |
| [Last Alive](/titles/last-alive#save-data) | bookmarked chapter | 3 | 0 to 1 | `1` | – | Visual diff |
| [Mahjong Touryuumon](/titles/mahjong-touryuumon#save-data) | p1_money | 6 | 0 to 100 | `100` | – | Visual diff |
| [Makai Toushi SaGa](/titles/makai-toushi-saga#save-data) | max_floor | 25 | 1 to 15 | `15` | – | WRAM diff |
| [Meitantei Conan: Nishi no Meitantei Saidai no Kiki!?](/titles/meitantei-conan-nishi-no-meitantei-saidai-no-kiki#save-data) | progress | 24 | 0 to 2 | `2` | – | Visual diff |
| [Moero!! Pro Yakyuu Rookies](/titles/moero-pro-yakyuu-rookies#save-data) | wins | 6 | 0 to 1 | `1` | – | WRAM diff |
| [Nazo-Ou Pocket](/titles/nazo-ou-pocket#save-data) | questions_seen | 43 | 0 to 1 | `1` | – | WRAM diff |
| [Neon Genesis Evangelion: Shito Ikusei](/titles/neon-genesis-evangelion-shito-ikusei#save-data) | clock_hours | 9 | 9 to 0 | `0` | – | Visual diff |
| [Nihon Pro Mahjong Renmei Kounin: Tetsuman](/titles/nihon-pro-mahjong-renmei-kounin-tetsuman#save-data) | opt_bgm | 12 | 1 to 0 | `0` | `--all-copies` | Visual diff |
| [O-chan no Oekaki Logic](/titles/o-chan-no-oekaki-logic#save-data) | story_chapter_seq | 21 | 0 to 1 | `1` | – | WRAM diff |
| [Pro Mahjong Kiwame for WonderSwan](/titles/pro-mahjong-kiwame-for-wonderswan#save-data) | level progress | 3 | 0 to 1 | `1` | – | WRAM diff |
| [Ring Infinity](/titles/ring-infinity#save-data) | extra menu unlock B | 7 | 0 to 1 | `1` | – | Visual diff |
| [Rockman EXE N1 Battle](/titles/rockman-exe-n1-battle#save-data) | game save: block number | 8 | 0 to 1 | `1` | – | WRAM diff |
| [Romancing SaGa](/titles/romancing-saga#save-data) | map_state_e05 | 48 | 10 to 0 | `0` | – | WRAM diff |
| [Sangokushi II for WonderSwan](/titles/sangokushi-ii-for-wonderswan#save-data) | hdr_players | 6 | 1 to 2 | `2` | – | Visual diff |
| [SD Gundam G Generation: Mono-Eye Gundams](/titles/sd-gundam-g-generation-mono-eye-gundams#save-data) | clear_flag | 37 | 0 to 1 | `1` | – | WRAM diff |
| [SD Gundam: Operation U.C.](/titles/sd-gundam-operation-u-c#save-data) | resume.scenario | 3 | 1 to 10 | `10` | – | WRAM diff |
| [Senkaiden Ni: TV Animation Senkaiden Houshin Engi Yori](/titles/senkaiden-ni-tv-animation-senkaiden-houshin-engi-yori#save-data) | map id | 17 | 0 to 1 | `1` | – | Visual diff |
| [Shaman King: Asu e no Ishi](/titles/shaman-king-asu-e-no-ishi#save-data) | carryover_flag | 7 | 0 to 65535 | `65535` | – | Visual diff |
| [Super Robot Taisen Compact 3](/titles/super-robot-taisen-compact-3#save-data) | b_cursor_y | 9 | 20 to 21 | `21` | – | Visual diff |
| [Terrors](/titles/terrors#save-data) | last_chapter | 3 | 1 to 2 | `2` | – | WRAM diff |
| [Terrors 2](/titles/terrors-2#save-data) | chapter | 2 | 0 to 12 | `12` | – | Visual diff |
| [Time Bokan Series: Bokan Densetsu: Buta mo Odaterya Doronboo](/titles/time-bokan-series-bokan-densetsu-buta-mo-odaterya-doronboo#save-data) | current episode | 1 | 0 to 1 | `1` | – | Visual diff |
| [Trump Collection 2: Bottom-Up Teki Sekai Isshuu no Tabi](/titles/trump-collection-2-bottom-up-teki-sekai-isshuu-no-tabi#save-data) | country | 6 | 0 to 1 | `1` | – | Visual diff |
| [Trump Collection: Bottom-Up Teki Trump Seikatsu](/titles/trump-collection-bottom-up-teki-trump-seikatsu#save-data) | exp | 5 | 100 to 250 | `250` | – | WRAM diff |
| [Uchuu Senkan Yamato](/titles/uchuu-senkan-yamato#save-data) | f1_days_left | 18 | 369 to 0 | `0` | – | WRAM diff |
| [Wasabi Produce: Street Dancer](/titles/wasabi-produce-street-dancer#save-data) | continue saved | 25 | 0 to 1 | `1` | – | Visual diff |
| [Wild Card](/titles/wild-card#save-data) | last_file | 2 | 1 to 2 | `2` | – | Visual diff |
| [Wizardry Scenario 1: Proving Grounds of the Mad Overlord](/titles/wizardry-scenario-1-proving-grounds-of-the-mad-overlord#save-data) | message_speed | 40 | 9 to 10 | `10` | – | WRAM diff |
| [X: Card of Fate](/titles/x-card-of-fate#save-data) | ward list row | 3 | 7 to 0 | `0` | – | WRAM diff |
| [Digimon Adventure 02: D1 Tamers](/titles/digimon-adventure-02-d1-tamers#save-data) | Player X position | 62 | 11 to 9 in both save copies | `9` | `--all-copies` | Requires `--all-copies` so both save copies are updated together. |

Every other bundled definition decodes and checks saves. Its fields are untested for editing: the game may ignore or reject a changed value, and restoring from a backup has not been checked. Each game's save notes show its editing status.

## Change one value

Change only a value listed under [Tested edits](#tested-edits), passing any option shown there. Other bundled definitions decode and check saves, but their fields are untested for editing: the game may ignore or reject a change, and restoring from a backup has not been checked. Replace `FIELD` with the field index from the table and `VALUE` with the new value, and choose a new path for `OUTPUT`. Keep the original backup for comparison and restoration.

```text
swankit save set "DEFINITION" "INPUT" --field FIELD --value VALUE --output "OUTPUT"
swankit save decode "DEFINITION" "OUTPUT" --json
```

The editor checks declared ranges and value encodings. When the definition lists a copy group and the game expects those copies to agree, `--all-copies` edits the explicitly grouped copies together. The default edit also runs the definition's repair rules. `--no-repair` disables automatic repair while still requiring a usable result. `--skip-validation` bypasses semantic checks and the post-edit usability check, while storage bounds and byte encoding still apply. Use that override only on an experimental copy.

For the [Mobile WonderGate](/titles/mobile-wondergate#save-data) text encoding, add `--no-repair` (with the default repair, the game resets the setting to Automatic). For [Digimon Adventure 02: D1 Tamers](/titles/digimon-adventure-02-d1-tamers#save-data), pass `--all-copies` so both mirrored save copies are updated together.

For the [Tetris Ghost Piece setting](/titles/tetris-save-map), use `0` for `ON` and `1` for `OFF`. Before loading the edited cartridge EEPROM, run the decode command above and confirm that `options.ghost_piece.raw` matches your intended `0` or `1`.

## Worked example with Gather Beat

Use [Swankit v0.1.3](https://github.com/JidouGhost-TL/swankit/releases/tag/v0.1.3) and a copy of the [sample SRAM](/saves/sd-gundam-g-generation-gather-beat/sd-gundam-g-generation-gather-beat.sram) with a battle saved in slot 1. Keep the original backup and any internal EEPROM file in a separate location. The [game page](/titles/sd-gundam-g-generation-gather-beat#save-data) explains the controls.

Run detection and copy the bundled ID for Gather Beat into the two commands in place of GATHER-BEAT-DEFINITION. A save of this size can match multiple games, so choose the Gather Beat entry by name.

```text
swankit detect "original.sram" --json
swankit save decode "GATHER-BEAT-DEFINITION" "original.sram" --json
swankit save set "GATHER-BEAT-DEFINITION" "original.sram" --field 5 --value 34567 --output "edited.sram" --json
```

Field 5 is supply points in slot 1. Use 34567 for this example. The documented maximum is 999999.

Close the emulator, put the edited SRAM copy in its cartridge save location, and cold boot the game. Choose 続きから and look for 34567 under 補給ポイント in slot 1. Load that slot, press START on the tactical map, choose セーブ, select slot 1 and confirm はい. Cold boot again to verify the saved value. To restore, close the emulator, replace the cartridge save with the original backup, and cold boot to verify the original value. Restore any companion save file you originally backed up as well.

## Repair a damaged save

Confirm which medium the backup came from, use the matching definition explicitly, and choose a new output path.

```text
swankit save fix "DEFINITION" "DAMAGED" --output "REPAIRED"
```

Repair can rewrite checksums or redundant records. It does not make an untested edit safe. A same-size export from the wrong medium can pass a named decode or repair. Decode the result, compare it to the original, then test a copy in the game. Game logic can impose additional conditions.

## Check individual records

A single save can hold several checksummed records. Compare the per-record flags in the decoded output before and after an edit. In [Digimon Adventure 02: D1 Tamers](/titles/digimon-adventure-02-d1-tamers), either of two copies can have a matching checksum while the other fails. In [SD Gundam G Generation: Gather Beat](/titles/sd-gundam-g-generation-gather-beat), unused slots in a naturally played save can show failed checks even when a populated slot is valid. Use the game-specific save notes to interpret these flags before deciding whether to repair the file.

For a one-use suspend save, check that the restored file matches the backup byte for byte before booting. Then resume and confirm that the expected scene or game state appears. The game may consume the suspend record and change the file during this check.

[Swankit overview](/guides/swankit) · [Save data](/guides/save-data) · [Glossary](/indexes/glossary)

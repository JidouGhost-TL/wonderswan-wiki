---
id: kaze-no-klonoa-moonlight-museum-save-map
title: "Kaze no Klonoa: Moonlight Museum — Save map"
sidebar_label: "Save map"
slug: /titles/kaze-no-klonoa-moonlight-museum-save-map
---

# Kaze no Klonoa: Moonlight Museum: save map

Part of [Kaze no Klonoa: Moonlight Museum](/titles/kaze-no-klonoa-moonlight-museum#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/kaze-no-klonoa-moonlight-museum/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/kaze-no-klonoa-moonlight-museum/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [cartridge SRAM (32,768 bytes)](/saves/kaze-no-klonoa-moonlight-museum/kaze-no-klonoa-moonlight-museum.sram), [console's built-in EEPROM (128 bytes)](/saves/kaze-no-klonoa-moonlight-museum/kaze-no-klonoa-moonlight-museum.ieep). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** Tested edit: in-vision flag (field 17), 0 to 255, only with a later build (not released yet). Give it as `--value` `255`. Verified via 3-way cold boot (visual screen diff and byte-exact restore). Other values in this save decode and check, but editing them is untested. See [tested edits](/guides/swankit-saves#tested-edits) in the save guide.


## Save layout (60 fields, 21 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| cartridge SRAM | 0000 | 8 | signature | Text 'KLONOA ' (KLONOA plus two spaces). Checked at power-on; if it does not match, the game writes it and wipes 0008-01FF (all saves) | ascii | confirmed |
| cartridge SRAM | 0008 | 38 | unused | Never written by the save code; wiped to zero with the rest of 0008-01FF when the signature is missing | zero | confirmed |
| cartridge SRAM | 0040 | 2 | mid-vision marker | FE FE = a vision in progress can be resumed: the title menu then offers 'continue from the middle of the vision'. Set to 00 00 on game over (lives below zero) and after saving to a file slot; the rest of the record is left in place | u16le magic | confirmed |
| cartridge SRAM | 0042 | 1 | hearts | Health (hearts) for the resumed vision; 3 = full, reset to 3 at vision start and after each lost life, +1 (capped at 3) from heart pickups | u8 | likely |
| cartridge SRAM | 0043 | 1 | lives | Lives left in the vision in progress. Taken from the file record (0161) at vision start (3 on a new game), minus one per lost life; when it goes below zero the marker at 0040 is cleared (game over) and the record is not re-saved | u8 signed | confirmed |
| cartridge SRAM | 0044 | 1 | unused | Stale RAM byte copied into the save: no instruction references it, and the vision-start init writes the bytes around it (hearts, lives, flags) but skips this one | u8 | likely |
| cartridge SRAM | 0045 | 1 | vision flags | Bit flags for the vision in progress: bit 0 and bit 7 come from per-vision ROM tables, bits 1-2 copy two settings bits from the file record (017A); refreshed from the live flags at checkpoints | bitflags | likely |
| cartridge SRAM | 0046 | 2 | restart X | Horizontal position where Klonoa restarts (checkpoint start), from a map-table entry times 16 | u16le | likely |
| cartridge SRAM | 0048 | 2 | restart Y | Vertical position where Klonoa restarts (checkpoint start) | u16le | likely |
| cartridge SRAM | 004a | 2 | taken-object flags | Two bytes of bit flags for one-time pickups already consumed in this vision (first byte heart-type, second bonus-type; bit number from the object data); zeroed at vision start | bitflags | likely |
| cartridge SRAM | 004c | a | checkpoint scroll state | Copy of the screen scroll/camera state at the last checkpoint, restored when the vision resumes (default 00..00, 02 00, FF FF) | bytes/u16le | likely |
| cartridge SRAM | 0056 | 1 | checkpoint taken flags A | Snapshot of the first taken-object byte (004A) at the last checkpoint | u8 | likely |
| cartridge SRAM | 0057 | 1 | checkpoint taken flags B | Snapshot of the second taken-object byte (004B) at the last checkpoint, refreshed from it again on each lost life | u8 | likely |
| cartridge SRAM | 0058 | 1 | checkpoint hearts | Hearts snapshot at the last checkpoint or lost life (always 3: the value is reset to 3 in both cases) | u8 | likely |
| cartridge SRAM | 0059 | 1 | checkpoint lives | Lives snapshot at the last checkpoint or lost life; tracks the lives count (0043) | u8 signed | confirmed |
| cartridge SRAM | 005a | 2 | checkpoint stone bits, low | Low half of the collected-dream-stone bitfield at the last checkpoint (one bit per stone, stones 0-15); exact stone-to-bit mapping not observed | u16le | guessed |
| cartridge SRAM | 005c | 2 | checkpoint stone bits, high | High half of the collected-dream-stone bitfield at the last checkpoint (stones 16-31) | u16le | guessed |
| cartridge SRAM | 005e | 1 | checkpoint dream stones | Dream-stone count at the last checkpoint (snapshot of the in-vision counter) | u8 | likely |
| cartridge SRAM | 005f | 1 | in-vision flag | A flag zeroed at vision start and tested by the in-vision code; never observed nonzero | u8 | guessed |
| cartridge SRAM | 0060 | 1 | entry point | Which entry of the vision to start from (01 = vision start) | u8 | likely |
| cartridge SRAM | 0061 | 1 | vision number | The vision in progress: high digit = world, low digit = vision (11 = VISION 1-1). 61 and 62 are two special visions that never keep a mid-vision record | u8 (two hex digits) | confirmed |
| cartridge SRAM | 0062 | 1e | unused | Past the end of the 32-byte mid-vision record; never written | zero | confirmed |
| cartridge SRAM | 0080 | 40 | file slot 1 | Saved game file 1: marker FE FE then a 60-byte progress record with the same layout as the current-game record at 0140. Empty (zero) in all saves made so far | record | confirmed |
| cartridge SRAM | 00c0 | 40 | file slot 2 | Saved game file 2, same layout as file slot 1 | record | confirmed |
| cartridge SRAM | 0100 | 40 | file slot 3 | Saved game file 3, same layout as file slot 1 | record | confirmed |
| cartridge SRAM | 0140 | 2 | current-game marker | FE FE = the current-game progress record below is valid | u16le magic | confirmed |
| cartridge SRAM | 0142 | 6 | world 1 best dream stones | Best number of dream stones collected in each of visions 1-1 to 1-6 (one byte each, 0-30) | u8 x6 | likely |
| cartridge SRAM | 0148 | 1 | world 1 stone total | Best total of dream stones over world 1 (180 = all) | u8 | likely |
| cartridge SRAM | 0149 | 1 | file number | Which file slot (0-2) this record was last saved to, loaded from, or picked for a new game; the file screens start their cursor here | u8 | confirmed |
| cartridge SRAM | 014a | 6 | world 2 best dream stones | Best dream stones for visions 2-1 to 2-6 | u8 x6 | likely |
| cartridge SRAM | 0150 | 1 | world 2 stone total | Best total of dream stones over world 2 | u8 | likely |
| cartridge SRAM | 0151 | 1 | progress | Furthest vision unlocked: high digit world, low digit vision (11 = 1-1 at a new game); FF = all main visions cleared. Shown on the file screen | u8 (two hex digits) | confirmed |
| cartridge SRAM | 0152 | 6 | world 3 best dream stones | Best dream stones for visions 3-1 to 3-6 | u8 x6 | likely |
| cartridge SRAM | 0158 | 1 | world 3 stone total | Best total of dream stones over world 3 | u8 | likely |
| cartridge SRAM | 0159 | 1 | completion flags | Bits 0-4: world 1-5 has all 180 dream stones; bit 5: set once the extra visions are cleared | bitflags | likely |
| cartridge SRAM | 015a | 6 | world 4 best dream stones | Best dream stones for visions 4-1 to 4-6 | u8 x6 | likely |
| cartridge SRAM | 0160 | 1 | world 4 stone total | Best total of dream stones over world 4 | u8 | likely |
| cartridge SRAM | 0161 | 1 | lives carried | Lives carried between visions; becomes the lives count at the next vision start. 3 at a new game. Shown on the file screen | u8 | confirmed |
| cartridge SRAM | 0162 | 6 | world 5 best dream stones | Best dream stones for visions 5-1 to 5-6 | u8 x6 | likely |
| cartridge SRAM | 0168 | 1 | world 5 stone total | Best total of dream stones over world 5 | u8 | likely |
| cartridge SRAM | 0169 | 1 | extra visions cleared | Bit n set = extra vision 6-(n+1) cleared; the file screen shows how many of the bits are set. The all-extra-clear reward checks for exactly 0x1F (five bits) | bitflags | likely |
| cartridge SRAM | 016a | 6 | extra-vision best stones | Best dream stones for the extra visions | u8 x6 | likely |
| cartridge SRAM | 0170 | 1 | extra-vision stone total | Best total of dream stones over the extra visions | u8 | likely |
| cartridge SRAM | 0171 | 1 | last vision played | Number of the vision played last (same coding as 0061) | u8 (two hex digits) | likely |
| cartridge SRAM | 0172 | 4 | best time, vision 61 | Best clear time of special vision 61, in frames (75 per second) as a 32-bit value stored high word first; new game value 270000 = 60:00 | u16le hi, u16le lo | likely |
| cartridge SRAM | 0176 | 4 | best time, vision 62 | Best clear time of special vision 62, same coding as 0172 | u16le hi, u16le lo | likely |
| cartridge SRAM | 017a | 1 | settings bits | Bits 0-2: game setting bits saved with the file (bits 1-2 are copied into the vision flags at 0045); individual bit meanings not pinned down | bitflags | likely |
| cartridge SRAM | 017b | 1 | unused | Zeroed by the new-game init (tail of its clear loop); never used | zero | likely |
| cartridge SRAM | 017c | 2 | uninitialized tail | Not covered by the new-game clear loop: whatever was in RAM is copied verbatim; 0 in practice because boot clears all RAM | bytes | likely |
| cartridge SRAM | 017e | 2 | unused | Past the end of the record (marker + 60 bytes); never written | zero | confirmed |
| cartridge SRAM | 0180 | 80 | unused | Inside the wiped area but never written | zero | confirmed |
| cartridge SRAM | 0200 | 1e00 | unused | Rest of the 8 KB cartridge window; never touched (no code access; not a mirror of lower data) | zero | confirmed |
| cartridge SRAM | 2000 | 6000 | beyond cartridge | Bytes past the 8 KB window in 32 KB emulator images; never touched | zero | confirmed |
| built-in EEPROM | 0000 | 7 | shared-table ages | Age of each slot in a table that several games share in the console's built-in memory: byte N is the age of slot N+1 (this game is slot 1, byte 0); 0 = just used, rising to 6. Written on every power-on | u8 x7 | confirmed |
| built-in EEPROM | 0007 | 1 | header padding | High byte of header word 3; always 0 | u8 | likely |
| built-in EEPROM | 0008 | 4 | shared-table reserved | Header words 4-5 between the ages and the first entry; never touched | bytes | likely |
| built-in EEPROM | 000c | 2 | game key | Key of this game's entry in the shared table (0001) | u16le | confirmed |
| built-in EEPROM | 000e | a | game entry data | Ten bytes starting with version tag 03 (checked on boot; any other value rewrites the defaults from ROM). Copied from ROM; purpose not found | bytes | likely |
| built-in EEPROM | 0018 | 48 | other games' entries | Slots 2-7 of the shared table (other games' keys and data); all zero here | bytes | likely |
| built-in EEPROM | 0060 | 20 | not this game's | Outside the shared table; pre-existing console data, identical before the game ever ran; nothing in the code reads or writes it | bytes | confirmed |

## Saved fields (7)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10000-10007 | 8 | sram_signature | code 4000:F2BE; first-boot diff; boot-time reads pc 4000:F2D7 | 4000:F2BE |
| SRAM window 0x10040-10041 | 2 | sram_midvision_marker | code 4000:F34F/F3DF/F3FC; set/cleared diffs | 4000:F332,4000:F3FC |
| SRAM window 0x10042-10061 | 32 | sram_midvision_record | code 4000:F332 ax=0; boot-time reads pc 4000:F32A | 4000:F332 |
| SRAM window 0x10080-100bf | 64 | sram_file_slot1 | code 4000:F332/F302 ax=1; always empty | 4000:F332 |
| SRAM window 0x100c0-100ff | 64 | sram_file_slot2 | code ax=2 | 4000:F332 |
| SRAM window 0x10100-1013f | 64 | sram_file_slot3 | code ax=3 | 4000:F332 |
| SRAM window 0x10140-1017f | 64 | sram_current_game | code ax=4 (save 4000:24AA; loads 4000:101B,265B,294B); vision-start diff | 4000:F332 |

## Game code that changes saved values (47)

| Address | Name | Updates |
|---|---|---|
| 4000:F2BE | sram_check_signature | sram_signature,  wipe 10008-101ff |
| 4000:F302 | sram_load_block | RAM 13e0.. (ax=0,  caller di/cx) or 01480-014bb (ax=1..4) |
| 4000:F332 | sram_save_block | sram 10040+ax*40h: FEFE + payload (ax=1..4: 1480/1Eh words; ax=0: caller si/cx) |
| 4000:F360 | file_slot_scan | RAM 1316-1319 (slot used),  131a (count),  1332+ (file screen rows) |
| 4000:F3DF | midvision_valid | returns 1 when 10040 = FEFE |
| 4000:F3FC | midvision_clear | sram_midvision_marker = 0 |
| 4000:F940 | file_save_to_slot | 01487,  file slot [131c]+1; clears mid marker; rescans |
| 4000:F77F | file_load_from_slot | 01480 record,  012d8 = progress:01 |
| 4000:F75C | file_erase_slot | 01487,  slot marker = 0 (body left) |
| 4000:F627 | load_screen_machine | screen state 131e,  cursor 131c |
| 4000:F88E | save_screen_machine | screen state 131e |
| 4000:F60B | load_screen_driver | returns 0/1/2 by state (done at 5/6) |
| 4000:F86B | save_screen_driver | returns 0/1/2 by state |
| 4000:F410 | load_screen_init | mode 12df,  cursor (first empty slot if mode!=0 else [1487]) |
| 4000:F434 | save_screen_init | cursor = [1487],  state/anim vars zeroed |
| 4000:AD25 | new_game_init_record | 01480-014b9 (zero; times 270000; lives 3; progress 11) |
| 4000:AD5F | vision_clear_update | 148f, 149f, 1480 stone table, 1497, 14a7, 14af, 14b0-14b8 |
| 4000:AF67 | vision_start_init | 13e0-13ff (hearts 3,  lives from 149f,  restart pos,  defaults; skips 13e2) |
| 4000:2409 | vision_start_and_save | 13fe (from 12d8),  13e3 flag bits; saves blocks 0+4; timer zero |
| 4000:25F8 | checkpoint_save | B0BB snapshot; saves block 0 (not 61/62); 12d8 snapshot |
| 4000:2641 | midvision_resume | 13e0 (block 0),  1480 (block 4),  B11A restore,  timer zero |
| 4000:2762 | lose_life | 13e1 dec,  13e0=3,  13f5-13f7 snapshots; saves block 0 or clears marker on game over |
| 4000:B0BB | checkpoint_copy | 13ea-13f7 (scroll,  taken,  stone bits/count,  hearts/lives),  13e3 merge |
| 4000:B11A | checkpoint_restore | 13d0-13e1, 13da-13df from 13ea-13f7 |
| 4000:AC60 | ieep_register_game | internal EEPROM entry key 1 (bytes 0c-17),  ages 00-06 |
| 4000:EA06 | ieep_find_slot | CX = slot (1-based) or AX=2 if key missing |
| 4000:EA31 | ieep_touch_ages | header ages LRU update (bytes 00-06) |
| 4000:EAC8 | ieep_alloc_slot | picks a slot for a new key (oldest age) |
| 4000:EB31 | ieep_read_words | buffer DX = 5 words of slot CX |
| 4000:EB54 | ieep_write_entry | internal EEPROM words 6*slot..6*slot+5 |
| 4000:EB82 | ieep_read_word | DX = word BX |
| 4000:EBAF | ieep_write_word | word BX = DX |
| 4000:E9D0 | ieep_read_entry | buffer 12ca; carry if key missing |
| 4000:E9E6 | ieep_write_entry_slot | entry key BX from buffer DX |
| 4000:0229 | main_dispatch | jump via table 4000:B5A2[1380](1380) |
| 4000:1616 | title_menu | menu: AD25 init,  F3DF/F360 tests,  choice table 15FD -> new/file/resume |
| 4000:21CE | post_clear_next | routes to save screen (11) after clears; advances 13fe/12d8 |
| 4000:1835 | worldmap_start_vision | 13de=0,  13fe=12d8; routes to vision start (3) |
| 4000:187D | save_screen_driver | F86B loop until done |
| 4000:18EE | file_screen_driver | F410 mode init + F60B loop; routes load->2/new->10 |
| 4000:ACD0 | map_setup_for_vision | 13c4/13c6 map segment/pointer from vision number |
| 4000:A89E | collect_item | stone bits OR (13da/13dc),  count ADD (13de) |
| 4000:A942 | bonus_pickup | taken bit in 13e9; +1 life if &lt; 99 |
| 4000:A9B6 | heart_pickup | taken bit in 13e8; +1 heart capped at 3 |
| 4000:C703 | stone_hud_counter | display counter 13df follows 13de |
| 4000:AF03 | time_display_packed | BCD-ish minutes/seconds in AX/BX/CX from DX:AX frames |
| 4000:01D9 | reset | RAM clear,  AC60,  F2BE,  dispatch 8 |

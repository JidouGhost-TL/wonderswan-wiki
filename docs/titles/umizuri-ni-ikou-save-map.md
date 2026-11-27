---
id: umizuri-ni-ikou-save-map
title: "Umizuri ni Ikou! — Save map"
sidebar_label: "Save map"
slug: /titles/umizuri-ni-ikou-save-map
---

# Umizuri ni Ikou!: save map

Part of [Umizuri ni Ikou!](/titles/umizuri-ni-ikou#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Save format files:** [save.h](/formats/umizuri-ni-ikou/save.h) (C structs of the whole save, every field commented) and [parse_save.py](/formats/umizuri-ni-ikou/parse_save.py) (Python 3.11+, no dependencies: `python3 parse_save.py <save file>` prints every field as JSON. There is no checksum; `--fix <in> <out>` does nothing to the save data and copies it unchanged to a new output file, and refuses to overwrite the input). Licence: MIT OR Apache-2.0.
**Sample save file:** [console's built-in EEPROM (128 bytes)](/saves/umizuri-ni-ikou/umizuri-ni-ikou.ieep). A real save, made by playing the game the normal way and checked by switching the game off and on. Load it as the game's save memory in your emulator or flash cart; it is a raw copy, the same size as the chip.

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Save layout (16 fields, 12 confirmed)

Where each value sits in the save memory itself, worked out from a real save made by playing. **Certainty:** *confirmed* = shown by comparing saves and by the game code; *likely* = one of the two; *guessed* = inferred. Offsets are hexadecimal from the start of the chip; sizes are in bytes. Unknown areas are listed, not hidden.

| Memory | Offset | Size | Field | Meaning | Format | Certainty |
|---|---|---|---|---|---|---|
| built-in EEPROM | 0000 | 7 | shared-table ages | Age of each of the seven entries in a table that several games share in the console's built-in memory (one byte per entry, entry 1 first): 0 = most recently used, up to 6. When all are 0 they are first set to 6. Updated whenever this game saves or loads | u8 x7 | confirmed |
| built-in EEPROM | 0007 | 1 | table header spare byte | Read and written back unchanged with the ages; never set by this game | u8 | confirmed |
| built-in EEPROM | 0008 | 4 | header padding | Gap between the header and the first entry; never touched by the table code | zero | confirmed |
| built-in EEPROM | 000c | 2 | game key | Key that marks this game's entry in the shared table: 000A. The game scans entries 1-7 for this key; on the first save it takes the oldest entry (here entry 1, bytes 000C-0017) | u16le | confirmed |
| built-in EEPROM | 000e | 7 | progress record | The player's progress packed into 56 bits, stored plain (not scrambled). The first of the 7 bytes is the most significant; the rows below give its parts. The 10-character password the game shows is computed from these bytes | packed bits, big-endian | confirmed |
| built-in EEPROM | 0014 | 1 (bits 0-4) | password key | Random number 8-31 picked each time the save menu is opened; it scrambles the shown password so the same progress gives different passwords. Passwords with a key below 8 are refused | u5 | confirmed |
| built-in EEPROM | 0014 | 1 (bits 5-7) | stage | Current stage: 0-3 = stages 1-4, 4 = special stage | u3 | confirmed |
| built-in EEPROM | 0011 | 3 (bits 8-31) | catch record, current stage | Twelve 2-bit values, one per fish (or monster) of the current stage in the stage's own list order: 0 = never caught, 1-3 = best catch grade so far. Fish 1-4 in the last byte (low bits first), 5-8 in the middle byte, 9-12 in the first byte. Records for other stages are not kept | u2 x12 | confirmed |
| built-in EEPROM | 000f | 2 (bits 32-37) | items | Six flags, one per item owned (3F = all six). Clearing a stage gives one random item not yet owned; using some items clears their flag | bitflags u6 | confirmed |
| built-in EEPROM | 000f | 2 (bits 38-45) | unknown value | 8 bits packed between the items and the special-stage counter. Cleared when a new game starts; no other writer exists anywhere in the game. Zero in every save and every published password | u8 | guessed |
| built-in EEPROM | 000e | 2 (bits 46-53) | special-stage counter | Two-digit counter shown on screen. Each stage clear adds a bonus worked out from the grades of fish caught (a top-grade catch counts 1, middle 1/2, small 1/3); set to 10 when the special stage is picked directly; counts down during the special stage, which ends at 0 | u8 | likely |
| built-in EEPROM | 000e | 1 (bits 54-55) | padding | Two zero bits at the top of the record | zero | confirmed |
| built-in EEPROM | 0015 | 2 | unused | Copied from two save-buffer bytes that no code fills; always 0 | zero | likely |
| built-in EEPROM | 0017 | 1 | valid marker | AA when the entry holds a saved password. On load the game shows the stored password only if this byte is AA | u8 const | confirmed |
| built-in EEPROM | 0018 | 72 | other shared-table entries | Entries 2-7 of the shared table (12 bytes each), free for other games; this game only uses one entry | bytes | confirmed |
| built-in EEPROM | 0060 | 32 | console owner data | The console owner's name and details set up in the console's own menu; not written or read by this game | bytes | likely |

## Saved fields (6)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| ieep:0000 | 8 | ieep_table_ages | decomp ieep_update_ages_3ef1/ieep_pick_oldest_3f88; diff blank->save | f000:3ef1 (via f000:406f) |
| ieep:0008 | 4 | ieep_header_pad | diff: always 0 in all 114 images | (none) |
| ieep:000c | 2 | ieep_umizuri_key | decomp ieep_write_entry_4014/ieep_find_key_3ec6; diff | f000:4014 |
| ieep:000e | 7 | ieep_progress_record | decomp pack/unpack/make_password; 3 screenshot matches; 7 password round-trips | f000:4014 |
| ieep:0015 | 2 | ieep_unused | decomp save_password_7e1d (10-byte buffer, 7+1 set); diff | f000:4014 |
| ieep:0017 | 1 | ieep_valid_marker | decomp save_password_7e1d/title_continue_9f4d; diff | f000:4014 |

## Game code that changes saved values (43)

| Address | Name | Updates |
|---|---|---|
| f000:3d60 | ieep_far_entry | far thunk into the dispatcher |
| f000:3da7 | ieep_table_dispatch | dispatches 0-11 (0-9 owner data,  0A load,  0B save) |
| f000:3ea6 | ieep_table_save | ieep entry + ages |
| f000:3e90 | ieep_table_load | dx 10-byte buffer + ages |
| f000:3ec6 | ieep_find_key | bx = entry 1-7 or not-found |
| f000:3ef1 | ieep_update_ages | ieep_table_ages |
| f000:3f88 | ieep_pick_oldest | bx = first max-age entry |
| f000:4014 | ieep_write_entry | ieep key + 5 data words |
| f000:3ff1 | ieep_read_entry | dx 10-byte buffer |
| f000:4042 | ieep_read_word | dx = word |
| f000:406f | ieep_write_word | ieep word |
| f000:7e1d | save_password | save_buffer[9]=AA,  ieep entry |
| f000:53a8 | save_confirm_site1 | nothing or save_password |
| f000:5aa8 | save_confirm_site2 | nothing or save_password |
| f000:59d4 | save_menu_setup | save_buffer refresh |
| f000:7dff | load_password | 08a2-08ab (record + marker shadow) |
| f000:9f4d | title_continue | password entry screen pre-fill |
| f000:a65f | pack_progress | pw_bits 08a2-08a8 then save copies |
| f000:a72b | copy_record_to_save | save_buffer 0e9e-0ea4,  backup 0f07 |
| f000:a74f | restore_save_buffer | save_buffer 0e9e-0ea4 |
| f000:a5c1 | make_password_text | 0e6a-0e73 password chars; destroys pw_bits |
| f000:a76d | shift_in_lsb | pw_bits (top-fed,  LSB first) |
| f000:aa03 | shift_in_msb | pw_bits (top-fed,  MSB first) |
| f000:aa2e | shift_out | unpacked value; pw_bits shifted |
| f000:a795 | shift_out_digit | 6-bit digit; pw_bits shifted |
| f000:a80e | decode_password | pw_bits then RAM fields (via a917); 1/0 |
| f000:a917 | unpack_progress | 0e80,  grades,  0e24,  0e28,  0e2b,  0e26 (recomputed) |
| f000:555c | get_stage_catch | (return grade 0-3) |
| f000:5579 | set_stage_catch | grades (OR bits) |
| f000:552a | grade_of_species | (return grade 0-3) |
| f000:5454 | record_catch | grades,  0e25,  0e26,  0e27,  0e2c |
| f000:f46d | stage_clear_bonus | 0e2a,  0e2b (+= bonus n3+n2/2+n1/3) |
| f000:e4b5 | stage_clear | 0e80 (+1),  0e24 (random new item) |
| f000:2dde | stage_choices | 0e80 = 0..4; 0e2b = 10 for special |
| f000:8ee6 | special_countdown | 0e2b (-1,  clamp 0) |
| f000:7b2d | new_game_clear | 0e24,  0e28-0e2b,  0e2d block,  0e25 |
| f000:520e | item_consume | 0e24 (set path f000:5221) |
| f000:6542 | item_clear_use | 0e24 &= ~(1&lt;&lt;item) |
| f000:5834 | item_clear_bit5 | 0e24 &= ~0x20 |
| f000:f382 | item_clear_bit4 | 0e24 &= ~0x10 |
| f000:db58 | random_word | (return random) |
| f000:8836 | counter_display | 2-digit counter display |
| f000:8ab6 | counter_display2 | 2-digit counter display |

---
id: kidou-senshi-gundam-vol-3-a-baoa-qu-save-map
title: "Kidou Senshi Gundam Vol. 3: A Baoa Qu — Save map"
sidebar_label: "Save map"
slug: /titles/kidou-senshi-gundam-vol-3-a-baoa-qu-save-map
---

# Kidou Senshi Gundam Vol. 3: A Baoa Qu: save map

Part of [Kidou Senshi Gundam Vol. 3: A Baoa Qu](/titles/kidou-senshi-gundam-vol-3-a-baoa-qu#save-data); all games: [Home](/), [Save data](/guides/save-data).

Mapped saved fields, with their CPU addresses or save-memory offsets where recorded, their sizes in bytes, names and meanings. A working address can be in internal RAM or in the cartridge's SRAM window; it is separate from the save-file offset. Names come from how the game's code uses the field; names marked *(guessed)* are inferred from the code that writes them. Addresses like `c000:4532` point to the game code that uses the field ([how to read addresses](/indexes/glossary#addresses-c0002837-0x0500-0x32078a)).

**Editing status:** [Swankit](/guides/swankit-saves) can decode and check this save. Editing it is untested: the game may ignore or reject a changed value, and restoring from a backup has not been checked.


## Saved fields (456)

This count is the number of mapped field rows, not the number of bytes. Writers are shown as code addresses where known; otherwise a number gives the count of recorded writer routines, with zero meaning none was recorded. EEPROM offsets refer to the named save memory, not CPU addresses. CPU addresses 0x10000–0x1ffff are the cartridge SRAM window, not internal RAM.

| Location | Size | Name | Meaning | Writer routines or count |
|---|---|---|---|---|
| SRAM window 0x10000-1002f | 48 | sram_0000 | - | 1 |
| SRAM window 0x10030 | 1 | sram_0030 | - | 2 |
| SRAM window 0x10031-10036 | 6 | sram_0031 | - | 1 |
| SRAM window 0x10037 | 1 | sram_0037 | - | 1 |
| SRAM window 0x10038-1006a | 51 | sram_0038 | - | 1 |
| SRAM window 0x1006b-1006c | 2 | sram_006b | - | 1 |
| SRAM window 0x1006d-10077 | 11 | sram_006d | - | 1 |
| SRAM window 0x10078-10079 | 2 | sram_0078 | - | 1 |
| SRAM window 0x1007a-10214 | 411 | sram_007a | - | 1 |
| SRAM window 0x10215 | 1 | sram_0215 | - | 1 |
| SRAM window 0x10216-10217 | 2 | sram_0216 | - | 0 |
| SRAM window 0x10218 | 1 | sram_0218 | - | 0 |
| SRAM window 0x10219 | 1 | sram_0219 | - | 0 |
| SRAM window 0x1021a | 1 | sram_021a | - | 0 |
| SRAM window 0x1021b-102f1 | 215 | sram_021b | - | 0 |
| SRAM window 0x102f2-102f3 | 2 | sram_02f2 | - | 2 |
| SRAM window 0x102f4-111db | 3816 | sram_02f4 | - | 2 |
| SRAM window 0x111dc | 1 | sram_11dc | - | 2 |
| SRAM window 0x111dd | 1 | sram_11dd | - | 2 |
| SRAM window 0x111de | 1 | sram_11de | - | 2 |
| SRAM window 0x111df | 1 | sram_11df | - | 2 |
| SRAM window 0x111e0-111e1 | 2 | sram_11e0 | - | 1 |
| SRAM window 0x111e2-111e3 | 2 | sram_11e2 | - | 1 |
| SRAM window 0x111e4-111e5 | 2 | sram_11e4 | - | 1 |
| SRAM window 0x111e6-111e7 | 2 | sram_11e6 | - | 1 |
| SRAM window 0x111e8-111ef | 8 | sram_11e8 | - | 10 |
| SRAM window 0x111f0 | 1 | sram_11f0 | - | 4 |
| SRAM window 0x111f1-11205 | 21 | sram_11f1 | - | 9 |
| SRAM window 0x11206-11207 | 2 | sram_1206 | - | 2 |
| SRAM window 0x11208 | 1 | sram_1208 | - | 3 |
| SRAM window 0x11209-11210 | 8 | sram_1209 | - | 21 |
| SRAM window 0x11211 | 1 | sram_1211 | - | 1 |
| SRAM window 0x11212-1122a | 25 | sram_1212 | - | 3 |
| SRAM window 0x1122b | 1 | sram_122b | - | 1 |
| SRAM window 0x1122c-1122e | 3 | sram_122c | - | 1 |
| SRAM window 0x1122f | 1 | sram_122f | - | 3 |
| SRAM window 0x11230-1123e | 15 | sram_1230 | - | 1 |
| SRAM window 0x1123f-11240 | 2 | sram_123f | - | 1 |
| SRAM window 0x11241 | 1 | sram_1241 | - | 1 |
| SRAM window 0x11242 | 1 | sram_1242 | - | 2 |
| SRAM window 0x11243-11298 | 86 | sram_1243 | - | 46 |
| SRAM window 0x11299-1129a | 2 | sram_1299 | - | 1 |
| SRAM window 0x1129b-1129c | 2 | sram_129b | - | 1 |
| SRAM window 0x1129d-1159a | 766 | sram_129d | - | 58 |
| SRAM window 0x1159b | 1 | sram_159b | - | 2 |
| SRAM window 0x1159c-115ab | 16 | sram_159c | - | 8 |
| SRAM window 0x115ac | 1 | sram_15ac | - | 0 |
| SRAM window 0x115ad-115b4 | 8 | sram_15ad | - | 0 |
| SRAM window 0x115b5 | 1 | sram_15b5 | - | 0 |
| SRAM window 0x115b6-115cb | 22 | sram_15b6 | - | 5 |
| SRAM window 0x115cc | 1 | sram_15cc | - | 1 |
| SRAM window 0x115cd-11d03 | 1847 | sram_15cd | - | 93 |
| SRAM window 0x11d04-11d05 | 2 | sram_1d04 | - | 0 |
| SRAM window 0x11d06-11d07 | 2 | sram_1d06 | - | 0 |
| SRAM window 0x11d08-11d09 | 2 | sram_1d08 | - | 0 |
| SRAM window 0x11d0a-11d0f | 6 | sram_1d0a | - | 0 |
| SRAM window 0x11d10-11d11 | 2 | sram_1d10 | - | 4 |
| SRAM window 0x11d12-11d13 | 2 | sram_1d12 | - | 6 |
| SRAM window 0x11d14-11d15 | 2 | sram_1d14 | - | 3 |
| SRAM window 0x11d16-11d17 | 2 | sram_1d16 | - | 6 |
| SRAM window 0x11d18-11d19 | 2 | sram_1d18 | - | 4 |
| SRAM window 0x11d1a-11d1b | 2 | sram_1d1a | - | 6 |
| SRAM window 0x11d1c-11d1d | 2 | sram_1d1c | - | 3 |
| SRAM window 0x11d1e | 1 | sram_1d1e | - | 7 |
| SRAM window 0x11d1f | 1 | sram_1d1f | - | 1 |
| SRAM window 0x11d20 | 1 | sram_1d20 | - | 3 |
| SRAM window 0x11d21 | 1 | sram_1d21 | - | 4 |
| SRAM window 0x11d22 | 1 | sram_1d22 | - | 5 |
| SRAM window 0x11d23 | 1 | sram_1d23 | - | 3 |
| SRAM window 0x11d24-11d25 | 2 | sram_1d24 | - | 1 |
| SRAM window 0x11d26 | 1 | sram_1d26 | - | 0 |
| SRAM window 0x11d27 | 1 | sram_1d27 | - | 2 |
| SRAM window 0x11d28 | 1 | sram_1d28 | - | 0 |
| SRAM window 0x11d29 | 1 | sram_1d29 | - | 3 |
| SRAM window 0x11d2a | 1 | sram_1d2a | - | 1 |
| SRAM window 0x11d2b-11d2c | 2 | sram_1d2b | - | 1 |
| SRAM window 0x11d2d-11d2e | 2 | sram_1d2d | - | 1 |
| SRAM window 0x11d2f-11e02 | 212 | sram_1d2f | - | 18 |
| SRAM window 0x11e03 | 1 | sram_1e03 | - | 3 |
| SRAM window 0x11e04 | 1 | sram_1e04 | - | 1 |
| SRAM window 0x11e05-11e06 | 2 | sram_1e05 | - | 1 |
| SRAM window 0x11e07-11e08 | 2 | sram_1e07 | - | 1 |
| SRAM window 0x11e09-11edc | 212 | sram_1e09 | - | 18 |
| SRAM window 0x11edd | 1 | sram_1edd | - | 2 |
| SRAM window 0x11ede-11ee0 | 3 | sram_1ede | - | 0 |
| SRAM window 0x11ee1-11ee2 | 2 | sram_1ee1 | - | 15 |
| SRAM window 0x11ee3 | 1 | sram_1ee3 | - | 4 |
| SRAM window 0x11ee4 | 1 | sram_1ee4 | - | 3 |
| SRAM window 0x11ee5 | 1 | sram_1ee5 | - | 1 |
| SRAM window 0x11ee6 | 1 | sram_1ee6 | - | 2 |
| SRAM window 0x11ee7 | 1 | sram_1ee7 | - | 1 |
| SRAM window 0x11ee8-11ee9 | 2 | sram_1ee8 | - | 0 |
| SRAM window 0x11eea | 1 | sram_1eea | - | 5 |
| SRAM window 0x11eeb | 1 | sram_1eeb | - | 6 |
| SRAM window 0x11eec | 1 | sram_1eec | - | 3 |
| SRAM window 0x11eed | 1 | sram_1eed | - | 9 |
| SRAM window 0x11eee | 1 | sram_1eee | - | 2 |
| SRAM window 0x11eef | 1 | sram_1eef | - | 2 |
| SRAM window 0x11ef0-11ef1 | 2 | sram_1ef0 | - | 1 |
| SRAM window 0x11ef2 | 1 | sram_1ef2 | - | 0 |
| SRAM window 0x11ef3-11ef4 | 2 | sram_1ef3 | - | 1 |
| SRAM window 0x11ef5-11ef6 | 2 | sram_1ef5 | - | 1 |
| SRAM window 0x11ef7-11ef8 | 2 | sram_1ef7 | - | 1 |
| SRAM window 0x11ef9-11efa | 2 | sram_1ef9 | - | 1 |
| SRAM window 0x11efb-11efc | 2 | sram_1efb | - | 1 |
| SRAM window 0x11efd-12105 | 521 | sram_1efd | - | 4 |
| SRAM window 0x12106 | 1 | sram_2106 | - | 1 |
| SRAM window 0x12107-12108 | 2 | sram_2107 | - | 2 |
| SRAM window 0x12109 | 1 | sram_2109 | - | 1 |
| SRAM window 0x1210a-1210b | 2 | sram_210a | - | 2 |
| SRAM window 0x1210c | 1 | sram_210c | - | 1 |
| SRAM window 0x1210d-1210f | 3 | sram_210d | - | 2 |
| SRAM window 0x12110-12111 | 2 | sram_2110 | - | 3 |
| SRAM window 0x12112-12113 | 2 | sram_2112 | - | 3 |
| SRAM window 0x12114-12117 | 4 | sram_2114 | - | 0 |
| SRAM window 0x12118-12119 | 2 | sram_2118 | - | 16 |
| SRAM window 0x1211a-1211b | 2 | sram_211a | - | 11 |
| SRAM window 0x1211c-1211d | 2 | sram_211c | - | 13 |
| SRAM window 0x1211e-1211f | 2 | sram_211e | - | 7 |
| SRAM window 0x12120 | 1 | sram_2120 | - | 0 |
| SRAM window 0x12121 | 1 | sram_2121 | - | 2 |
| SRAM window 0x12122 | 1 | sram_2122 | - | 3 |
| SRAM window 0x12123 | 1 | sram_2123 | - | 17 |
| SRAM window 0x12124 | 1 | sram_2124 | - | 3 |
| SRAM window 0x12125 | 1 | sram_2125 | - | 1 |
| SRAM window 0x12126 | 1 | sram_2126 | - | 2 |
| SRAM window 0x12127-12128 | 2 | sram_2127 | - | 1 |
| SRAM window 0x12129 | 1 | sram_2129 | - | 5 |
| SRAM window 0x1212a | 1 | sram_212a | - | 9 |
| SRAM window 0x1212b | 1 | sram_212b | - | 1 |
| SRAM window 0x1212c | 1 | sram_212c | - | 2 |
| SRAM window 0x1212d | 1 | sram_212d | - | 4 |
| SRAM window 0x1212e | 1 | sram_212e | - | 4 |
| SRAM window 0x1212f | 1 | sram_212f | - | 1 |
| SRAM window 0x12130 | 1 | sram_2130 | - | 3 |
| SRAM window 0x12131 | 1 | sram_2131 | - | 0 |
| SRAM window 0x12132-12133 | 2 | sram_2132 | - | 0 |
| SRAM window 0x12134-12135 | 2 | sram_2134 | - | 55 |
| SRAM window 0x12136-12137 | 2 | sram_2136 | - | 8 |
| SRAM window 0x12138 | 1 | sram_2138 | - | 3 |
| SRAM window 0x12139 | 1 | sram_2139 | - | 1 |
| SRAM window 0x1213a | 1 | sram_213a | - | 1 |
| SRAM window 0x1213b-1214a | 16 | sram_213b | - | 0 |
| SRAM window 0x1214b-1214c | 2 | sram_214b | - | 3 |
| SRAM window 0x1214d-1214e | 2 | sram_214d | - | 2 |
| SRAM window 0x1214f-12150 | 2 | sram_214f | - | 2 |
| SRAM window 0x12151-12152 | 2 | sram_2151 | - | 2 |
| SRAM window 0x12153-12154 | 2 | sram_2153 | - | 2 |
| SRAM window 0x12155-12156 | 2 | sram_2155 | - | 3 |
| SRAM window 0x12157-12158 | 2 | sram_2157 | - | 3 |
| SRAM window 0x12159-1215a | 2 | sram_2159 | - | 3 |
| SRAM window 0x1215b-1215c | 2 | sram_215b | - | 3 |
| SRAM window 0x1215d-1215e | 2 | sram_215d | - | 3 |
| SRAM window 0x1215f-12160 | 2 | sram_215f | - | 3 |
| SRAM window 0x12161-12162 | 2 | sram_2161 | - | 3 |
| SRAM window 0x12163-12164 | 2 | sram_2163 | - | 3 |
| SRAM window 0x12165-12168 | 4 | sram_2165 | - | 0 |
| SRAM window 0x12169-1216a | 2 | sram_2169 | - | 7 |
| SRAM window 0x1216b-1216c | 2 | sram_216b | - | 7 |
| SRAM window 0x1216d-1216e | 2 | sram_216d | - | 5 |
| SRAM window 0x1216f-12170 | 2 | sram_216f | - | 5 |
| SRAM window 0x12171-12174 | 4 | sram_2171 | - | 0 |
| SRAM window 0x12175-12176 | 2 | sram_2175 | - | 1 |
| SRAM window 0x12177-12178 | 2 | sram_2177 | - | 1 |
| SRAM window 0x12179-1217a | 2 | sram_2179 | - | 1 |
| SRAM window 0x1217b-1217c | 2 | sram_217b | - | 1 |
| SRAM window 0x1217d-1217e | 2 | sram_217d | - | 0 |
| SRAM window 0x1217f-12180 | 2 | sram_217f | - | 0 |
| SRAM window 0x12181-12182 | 2 | sram_2181 | - | 0 |
| SRAM window 0x12183-12184 | 2 | sram_2183 | - | 0 |
| SRAM window 0x12185 | 1 | sram_2185 | - | 4 |
| SRAM window 0x12186-1219e | 25 | sram_2186 | - | 15 |
| SRAM window 0x1219f | 1 | sram_219f | - | 4 |
| SRAM window 0x121a0-121d2 | 51 | sram_21a0 | - | 15 |
| SRAM window 0x121d3 | 1 | sram_21d3 | - | 7 |
| SRAM window 0x121d4-121d5 | 2 | sram_21d4 | - | 1 |
| SRAM window 0x121d6-121d7 | 2 | sram_21d6 | - | 1 |
| SRAM window 0x121d8-121ef | 24 | sram_21d8 | - | 2 |
| SRAM window 0x121f0-121f1 | 2 | sram_21f0 | - | 1 |
| SRAM window 0x121f2-121f3 | 2 | sram_21f2 | - | 1 |
| SRAM window 0x121f4-121f5 | 2 | sram_21f4 | - | 1 |
| SRAM window 0x121f6-121f7 | 2 | sram_21f6 | - | 1 |
| SRAM window 0x121f8-1225b | 100 | sram_21f8 | - | 13 |
| SRAM window 0x1225c | 1 | sram_225c | - | 6 |
| SRAM window 0x1225d | 1 | sram_225d | - | 1 |
| SRAM window 0x1225e-122db | 126 | sram_225e | - | 27 |
| SRAM window 0x122dc | 1 | sram_22dc | - | 4 |
| SRAM window 0x122dd-123ab | 207 | sram_22dd | - | 19 |
| SRAM window 0x123ac-123ad | 2 | sram_23ac | - | 1 |
| SRAM window 0x123ae-123af | 2 | sram_23ae | - | 1 |
| SRAM window 0x123b0 | 1 | sram_23b0 | - | 3 |
| SRAM window 0x123b1 | 1 | sram_23b1 | - | 1 |
| SRAM window 0x123b2 | 1 | sram_23b2 | - | 1 |
| SRAM window 0x123b3-123b4 | 2 | sram_23b3 | - | 5 |
| SRAM window 0x123b5-123b6 | 2 | sram_23b5 | - | 5 |
| SRAM window 0x123b7-123ba | 4 | sram_23b7 | - | 2 |
| SRAM window 0x123bb | 1 | sram_23bb | - | 8 |
| SRAM window 0x123bc-123bd | 2 | sram_23bc | - | 7 |
| SRAM window 0x123be-123bf | 2 | sram_23be | - | 5 |
| SRAM window 0x123c0 | 1 | sram_23c0 | - | 0 |
| SRAM window 0x123c1 | 1 | sram_23c1 | - | 10 |
| SRAM window 0x123c2 | 1 | sram_23c2 | - | 0 |
| SRAM window 0x123c3 | 1 | sram_23c3 | - | 25 |
| SRAM window 0x123c4-123c5 | 2 | sram_23c4 | - | 3 |
| SRAM window 0x123c6-123c7 | 2 | sram_23c6 | - | 3 |
| SRAM window 0x123c8-123c9 | 2 | sram_23c8 | - | 2 |
| SRAM window 0x123ca-123cb | 2 | sram_23ca | - | 2 |
| SRAM window 0x123cc-123cd | 2 | sram_23cc | - | 0 |
| SRAM window 0x123ce-123cf | 2 | sram_23ce | - | 1 |
| SRAM window 0x123d0-123d1 | 2 | sram_23d0 | - | 1 |
| SRAM window 0x123d2-123d3 | 2 | sram_23d2 | - | 1 |
| SRAM window 0x123d4 | 1 | sram_23d4 | - | 2 |
| SRAM window 0x123d5-123d6 | 2 | sram_23d5 | - | 3 |
| SRAM window 0x123d7-123f2 | 28 | sram_23d7 | - | 4 |
| SRAM window 0x123f3 | 1 | sram_23f3 | - | 5 |
| SRAM window 0x123f4-123f9 | 6 | sram_23f4 | - | 8 |
| SRAM window 0x123fa | 1 | sram_23fa | - | 2 |
| SRAM window 0x123fb | 1 | sram_23fb | - | 2 |
| SRAM window 0x123fc | 1 | sram_23fc | - | 2 |
| SRAM window 0x123fd | 1 | sram_23fd | - | 7 |
| SRAM window 0x123fe | 1 | sram_23fe | - | 3 |
| SRAM window 0x123ff | 1 | sram_23ff | - | 2 |
| SRAM window 0x12400 | 1 | sram_2400 | - | 0 |
| SRAM window 0x12401 | 1 | sram_2401 | - | 3 |
| SRAM window 0x12402 | 1 | sram_2402 | - | 1 |
| SRAM window 0x12403 | 1 | sram_2403 | - | 12 |
| SRAM window 0x12404-12405 | 2 | sram_2404 | - | 9 |
| SRAM window 0x12406 | 1 | sram_2406 | - | 21 |
| SRAM window 0x12407 | 1 | sram_2407 | - | 19 |
| SRAM window 0x12408 | 1 | sram_2408 | - | 4 |
| SRAM window 0x12409-1240a | 2 | sram_2409 | - | 14 |
| SRAM window 0x1240b | 1 | sram_240b | - | 1 |
| SRAM window 0x1240c | 1 | sram_240c | - | 5 |
| SRAM window 0x1240d | 1 | sram_240d | - | 1 |
| SRAM window 0x1240e-1240f | 2 | sram_240e | - | 1 |
| SRAM window 0x12410 | 1 | sram_2410 | - | 4 |
| SRAM window 0x12411-12412 | 2 | sram_2411 | - | 1 |
| SRAM window 0x12413-12414 | 2 | sram_2413 | - | 4 |
| SRAM window 0x12415-12416 | 2 | sram_2415 | - | 4 |
| SRAM window 0x12417 | 1 | sram_2417 | - | 3 |
| SRAM window 0x12418-12419 | 2 | sram_2418 | - | 1 |
| SRAM window 0x1241a-1241b | 2 | sram_241a | - | 1 |
| SRAM window 0x1241c | 1 | sram_241c | - | 1 |
| SRAM window 0x1241d-1241e | 2 | sram_241d | - | 1 |
| SRAM window 0x1241f | 1 | sram_241f | - | 6 |
| SRAM window 0x12420 | 1 | sram_2420 | - | 8 |
| SRAM window 0x12421-1243d | 29 | sram_2421 | - | 2 |
| SRAM window 0x1243e | 1 | sram_243e | - | 2 |
| SRAM window 0x1243f | 1 | sram_243f | - | 1 |
| SRAM window 0x12440 | 1 | sram_2440 | - | 2 |
| SRAM window 0x12441 | 1 | sram_2441 | - | 2 |
| SRAM window 0x12442-124c4 | 131 | sram_2442 | - | 1 |
| SRAM window 0x124c5 | 1 | sram_24c5 | - | 2 |
| SRAM window 0x124c6 | 1 | sram_24c6 | - | 2 |
| SRAM window 0x124c7 | 1 | sram_24c7 | - | 1 |
| SRAM window 0x124c8 | 1 | sram_24c8 | - | 2 |
| SRAM window 0x124c9 | 1 | sram_24c9 | - | 2 |
| SRAM window 0x124ca-124ce | 5 | sram_24ca | - | 1 |
| SRAM window 0x124cf | 1 | sram_24cf | - | 2 |
| SRAM window 0x124d0 | 1 | sram_24d0 | - | 2 |
| SRAM window 0x124d1 | 1 | sram_24d1 | - | 2 |
| SRAM window 0x124d2 | 1 | sram_24d2 | - | 2 |
| SRAM window 0x124d3 | 1 | sram_24d3 | - | 2 |
| SRAM window 0x124d4-124df | 12 | sram_24d4 | - | 1 |
| SRAM window 0x124e0 | 1 | sram_24e0 | - | 2 |
| SRAM window 0x124e1 | 1 | sram_24e1 | - | 2 |
| SRAM window 0x124e2-124eb | 10 | sram_24e2 | - | 1 |
| SRAM window 0x124ec | 1 | sram_24ec | - | 4 |
| SRAM window 0x124ed-124f5 | 9 | sram_24ed | - | 3 |
| SRAM window 0x124f6 | 1 | sram_24f6 | - | 1 |
| SRAM window 0x124f7-124fb | 5 | sram_24f7 | - | 1 |
| SRAM window 0x124fc | 1 | sram_24fc | - | 0 |
| SRAM window 0x124fd-12522 | 38 | sram_24fd | - | 0 |
| SRAM window 0x12523 | 1 | sram_2523 | - | 0 |
| SRAM window 0x12524-1252e | 11 | sram_2524 | - | 0 |
| SRAM window 0x1252f | 1 | sram_252f | - | 0 |
| SRAM window 0x12530-12532 | 3 | sram_2530 | - | 0 |
| SRAM window 0x12533 | 1 | sram_2533 | - | 0 |
| SRAM window 0x12534 | 1 | sram_2534 | - | 0 |
| SRAM window 0x12535-12568 | 52 | sram_2535 | - | 0 |
| SRAM window 0x12569 | 1 | sram_2569 | - | 0 |
| SRAM window 0x1256a-1256b | 2 | sram_256a | - | 0 |
| SRAM window 0x1256c | 1 | sram_256c | - | 0 |
| SRAM window 0x1256d-12570 | 4 | sram_256d | - | 0 |
| SRAM window 0x12571 | 1 | sram_2571 | - | 0 |
| SRAM window 0x12572 | 1 | sram_2572 | - | 0 |
| SRAM window 0x12573-12575 | 3 | sram_2573 | - | 0 |
| SRAM window 0x12576 | 1 | sram_2576 | - | 0 |
| SRAM window 0x12577-125a0 | 42 | sram_2577 | - | 0 |
| SRAM window 0x125a1 | 1 | sram_25a1 | - | 0 |
| SRAM window 0x125a2-125b8 | 23 | sram_25a2 | - | 1 |
| SRAM window 0x125b9 | 1 | sram_25b9 | - | 3 |
| SRAM window 0x125ba | 1 | sram_25ba | - | 1 |
| SRAM window 0x125bb | 1 | sram_25bb | - | 1 |
| SRAM window 0x125bc | 1 | sram_25bc | - | 1 |
| SRAM window 0x125bd | 1 | sram_25bd | - | 1 |
| SRAM window 0x125be | 1 | sram_25be | - | 2 |
| SRAM window 0x125bf-12bb4 | 1526 | sram_25bf | - | 3 |
| SRAM window 0x12bb5 | 1 | sram_2bb5 | - | 15 |
| SRAM window 0x12bb6 | 1 | sram_2bb6 | - | 0 |
| SRAM window 0x12bb7 | 1 | sram_2bb7 | - | 14 |
| SRAM window 0x12bb8 | 1 | sram_2bb8 | - | 17 |
| SRAM window 0x12bb9 | 1 | sram_2bb9 | - | 14 |
| SRAM window 0x12bba-12bbb | 2 | sram_2bba | - | 1 |
| SRAM window 0x12bbc-12bbd | 2 | sram_2bbc | - | 3 |
| SRAM window 0x12bbe-12bbf | 2 | sram_2bbe | - | 1 |
| SRAM window 0x12bc0-12bc1 | 2 | sram_2bc0 | - | 1 |
| SRAM window 0x12bc2-12bc3 | 2 | sram_2bc2 | - | 1 |
| SRAM window 0x12bc4-12bc5 | 2 | sram_2bc4 | - | 3 |
| SRAM window 0x12bc6-12bc7 | 2 | sram_2bc6 | - | 1 |
| SRAM window 0x12bc8-12bc9 | 2 | sram_2bc8 | - | 1 |
| SRAM window 0x12bca-12bd1 | 8 | sram_2bca | - | 0 |
| SRAM window 0x12bd2 | 1 | sram_2bd2 | - | 0 |
| SRAM window 0x12bd3-12be9 | 23 | sram_2bd3 | - | 0 |
| SRAM window 0x12bea | 1 | sram_2bea | - | 0 |
| SRAM window 0x12beb-12c30 | 70 | sram_2beb | - | 0 |
| SRAM window 0x12c31 | 1 | sram_2c31 | - | 0 |
| SRAM window 0x12c32-137d5 | 2980 | sram_2c32 | - | 4 |
| SRAM window 0x137d6 | 1 | sram_37d6 | - | 0 |
| SRAM window 0x137d7 | 1 | sram_37d7 | - | 0 |
| SRAM window 0x137d8 | 1 | sram_37d8 | - | 0 |
| SRAM window 0x137d9 | 1 | sram_37d9 | - | 0 |
| SRAM window 0x137da | 1 | sram_37da | - | 0 |
| SRAM window 0x137db-137dc | 2 | sram_37db | - | 0 |
| SRAM window 0x137dd | 1 | sram_37dd | - | 0 |
| SRAM window 0x137de-13883 | 166 | sram_37de | - | 14 |
| SRAM window 0x13884 | 1 | sram_3884 | - | 5 |
| SRAM window 0x13885-139d4 | 336 | sram_3885 | - | 1 |
| SRAM window 0x139d5 | 1 | sram_39d5 | - | 10 |
| SRAM window 0x139d6 | 1 | sram_39d6 | - | 6 |
| SRAM window 0x139d7 | 1 | sram_39d7 | - | 3 |
| SRAM window 0x139d8 | 1 | sram_39d8 | - | 7 |
| SRAM window 0x139d9 | 1 | sram_39d9 | - | 2 |
| SRAM window 0x139da-13bcb | 498 | sram_39da | - | 0 |
| SRAM window 0x13bcc-13bcd | 2 | sram_3bcc | - | 0 |
| SRAM window 0x13bce-13bcf | 2 | sram_3bce | - | 0 |
| SRAM window 0x13bd0-13bd3 | 4 | sram_3bd0 | - | 0 |
| SRAM window 0x13bd4-13bd5 | 2 | sram_3bd4 | - | 1 |
| SRAM window 0x13bd6-13bdb | 6 | sram_3bd6 | - | 0 |
| SRAM window 0x13bdc | 1 | sram_3bdc | - | 1 |
| SRAM window 0x13bdd | 1 | sram_3bdd | - | 1 |
| SRAM window 0x13bde-13be0 | 3 | sram_3bde | - | 0 |
| SRAM window 0x13be1-13be2 | 2 | sram_3be1 | - | 1 |
| SRAM window 0x13be3-13be4 | 2 | sram_3be3 | - | 2 |
| SRAM window 0x13be5-13bec | 8 | sram_3be5 | - | 0 |
| SRAM window 0x13bed | 1 | sram_3bed | - | 0 |
| SRAM window 0x13bee-13c1f | 50 | sram_3bee | - | 0 |
| SRAM window 0x13c20 | 1 | sram_3c20 | - | 0 |
| SRAM window 0x13c21-14060 | 1088 | sram_3c21 | - | 11 |
| SRAM window 0x14061-14062 | 2 | sram_4061 | - | 1 |
| SRAM window 0x14063-16113 | 8369 | sram_4063 | - | 3 |
| SRAM window 0x16114 | 1 | sram_6114 | - | 1 |
| SRAM window 0x16115-1623b | 295 | sram_6115 | - | 233 |
| SRAM window 0x1623c-1623d | 2 | sram_623c | - | 1 |
| SRAM window 0x1623e | 1 | sram_623e | - | 3 |
| SRAM window 0x1623f | 1 | sram_623f | - | 2 |
| SRAM window 0x16240-16243 | 4 | sram_6240 | - | 2 |
| SRAM window 0x16244 | 1 | sram_6244 | - | 2 |
| SRAM window 0x16245 | 1 | sram_6245 | - | 0 |
| SRAM window 0x16246 | 1 | sram_6246 | - | 1 |
| SRAM window 0x16247 | 1 | sram_6247 | - | 3 |
| SRAM window 0x16248 | 1 | sram_6248 | - | 0 |
| SRAM window 0x16249-1624a | 2 | sram_6249 | - | 4 |
| SRAM window 0x1624b-1624c | 2 | sram_624b | - | 4 |
| SRAM window 0x1624d-1636b | 287 | sram_624d | - | 18 |
| SRAM window 0x1636c | 1 | sram_636c | - | 13 |
| SRAM window 0x1636d | 1 | sram_636d | - | 2 |
| SRAM window 0x1636e | 1 | sram_636e | - | 1 |
| SRAM window 0x1636f-16370 | 2 | sram_636f | - | 3 |
| SRAM window 0x16371-16372 | 2 | sram_6371 | - | 3 |
| SRAM window 0x16373-16374 | 2 | sram_6373 | - | 3 |
| SRAM window 0x16375 | 1 | sram_6375 | - | 2 |
| SRAM window 0x16376-1637d | 8 | sram_6376 | - | 1 |
| SRAM window 0x1637e | 1 | sram_637e | - | 2 |
| SRAM window 0x1637f-1638e | 16 | sram_637f | - | 1 |
| SRAM window 0x1638f | 1 | sram_638f | - | 2 |
| SRAM window 0x16390-1645a | 203 | sram_6390 | - | 2 |
| SRAM window 0x1645b | 1 | sram_645b | - | 2 |
| SRAM window 0x1645c-16899 | 1086 | sram_645c | - | 119 |
| SRAM window 0x1689a-1689b | 2 | sram_689a | - | 2 |
| SRAM window 0x1689c | 1 | sram_689c | - | 1 |
| SRAM window 0x1689d | 1 | sram_689d | - | 9 |
| SRAM window 0x1689e-168a1 | 4 | sram_689e | - | 1 |
| SRAM window 0x168a2 | 1 | sram_68a2 | - | 4 |
| SRAM window 0x168a3-168a6 | 4 | sram_68a3 | - | 1 |
| SRAM window 0x168a7-168a8 | 2 | sram_68a7 | - | 2 |
| SRAM window 0x168a9-168aa | 2 | sram_68a9 | - | 3 |
| SRAM window 0x168ab-168ac | 2 | sram_68ab | - | 2 |
| SRAM window 0x168ad | 1 | sram_68ad | - | 1 |
| SRAM window 0x168ae | 1 | sram_68ae | - | 5 |
| SRAM window 0x168af-168b2 | 4 | sram_68af | - | 1 |
| SRAM window 0x168b3 | 1 | sram_68b3 | - | 4 |
| SRAM window 0x168b4-168bb | 8 | sram_68b4 | - | 4 |
| SRAM window 0x168bc-168bd | 2 | sram_68bc | - | 2 |
| SRAM window 0x168be | 1 | sram_68be | - | 1 |
| SRAM window 0x168bf | 1 | sram_68bf | - | 4 |
| SRAM window 0x168c0-168c3 | 4 | sram_68c0 | - | 1 |
| SRAM window 0x168c4 | 1 | sram_68c4 | - | 4 |
| SRAM window 0x168c5-168cc | 8 | sram_68c5 | - | 4 |
| SRAM window 0x168cd-168ce | 2 | sram_68cd | - | 2 |
| SRAM window 0x168cf | 1 | sram_68cf | - | 1 |
| SRAM window 0x168d0 | 1 | sram_68d0 | - | 3 |
| SRAM window 0x168d1-168d4 | 4 | sram_68d1 | - | 1 |
| SRAM window 0x168d5 | 1 | sram_68d5 | - | 4 |
| SRAM window 0x168d6-168dd | 8 | sram_68d6 | - | 4 |
| SRAM window 0x168de-168df | 2 | sram_68de | - | 2 |
| SRAM window 0x168e0 | 1 | sram_68e0 | - | 1 |
| SRAM window 0x168e1 | 1 | sram_68e1 | - | 3 |
| SRAM window 0x168e2-168e5 | 4 | sram_68e2 | - | 1 |
| SRAM window 0x168e6 | 1 | sram_68e6 | - | 5 |
| SRAM window 0x168e7-168ee | 8 | sram_68e7 | - | 5 |
| SRAM window 0x168ef-168f0 | 2 | sram_68ef | - | 1 |
| SRAM window 0x168f1 | 1 | sram_68f1 | - | 0 |
| SRAM window 0x168f2 | 1 | sram_68f2 | - | 3 |
| SRAM window 0x168f3-168f6 | 4 | sram_68f3 | - | 0 |
| SRAM window 0x168f7 | 1 | sram_68f7 | - | 4 |
| SRAM window 0x168f8-168fb | 4 | sram_68f8 | - | 0 |
| SRAM window 0x168fc-168fd | 2 | sram_68fc | - | 1 |
| SRAM window 0x168fe-168ff | 2 | sram_68fe | - | 2 |
| SRAM window 0x16900-16901 | 2 | sram_6900 | - | 1 |
| SRAM window 0x16902 | 1 | sram_6902 | - | 0 |
| SRAM window 0x16903 | 1 | sram_6903 | - | 3 |
| SRAM window 0x16904-16907 | 4 | sram_6904 | - | 0 |
| SRAM window 0x16908 | 1 | sram_6908 | - | 3 |
| SRAM window 0x16909-16910 | 8 | sram_6909 | - | 3 |
| SRAM window 0x16911-16912 | 2 | sram_6911 | - | 1 |
| SRAM window 0x16913 | 1 | sram_6913 | - | 0 |
| SRAM window 0x16914 | 1 | sram_6914 | - | 2 |
| SRAM window 0x16915-16918 | 4 | sram_6915 | - | 0 |
| SRAM window 0x16919 | 1 | sram_6919 | - | 3 |
| SRAM window 0x1691a-16921 | 8 | sram_691a | - | 3 |
| SRAM window 0x16922 | 1 | sram_6922 | - | 8 |
| SRAM window 0x16923 | 1 | sram_6923 | - | 2 |
| SRAM window 0x16924 | 1 | sram_6924 | - | 1 |
| SRAM window 0x16925 | 1 | sram_6925 | - | 0 |
| SRAM window 0x16926-16927 | 2 | sram_6926 | - | 2 |
| SRAM window 0x16928-16929 | 2 | sram_6928 | - | 2 |
| SRAM window 0x1692a-16afb | 466 | sram_692a | - | 0 |
| SRAM window 0x16afc | 1 | sram_6afc | - | 1 |
| SRAM window 0x16afd-16afe | 2 | sram_6afd | - | 3 |
| SRAM window 0x16aff-16b0e | 16 | sram_6aff | - | 0 |
| SRAM window 0x16b0f-16b10 | 2 | sram_6b0f | - | 2 |
| SRAM window 0x16b11 | 1 | sram_6b11 | - | 2 |
| SRAM window 0x16b12 | 1 | sram_6b12 | - | 2 |
| SRAM window 0x16b13 | 1 | sram_6b13 | - | 3 |
| SRAM window 0x16b14 | 1 | sram_6b14 | - | 2 |
| SRAM window 0x16b15 | 1 | sram_6b15 | - | 2 |
| SRAM window 0x16b16 | 1 | sram_6b16 | - | 1 |
| SRAM window 0x16b17 | 1 | sram_6b17 | - | 1 |
| SRAM window 0x16b18-171d7 | 1728 | sram_6b18 | - | 0 |
| SRAM window 0x171d8 | 1 | sram_71d8 | - | 0 |
| SRAM window 0x171d9-171db | 3 | sram_71d9 | - | 0 |
| SRAM window 0x171dc-171dd | 2 | sram_71dc | - | 0 |
| SRAM window 0x171de-17f7f | 3490 | sram_71de | - | 0 |
| SRAM window 0x17f80-17f81 | 2 | sram_7f80 | - | 0 |
| SRAM window 0x17f82-17fff | 126 | sram_7f82 | - | 0 |

## Game code that changes saved values (158)

| Address | Name | Updates |
|---|---|---|
| - | writes_99_vars_sram_11e8_etc *(guessed)* | sram_11e8, sram_11f0, sram_11f1, sram_1208, sram_1209, sram_1212, sram_122f, sram_1242, sram_1243, sram_129d, sram_159b, sram_159c, sram_15b6, sram_15cc, sram_15cd, sram_1d10, sram_1d12, sram_1d16, sram_1d18, sram_1d1a,  |
| b000:4000 reset | reset | sram_6afc |
| b000:5357 | write_sram_6b11_etc *(guessed)* | sram_6b11, sram_6b12, sram_6b13, sram_6b14, sram_6b15 |
| b000:5553 | writes_7_vars_sram_6b11_etc *(guessed)* | sram_6b11, sram_6b12, sram_6b13, sram_6b14, sram_6b15, sram_6b16, sram_6b17 |
| b000:55ed | set_sram_6afd_const *(guessed)* | sram_6afd |
| b000:5615 | set_sram_6afd_const *(guessed)* | sram_6afd |
| b000:5667 | sub_from_sram_6afd *(guessed)* | sram_6afd |
| b000:56d1 | set_sram_6b0f_const *(guessed)* | sram_6b0f |
| b000:5714 | sub_from_sram_0215_etc *(guessed)* | sram_0215, sram_6b0f |
| b000:63a1 | write_sram_215d_etc *(guessed)* | sram_215d, sram_215f, sram_2161, sram_2163 |
| b000:63c0 | set_clear_bits_sram_1ee1_etc *(guessed)* | sram_1ee1, sram_1ee3, sram_1ee5, sram_1ee6 |
| b000:650f | set_bits_sram_1ee7_etc *(guessed)* | sram_1ee7, sram_1eea |
| b000:6664 | set_clear_bits_sram_1d2b_etc *(guessed)* | sram_1d2b, sram_1d2d, sram_1e05, sram_1e07, sram_1ee4 |
| b000:672e | add_to_sram_2127_etc *(guessed)* | sram_2127, sram_2129 |
| b000:675b | writes_11_vars_sram_1d10_etc *(guessed)* | sram_1d10, sram_1d12, sram_1d14, sram_1d16, sram_1d18, sram_1d1a, sram_1d1c, sram_2121, sram_2122, sram_2123, sram_2126 |
| b000:67e5 | set_sram_2129_const *(guessed)* | sram_2129 |
| b000:67fe | set_sram_212d_etc_const *(guessed)* | sram_212d, sram_24ec, sram_24ed, sram_25a2 |
| b000:6883 | writes_12_vars_sram_1206_etc *(guessed)* | sram_1206, sram_1208, sram_1d10, sram_1d14, sram_1d18, sram_212a, sram_212d, sram_212e, sram_2130, sram_241f, sram_2420, sram_25b9 |
| b000:68f6 | writes_7_vars_sram_212d_etc *(guessed)* | sram_212d, sram_23c4, sram_23c6, sram_23c8, sram_23ca, sram_23fa, sram_23fb |
| b000:695c | write_sram_1d12_etc *(guessed)* | sram_1d12, sram_1d16, sram_1d1a |
| b000:69d9 | update_sram_2122_etc *(guessed)* | sram_2122, sram_212e, sram_2130 |
| b000:6a4b | writes_8_vars_sram_11dc_etc *(guessed)* | sram_11dc, sram_11dd, sram_11de, sram_11df, sram_25ba, sram_25bb, sram_25bc, sram_25bd |
| b000:6af1 | set_sram_2123_etc_const *(guessed)* | sram_2123, sram_212a |
| b000:6b8c | set_sram_2123_etc_const *(guessed)* | sram_2123, sram_212a |
| b000:6c24 | set_sram_2123_etc_const *(guessed)* | sram_2123, sram_212a |
| b000:6ca9 | set_sram_2123_etc_const *(guessed)* | sram_2123, sram_212a |
| b000:6d1c | set_sram_2123_const *(guessed)* | sram_2123 |
| b000:6d6a | set_sram_2123_const *(guessed)* | sram_2123 |
| b000:6db8 | set_sram_2123_const *(guessed)* | sram_2123 |
| b000:6e27 | set_sram_2123_etc_const *(guessed)* | sram_2123, sram_212a |
| b000:6e84 | set_sram_2123_etc_const *(guessed)* | sram_2123, sram_25be |
| b000:6f07 | set_sram_2123_const *(guessed)* | sram_2123 |
| b000:6f59 | set_sram_2123_const *(guessed)* | sram_2123 |
| b000:6fab | set_sram_2123_const *(guessed)* | sram_2123 |
| b000:6ffd | writes_7_vars_sram_1d12_etc *(guessed)* | sram_1d12, sram_1d16, sram_1d1a, sram_2123, sram_212a, sram_212f, sram_25b9 |
| b000:710d | writes_15_vars_sram_0030_etc *(guessed)* | sram_0030, sram_02f2, sram_11dc, sram_11dd, sram_11de, sram_11df, sram_1d12, sram_1d16, sram_1d1a, sram_23c3, sram_243e, sram_24e0, sram_24ec, sram_39d6, sram_39d8 |
| b000:74eb | write_sram_2110_etc *(guessed)* | sram_2110, sram_2112 |
| b000:7527 | set_sram_1edd_const *(guessed)* | sram_1edd |
| b000:7538 | writes_6_vars_sram_2106_etc *(guessed)* | sram_2106, sram_2107, sram_2109, sram_210a, sram_210c, sram_210d |
| b000:75b7 | write_sram_1d2a_etc *(guessed)* | sram_1d2a, sram_1d2f, sram_1e04, sram_1e09 |
| b000:7717 | add_to_sram_1e03_etc *(guessed)* | sram_1e03, sram_1e09 |
| b000:77ad | add_to_sram_1d29_etc *(guessed)* | sram_1d29, sram_1d2f |
| b000:7843 | add_to_sram_1e03 *(guessed)* | sram_1e03 |
| b000:7908 | add_to_sram_1d29 *(guessed)* | sram_1d29 |
| b000:79cd | sub_from_sram_1d29_etc *(guessed)* | sram_1d29, sram_1d2f |
| b000:7a2a | sub_from_sram_1e03_etc *(guessed)* | sram_1e03, sram_1e09 |
| b000:7a87 | write_sram_1e09_etc *(guessed)* | sram_1e09, sram_1edd |
| b000:7b8c | write_sram_1d2f *(guessed)* | sram_1d2f |
| b000:7c4e | writes_6_vars_sram_2185_etc *(guessed)* | sram_2185, sram_2186, sram_219f, sram_21a0, sram_22dc, sram_22dd |
| b000:7d79 | set_sram_2185_etc_const *(guessed)* | sram_2185, sram_219f, sram_22dc, sram_22dd |
| b000:7e07 | writes_8_vars_sram_2169_etc *(guessed)* | sram_2169, sram_216b, sram_216d, sram_216f, sram_2186, sram_21a0, sram_225e, sram_22dd |
| b000:7ef5 | set_sram_2185_etc_const *(guessed)* | sram_2185, sram_219f, sram_22dc, sram_22dd |
| b000:7f01 | write_sram_1ee1 *(guessed)* | sram_1ee1 |
| b000:7f13 | sub_from_sram_1eeb_etc *(guessed)* | sram_1eeb, sram_1eed |
| b000:8050 | sub_from_sram_1eeb_etc *(guessed)* | sram_1eeb, sram_1eed |
| b000:81dd | writes_7_vars_sram_1eeb_etc *(guessed)* | sram_1eeb, sram_1eec, sram_1eed, sram_1eee, sram_1eef, sram_1ef9, sram_1efb |
| b000:8208 | write_sram_1eee_etc *(guessed)* | sram_1eee, sram_1eef |
| b000:8219 | write_sram_1eeb_etc *(guessed)* | sram_1eeb, sram_1eec, sram_1eed, sram_1ef5, sram_1ef7 |
| b000:823f | write_sram_1eeb_etc *(guessed)* | sram_1eeb, sram_1eec, sram_1eed, sram_1ef0 |
| b000:86ba | add_to_sram_23be *(guessed)* | sram_23be |
| b000:87fe | write_sram_23bb_etc *(guessed)* | sram_23bb, sram_23bc |
| b000:897f | set_sram_23bb_etc_const *(guessed)* | sram_23bb, sram_23be |
| b000:8b0e | writes_10_vars_sram_11e8_etc *(guessed)* | sram_11e8, sram_1209, sram_129d, sram_15cd, sram_21f8, sram_225e, sram_623f, sram_6240, sram_624d, sram_645c |
| b000:a894 | set_sram_39d5_etc_const *(guessed)* | sram_39d5, sram_39d6, sram_39d7, sram_39d9 |
| b000:a944 | set_sram_39d7_const *(guessed)* | sram_39d7 |
| b000:aa0b | set_sram_39d8_const *(guessed)* | sram_39d8 |
| b000:acb3 | update_sram_23c3_etc *(guessed)* | sram_23c3, sram_39d5, sram_39d6, sram_39d8 |
| b000:add3 | update_sram_23c3_etc *(guessed)* | sram_23c3, sram_39d5, sram_39d6, sram_39d8 |
| b000:af00 | set_sram_23c3_etc_const *(guessed)* | sram_23c3, sram_39d7, sram_39d9 |
| b000:af3f | sub_from_sram_2401_etc *(guessed)* | sram_2401, sram_2409, sram_39d8 |
| b000:af94 | add_to_sram_2406_etc *(guessed)* | sram_2406, sram_2407 |
| b000:afd5 | write_sram_1243_etc *(guessed)* | sram_1243, sram_129d, sram_15cd, sram_6115 |
| b000:daf1 | writes_7_vars_sram_122f_etc *(guessed)* | sram_122f, sram_1d27, sram_2420, sram_24c5, sram_24c6, sram_24c8, sram_24c9 |
| b000:dd06 | set_sram_2420_etc_const *(guessed)* | sram_2420, sram_24e1 |
| b000:dd36 | set_sram_24ec_const *(guessed)* | sram_24ec |
| b000:f421 | write_sram_23bb_etc *(guessed)* | sram_23bb, sram_23bc |
| b000:f9ae | writes_9_vars_sram_2bb5_etc *(guessed)* | sram_2bb5, sram_2bb7, sram_2bb8, sram_2bb9, sram_3bd4, sram_3bdc, sram_3bdd, sram_3be1, sram_3be3 |
| c000:6b83 | add_to_sram_23be *(guessed)* | sram_23be |
| c000:6cd2 | write_sram_23bb_etc *(guessed)* | sram_23bb, sram_23bc |
| c000:6def | writes_8_vars_sram_2155_etc *(guessed)* | sram_2155, sram_2157, sram_2159, sram_215b, sram_2175, sram_2177, sram_2179, sram_217b |
| c000:6ef9 | load_sram_2134_etc_from_rom *(guessed)* | sram_2134, sram_2136 |
| c000:71ea | writes_8_vars_sram_1ee1_etc *(guessed)* | sram_1ee1, sram_2169, sram_216b, sram_216d, sram_216f, sram_21d3, sram_225c, sram_225e |
| c000:730f | writes_7_vars_sram_1eeb_etc *(guessed)* | sram_1eeb, sram_2169, sram_216b, sram_216d, sram_216f, sram_225c, sram_225e |
| c000:73fd | clear_bits_sram_1ee1_etc *(guessed)* | sram_1ee1, sram_2134, sram_2136, sram_21d3 |
| c000:7599 | set_sram_21d3_const *(guessed)* | sram_21d3 |
| c000:75b7 | add_to_sram_2134_etc *(guessed)* | sram_2134, sram_214b |
| c000:75e5 | add_to_sram_1ee1_etc *(guessed)* | sram_1ee1, sram_2134 |
| c000:77bd | add_to_sram_2134_etc *(guessed)* | sram_2134, sram_2169, sram_216b |
| c000:789e | writes_7_vars_sram_2134_etc *(guessed)* | sram_2134, sram_214d, sram_214f, sram_2151, sram_2153, sram_216d, sram_216f |
| c000:79d6 | add_to_sram_2134 *(guessed)* | sram_2134 |
| c000:7a29 | add_to_sram_2134_etc *(guessed)* | sram_2134, sram_225c, sram_225e |
| c000:7a79 | add_to_sram_2134 *(guessed)* | sram_2134 |
| c000:7b51 | writes_9_vars_sram_2134_etc *(guessed)* | sram_2134, sram_214d, sram_214f, sram_2151, sram_2153, sram_215d, sram_215f, sram_2161, sram_2163 |
| c000:7c25 | add_to_sram_2134 *(guessed)* | sram_2134 |
| c000:7d70 | writes_6_vars_sram_21d3_etc *(guessed)* | sram_21d3, sram_21d4, sram_21d6, sram_21d8, sram_21f0, sram_21f2 |
| c000:7da8 | add_to_sram_2134_etc *(guessed)* | sram_2134, sram_2136, sram_21d3 |
| c000:806f | add_to_sram_2134_etc *(guessed)* | sram_2134, sram_21f8, sram_225c, sram_225d, sram_225e |
| c000:81db | add_to_sram_2134 *(guessed)* | sram_2134 |
| c000:8239 | add_to_sram_2134 *(guessed)* | sram_2134 |
| c000:82ac | add_to_sram_2134_etc *(guessed)* | sram_2134, sram_225c, sram_225e, sram_23b3, sram_23b5 |
| c000:8333 | add_to_sram_1ee1_etc *(guessed)* | sram_1ee1, sram_1eea, sram_2134 |
| c000:83eb | writes_6_vars_sram_1ee1_etc *(guessed)* | sram_1ee1, sram_2134, sram_2bb5, sram_2bb7, sram_2bb8, sram_2bb9 |
| c000:886c | add_to_sram_2134 *(guessed)* | sram_2134 |
| c000:8911 | add_to_sram_2134 *(guessed)* | sram_2134 |
| c000:8a47 | add_to_sram_2134_etc *(guessed)* | sram_2134, sram_23c1, sram_23c3 |
| c000:8a86 | add_to_sram_2134_etc *(guessed)* | sram_2134, sram_23ac, sram_23ae, sram_23b0 |
| c000:8ab8 | add_sub_sram_2134_etc *(guessed)* | sram_2134, sram_2136, sram_23b0 |
| c000:8ae7 | add_to_sram_2134 *(guessed)* | sram_2134 |
| c000:8e0e | add_to_sram_2134_etc *(guessed)* | sram_2134, sram_2136, sram_214b, sram_21d3, sram_23b0 |
| c000:8ec2 | add_to_sram_2134_etc *(guessed)* | sram_2134, sram_23b1, sram_23b2 |
| c000:9507 | writes_6_vars_sram_2134_etc *(guessed)* | sram_2134, sram_215d, sram_215f, sram_2161, sram_2163, sram_2404 |
| c000:9b21 | add_to_sram_1ef3_etc *(guessed)* | sram_1ef3, sram_2134 |
| c000:9b3e | add_to_sram_2134 *(guessed)* | sram_2134 |
| c000:9bc9 | add_to_sram_2134 *(guessed)* | sram_2134 |
| c000:9c92 | add_to_sram_2134 *(guessed)* | sram_2134 |
| c000:9d14 | add_to_sram_2134_etc *(guessed)* | sram_2134, sram_2138, sram_2139, sram_213a |
| c000:9dca | writes_8_vars_sram_212d_etc *(guessed)* | sram_212d, sram_2134, sram_23c4, sram_23c6, sram_23c8, sram_23ca, sram_23fa, sram_23fb |
| c000:9e39 | add_to_sram_2134 *(guessed)* | sram_2134 |
| c000:9eac | add_to_sram_2134 *(guessed)* | sram_2134 |
| c000:9ecc | add_to_sram_2134 *(guessed)* | sram_2134 |
| c000:a251 | writes_9_vars_sram_2bb8_etc *(guessed)* | sram_2bb8, sram_2bba, sram_2bbc, sram_2bbe, sram_2bc0, sram_2bc2, sram_2bc4, sram_2bc6, sram_2bc8 |
| c000:a4d2 | set_sram_2bbc_etc_const *(guessed)* | sram_2bbc, sram_2bc4 |
| c000:a551 | set_clear_bits_sram_1eea_etc *(guessed)* | sram_1eea, sram_2bb5 |
| c000:aa68 | sub_from_sram_2409 *(guessed)* | sram_2409 |
| c000:aa94 | writes_14_vars_sram_1efd_etc *(guessed)* | sram_1efd, sram_2134, sram_23fd, sram_2402, sram_2403, sram_2404, sram_2406, sram_2407, sram_2408, sram_2409, sram_240c, sram_2413, sram_2415, sram_2417 |
| c000:abf3 | writes_7_vars_sram_2134_etc *(guessed)* | sram_2134, sram_23fc, sram_240b, sram_240c, sram_240d, sram_240e, sram_2411 |
| c000:ac74 | writes_9_vars_sram_2403_etc *(guessed)* | sram_2403, sram_2404, sram_2413, sram_2415, sram_2417, sram_2418, sram_241a, sram_241c, sram_241d |
| c000:ad0b | add_sub_sram_2401_etc *(guessed)* | sram_2401, sram_2406, sram_2407, sram_2408, sram_2409 |
| c000:ae1f | sub_from_sram_23fd_etc *(guessed)* | sram_23fd, sram_2401, sram_2409 |
| c000:ae73 | writes_6_vars_sram_2138_etc *(guessed)* | sram_2138, sram_23fd, sram_23fe, sram_23ff, sram_2406, sram_2407 |
| c000:af58 | writes_12_vars_sram_1efd_etc *(guessed)* | sram_1efd, sram_23fd, sram_2403, sram_2404, sram_2406, sram_2407, sram_2409, sram_240c, sram_2410, sram_2413, sram_2415, sram_2417 |
| c000:b0a7 | add_to_sram_2403_etc *(guessed)* | sram_2403, sram_2404, sram_2406, sram_2407, sram_2410 |
| e000:c70b | writes_10_vars_sram_1ee1_etc *(guessed)* | sram_1ee1, sram_2118, sram_211a, sram_211c, sram_211e, sram_2bb5, sram_2bb7, sram_2bb8, sram_2bb9, sram_6114 |
| e000:d3c1 | set_sram_23c1_etc_const *(guessed)* | sram_23c1, sram_23c3 |
| f000:12a6 | write_sram_6115 *(guessed)* | sram_6115 |
| f000:1345 | set_sram_6115_const *(guessed)* | sram_6115 |
| f000:140d | write_sram_6115 *(guessed)* | sram_6115 |
| f000:1429 | write_sram_6115 *(guessed)* | sram_6115 |
| f000:1910 | writes_9_vars_sram_623c_etc *(guessed)* | sram_623c, sram_623e, sram_623f, sram_6244, sram_6246, sram_6247, sram_6249, sram_624b, sram_624d |
| f000:391a | sub_from_sram_1d21_etc *(guessed)* | sram_1d21, sram_1d22, sram_1d23 |
| f000:6879 | write_sram_23bb_etc *(guessed)* | sram_23bb, sram_23bc |
| f000:6a26 | add_to_sram_3884_etc *(guessed)* | sram_3884, sram_636c, sram_6375 |
| f000:6c00 | add_to_sram_211c_etc *(guessed)* | sram_211c, sram_23c3, sram_636c |
| f000:6eb1 | set_sram_23c1_etc_const *(guessed)* | sram_23c1, sram_2bb5, sram_2bb7, sram_2bb8, sram_2bb9 |
| f000:6fb1 | set_sram_2129_etc_const *(guessed)* | sram_2129, sram_23c1 |
| f000:7004 | writes_9_vars_sram_1ee1_etc *(guessed)* | sram_1ee1, sram_2118, sram_211a, sram_211c, sram_211e, sram_636d, sram_636f, sram_6371, sram_6373 |
| f000:b561 | write_sram_23bb_etc *(guessed)* | sram_23bb, sram_23bc |
| f000:b5b3 | add_to_sram_6926 *(guessed)* | sram_6926 |
| f000:b5d9 | write_sram_6922 *(guessed)* | sram_6922 |
| f000:b644 | writes_19_vars_sram_1d20_etc *(guessed)* | sram_1d20, sram_1d21, sram_1d22, sram_23c3, sram_689d, sram_68a2, sram_68b3, sram_68c4, sram_68d5, sram_68e6, sram_68f2, sram_68f7, sram_6903, sram_6908, sram_6914, sram_6919, sram_6922, sram_6923, sram_6928 |
| f000:b8d7 | update_sram_2126_etc *(guessed)* | sram_2126, sram_2129, sram_23c1 |
| f000:b948 | set_clear_bits_sram_2118_etc *(guessed)* | sram_2118, sram_211a, sram_211c, sram_211e, sram_23c1 |
| f000:ba52 | writes_46_vars_sram_1d20_etc *(guessed)* | sram_1d20, sram_1d21, sram_1d22, sram_1ee1, sram_2118, sram_211a, sram_211c, sram_211e, sram_689a, sram_689d, sram_68a2, sram_68a7, sram_68a9, sram_68ab, sram_68ae, sram_68b3, sram_68b4, sram_68bc, sram_68bf, sram_68c4,  |
| f000:bc7d | set_sram_2124_etc_const *(guessed)* | sram_2124, sram_212c, sram_25b9 |
| f000:beae | writes_7_vars_sram_2121_etc *(guessed)* | sram_2121, sram_2122, sram_2123, sram_2124, sram_2125, sram_212b, sram_25be |
| f000:e3f2 | write_sram_02f4_etc *(guessed)* | sram_02f4, sram_15cd, sram_1efd |
| f000:e43c | writes_124_vars_sram_0000_etc *(guessed)* | sram_0000, sram_0030, sram_0031, sram_0037, sram_0038, sram_006b, sram_006d, sram_0078, sram_007a, sram_02f4, sram_11e0, sram_11e2, sram_11e4, sram_11e6, sram_11e8, sram_11f0, sram_11f1, sram_1206, sram_1208, sram_1209,  |
| f000:e511 | write_sram_2c32_etc *(guessed)* | sram_2c32, sram_3885 |

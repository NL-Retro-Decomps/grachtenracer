/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
'use strict';
// The saved games as a .zip file (web/savedgames.js).
const assert = require('node:assert');
const zlib = require('node:zlib');
global.GrachtenCD = require('../web/cd.js');
const SavedGames = require('../web/savedgames.js');

const asFile = (name, content) => Object.assign(new Blob([content]), {name});
const PROFILE = Buffer.from('FORM LIST {\r\n\tFORM PLYR {\r\n\t}\r\n}');
const SCORES = Buffer.from('FORM\x00\x00\x00\x20HIGH and some numbers', 'latin1');
const SETTINGS = Buffer.from('3DST {\r\n\t0 640 480\r\n}');
const FILES = [{name: 'profile.iff', content: PROFILE}, {name: 'highscore.iff', content: SCORES},
    {name: 'GrachtenRacer.cfg', content: SETTINGS}];

// The same as other programs make it: packed, in a folder, with other files.
function makeZip(files) {
    const u16 = value => Buffer.from([value & 255, value >> 8]);
    const u32 = value => Buffer.concat([u16(value & 0xffff), u16(value >>> 16)]);
    const parts = [];
    const central = [];
    let at = 0;
    for (const {name, content} of files) {
        const packed = zlib.deflateRawSync(content);
        const same = Buffer.concat([u16(20), u16(0), u16(8), u32(0), u32(zlib.crc32(content)), u32(packed.length),
            u32(content.length), u16(name.length)]);
        parts.push(u32(0x04034b50), same, u16(4), Buffer.from(name), Buffer.alloc(4), packed);
        central.push(u32(0x02014b50), u16(20), same, Buffer.alloc(12), u32(at), Buffer.from(name));
        at = Buffer.concat(parts).length;
    }
    const list = Buffer.concat(central);
    return Buffer.concat([...parts, list, u32(0x06054b50), u32(0), u16(files.length), u16(files.length), u32(list.length),
        u32(at), u16(4), Buffer.from('note')]);
}

(async () => {
    const check = ({files}, expected) => {
        assert.deepStrictEqual(files.map(({name}) => name), expected.map(({name}) => name));
        files.forEach(({content}, i) => assert.ok(expected[i].content.equals(Buffer.from(content))));
    };
    const zip = Buffer.from(await SavedGames.pack(FILES).arrayBuffer());
    const own = await SavedGames.open([asFile('saved.zip', zip)]);
    check(own, FILES);
    assert.strictEqual(own.all, true);

    const others = await SavedGames.open([asFile('again.zip', makeZip([{name: 'My games/', content: Buffer.alloc(0)},
        {name: 'My games/PROFILE.IFF', content: PROFILE}, {name: 'My games/readme.txt', content: Buffer.from('hello')}]))]);
    check(others, FILES.slice(0, 1));

    const single = await SavedGames.open([asFile('HIGHSCORE.IFF', SCORES)]);
    check(single, FILES.slice(1, 2));
    assert.strictEqual(single.all, false);

    const refuses = (name, content, message) => assert.rejects(SavedGames.open([asFile(name, content)]), message);
    await refuses('notes.txt', 'hello', /no saved games in that file/);
    await refuses('other.zip', makeZip([{name: 'readme.txt', content: PROFILE}]), /no saved games in that file/);
    await refuses('profile.iff', 'hello', /profile\.iff in there is not a file of the game/);
    await refuses('highscore.iff', PROFILE, /highscore\.iff in there is not/);
    await refuses('cut.zip', zip.subarray(0, zip.length - 30), /damaged/);
    const changed = Buffer.from(zip);
    changed[changed.indexOf('PLYR')] ^= 1;
    await refuses('changed.zip', changed, /damaged/);
    console.log('Saved games: all good');
})().catch(error => {
    console.error(error);
    process.exitCode = 1;
});

/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
'use strict';
// The reading of CD images (web/cd.js), with a small installer and disc of our own.
const assert = require('node:assert');
const zlib = require('node:zlib');
const GrachtenCD = require('../web/cd.js');

const SECTOR = 2048;
const u16 = value => Buffer.from([value & 255, value >> 8]);
const u32 = value => {
    const bytes = Buffer.alloc(4);
    bytes.writeUInt32LE(value);
    return bytes;
};
const asFile = (name, content) => Object.assign(new Blob([content]), {name});
const packed = (content, options) => Buffer.concat([zlib.deflateRawSync(content, options), u32(zlib.crc32(content))]);

// Text that packs well, bytes that don't, and long runs: between them every kind of block.
const noise = Buffer.alloc(100000);
for (let i = 0, value = 1; i < noise.length; i++) {
    value = Math.imul(value, 1103515245) + 12345 >>> 0;
    noise[i] = value >>> 16;
}
const GAME = {
    'GrachtenRacer.exe': [Buffer.from('not a program'), {strategy: zlib.constants.Z_FIXED}],
    'Media\\GameInfo.iff': [Buffer.from('tracks and boats, '.repeat(5000)), {}],
    'Media\\Texturedb.dat': [noise, {}],
    'Media\\Menu\\Stored.iff': [noise.subarray(0, 70000), {level: 0}],
    'Media\\Menu\\Run.iff': [Buffer.alloc(300000, 7), {level: 9}],
};

function makeInstaller(game) {
    const streams = [];
    const records = [];
    let at = 0;
    for (const [name, [content, options]] of Object.entries(game)) {
        const stream = packed(content, options);
        streams.push(stream);
        records.push(Buffer.concat([
            u16(0), u32(at), u32(at + stream.length), u16(0), u16(0), u32(content.length), Buffer.alloc(20),
            u32(zlib.crc32(content)), Buffer.from(`%MAINDIR%\\${name}\0`),
        ]));
        at += stream.length;
    }
    return Buffer.concat([
        Buffer.from('MZ, and then a program. '.repeat(40)), packed(Buffer.from('the first stream')),
        packed(Buffer.concat([Buffer.from('%MAINDIR%\\\0'), ...records])), packed(Buffer.from('in between')), ...streams,
    ]);
}

// files: {name: content}, or {name: {...}} for a folder.
function makeDisc(files) {
    const entry = (name, sector, size, folder) => {
        const bytes = Buffer.alloc(33 + name.length + (name.length % 2 ? 0 : 1));
        bytes[0] = bytes.length;
        bytes.writeUInt32LE(sector, 2);
        bytes.writeUInt32LE(size, 10);
        bytes[25] = folder ? 2 : 0;
        bytes[32] = name.length;
        bytes.write(name, 33, 'latin1');
        return bytes;
    };
    const pad = bytes => Buffer.concat([bytes, Buffer.alloc((SECTOR - bytes.length % SECTOR) % SECTOR)]);
    const contents = [];
    let sector = 20;
    const store = content => {
        const at = sector;
        contents.push(pad(content));
        sector += contents[contents.length - 1].length / SECTOR;
        return at;
    };
    const makeEntries = folder => Buffer.concat(Object.entries(folder).map(([name, content]) => {
        if (Buffer.isBuffer(content)) {
            return entry(name, store(content), content.length, false);
        }
        // As on a real disc, a folder comes before what is in it.
        const slot = contents.length;
        const at = store(Buffer.alloc(SECTOR));
        contents[slot] = pad(makeEntries(content));
        return entry(name, at, SECTOR, true);
    }));
    // The files are named in the second sector of the main folder.
    const entries = makeEntries(files);
    const volume = Buffer.alloc(SECTOR);
    volume.write('\x01CD001\x01', 0, 'latin1');
    entry('\0', 18, 2 * SECTOR).copy(volume, 156);
    return Buffer.concat([Buffer.alloc(16 * SECTOR), volume, Buffer.alloc(SECTOR), pad(entry('\0', 18, 2 * SECTOR)),
        pad(entries), ...contents]);
}

function makeRaw(disc, skip) {
    const sectors = [];
    for (let at = 0; at < disc.length; at += SECTOR) {
        const raw = Buffer.alloc(2352, 0xee);
        disc.copy(raw, skip, at, at + SECTOR);
        sectors.push(raw);
    }
    return Buffer.concat(sectors);
}

async function checkGame({files}) {
    const found = new Map(files.map(({name, file}) => [name, file]));
    for (const [name, [content]] of Object.entries(GAME)) {
        const file = found.get(name.replace(/\\/g, '/'));
        assert.strictEqual(file.size, content.length, name);
        assert.ok(content.equals(Buffer.from(await file.arrayBuffer())), name);
    }
}

const time = sectors => [sectors / 75 / 60, sectors / 75 % 60, sectors % 75]
    .map(part => String(Math.floor(part)).padStart(2, '0')).join(':');

(async () => {
    const setup = makeInstaller(GAME);
    const intro = noise.subarray(0, 5000);
    const winner = noise.subarray(7000, 7000 + 3 * SECTOR);
    const movies = {'INTRO.MPG;1': intro, 'NOTES.TXT;1': Buffer.from('no video'), 'WINNER.MPG;1': winner};
    const disc = makeDisc({'README.TXT;1': Buffer.from('hello'), 'Setup.EXE;1': setup, MEDIA: {MOVIES: movies}});

    const videosOf = ({files}) => files.filter(({name}) => /movies/i.test(name));
    const checkVideos = async game => {
        const videos = videosOf(game);
        assert.deepStrictEqual(videos.map(({name}) => name), ['Media/Movies/INTRO.MPG', 'Media/Movies/WINNER.MPG']);
        for (const [i, content] of [intro, winner].entries()) {
            assert.strictEqual(videos[i].file.size, content.length);
            assert.ok(content.equals(Buffer.from(await videos[i].file.arrayBuffer())));
        }
    };
    const installer = await GrachtenCD.open([asFile('Setup.EXE', setup)]);
    await checkGame(installer);
    assert.strictEqual(videosOf(installer).length, 0);
    for (const image of [asFile('game.iso', disc), asFile('game.bin', makeRaw(disc, 24))]) {
        const game = await GrachtenCD.open([image]);
        await checkGame(game);
        await checkVideos(game);
    }
    // Without the videos, or with one cut off, there is still a game.
    const plain = await GrachtenCD.open([asFile('game.iso', makeDisc({'Setup.EXE;1': setup}))]);
    await checkGame(plain);
    assert.strictEqual(videosOf(plain).length, 0);
    const winnerAt = disc.lastIndexOf(winner);
    const cut = await GrachtenCD.open([asFile('game.iso', disc.subarray(0, winnerAt + SECTOR))]);
    await checkGame(cut);
    assert.deepStrictEqual(videosOf(cut).map(({name}) => name), ['Media/Movies/INTRO.MPG']);

    // One .bin with a pause before the first music track, and one .bin for each track.
    const data = makeRaw(disc, 16);
    const first = Buffer.alloc(2352 * 80, 1);
    const second = Buffer.alloc(2352 * 90, 2);
    const start = data.length / 2352;
    const one = [
        asFile('Game.cue', `FILE "GAME.BIN" BINARY\r\n  TRACK 01 MODE1/2352\r\n    INDEX 01 00:00:00\r\n`
            + `  TRACK 02 AUDIO\r\n    INDEX 00 ${time(start)}\r\n    INDEX 01 ${time(start + 150)}\r\n`
            + `  TRACK 03 AUDIO\r\n    INDEX 01 ${time(start + 230)}\r\n`),
        asFile('game.bin', Buffer.concat([data, Buffer.alloc(2352 * 150), first, second])),
    ];
    const many = [
        asFile('t3.bin', second), asFile('t2.bin', first), asFile('t1.bin', data),
        asFile('game.cue', 'FILE t1.bin BINARY\nTRACK 01 MODE1/2352\nINDEX 01 00:00:00\n'
            + 'FILE t2.bin BINARY\nTRACK 02 AUDIO\nINDEX 01 00:00:00\nFILE t3.bin BINARY\nTRACK 03 AUDIO\nINDEX 01 00:00:00\n'),
    ];
    for (const files of [one, many]) {
        const game = await GrachtenCD.open(files);
        await checkGame(game);
        await checkVideos(game);
        assert.strictEqual(game.tracks, 2);
        const music = game.files.filter(({name}) => name.startsWith('Music/'));
        assert.deepStrictEqual(music.map(({name}) => name), ['Music/Track02.wav', 'Music/Track03.wav']);
        const sounds = await Promise.all(music.map(async ({file}) => Buffer.from(await file.arrayBuffer())));
        assert.ok(sounds[0].subarray(44).equals(first));
        assert.ok(sounds[1].subarray(44).equals(second));
        assert.strictEqual(sounds[1].readUInt32LE(40), second.length);
    }

    const refuses = (files, message) => assert.rejects(GrachtenCD.open(files), message);
    await refuses([], /Choose a file/);
    await refuses([one[0]], /Choose GAME\.BIN too/);
    await refuses([asFile('notes.txt', 'hello')], /notes\.txt is not a CD image/);
    await refuses([asFile('Setup.EXE', 'MZ'.repeat(5000))], /not the Setup\.EXE of Grachten Racer/);
    const {'GrachtenRacer.exe': program, ...others} = GAME;
    await refuses([asFile('Setup.EXE', makeInstaller({'Other.exe': program, ...others}))], /not the Setup\.EXE of Grachten/);
    await refuses([asFile('other.iso', makeDisc({'README.TXT;1': Buffer.from('hello')}))], /has no Setup\.EXE/);
    await refuses([asFile('short.iso', disc.subarray(0, disc.indexOf(setup) + setup.length - 4 * SECTOR))], /not complete/);

    // A byte that changed is noticed when the file is unpacked.
    const damaged = Buffer.from(setup);
    damaged[damaged.indexOf(noise.subarray(500, 520))] ^= 1;
    const {files} = await GrachtenCD.open([asFile('Setup.EXE', damaged)]);
    const broken = files.find(({name}) => name === 'Media/Texturedb.dat');
    await assert.rejects(broken.file.arrayBuffer(), /Media\/Texturedb\.dat is damaged/);
    console.log('CD images: all good');
})().catch(error => {
    console.error(error);
    process.exitCode = 1;
});

/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
'use strict';
// Reads the game from the player's own CD image or installer, in the browser:
//
//   const {files, tracks} = await GrachtenCD.open(chosen);
//
// chosen: File objects: a Setup.EXE, an .iso, a .bin, or a .cue with its .bin files.
// files: [{name: 'Media/...', file}] for GrachtenRacer.copyGame; tracks: how many of them
// are music. A file has the size and arrayBuffer() of a Blob; the files of the installer
// are unpacked when they are asked for. The videos are only on a CD, not in the Setup.EXE. tools/extract/wise_extract.py explains the installer.
const GrachtenCD = (() => {
    const SECTOR = 2048;
    const RAW_SECTOR = 2352; // with the sync bytes and error correction, or one of audio
    const FRAMES = 75; // sectors in a second
    const MAX_SIZE = 256 << 20;
    const FIRST_STREAMS = 0x100000; // the script is within the first megabyte
    const MAIN_FOLDER = '%MAINDIR%\\';
    const RECORD_SIZE = 42;
    const PROGRAM = 'grachtenracer.exe';

    const latin1 = new TextDecoder('windows-1252');
    const viewOf = bytes => new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
    const read = async (blob, from, to) => new Uint8Array(await blob.slice(from, to).arrayBuffer());

    const CRC_TABLE = Uint32Array.from({length: 256}, (_, value) => {
        for (let bit = 0; bit < 8; bit++) {
            value = value & 1 ? 0xedb88320 ^ (value >>> 1) : value >>> 1;
        }
        return value;
    });

    function crc32(bytes) {
        let crc = 0xffffffff;
        for (let i = 0; i < bytes.length; i++) {
            crc = CRC_TABLE[(crc ^ bytes[i]) & 0xff] ^ (crc >>> 8);
        }
        return ~crc >>> 0;
    }

    // Deflate (RFC 1951). The browser's DecompressionStream needs to know where a stream
    // ends, and doesn't tell, which is what the search for the script is about.

    // table[the next bits] = symbol << 4 | length; null when the lengths make no code.
    function makeTable(lengths) {
        const counts = new Uint16Array(16);
        for (const length of lengths) {
            counts[length]++;
        }
        counts[0] = 0;
        let bits = 15;
        while (bits > 0 && !counts[bits]) {
            bits--;
        }
        const next = new Uint32Array(17);
        for (let length = 1; length <= 15; length++) {
            next[length + 1] = (next[length] + counts[length]) << 1;
            if (next[length] + counts[length] > 1 << length) {
                return null;
            }
        }
        const table = new Uint16Array(1 << bits);
        for (let symbol = 0; symbol < lengths.length; symbol++) {
            const length = lengths[symbol];
            if (length) {
                let code = next[length]++;
                let reversed = 0;
                for (let i = 0; i < length; i++, code >>= 1) {
                    reversed = reversed << 1 | code & 1;
                }
                for (let i = reversed; i < table.length; i += 1 << length) {
                    table[i] = symbol << 4 | length;
                }
            }
        }
        return {table, mask: table.length - 1};
    }

    const LENGTH_BASE = [3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115,
        131, 163, 195, 227, 258];
    const LENGTH_BITS = [0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0];
    const DISTANCE_BASE = [1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513, 769, 1025, 1537,
        2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577];
    const DISTANCE_BITS = [0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12,
        13, 13];
    const CODE_ORDER = [16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15];
    const FIXED = [
        makeTable(Uint8Array.from({length: 288}, (_, i) => i < 144 ? 8 : i < 256 ? 9 : i < 280 ? 7 : 8)),
        makeTable(new Uint8Array(30).fill(5)),
    ];

    // The unpacked stream at start and the place where it ends, or null when there is none.
    // With a size, the stream has to be exactly that long.
    function inflate(data, start, size = -1) {
        let out = new Uint8Array(size < 0 ? 1 << 16 : size);
        let used = 0;
        let at = start;
        let buffer = 0;
        let count = 0;
        let failed = false;

        // Up to 16 bits. Past the end of the data there are zeros, and failed is set.
        const take = bits => {
            while (count < bits) {
                failed = failed || at >= data.length;
                buffer |= data[at++] << count;
                count += 8;
            }
            const value = buffer & (1 << bits) - 1;
            buffer >>>= bits;
            count -= bits;
            return value;
        };
        const symbol = ({table, mask}) => {
            while (count < 15) {
                buffer |= data[at++] << count;
                count += 8;
            }
            const entry = table[buffer & mask];
            const length = entry & 15;
            buffer >>>= length;
            count -= length;
            failed = failed || !length || at - (count >> 3) > data.length;
            return entry >> 4;
        };
        const room = more => {
            if (used + more <= out.length) {
                return true;
            }
            if (size >= 0 || used + more > MAX_SIZE) {
                return false;
            }
            const bigger = new Uint8Array(Math.max(out.length * 2, used + more));
            bigger.set(out.subarray(0, used));
            out = bigger;
            return true;
        };
        const readTables = () => {
            const literals = take(5) + 257;
            const distances = take(5) + 1;
            const codes = take(4) + 4;
            const codeLengths = new Uint8Array(19);
            for (let i = 0; i < codes; i++) {
                codeLengths[CODE_ORDER[i]] = take(3);
            }
            const table = makeTable(codeLengths);
            if (!table || literals > 286 || distances > 30) {
                return null;
            }
            const lengths = new Uint8Array(literals + distances);
            for (let i = 0; i < lengths.length;) {
                const code = symbol(table);
                if (failed) {
                    return null;
                }
                if (code < 16) {
                    lengths[i++] = code;
                    continue;
                }
                const value = code === 16 && i ? lengths[i - 1] : 0;
                const times = code === 18 ? take(7) + 11 : take(code === 17 ? 3 : 2) + 3;
                if ((code === 16 && !i) || i + times > lengths.length) {
                    return null;
                }
                lengths.fill(value, i, i + times);
                i += times;
            }
            const both = [makeTable(lengths.subarray(0, literals)), makeTable(lengths.subarray(literals))];
            return lengths[256] && both[0] && both[1] ? both : null;
        };

        for (let last = false; !last;) {
            last = take(1) === 1;
            const type = take(2);
            if (type === 0) {
                take(count & 7);
                const length = take(16);
                if ((length ^ take(16)) !== 0xffff || failed) {
                    return null;
                }
                at -= count >> 3;
                buffer = count = 0;
                if (at + length > data.length || !room(length)) {
                    return null;
                }
                out.set(data.subarray(at, at + length), used);
                at += length;
                used += length;
                continue;
            }
            const tables = type === 1 ? FIXED : type === 2 ? readTables() : null;
            if (!tables) {
                return null;
            }
            for (;;) {
                const code = symbol(tables[0]);
                if (failed) {
                    return null;
                }
                if (code < 256) {
                    if (used === out.length && !room(1)) {
                        return null;
                    }
                    out[used++] = code;
                    continue;
                }
                if (code === 256) {
                    break;
                }
                if (code > 285) {
                    return null;
                }
                const length = LENGTH_BASE[code - 257] + take(LENGTH_BITS[code - 257]);
                const far = symbol(tables[1]);
                if (failed || far > 29) {
                    return null;
                }
                const distance = DISTANCE_BASE[far] + take(DISTANCE_BITS[far]);
                if (distance > used || !room(length)) {
                    return null;
                }
                for (let i = 0; i < length; i++, used++) {
                    out[used] = out[used - distance];
                }
            }
        }
        if (failed || (size >= 0 && used !== size)) {
            return null;
        }
        return {content: out.subarray(0, used), end: at - (count >> 3)};
    }

    // The installer

    function findScript(data) {
        const view = viewOf(data);
        for (let at = 0; at < Math.min(data.length, FIRST_STREAMS);) {
            const found = inflate(data, at);
            if (found && found.end + 4 <= data.length
                && view.getUint32(found.end, true) === crc32(found.content)) {
                at = found.end + 4;
                if (latin1.decode(found.content).includes(MAIN_FOLDER)) {
                    return {script: found.content, after: at};
                }
            }
            else {
                at++;
            }
        }
        return null;
    }

    function readRecords(script, limit) {
        const text = latin1.decode(script);
        const view = viewOf(script);
        const records = [];
        for (let at = text.indexOf(MAIN_FOLDER); at >= 0; at = text.indexOf(MAIN_FOLDER, at + 1)) {
            const nameStart = at + MAIN_FOLDER.length;
            const nameEnd = text.indexOf('\0', nameStart);
            const from = at - RECORD_SIZE;
            if (from < 0 || nameEnd <= nameStart) {
                continue;
            }
            const record = {
                start: view.getUint32(from + 2, true),
                end: view.getUint32(from + 6, true),
                size: view.getUint32(from + 14, true),
                crc: view.getUint32(from + 38, true),
                name: text.slice(nameStart, nameEnd).replace(/\\/g, '/'),
            };
            // The name also occurs outside file records; those bytes make no sense as one.
            if (record.start < record.end && record.end <= limit && record.size > 0 && record.size <= MAX_SIZE
                && record.end - record.start <= record.size + 4096) {
                records.push(record);
            }
        }
        return records;
    }

    function unpack(data, base, record) {
        const found = inflate(data.subarray(0, base + record.end), base + record.start, record.size);
        return found && crc32(found.content) === record.crc ? found.content : null;
    }

    // The place that the records count from: the first one where the smallest file unpacks.
    function findBase(data, after, records) {
        const probe = records.reduce((a, b) => b.size < a.size ? b : a);
        const last = records.reduce((end, record) => Math.max(end, record.end), 0);
        for (let base = after; base + last <= data.length; base++) {
            if (unpack(data, base, probe)) {
                return base;
            }
        }
        return -1;
    }

    function openInstaller(data) {
        const found = findScript(data);
        const records = found ? readRecords(found.script, data.length) : [];
        const base = records.length ? findBase(data, found.after, records) : -1;
        // Davilex made more games with this engine and installer.
        if (base < 0 || !records.some(({name}) => name.toLowerCase() === PROGRAM)) {
            throw new Error('That is not the Setup.EXE of Grachten Racer.');
        }
        return records.map(record => ({
            name: record.name,
            file: {
                size: record.size,
                async arrayBuffer() {
                    const content = unpack(data, base, record);
                    if (!content) {
                        throw new Error(`${record.name} is damaged in that copy of the CD.`);
                    }
                    return content.buffer;
                },
            },
        }));
    }

    // The disc

    // How the data track is stored: with 2048 bytes in a sector, or raw. Null for no CD.
    async function findLayout(blob) {
        for (const [size, skip] of [[SECTOR, 0], [RAW_SECTOR, 16], [RAW_SECTOR, 24]]) {
            const at = 16 * size + skip;
            const volume = await read(blob, at, at + SECTOR);
            if (volume.length === SECTOR && latin1.decode(volume.subarray(1, 6)) === 'CD001') {
                return {size, skip, volume};
            }
        }
        return null;
    }

    async function readSectors(blob, {size, skip}, sector, length) {
        const raw = await read(blob, sector * size, (sector + Math.ceil(length / SECTOR)) * size);
        if (size === SECTOR) {
            return raw.subarray(0, length);
        }
        const data = new Uint8Array(length);
        for (let at = 0, from = skip; at < length; at += SECTOR, from += size) {
            data.set(raw.subarray(from, from + Math.min(SECTOR, length - at)), at);
        }
        return data;
    }

    // [{name, folder, sector, size}] of what is in a folder.
    async function readFolder(blob, layout, sector, size) {
        const folder = await readSectors(blob, layout, sector, size);
        const view = viewOf(folder);
        const entries = [];
        for (let at = 0; at + 33 < folder.length;) {
            const length = folder[at];
            if (!length) {
                at = (Math.floor(at / SECTOR) + 1) * SECTOR; // an entry never crosses into the next sector
                continue;
            }
            entries.push({
                name: latin1.decode(folder.subarray(at + 33, at + 33 + folder[at + 32])).replace(/;\d+$/, ''),
                folder: (folder[at + 25] & 2) !== 0,
                sector: view.getUint32(at + 2, true),
                size: view.getUint32(at + 10, true),
            });
            at += length;
        }
        return entries;
    }

    function readRoot(blob, layout) {
        const root = viewOf(layout.volume);
        return readFolder(blob, layout, root.getUint32(156 + 2, true), root.getUint32(156 + 10, true));
    }

    async function readSetup(blob, layout, root) {
        const entry = root.find(({name, folder}) => !folder && /^setup\.exe$/i.test(name));
        if (!entry) {
            throw new Error('That CD has no Setup.EXE on it, so it is not the CD of Grachten Racer.');
        }
        const setup = await readSectors(blob, layout, entry.sector, entry.size);
        if (setup.length !== entry.size) {
            throw new Error('That CD image is not complete.');
        }
        return setup;
    }

    // The videos, which the installer leaves on the CD. The game also works without them, so
    // one that isn't there, or not all of it, is no error.
    async function findVideos(blob, layout, root) {
        let entries = root;
        for (const part of ['media', 'movies']) {
            const entry = entries.find(({name, folder}) => folder && name.toLowerCase() === part);
            if (!entry) {
                return [];
            }
            entries = await readFolder(blob, layout, entry.sector, entry.size);
        }
        return entries
            .filter(({name, folder, sector, size}) => !folder && /\.mpg$/i.test(name)
                && (sector + Math.ceil(size / SECTOR)) * layout.size <= blob.size)
            .map(({name, sector, size}) => ({
                name: `Media/Movies/${name}`,
                file: {
                    size,
                    async arrayBuffer() {
                        return (await readSectors(blob, layout, sector, size)).slice().buffer;
                    },
                },
            }));
    }

    // [{number, audio, file, start}], with the start as a sector of the file.
    function readCue(text) {
        const tracks = [];
        let file = '';
        for (const line of text.split(/\r?\n/)) {
            let match;
            if ((match = /^\s*FILE\s+(?:"([^"]*)"|(\S+))/i.exec(line))) {
                file = (match[1] || match[2] || '').split(/[\\/]/).pop();
            }
            else if ((match = /^\s*TRACK\s+(\d+)\s+(\S+)/i.exec(line))) {
                tracks.push({number: Number(match[1]), audio: /^audio$/i.test(match[2]), file, start: 0});
            }
            else if (tracks.length && (match = /^\s*INDEX\s+0*1\s+(\d+):(\d+):(\d+)/i.exec(line))) {
                tracks[tracks.length - 1].start = (Number(match[1]) * 60 + Number(match[2])) * FRAMES + Number(match[3]);
            }
        }
        return tracks;
    }

    // The header of a .wav file with CD audio: 44100 Hz, two channels, 16 bits.
    function waveHeader(size) {
        const header = new Uint8Array(44);
        const view = viewOf(header);
        const text = (at, value) => header.set(Array.from(value, letter => letter.charCodeAt(0)), at);
        text(0, 'RIFF');
        view.setUint32(4, size + 36, true);
        text(8, 'WAVEfmt ');
        view.setUint32(16, 16, true);
        view.setUint16(20, 1, true);
        view.setUint16(22, 2, true);
        view.setUint32(24, 44100, true);
        view.setUint32(28, 44100 * 4, true);
        view.setUint16(32, 4, true);
        view.setUint16(34, 16, true);
        text(36, 'data');
        view.setUint32(40, size, true);
        return header;
    }

    // A track goes on until the next one starts, as in a CD drive.
    function makeMusic(tracks, bins) {
        const music = [];
        tracks.forEach((track, i) => {
            if (!track.audio) {
                return;
            }
            const bin = bins.get(track.file.toLowerCase());
            const next = tracks[i + 1];
            const end = next && next.file === track.file ? next.start * RAW_SECTOR : bin.size;
            const sound = bin.slice(track.start * RAW_SECTOR, end);
            if (sound.size) {
                music.push({
                    name: `Music/Track${String(track.number).padStart(2, '0')}.wav`,
                    file: new Blob([waveHeader(sound.size), sound]),
                });
            }
        });
        return music;
    }

    async function open(chosen) {
        const all = Array.from(chosen);
        const cue = all.find(({name}) => /\.cue$/i.test(name));
        let image = all.find(({name}) => !/\.cue$/i.test(name));
        let music = [];
        if (cue) {
            const tracks = readCue(latin1.decode(await read(cue)));
            const bins = new Map(all.map(file => [file.name.toLowerCase(), file]));
            const missing = tracks.find(({file}) => !bins.has(file.toLowerCase()));
            if (missing) {
                throw new Error(`Choose ${missing.file} too, together with ${cue.name}.`);
            }
            const data = tracks.find(({audio}) => !audio);
            if (!data) {
                throw new Error(`${cue.name} names no track with files, so it is not the CD of Grachten Racer.`);
            }
            image = bins.get(data.file.toLowerCase());
            music = makeMusic(tracks, bins);
        }
        if (!image) {
            throw new Error('Choose a file first.');
        }
        const layout = await findLayout(image);
        if (!layout && latin1.decode(await read(image, 0, 2)) !== 'MZ') {
            throw new Error(`${image.name} is not a CD image or a Setup.EXE.`);
        }
        if (!layout) {
            return {files: openInstaller(await read(image)), tracks: 0};
        }
        const root = await readRoot(image, layout);
        const files = openInstaller(await readSetup(image, layout, root));
        const videos = await findVideos(image, layout, root);
        return {files: files.concat(videos, music), tracks: music.length};
    }

    return {open, inflate, crc32};
})();

// For the test, in Node.
if (typeof module !== 'undefined') {
    module.exports = GrachtenCD;
}

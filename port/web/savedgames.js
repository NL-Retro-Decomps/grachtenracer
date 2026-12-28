/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
'use strict';
// The saved games as one .zip file, with the files that the versions for Windows and Linux
// have in their save folder too. Needs cd.js.
const SavedGames = (() => {
    // How each file starts, as text or as numbers.
    const FILES = {
        'profile.iff': /^FORM[^]{1,4}LIST/,
        'highscore.iff': /^FORM[^]{1,4}HIGH/,
        'GrachtenRacer.cfg': /^3DST/,
    };
    const MAX_SIZE = 16 << 20; // they are a few kilobytes
    const LOCAL = 0x04034b50;
    const CENTRAL = 0x02014b50;
    const END = 0x06054b50;

    const latin1 = new TextDecoder('windows-1252');
    const viewOf = bytes => new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
    const baseName = path => path.split(/[\\/]/).pop();
    const nameOf = path => Object.keys(FILES).find(name => name.toLowerCase() === baseName(path).toLowerCase());

    // [size in bytes, value]...
    function fields(...list) {
        const bytes = new Uint8Array(list.reduce((sum, [size]) => sum + size, 0));
        const view = viewOf(bytes);
        let at = 0;
        for (const [size, value] of list) {
            if (size === 2) {
                view.setUint16(at, value, true);
            }
            else {
                view.setUint32(at, value, true);
            }
            at += size;
        }
        return bytes;
    }

    // files: [{name, content}]
    function pack(files, now = new Date()) {
        const time = now.getHours() << 11 | now.getMinutes() << 5 | now.getSeconds() >> 1;
        const date = now.getFullYear() - 1980 << 9 | now.getMonth() + 1 << 5 | now.getDate();
        const parts = [];
        const central = [];
        let at = 0;
        for (const {name, content} of files) {
            const letters = new TextEncoder().encode(name);
            // Version 2.0, no flags, stored as it is.
            const same = [[2, 20], [2, 0], [2, 0], [2, time], [2, date], [4, GrachtenCD.crc32(content)],
                [4, content.length], [4, content.length], [2, letters.length], [2, 0]];
            central.push(fields([4, CENTRAL], [2, 20], ...same, [2, 0], [2, 0], [2, 0], [4, 0], [4, at]), letters);
            parts.push(fields([4, LOCAL], ...same), letters, content);
            at += 30 + letters.length + content.length;
        }
        const size = central.reduce((sum, part) => sum + part.length, 0);
        const end = fields([4, END], [2, 0], [2, 0], [2, files.length], [2, files.length], [4, size], [4, at], [2, 0]);
        return new Blob([...parts, ...central, end], {type: 'application/zip'});
    }

    // Every file in a .zip that has the name of a saved one, also when somebody packed it again.
    function unpack(bytes) {
        const damaged = () => new Error('That .zip file is damaged.');
        const view = viewOf(bytes);
        let end = bytes.length - 22;
        while (end >= 0 && view.getUint32(end, true) !== END) {
            end--;
        }
        if (end < 0) {
            throw damaged();
        }
        const files = [];
        let at = view.getUint32(end + 16, true);
        for (let left = view.getUint16(end + 10, true); left > 0; left--) {
            if (at + 46 > end || view.getUint32(at, true) !== CENTRAL) {
                throw damaged();
            }
            const method = view.getUint16(at + 10, true);
            const packed = view.getUint32(at + 20, true);
            const size = view.getUint32(at + 24, true);
            const local = view.getUint32(at + 42, true);
            const nameEnd = at + 46 + view.getUint16(at + 28, true);
            const name = nameOf(latin1.decode(bytes.subarray(at + 46, nameEnd)));
            if (name && size <= MAX_SIZE) {
                if (local + 30 > end) {
                    throw damaged();
                }
                const start = local + 30 + view.getUint16(local + 26, true) + view.getUint16(local + 28, true);
                const found = method === 0 ? {content: bytes.slice(start, start + size)}
                    : method === 8 ? GrachtenCD.inflate(bytes.subarray(0, start + packed), start, size) : null;
                if (!found || found.content.length !== size
                    || GrachtenCD.crc32(found.content) !== view.getUint32(at + 16, true)) {
                    throw damaged();
                }
                files.push({name, content: found.content});
            }
            at = nameEnd + view.getUint16(at + 30, true) + view.getUint16(at + 32, true);
        }
        return files;
    }

    // chosen: File objects: a .zip, or the files themselves. all: whether they are everything
    // that was saved, so that what isn't among them has to go.
    async function open(chosen) {
        const found = new Map();
        let all = false;
        for (const file of Array.from(chosen)) {
            if (file.size > MAX_SIZE) {
                throw new Error(`${file.name} is too big for saved games.`);
            }
            const bytes = new Uint8Array(await file.arrayBuffer());
            const zip = latin1.decode(bytes.subarray(0, 2)) === 'PK';
            all = all || zip;
            const name = nameOf(file.name);
            for (const part of zip ? unpack(bytes) : name ? [{name, content: bytes}] : []) {
                if (!FILES[part.name].test(latin1.decode(part.content.subarray(0, 16)))) {
                    throw new Error(`${part.name} in there is not a file of the game.`);
                }
                found.set(part.name, part.content);
            }
        }
        if (!found.size) {
            throw new Error('There are no saved games in that file.');
        }
        return {files: Array.from(found, ([name, content]) => ({name, content})), all};
    }

    return {names: Object.keys(FILES), pack, open};
})();

// For the test, in Node.
if (typeof module !== 'undefined') {
    module.exports = SavedGames;
}

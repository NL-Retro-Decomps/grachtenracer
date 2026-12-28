/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
'use strict';
// The browser version without its looks: where the player's files are kept, starting and
// stopping, and full screen. index.html next to this file is the plainest page around it.
//
//   const game = new GrachtenRacer({log: text => ..., exit: message => ...});
//   if (!await game.open()) await game.importFolder(files, part => ...); // or importCD
//   game.start(fullScreen);
//
// The page needs a <canvas id="canvas" width="1" height="1"> that no style gives a size:
// while the game runs it covers the whole page. After that, load the page again. importCD
// needs cd.js, and the saved games as a file need savedgames.js as well.
class GrachtenRacer {
    constructor({base = '', log = () => {}, exit = () => {}} = {}) {
        this.base = base;
        this.log = log;
        this.onExit = exit;
        this.canvas = document.getElementById('canvas');
        this.playing = false;
        this.swallowEnter = false;
    }

    // Loads the program and what this browser kept. True when the game's files are there.
    async open() {
        await new Promise((resolve, reject) => {
            window.Module = {
                canvas: this.canvas,
                locateFile: name => this.base + name,
                print: this.log,
                printErr: this.log,
                onRuntimeInitialized: resolve,
                onAbort: reason => {
                    reject(new Error(String(reason)));
                    this.stopped(`The game stopped with an error: ${reason}`);
                },
                onExit: code => this.stopped(code ? `The game stopped with error ${code}.` : ''),
            };
            const script = document.createElement('script');
            script.src = this.base + 'grachtenracer.js';
            script.onerror = () => reject(new Error('The game program could not be loaded.'));
            document.head.append(script);
        });
        const {FS, IDBFS} = Module;
        FS.mkdir('/game');
        FS.mkdir('/saves');
        FS.mount(IDBFS, {}, '/game');
        // Written to the browser's storage each time the game closes a file.
        FS.mount(IDBFS, {autoPersist: true}, '/saves');
        await this.sync(true);
        return this.hasGame();
    }

    // Between the program's files and the browser's storage; true reads, false writes.
    sync(read) {
        return new Promise((resolve, reject) => Module.FS.syncfs(read, error => error ? reject(error) : resolve()));
    }

    // GameInfo.iff is copied last, so a copy that was cut off doesn't count.
    hasGame() {
        return Module.FS.analyzePath('/game/Media/GameInfo.iff').exists;
    }

    // Copies an installed game, from an <input type="file" webkitdirectory>. progress gets
    // a number from 0 to 1.
    async importFolder(files, progress = () => {}) {
        const all = Array.from(files, file => ({file, path: file.webkitRelativePath || file.name}));
        const info = all.filter(({path}) => /(^|\/)media\/gameinfo\.iff$/i.test(path))
            .sort((a, b) => a.path.length - b.path.length)[0];
        if (!info) {
            throw new Error('That folder has no Media/GameInfo.iff in it. Choose the folder in which the game is installed.');
        }
        const root = info.path.slice(0, -'media/gameinfo.iff'.length);
        const wanted = [];
        for (const {file, path} of all) {
            if (!path.startsWith(root)) {
                continue;
            }
            const inside = path.slice(root.length);
            wanted.push({name: inside.replace(/^media\//i, 'Media/').replace(/^music\//i, 'Music/'), file});
        }
        await this.copyGame(wanted, progress);
    }

    // The same from a Setup.EXE, an .iso, or a .cue with its .bin files. Gives the number of
    // music tracks, which only the last has.
    async importCD(chosen, progress = () => {}) {
        const {files, tracks} = await GrachtenCD.open(chosen);
        await this.copyGame(files, progress);
        return tracks;
    }

    // files: [{name: 'Media/...', file}], with the size and arrayBuffer() of a Blob
    async copyGame(files, progress) {
        const {FS} = Module;
        // The profiles and times too, which the port takes over.
        files = files.filter(({name}) => /^(profile\.iff|highscore\.iff|grachtenracer\.cfg)$/i.test(name)
            || /^music\/[^/]+\.wav$/i.test(name) || /^media\//i.test(name));
        if (!files.some(({name}) => /^media\/texturedb\.dat$/i.test(name))) {
            throw new Error('There is no Media/Texturedb.dat, so it is not the whole game.');
        }
        const last = ({name}) => /^media\/gameinfo\.iff$/i.test(name);
        files.sort((a, b) => last(a) - last(b));
        const total = files.reduce((sum, {file}) => sum + file.size, 0);
        let done = 0;
        for (const {name, file} of files) {
            const folder = name.split('/').slice(0, -1).join('/');
            if (folder) {
                FS.mkdirTree('/game/' + folder);
            }
            const path = '/game/' + (last({name}) ? 'Media/GameInfo.iff' : name);
            FS.writeFile(path, new Uint8Array(await file.arrayBuffer()), {canOwn: true});
            done += file.size;
            progress(done / total);
        }
        // Or the browser may throw it away when the disk is full.
        if (navigator.storage && navigator.storage.persist) {
            navigator.storage.persist().catch(() => {});
        }
        await this.sync(false);
    }

    // Removes the game's files from the browser. The saved games stay.
    async forget() {
        const {FS} = Module;
        const clear = folder => {
            for (const name of FS.readdir(folder).filter(name => name !== '.' && name !== '..')) {
                const path = folder + '/' + name;
                if (FS.isDir(FS.stat(path).mode)) {
                    clear(path);
                    FS.rmdir(path);
                }
                else {
                    FS.unlink(path);
                }
            }
        };
        clear('/game');
        await this.sync(false);
    }

    // Where a saved file is. The game reads the one of an imported folder as long as it has
    // not saved one itself.
    findSaved(name, folders = ['/saves', '/game']) {
        const {FS} = Module;
        for (const folder of folders) {
            const found = FS.readdir(folder).find(entry => entry.toLowerCase() === name.toLowerCase());
            if (found) {
                return folder + '/' + found;
            }
        }
        return null;
    }

    hasSavedGames() {
        return SavedGames.names.some(name => this.findSaved(name));
    }

    // The profiles, settings and high scores as one .zip file, a Blob.
    exportSavedGames() {
        return SavedGames.pack(SavedGames.names.map(name => ({name, path: this.findSaved(name)}))
            .filter(({path}) => path)
            .map(({name, path}) => ({name, content: Module.FS.readFile(path)})));
    }

    // Puts back what exportSavedGames gave, or single files from a save folder. Reads and
    // checks them first; write() then replaces what this browser has.
    async readSavedGames(chosen) {
        const {files, all} = await SavedGames.open(chosen);
        return {
            write: async () => {
                const {FS} = Module;
                for (const name of all ? SavedGames.names : files.map(file => file.name)) {
                    for (const folder of ['/saves', '/game']) {
                        const path = this.findSaved(name, [folder]);
                        if (path) {
                            FS.unlink(path);
                        }
                    }
                }
                for (const {name, content} of files) {
                    FS.writeFile('/saves/' + name, content);
                }
                await this.sync(false);
            },
        };
    }

    // From a click or a key: a browser gives sound and full screen only then.
    start(fullScreen = false, options = []) {
        this.playing = true;
        // First, because SDL has a listener of its own.
        window.addEventListener('keydown', event => this.handleKey(event), true);
        window.addEventListener('keyup', event => this.handleKey(event), true);
        // Ctrl is a key of the game, and Ctrl+W closes the page.
        window.addEventListener('beforeunload', event => {
            if (this.playing) {
                event.preventDefault();
            }
        });
        document.addEventListener('fullscreenchange', () => this.fullScreenChanged());
        if (fullScreen) {
            this.toggleFullScreen();
        }
        Module.callMain(['--game', '/game', '--saves', '/saves', ...options]);
    }

    // Alt+Enter, as in the other versions. The game doesn't get that Enter, also not when it
    // is held longer than Alt.
    handleKey(event) {
        if (!this.playing || event.key !== 'Enter') {
            return;
        }
        if (event.type === 'keydown' && event.altKey && !event.repeat) {
            this.swallowEnter = true;
            this.toggleFullScreen();
        }
        if (this.swallowEnter) {
            event.preventDefault();
            event.stopImmediatePropagation();
        }
        if (event.type === 'keyup') {
            this.swallowEnter = false;
        }
    }

    // The whole page and not the canvas: the canvas follows the size of the page.
    async toggleFullScreen() {
        try {
            if (document.fullscreenElement) {
                await document.exitFullscreen();
            }
            else {
                await document.documentElement.requestFullscreen();
            }
        }
        catch (error) {
            this.log(`No full screen: ${error.message}`);
        }
    }

    fullScreenChanged() {
        const on = document.fullscreenElement !== null;
        if (on && this.playing) {
            this.canvas.style.setProperty('cursor', 'none', 'important');
            // Escape is a key of the game too. Where this isn't there (Firefox, Safari) it
            // leaves full screen first.
            if (navigator.keyboard && navigator.keyboard.lock) {
                navigator.keyboard.lock(['Escape']).catch(() => {});
            }
        }
        else {
            this.canvas.style.removeProperty('cursor');
        }
    }

    // The program's last files are written here: its own way ends with it.
    async stopped(message) {
        if (!this.playing) {
            return;
        }
        this.playing = false;
        if (document.fullscreenElement) {
            document.exitFullscreen().catch(() => {});
        }
        try {
            await this.sync(false);
        }
        catch (error) {
            message = message || `The game could not be saved: ${error.message || error}`;
        }
        this.onExit(message);
    }
}

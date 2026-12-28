/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
'use strict';
(async () => {
    const $ = id => document.getElementById(id);
    const status = text => { $('status').textContent = text; };
    const game = window.game = new GrachtenRacer({
        log: text => {
            console.log(text);
            $('log').textContent += text + '\n';
        },
        exit: message => {
            if (message) {
                status(message);
            }
            else {
                location.reload();
            }
        },
    });
    const show = hasGame => {
        $('pick').hidden = hasGame;
        $('ready').hidden = !hasGame;
        status(hasGame ? 'Ready.' : 'Choose your own copy of the game. It stays in this browser.');
    };
    const progress = part => status(`Copying the game: ${Math.round(part * 100)}%`);
    const pick = (id, copy) => $(id).addEventListener('change', async () => {
        try {
            await copy($(id).files);
            show(true);
        }
        catch (error) {
            status(error.message);
        }
        $(id).value = ''; // so that the same choice counts again
    });
    pick('folder', files => game.importFolder(files, progress));
    pick('cd', files => game.importCD(files, progress));
    // ?options=--track 1 --character 1 goes to the program.
    const options = (new URLSearchParams(location.search).get('options') || '').split(' ').filter(option => option);
    const licenceDialog = $('licence-dialog');
    const closeLicence = () => {
        if (typeof licenceDialog.close === 'function') licenceDialog.close();
        else licenceDialog.removeAttribute('open');
    };
    $('open-licence').addEventListener('click', () => {
        if (typeof licenceDialog.showModal === 'function') licenceDialog.showModal();
        else licenceDialog.setAttribute('open', '');
    });
    $('close-licence').addEventListener('click', closeLicence);
    licenceDialog.addEventListener('click', event => {
        if (event.target === licenceDialog) closeLicence();
    });
    const startGame = fullScreen => {
        closeLicence();
        $('legal-notice').hidden = true;
        game.start(fullScreen, options);
    };
    $('play').addEventListener('click', () => startGame(false));
    $('fullscreen').addEventListener('click', () => startGame(true));
    $('forget').addEventListener('click', async () => {
        await game.forget();
        show(false);
    });
    try {
        show(await game.open());
    }
    catch (error) {
        status(error.message);
    }
})();

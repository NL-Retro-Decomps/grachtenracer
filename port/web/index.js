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
        status(hasGame ? 'Ready.' : 'Choose the folder of your own copy of the game. It stays in this browser.');
    };
    $('folder').addEventListener('change', async () => {
        try {
            await game.importFolder($('folder').files, part => status(`Copying the game: ${Math.round(part * 100)}%`));
            show(true);
        }
        catch (error) {
            status(error.message);
        }
    });
    // ?options=--track 1 --character 1 goes to the program.
    const options = (new URLSearchParams(location.search).get('options') || '').split(' ').filter(option => option);
    $('play').addEventListener('click', () => game.start(false, options));
    $('fullscreen').addEventListener('click', () => game.start(true, options));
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

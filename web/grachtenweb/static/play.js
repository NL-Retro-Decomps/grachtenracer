// The Play page around the game. port/web/game.js keeps the files and runs the game.
(async () => {
  const $ = (id) => document.getElementById(id);
  const FAILED = 'grachten-play-error'; // a message that has to survive loading the page again
  const status = (text) => { $('player-status').textContent = text; };
  const fail = (text) => {
    $('player-error').textContent = text;
    $('player-error').hidden = !text;
  };
  const show = (part) => {
    $('player-choose').hidden = part !== 'choose';
    $('player-ready').hidden = part !== 'ready';
    $('player-progress').hidden = part !== 'copying';
  };

  if (!document.createElement('canvas').getContext('webgl2')) {
    status('This browser can\'t draw the game: it has no WebGL 2. Try a recent Chrome, Edge or Firefox, or turn on hardware acceleration in the settings of your browser.');
    return;
  }

  const game = new GrachtenRacer({
    base: $('player').dataset.files,
    log: (text) => console.log(text),
    // The program can't start twice, so the page loads again, with the message if there is one.
    exit: (message) => {
      if (message) sessionStorage.setItem(FAILED, message);
      location.reload();
    },
  });

  const ready = () => {
    show('ready');
    status('Your game is ready.');
  };
  const choose = () => {
    show('choose');
    status('Choose your own copy of the game. You only do this once in this browser.');
  };

  const copy = async (input, importer) => {
    if (!input.files.length) return;
    fail('');
    show('copying');
    status('Reading your files…');
    const progress = (part) => {
      $('player-progress').value = part;
      status(`Copying the game: ${Math.round(part * 100)}%`);
    };
    progress(0);
    try {
      await importer(input.files, progress);
      ready();
      showSaves(); // an installed folder brings its own
      $('play').focus();
    } catch (error) {
      choose();
      fail(error.name === 'QuotaExceededError' || error.errno
        ? 'There is no room for the game in this browser. A private window has less room, and so has a disk that is almost full.'
        : error.message);
    }
    input.value = ''; // so that the same choice counts again
  };
  for (const [button, input, importer] of [
    ['choose-cd', 'file-cd', (files, progress) => game.importCD(files, progress)],
    ['choose-folder', 'file-folder', (files, progress) => game.importFolder(files, progress)],
  ]) {
    $(button).addEventListener('click', () => $(input).click());
    $(input).addEventListener('change', () => copy($(input), importer));
  }

  const start = (fullScreen) => {
    fail('');
    document.documentElement.classList.add('playing');
    $('canvas').focus();
    game.start(fullScreen);
  };
  $('play').addEventListener('click', () => start(false));
  $('play-full').addEventListener('click', () => start(true));
  $('forget').addEventListener('click', async () => {
    await game.forget();
    choose();
    showSaves();
    $('choose-cd').focus();
  });

  // The saved games as a file
  const saves = (text, error = false) => {
    $('saves-error').hidden = !error;
    $('saves-error').textContent = error ? text : '';
    $('saves-status').textContent = error ? '' : text;
  };
  const showSaves = () => {
    $('saves').hidden = false;
    $('saves-export').disabled = !game.hasSavedGames();
    saves($('saves-export').disabled ? 'There are no saved games in this browser yet.' : '');
  };
  $('saves-export').addEventListener('click', () => {
    const link = document.createElement('a');
    link.href = URL.createObjectURL(game.exportSavedGames());
    const now = new Date();
    const day = [now.getFullYear(), now.getMonth() + 1, now.getDate()].map((n) => String(n).padStart(2, '0')).join('-');
    link.download = `grachten-racer-saved-games-${day}.zip`;
    link.click();
    setTimeout(() => URL.revokeObjectURL(link.href), 60000);
    saves(`Saved as ${link.download}, in the folder where your browser puts downloads.`);
  });
  $('saves-import').addEventListener('click', () => $('file-saves').click());
  $('file-saves').addEventListener('change', async () => {
    if (!$('file-saves').files.length) return;
    try {
      const chosen = await game.readSavedGames($('file-saves').files);
      if (!game.hasSavedGames() || confirm('Replace the saved games in this browser with the ones from the file? This can\'t be undone.')) {
        await chosen.write();
        showSaves();
        saves('The saved games are loaded.');
      } else {
        saves('Nothing was changed.');
      }
    } catch (error) {
      saves(error.message, true);
    }
    $('file-saves').value = '';
  });

  const failed = sessionStorage.getItem(FAILED);
  sessionStorage.removeItem(FAILED);
  if (failed) fail(failed);
  try {
    if (await game.open()) ready();
    else choose();
    showSaves();
  } catch (error) {
    status('The game could not be loaded. Load the page again to retry.');
    fail(error.message);
  }
})();

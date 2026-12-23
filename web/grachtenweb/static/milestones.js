// The milestone celebrations on the home page: when this browser sees a 10% checkpoint it has not seen before,
// fireworks rise from the canal and burst over the houses, dancers come up from the bottom, and a banner names the
// checkpoint and everyone who helped (copied from the Milestones list on the page), while their avatars bounce
// along the bottom of the window. 100% gets a longer show. The browser remembers the highest checkpoint it has
// seen; a first visit celebrates the latest one, so every newcomer sees a show once. Once the game is at 100%,
// every visit gets the finale.
// Fireworks and sound are the grind machine's (grind/webui/fx/fx.js), in the site's colours: the bangs are made
// here with Web Audio, with one of the cheering clips (/static/sounds/solved/) at random.
// Two visitor switches, both on until the visitor turns them off: Fireworks (fireworks and avatars) and Sound.
// The Sound switch starts and stops the music for as long as the banner is open; closing the banner ends it all.
// Browsers can hold sound back until the visitor has clicked: then the banner offers "Play with sound", and the
// first click or key anywhere (the Sound switch too, which then stays on) starts it.
// Under `python -m grachtenweb sim` a dev panel adds buttons to reach each checkpoint, and the page reloads
// when a template, style or script changes.
(() => {
  const data = JSON.parse(document.getElementById('milestone-data').textContent);
  const SEEN = 'gr-milestone-seen', FX = 'gr-effects', SOUND = 'gr-sound';
  const reached = data.milestones;
  const top = reached.length ? Math.max(...reached) : 0;
  const stored = localStorage.getItem(FX);
  let effectsOn = stored ? stored === 'on' : true;
  let soundOn = localStorage.getItem(SOUND) !== 'off';

  // ---- fireworks: shells rise from the canal and burst over the houses
  let canvas, g, parts = [], shells = [], running = false, last = 0, stopShow = null, dancersEnd = 0;
  const KINDS = ['peony', 'chrysanthemum', 'willow', 'ring', 'double', 'palm', 'crossette', 'glitter', 'multi'];
  const G = .12;
  const rand = (a, b) => a + Math.random() * (b - a);
  const pick = l => l[Math.floor(Math.random() * l.length)];
  // the site's lights: window gold, the accent orange, effective teal, the sky's pink, and white
  const COLOURS = ['#f5bb4b', '#ffb347', '#ff7a1a', '#35d2bd', '#ec9a62', '#ffd9a0', '#aebcff'];

  // where the canal is: shells start on the water and burst in the sky above the houses
  function stage() {
    const canal = document.querySelector('.canal'), hud = document.querySelector('header.hud');
    const c = canal ? canal.getBoundingClientRect() : null, h = hud ? hud.getBoundingClientRect() : null;
    if (!c || c.bottom < 0) return {water: innerHeight + 10, low: innerHeight * .15, high: innerHeight * .5};
    return {water: Math.min(innerHeight + 10, c.bottom), low: Math.max(20, h.top + 20), high: Math.max(60, c.top + 20)};
  }

  function ensureCanvas() {
    if (canvas) return;
    canvas = document.createElement('canvas');
    canvas.className = 'ms-canvas';
    canvas.setAttribute('aria-hidden', 'true');
    document.body.append(canvas);
    g = canvas.getContext('2d');
    const fit = () => { canvas.width = innerWidth * devicePixelRatio; canvas.height = innerHeight * devicePixelRatio; };
    fit();
    addEventListener('resize', fit);
  }

  function wake() { if (!running) { running = true; last = performance.now(); requestAnimationFrame(frame); } }

  function launch() {
    if (!effectsOn) return;
    ensureCanvas();
    const s = stage(), x0 = rand(.06, .94) * innerWidth, y0 = s.water;
    const ty = rand(s.low, s.high), vy = -Math.sqrt(2 * G * Math.max(40, y0 - ty)), frames = -vy / G;
    const kind = pick(KINDS), size = rand(.7, 1.2);
    shells.push({x: x0, y: y0, vx: rand(-60, 60) / frames, vy, kind, size});
    if (loud()) launchSound(x0, frames / 60);
    wake();
  }

  function spark(x, y, a, v, o) {
    parts.push(Object.assign({x, y, vx: Math.cos(a) * v, vy: Math.sin(a) * v, life: 1, decay: rand(.009, .014),
                              drag: .975, grav: .06, r: 2.2}, o));
  }

  function crackle(x, y, n) {
    for (let i = 0; i < n; i++) spark(x + rand(-30, 30), y + rand(-20, 30), rand(0, Math.PI * 2), rand(.3, 1.2),
      {colour: '#fff', decay: rand(.03, .06), r: 1.4, twinkle: true});
  }

  function burst(s) {
    const {x, y, size, kind} = s, c = pick(COLOURS), n = Math.round(rand(70, 110) * size), vmax = rand(3.6, 5.2) * size;
    const tilt = rand(0, Math.PI), flat = rand(.25, .7);
    const ring = (count, v, colour) => {
      for (let i = 0; i < count; i++) {
        const a = Math.PI * 2 * i / count, rx = Math.cos(a) * v, ry = Math.sin(a) * v * flat;
        parts.push({x, y, vx: rx * Math.cos(tilt) - ry * Math.sin(tilt), vy: rx * Math.sin(tilt) + ry * Math.cos(tilt),
                    life: 1, decay: .012, drag: .975, grav: .05, r: 2.4, colour});
      }
    };
    switch (kind) {
      case 'peony':
        for (let i = 0; i < n; i++) spark(x, y, Math.PI * 2 * i / n, vmax * rand(.85, 1), {colour: Math.random() < .15 ? '#fff' : c});
        break;
      case 'chrysanthemum':
        for (let i = 0; i < n; i++) spark(x, y, Math.PI * 2 * i / n, vmax * rand(.8, 1), {colour: c, trail: '#ffd9a0'});
        break;
      case 'willow':
        for (let i = 0; i < n; i++) spark(x, y, rand(0, Math.PI * 2), vmax * rand(.5, 1),
          {colour: '#f5bb4b', trail: '#b56f00', drag: .955, grav: .025, decay: rand(.0045, .006), r: 1.8});
        break;
      case 'ring': ring(Math.round(n * .7), vmax, c); break;
      case 'double': ring(Math.round(n * .6), vmax, c); ring(Math.round(n * .4), vmax * .55, pick(COLOURS)); break;
      case 'palm': {
        const k = Math.floor(rand(6, 10));
        for (let i = 0; i < k; i++) spark(x, y, Math.PI * 2 * i / k + rand(-.15, .15), vmax * rand(1.1, 1.3),
          {colour: c, trail: c, decay: .008, r: 3.4, grav: .07});
        break;
      }
      case 'crossette': {
        const k = Math.floor(rand(10, 16));
        for (let i = 0; i < k; i++) spark(x, y, Math.PI * 2 * i / k, vmax * .9, {colour: c, trail: c, decay: .016, r: 3, split: .55});
        break;
      }
      case 'glitter':
        for (let i = 0; i < n; i++) spark(x, y, rand(0, Math.PI * 2), vmax * rand(.3, 1),
          {colour: Math.random() < .5 ? '#fff' : '#f5bb4b', twinkle: true, decay: rand(.007, .011), r: 1.8});
        crackle(x, y, 40);
        break;
      default: {
        const cs = [c, pick(COLOURS), pick(COLOURS)];
        for (let i = 0; i < n; i++) spark(x, y, Math.PI * 2 * i / n, vmax * rand(.8, 1), {colour: pick(cs)});
      }
    }
    parts.push({x, y, vx: 0, vy: 0, life: 1, decay: .12, drag: 1, grav: 0, r: 26 * size, colour: '#fff'});
    if (loud()) { bangSound(x, size, kind); if (kind === 'willow') sizzle(x, 2.5); }
    if (parts.length > 6000) parts.splice(0, parts.length - 6000);
  }

  function frame(now) {
    const k = Math.min(3, (now - last) / 16.7), d = devicePixelRatio;
    last = now;
    g.clearRect(0, 0, canvas.width, canvas.height);
    g.globalCompositeOperation = 'lighter';
    for (const s of shells) {
      s.x += s.vx * k; s.y += s.vy * k; s.vy += G * k;
      parts.push({x: s.x + rand(-1, 1), y: s.y, vx: rand(-.3, .3), vy: rand(.5, 1.5), life: .7, decay: .05, drag: .95,
                  grav: .02, r: 1.6, colour: '#ffcf7a'});
      if (s.vy >= -.4) { s.done = true; burst(s); }
    }
    shells = shells.filter(s => !s.done);
    const born = [];
    for (const p of parts) {
      const f = Math.pow(p.drag, k);
      p.x += p.vx * k; p.y += p.vy * k; p.vy += p.grav * k; p.vx *= f; p.vy *= f; p.life -= p.decay * k;
      if (p.trail && Math.random() < .5 * k)
        born.push({x: p.x, y: p.y, vx: 0, vy: .3, life: .5, decay: .03, drag: .9, grav: .01, r: p.r * .6, colour: p.trail});
      if (p.split && p.life < p.split) {     // the crossette: each comet splits in four
        p.split = 0; p.life = 0;
        const a0 = rand(0, Math.PI / 2);
        for (let i = 0; i < 4; i++) {
          const a = a0 + i * Math.PI / 2;
          born.push({x: p.x, y: p.y, vx: Math.cos(a) * 2.6, vy: Math.sin(a) * 2.6, life: .8, decay: .02, drag: .96,
                     grav: .05, r: 1.9, colour: p.colour});
        }
      }
      let a = Math.max(0, p.life);
      if (p.twinkle) a *= Math.random() < .35 ? 1 : .15;
      if (a <= 0) continue;
      g.globalAlpha = a;
      g.fillStyle = p.colour;
      g.beginPath(); g.arc(p.x * d, p.y * d, p.r * d * (p.r > 10 ? p.life : 1), 0, Math.PI * 2); g.fill();
    }
    parts = parts.filter(p => p.life > 0).concat(born);
    g.globalAlpha = 1;
    g.globalCompositeOperation = 'source-over';
    if (parts.length || shells.length) requestAnimationFrame(frame);
    else { running = false; g.clearRect(0, 0, canvas.width, canvas.height); }
  }

  // a show of SECONDS: shells at random moments, now and then a salvo; the finale has more salvos
  function show(seconds, finale) {
    let alive = true;
    const end = performance.now() + seconds * 1000;
    const next = () => {
      if (!alive || performance.now() > end) return;
      const salvo = Math.random() < (finale ? .4 : .2) ? Math.floor(rand(3, finale ? 9 : 6)) : 1;
      for (let i = 0; i < salvo; i++) setTimeout(() => alive && launch(), i * rand(30, 140));
      setTimeout(next, rand(finale ? 150 : 250, finale ? 700 : 1100) + (salvo > 1 ? 700 : 0));
    };
    next();
    return () => { alive = false; };
  }

  function stopFireworks() {
    if (stopShow) { stopShow(); stopShow = null; }
    clearTimeout(dancersEnd);
    parts = []; shells = [];
    const d = document.querySelector('.ms-dancers');
    if (d) d.remove();
  }

  // ---- sound: every voice is panned to where its shell is and goes through a compressor, with a share of it into a
  // long reverb so the bangs echo over the canal
  let ctx = null, bus = null, noiseBuf = null, clip = null;
  const loud = () => soundOn && ctx && ctx.state === 'running';
  function audio() {
    if (!ctx) ctx = new (window.AudioContext || window.webkitAudioContext)();
    ctx.resume();                  // always: right after a suspend() the state still says 'running'
    return ctx;
  }
  function noiseBuffer(c, secs) {
    const b = c.createBuffer(1, Math.floor(c.sampleRate * secs), c.sampleRate), d = b.getChannelData(0);
    for (let i = 0; i < d.length; i++) d[i] = Math.random() * 2 - 1;
    return b;
  }
  function mix() {
    const c = audio();
    if (bus) return bus;
    const comp = c.createDynamicsCompressor();
    comp.threshold.value = -16; comp.ratio.value = 5; comp.attack.value = .003; comp.release.value = .25;
    comp.connect(c.destination);
    const verb = c.createConvolver(), len = Math.floor(c.sampleRate * 3), ir = c.createBuffer(2, len, c.sampleRate);
    for (let ch = 0; ch < 2; ch++) {
      const dd = ir.getChannelData(ch);
      for (let i = 0; i < len; i++) dd[i] = (Math.random() * 2 - 1) * Math.pow(1 - i / len, 3.5);
    }
    verb.buffer = ir;
    const back = c.createGain(); back.gain.value = .45;
    verb.connect(back); back.connect(comp);
    noiseBuf = noiseBuffer(c, 4);
    bus = {dry: comp, verb};
    return bus;
  }
  function voice(x, wet) {
    const c = audio(), b = mix(), v = c.createGain(), p = c.createStereoPanner(), w = c.createGain();
    p.pan.value = Math.max(-1, Math.min(1, (x / innerWidth) * 2 - 1)) * .85;
    w.gain.value = wet;
    v.connect(p); p.connect(b.dry); p.connect(w); w.connect(b.verb);
    return v;
  }
  function noise(c, at, dur) {
    const n = c.createBufferSource();
    n.buffer = noiseBuf;
    n.start(at, Math.random() * Math.max(0, 3.9 - dur), dur);
    return n;
  }
  // the shell going up: a rising whoosh
  function launchSound(x, secs) {
    const c = audio(), t = c.currentTime, v = voice(x, .25), bp = c.createBiquadFilter();
    bp.type = 'bandpass'; bp.Q.value = 1.2;
    bp.frequency.setValueAtTime(250, t);
    bp.frequency.exponentialRampToValueAtTime(rand(1800, 3000), t + secs);
    v.gain.setValueAtTime(0, t);
    v.gain.linearRampToValueAtTime(.22, t + secs * .4);
    v.gain.linearRampToValueAtTime(0, t + secs);
    bp.connect(v);
    noise(c, t, secs + .05).connect(bp);
  }
  // the burst: a low thump, a crack, and a body of noise that closes down; bigger shells deeper and longer
  function bangSound(x, size, kind) {
    const c = audio(), t = c.currentTime + rand(0, .06), v = voice(x, .6);
    const o = c.createOscillator(), og = c.createGain();
    o.frequency.setValueAtTime(rand(90, 130) / size, t);
    o.frequency.exponentialRampToValueAtTime(32, t + .5);
    og.gain.setValueAtTime(.9 * size, t); og.gain.exponentialRampToValueAtTime(.001, t + .7);
    o.connect(og); og.connect(v); o.start(t); o.stop(t + .75);
    const hp = c.createBiquadFilter(), hg = c.createGain();
    hp.type = 'highpass'; hp.frequency.value = 1800;
    hg.gain.setValueAtTime(.6, t); hg.gain.exponentialRampToValueAtTime(.001, t + .06);
    hp.connect(hg); hg.connect(v); noise(c, t, .08).connect(hp);
    const lp = c.createBiquadFilter(), lg = c.createGain(), tail = rand(.9, 1.6) * size;
    lp.type = 'lowpass'; lp.Q.value = .7;
    lp.frequency.setValueAtTime(rand(2500, 5000), t); lp.frequency.exponentialRampToValueAtTime(200, t + tail);
    lg.gain.setValueAtTime(.75, t); lg.gain.exponentialRampToValueAtTime(.001, t + tail);
    lp.connect(lg); lg.connect(v); noise(c, t, tail + .05).connect(lp);
    if (kind === 'chrysanthemum' || kind === 'palm' || kind === 'glitter') snaps(x, rand(.6, 1.1), Math.round(rand(8, 18)), .5);
  }
  // crackling: COUNT tiny snaps spread over SECS, starting a little after the bang
  function snaps(x, secs, count, level) {
    const c = audio(), t = c.currentTime + .25, v = voice(x, .35), hp = c.createBiquadFilter();
    hp.type = 'highpass'; hp.frequency.value = 2500;
    hp.connect(v);
    for (let i = 0; i < count; i++) {
      const at = t + Math.random() * secs, dur = rand(.004, .018), kg = c.createGain();
      kg.gain.setValueAtTime(rand(.08, .3) * level, at); kg.gain.exponentialRampToValueAtTime(.001, at + dur);
      kg.connect(hp); noise(c, at, dur + .005).connect(kg);
    }
  }
  // the willow's long, soft hiss as it falls
  function sizzle(x, secs) {
    const c = audio(), t = c.currentTime + .2, v = voice(x, .3), hp = c.createBiquadFilter();
    hp.type = 'highpass'; hp.frequency.value = 5000;
    v.gain.setValueAtTime(0, t); v.gain.linearRampToValueAtTime(.06, t + .4); v.gain.linearRampToValueAtTime(0, t + secs);
    hp.connect(v); noise(c, t, secs + .05).connect(hp);
  }
  // the music: one of the cheering clips at random, while the banner is open and the Sound switch is on
  function startMusic() {
    if (!soundOn || clip || !document.querySelector('.ms-banner')) return;
    audio();
    const l = data.sounds || [];
    if (!l.length) return;
    const c = clip = new Audio(pick(l));
    c.volume = .8;
    c.onended = () => { if (clip === c) clip = null; };
    c.play().then(() => { if (clip === c) stopWaiting(); }, e => {
      if (clip !== c) return;                      // stopped in the meantime
      clip = null;
      if (e.name === 'NotAllowedError') waitForClick();
    });
  }
  function stopSounds() {
    stopWaiting();
    if (clip) { const c = clip; clip = null; c.pause(); c.src = ''; }
    if (ctx) ctx.suspend();                        // cuts off the bangs that are still echoing
  }
  // the browser held the sound back: the banner offers "Play with sound", and the first click or key anywhere on the
  // page starts it too.
  // The Sound switch and Close do their own work.
  let waiting = false;
  function waitForClick() {
    waiting = true;
    addEventListener('pointerup', unlock, true); addEventListener('keydown', unlock, true);
    const button = document.querySelector('.ms-loud');
    if (button) button.hidden = false;
  }
  function stopWaiting() {
    waiting = false;
    removeEventListener('pointerup', unlock, true); removeEventListener('keydown', unlock, true);
    const button = document.querySelector('.ms-loud');
    if (button) button.hidden = true;
  }
  function unlock(e) {
    if (ss.contains(e.target) || (e.target.closest && e.target.closest('.ms-close'))) return;
    startMusic();
  }

  // ---- the dancers: the avatars of the checkpoint's people, bouncing along the bottom of the window, most points
  // in the middle; a coloured disc with the first letter when an avatar does not load
  function dancers(at) {
    const entry = document.getElementById('milestone-' + at);
    const people = entry ? [...entry.querySelectorAll('.ms-people a')] : [];
    if (!people.length) return;
    const stage = document.createElement('div');
    stage.className = 'ms-dancers';
    stage.setAttribute('aria-hidden', 'true');
    const order = [];
    people.slice(0, 16).forEach((a, i) => i % 2 ? order.push(a) : order.unshift(a));
    order.forEach((a, i) => {
      const d = document.createElement('div');
      d.className = 'ms-dancer';
      d.style.setProperty('--beat', rand(.38, .55).toFixed(2) + 's');
      d.style.setProperty('--delay', (-rand(0, .5)).toFixed(2) + 's');
      d.style.setProperty('--hop', Math.round(rand(18, 46)) + 'px');
      const img = document.createElement('img');
      img.alt = ''; img.width = 64; img.height = 64;
      img.onerror = () => {
        const f = document.createElement('span');
        f.className = 'ms-initial';
        f.textContent = a.textContent.trim().charAt(0).toUpperCase();
        f.style.background = COLOURS[i % COLOURS.length];
        img.replaceWith(f);
      };
      img.src = a.dataset.avatar || '';
      const name = document.createElement('span');
      name.className = 'ms-name';
      name.textContent = a.textContent.trim();
      d.append(img, name);
      stage.append(d);
    });
    document.body.append(stage);
  }

  // ---- the banner: the checkpoint's own entry of the Milestones list, with a title and a close button
  function banner(at, alsoPassed) {
    const old = document.querySelector('.ms-banner');
    if (old) old.remove();
    const entry = document.getElementById('milestone-' + at);
    const b = document.createElement('section');
    b.className = 'ms-banner panel' + (at === 100 ? ' finale' : '');
    b.setAttribute('role', 'status');
    b.setAttribute('aria-labelledby', 'ms-banner-title');
    const title = at === 100 ? 'Finished! Every byte matches' : `${at}% matched!`;
    b.innerHTML = `<p class="ms-kicker">${at === 100 ? 'Checkered flag' : 'Checkpoint'}</p>
      <h2 id="ms-banner-title">${title}</h2><div class="ms-body"></div>
      <div class="ms-actions"><button type="button" class="ms-loud" hidden>Play with sound</button>
      <button type="button" class="ms-close">Close</button></div>`;
    if (entry) {
      const line = entry.querySelector('.ms-line .muted');
      if (line) { const p = document.createElement('p'); p.className = 'ms-when'; p.append(...line.cloneNode(true).childNodes); b.querySelector('.ms-body').append(p); }
      const people = entry.querySelector('.ms-people');
      if (people) {
        const h = document.createElement('p');
        h.className = 'ms-thanks';
        h.textContent = 'With thanks to';
        b.querySelector('.ms-body').append(h, people.cloneNode(true));
      }
    }
    if (alsoPassed.length) {
      const p = document.createElement('p');
      p.className = 'ms-also';
      p.textContent = `Also passed since your last visit: ${alsoPassed.map(a => a + '%').join(', ')}.`;
      b.querySelector('.ms-body').append(p);
    }
    const close = () => { b.remove(); stopFireworks(); stopSounds(); removeEventListener('keydown', onKey); };
    const onKey = e => { if (e.key === 'Escape') close(); };
    b.querySelector('.ms-close').onclick = close;
    b.querySelector('.ms-loud').onclick = startMusic;
    addEventListener('keydown', onKey);
    document.body.append(b);
  }

  // the show itself: fireworks and dancers (when the animation is on) and the music (when sound is on); 30 s with
  // sound, about a clip's length, without it 7 s, or 20 s for 100%
  function play(at) {
    stopFireworks();
    stopSounds();
    const finale = at === 100, secs = soundOn ? 30 : finale ? 20 : 7;
    startMusic();
    if (!effectsOn) return;
    stopShow = show(secs, finale);
    dancers(at);
    dancersEnd = setTimeout(() => { const d = document.querySelector('.ms-dancers'); if (d) d.remove(); }, (secs + 3) * 1000);
  }

  function celebrate(at, alsoPassed) {
    banner(at, alsoPassed);
    play(at);
  }

  // ---- the switch
  const controls = document.querySelector('.ms-controls');
  const sw = document.createElement('button');
  sw.type = 'button';
  sw.className = 'ms-switch';
  sw.setAttribute('role', 'switch');
  sw.innerHTML = '<span class="ms-track" aria-hidden="true"><span class="ms-knob"></span></span><span>Fireworks</span>';
  function setEffects(on) {
    effectsOn = on;
    localStorage.setItem(FX, on ? 'on' : 'off');
    sw.setAttribute('aria-checked', String(on));
    if (!on) stopFireworks();
  }
  sw.onclick = () => setEffects(!effectsOn);
  const ss = document.createElement('button');
  ss.type = 'button';
  ss.className = 'ms-switch';
  ss.setAttribute('role', 'switch');
  ss.innerHTML = '<span class="ms-track" aria-hidden="true"><span class="ms-knob"></span></span><span>Sound</span>';
  function setSound(on) {
    soundOn = on;
    localStorage.setItem(SOUND, on ? 'on' : 'off');
    ss.setAttribute('aria-checked', String(on));
    if (on) startMusic(); else stopSounds();
  }
  ss.onclick = () => { if (waiting) startMusic(); else setSound(!soundOn); };
  if (controls) controls.append(sw, ss);
  setEffects(effectsOn);
  ss.setAttribute('aria-checked', String(soundOn));

  // ---- what this browser has seen
  const seenText = localStorage.getItem(SEEN);
  const seen = seenText === null ? -1 : Number(seenText) || 0;
  if (top > seen || top === 100) {                 // a first visit celebrates the latest checkpoint, 100% every visit
    celebrate(top, seenText === null ? [] : reached.filter(a => a > seen && a < top));
    localStorage.setItem(SEEN, String(top));
  }

  // ---- the simulator: buttons to reach each checkpoint, a reset, and live reload
  if (data.sim) {
    const p = document.createElement('div');
    p.className = 'ms-panel';
    const buttons = [10, 20, 30, 40, 50, 60, 70, 80, 90, 100].map(a =>
      `<button type="button" data-at="${a}"${reached.includes(a) ? ' class="done"' : ''}>${a}%</button>`).join('');
    p.innerHTML = `<h2>Simulator</h2><p>Reach a checkpoint (adds made-up builds):</p><div class="ms-row">${buttons}</div>
      <div class="ms-row"><button type="button" data-do="replay">Replay ${top || '-'}%</button>
      <button type="button" data-do="forget">Forget what this browser saw</button>
      <button type="button" data-do="reset">Start over at 0%</button></div>`;
    p.addEventListener('click', async e => {
      const t = e.target.closest('button');
      if (!t) return;
      if (t.dataset.at) { await fetch('/sim/reach?at=' + t.dataset.at); location.reload(); }
      else if (t.dataset.do === 'replay') { if (top) celebrate(top, []); }
      else if (t.dataset.do === 'forget') { localStorage.removeItem(SEEN); location.reload(); }
      else if (t.dataset.do === 'reset') { await fetch('/sim/reset'); localStorage.setItem(SEEN, '0'); location.reload(); }
    });
    document.body.append(p);
    if (location.hash === '#celebrate' && top) celebrate(top, []);      // a link that replays, for screenshots
    let version = null;
    setInterval(async () => {
      try {
        const v = (await (await fetch('/sim/version')).json()).version;
        if (version && v !== version) location.reload();
        version = v;
      } catch (e) { /* the server is restarting */ }
    }, 1000);
  }
})();

// The milestone celebrations on the home page: when this browser sees a 10% checkpoint it has not seen before,
// fireworks rise from the canal and burst over the houses, and a banner names the checkpoint and everyone who
// helped (copied from the Milestones list on the page). 100% gets a longer show. The browser remembers the
// highest checkpoint it has seen; a first visit only records it, so nobody gets old news.
// The fireworks are the grind machine's (grind/webui/fx/fx.js), without sound, in the site's colours.
// A visitor switch turns the animation off; it starts off when the system asks for reduced motion.
// Under `python -m grachtenweb sim` a dev panel adds buttons to reach each checkpoint, and the page reloads
// when a template, style or script changes.
(() => {
  const data = JSON.parse(document.getElementById('milestone-data').textContent);
  const SEEN = 'gr-milestone-seen', FX = 'gr-effects';
  const reached = data.milestones;
  const top = reached.length ? Math.max(...reached) : 0;
  const reduced = matchMedia('(prefers-reduced-motion: reduce)').matches;
  const stored = localStorage.getItem(FX);
  let effectsOn = stored ? stored === 'on' : !reduced;

  // ---- fireworks: shells rise from the canal and burst over the houses
  let canvas, g, parts = [], shells = [], running = false, last = 0, stopShow = null;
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
    shells.push({x: x0, y: y0, vx: rand(-60, 60) / frames, vy, kind: pick(KINDS), size: rand(.7, 1.2)});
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
    parts = []; shells = [];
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
      <button type="button" class="ms-close">Close</button>`;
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
    const close = () => { b.remove(); stopFireworks(); removeEventListener('keydown', onKey); };
    const onKey = e => { if (e.key === 'Escape') close(); };
    b.querySelector('.ms-close').onclick = close;
    addEventListener('keydown', onKey);
    document.body.append(b);
  }

  function celebrate(at, alsoPassed) {
    banner(at, alsoPassed);
    stopFireworks();
    if (effectsOn) stopShow = show(at === 100 ? 20 : 7, at === 100);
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
  if (controls) controls.append(sw);
  setEffects(effectsOn);

  // ---- what this browser has seen
  const seenText = localStorage.getItem(SEEN);
  if (seenText === null) {
    localStorage.setItem(SEEN, String(top));       // a first visit: nothing to celebrate yet
  }
  else {
    const seen = Number(seenText) || 0;
    if (top > seen) {
      celebrate(top, reached.filter(a => a > seen && a < top));
      localStorage.setItem(SEEN, String(top));
    }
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

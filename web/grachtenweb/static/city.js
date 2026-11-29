// The city map on the functions page: one window per game function, in address
// order, grouped into canal houses. Point at a window or tap it to see its
// function; a click or Enter opens the function page. The arrow keys walk the
// functions (up and down go a floor), Page Up and Page Down jump a house, Home
// and End go to the first and last function, Escape hides the label.
// The table under the map lists the same functions for anyone without this.
(function () {
  const city = document.querySelector('.city[data-src]');
  if (!city) return;
  const wrap = city.parentElement;
  const tip = document.getElementById('city-tip');
  const note = wrap.querySelector('.city-status');
  const LABEL = { m: 'Matched', e: 'Effective', p: 'In progress', s: 'Stub', t: 'To do' };
  // A fixed street: the same houses on every visit.
  const COLS = [4, 5, 4, 5, 4, 5, 5, 4];
  const ROWS = [6, 7, 5, 6, 7, 6, 5, 7];
  const GABLES = ['step', 'neck', 'bell', 'spout', 'neck', 'step', 'bell'];
  const FACADES = [1, 3, 2, 4, 1, 2, 3, 4, 2, 1, 4, 3];
  const hex = (a) => '0x' + a.toString(16).padStart(8, '0');
  const escapeHtml = (s) => s.replace(/[&<>"]/g, (c) => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' }[c]));

  function say(text, retry) {
    note.textContent = text;
    if (retry) {
      const again = document.createElement('button');
      again.type = 'button';
      again.className = 'small';
      again.textContent = 'Try again';
      again.addEventListener('click', load);
      note.append(' ', again);
    }
    note.hidden = false;
  }

  function load() {
    say('Loading the map…');
    fetch(city.dataset.src, { headers: { Accept: 'application/json' } })
      .then((r) => { if (!r.ok) throw new Error(r.status); return r.json(); })
      .then(build)
      .catch(() => say('The map did not load. The list below has the same functions.', true));
  }

  function build(D) {
    const N = D.status ? D.status.length : 0;
    if (!N) { say('No functions yet. The map fills after the first build of main reports to this site.'); return; }
    const addr = new Array(N);
    for (let i = 0, a = D.base; i < N; i++) { a += D.step[i]; addr[i] = a; }

    // The functions that pass the filters, one bit each, from the page itself.
    // A build that reported after the page loaded can change the list, so the
    // bits only apply to the map of the same build.
    let hit = null;
    let stale = false;
    if (city.dataset.mask) {
      if (String(D.ingest) === city.dataset.ingest) {
        const bytes = atob(city.dataset.mask);
        hit = (i) => (bytes.charCodeAt(i >> 3) >> (7 - (i & 7))) & 1;
      } else {
        stale = true;
      }
    }

    const houseStart = [];
    const houseCols = [];
    let html = '';
    for (let i = 0, h = 0; i < N; h++) {
      const cols = COLS[h % COLS.length];
      const count = Math.min(cols * ROWS[(h * 3) % ROWS.length], N - i);
      let windows = '';
      let any = false;
      for (let k = i; k < i + count; k++) {
        const s = D.status[k];
        let cls = s === 'm' || s === 'e' || s === 'p' ? s : '';
        if (hit && hit(k)) { cls += cls ? ' hit' : 'hit'; any = true; }
        windows += cls ? '<i class="' + cls + '"></i>' : '<i></i>';
      }
      html += '<div class="house f' + FACADES[h % FACADES.length] + ' g-' + GABLES[(h * 5) % GABLES.length] +
        (any ? ' has-hit' : '') + '" style="--cols:' + cols + '"><div class="gable"></div><div class="facade">' +
        windows + '</div></div>';
      houseStart.push(i);
      houseCols.push(cols);
      i += count;
    }
    city.innerHTML = html;
    city.classList.toggle('filtering', !!hit);
    if (stale) say('A new build of main reported while this page loaded. Reload the page to light up the functions that pass your filters.');
    else note.hidden = true;
    city.hidden = false;

    const houses = Array.from(city.children);
    houses.forEach((house, h) => { house.dataset.start = houseStart[h]; });
    const windows = city.getElementsByTagName('i');

    // Spread the houses over rows of equal length, so the city ends in a
    // straight edge instead of a last row with a few houses on it.
    function layout() {
      city.querySelectorAll('.br').forEach((b) => b.remove());
      const gap = parseFloat(getComputedStyle(city).columnGap) || 0;
      const widths = houses.map((h) => h.offsetWidth + gap);
      const total = widths.reduce((a, b) => a + b, 0);
      const room = Math.max(city.clientWidth - Math.max(...widths), 1);
      const rows = Math.max(1, Math.ceil(total / room));
      const target = total / rows;
      let cum = 0;
      let row = 0;
      houses.forEach((h, k) => {
        const r = Math.min(rows - 1, Math.floor((cum + widths[k] / 2) / target));
        if (r > row) {
          const br = document.createElement('span');
          br.className = 'br';
          city.insertBefore(br, h);
          row = r;
        }
        cum += widths[k];
      });
    }
    let laidOutAt = 0;
    new ResizeObserver(() => {
      if (city.clientWidth === laidOutAt) return;
      laidOutAt = city.clientWidth;
      layout();
      hide();
    }).observe(city);

    let current = -1;
    let pinned = false;
    let lastPointer = 'mouse';

    const houseOf = (i) => {
      let lo = 0;
      let hi = houseStart.length - 1;
      while (lo < hi) { const mid = (lo + hi + 1) >> 1; if (houseStart[mid] <= i) lo = mid; else hi = mid - 1; }
      return lo;
    };
    const indexOf = (el) => Number(el.closest('.house').dataset.start) +
      Array.prototype.indexOf.call(el.parentElement.children, el);

    function select(i, opts) {
      i = Math.max(0, Math.min(N - 1, i));
      if (current >= 0) windows[current].classList.remove('sel');
      current = i;
      const w = windows[i];
      w.classList.add('sel');
      const name = D.name[i];
      const hint = D.hint[i];
      const label = name ? '<b>' + escapeHtml(name) + '</b>'
        : '<b class="hint">' + (hint ? escapeHtml(hint) : 'No name yet') + '</b>';
      tip.innerHTML = '<code>' + hex(addr[i]) + '</code>' + label +
        '<span>' + D.size[i].toLocaleString('en') + ' bytes · ' + LABEL[D.status[i]] +
        (hit && hit(i) ? ' · passes your filters' : '') + '</span>' +
        (opts && opts.link ? '<a href="/functions/' + hex(addr[i]) + '">Open the function page</a>' : '');
      tip.hidden = false;
      const box = wrap.getBoundingClientRect();
      const r = w.getBoundingClientRect();
      const x = r.left + r.width / 2 - box.left;
      tip.style.left = Math.min(Math.max(x, 8), box.width - 8) + 'px';
      tip.style.top = (r.top - box.top) + 'px';
      tip.classList.toggle('flip', x > box.width / 2);
      tip.classList.toggle('below', r.top - box.top < 90);
    }

    function hide() {
      if (current >= 0) windows[current].classList.remove('sel');
      tip.hidden = true;
      pinned = false;
    }

    const open = (i) => { location.href = '/functions/' + hex(addr[i]); };

    city.addEventListener('pointerdown', (e) => { lastPointer = e.pointerType; });
    city.addEventListener('pointermove', (e) => {
      if (e.pointerType !== 'mouse' || pinned) return;
      if (e.target.tagName === 'I') select(indexOf(e.target));
    });
    city.addEventListener('pointerleave', (e) => { if (e.pointerType === 'mouse' && !pinned) hide(); });
    city.addEventListener('click', (e) => {
      if (e.target.tagName !== 'I') return;
      const i = indexOf(e.target);
      if (lastPointer === 'mouse') { open(i); return; }
      // Touch and pen: show the label with a link instead of leaving the page.
      pinned = true;
      select(i, { link: true });
    });
    document.addEventListener('pointerdown', (e) => {
      if (pinned && !wrap.contains(e.target)) hide();
    });
    city.addEventListener('focus', () => {
      if (current < 0) {
        let first = -1;
        if (hit) { for (let i = 0; i < N && first < 0; i++) if (hit(i)) first = i; }
        if (first < 0) first = D.status.search(/[me]/);
        current = first < 0 ? 0 : first;
      }
      select(current);
    });
    city.addEventListener('blur', (e) => { if (!wrap.contains(e.relatedTarget)) hide(); });
    city.addEventListener('keydown', (e) => {
      const h = houseOf(Math.max(current, 0));
      const moves = {
        ArrowRight: current + 1, ArrowLeft: current - 1,
        ArrowDown: current + houseCols[h], ArrowUp: current - houseCols[h],
        PageDown: h + 1 < houseStart.length ? houseStart[h + 1] : N - 1, PageUp: houseStart[Math.max(0, h - 1)],
        Home: 0, End: N - 1,
      };
      if (e.key in moves) { select(moves[e.key]); e.preventDefault(); }
      else if (e.key === 'Enter' && current >= 0) { open(current); }
      else if (e.key === 'Escape') { hide(); }
    });
  }

  load();
})();

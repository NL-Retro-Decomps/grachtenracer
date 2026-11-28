// Hover and keyboard tooltip for the progress chart. The table under the chart
// has the same numbers for anyone who doesn't use this.
(function () {
  for (const fig of document.querySelectorAll('figure.chart[data-points]')) {
    const points = JSON.parse(fig.dataset.points);
    const svg = fig.querySelector('svg');
    const cross = svg.querySelector('.crosshair');
    const dot = svg.querySelector('.focus');
    const tip = fig.querySelector('.tooltip');
    let current = points.length - 1;

    function show(i) {
      current = Math.max(0, Math.min(points.length - 1, i));
      const p = points[current];
      cross.setAttribute('x1', p.x);
      cross.setAttribute('x2', p.x);
      cross.setAttribute('visibility', 'visible');
      dot.setAttribute('cx', p.x);
      dot.setAttribute('cy', p.y);
      dot.setAttribute('visibility', 'visible');
      tip.textContent = p.value + ' matched, ' + p.functions + ' functions, ' + p.date + (p.pr ? ', PR #' + p.pr : '');
      const box = svg.getBoundingClientRect();
      const scale = box.width / svg.viewBox.baseVal.width;
      tip.style.left = Math.min(Math.max(p.x * scale, 90), box.width - 90) + 'px';
      tip.style.top = (p.y * scale) + 'px';
      tip.hidden = false;
    }

    function hide() {
      cross.setAttribute('visibility', 'hidden');
      dot.setAttribute('visibility', 'hidden');
      tip.hidden = true;
    }

    function nearest(clientX) {
      const box = svg.getBoundingClientRect();
      const x = (clientX - box.left) * svg.viewBox.baseVal.width / box.width;
      let best = 0;
      for (let i = 1; i < points.length; i++) {
        if (Math.abs(points[i].x - x) < Math.abs(points[best].x - x)) best = i;
      }
      return best;
    }

    svg.addEventListener('pointermove', (e) => show(nearest(e.clientX)));
    svg.addEventListener('pointerleave', hide);
    svg.addEventListener('focus', () => show(current));
    svg.addEventListener('blur', hide);
    svg.addEventListener('keydown', (e) => {
      if (e.key === 'ArrowLeft') { show(current - 1); e.preventDefault(); }
      else if (e.key === 'ArrowRight') { show(current + 1); e.preventDefault(); }
      else if (e.key === 'Home') { show(0); e.preventDefault(); }
      else if (e.key === 'End') { show(points.length - 1); e.preventDefault(); }
      else if (e.key === 'Escape') { hide(); }
    });
  }
})();

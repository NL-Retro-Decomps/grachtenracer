// The number keys follow the numbered menu links, like the shortcuts on a CD menu.
// Ignored while typing, and with a modifier key held.
document.addEventListener('keydown', (e) => {
  if (document.documentElement.classList.contains('playing')) return; // the keys are the game's
  if (e.altKey || e.ctrlKey || e.metaKey || e.shiftKey || e.defaultPrevented) return;
  if (e.target.closest('input, textarea, select, [contenteditable], .city, [role="img"][tabindex], svg[tabindex]')) return;
  const link = document.querySelector(`.tabs a[data-key="${CSS.escape(e.key)}"]`);
  if (!link || link.getAttribute('aria-current') === 'page') return;
  e.preventDefault();
  link.click();
});

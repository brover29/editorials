'use strict';
const all = (s, r = document) => [...r.querySelectorAll(s)];
const mark = (list, on, name = 'aria-current') => list.forEach((e) => { if (e === on) e.setAttribute(name, 'true'); else e.removeAttribute(name); });

function home() {
  const old = /^#(\d{4}-\d-[a-z]\d*)$/.exec(location.hash); // ссылки прошлой версии сайта
  if (old) return location.replace(`site/zhauty/${old[1]}.html`);
  const tabs = all('[role=tab]'), panel = (t) => document.getElementById(t.getAttribute('aria-controls'));
  const choose = (tab) => {
    for (const t of all('[role=tab]', tab.closest('[role=tablist]'))) {
      t.setAttribute('aria-selected', t === tab);
      t.tabIndex = t === tab ? 0 : -1;
      panel(t).classList.toggle('on', t === tab);
    }
  };
  const open = (id) => {
    const tab = tabs.find((t) => t.hash === '#' + id);
    if (!tab) return;
    const sheet = tab.closest('.sheet');
    if (sheet) choose(tabs.find((t) => panel(t) === sheet));
    choose(tab);
  };
  for (const list of all('[role=tablist]')) {
    choose(all('[role=tab]', list)[0]);
    list.addEventListener('click', (e) => {
      const tab = e.target.closest('[role=tab]');
      if (!tab || e.ctrlKey || e.metaKey || e.shiftKey) return;
      e.preventDefault();
      history.replaceState(null, '', tab.hash);
      open(tab.hash.slice(1));
    });
    list.addEventListener('keydown', (e) => {
      const step = { ArrowRight: 1, ArrowDown: 1, ArrowLeft: -1, ArrowUp: -1 }[e.key], mine = all('[role=tab]', list), i = mine.indexOf(e.target);
      if (!step || i < 0) return;
      e.preventDefault();
      const next = mine[(i + step + mine.length) % mine.length];
      next.focus();
      next.click();
    });
  }
  open(location.hash.slice(1));
  addEventListener('hashchange', () => open(location.hash.slice(1)));
}

function task() {
  const video = document.querySelector('video');
  if (video) {
    const chapters = all('.chapters button'), speeds = all('.speed button');
    for (const b of chapters) b.onclick = () => { video.currentTime = +b.dataset.at; video.play().catch(() => {}); };
    video.addEventListener('timeupdate', () => mark(chapters, chapters.filter((b) => video.currentTime >= b.dataset.at - .05).pop()));
    for (const b of speeds) b.onclick = () => { video.defaultPlaybackRate = video.playbackRate = +b.dataset.speed; };
    const showSpeed = () => {
      for (const b of speeds) b.setAttribute('aria-pressed', +b.dataset.speed === video.playbackRate);
      try { localStorage.speed = video.playbackRate; } catch {}
    };
    try { video.defaultPlaybackRate = video.playbackRate = +localStorage.speed || 1; } catch {}
    showSpeed();
    video.addEventListener('ratechange', showSpeed);
    video.addEventListener('error', () => { document.querySelector('.fail').hidden = false; });
  }

  const copy = document.querySelector('.copy');
  if (copy) copy.onclick = async () => {
    const code = all('.code code span').map((s) => s.textContent).join('\n') + '\n';
    try { await navigator.clipboard.writeText(code); } catch {
      const t = document.body.appendChild(Object.assign(document.createElement('textarea'), { value: code }));
      t.select();
      document.execCommand('copy');
      t.remove();
      copy.focus();
    }
    copy.textContent = 'Скопировано';
    setTimeout(() => { copy.textContent = 'Скопировать'; }, 1800);
  };

  // закладки и список разделов показывают, где сейчас читатель
  const groups = ['.flags a', '.parts a'].map((s) => all(s)).filter((g) => g.length);
  const where = () => {
    const end = innerHeight + scrollY >= document.documentElement.scrollHeight - 4;
    for (const links of groups) {
      const seen = links.filter((a) => document.getElementById(a.hash.slice(1)).getBoundingClientRect().top < innerHeight * .4);
      mark(links, links[0].closest('.flags') ? (end ? links.at(-1) : seen.at(-1) || links[0]) : seen.at(-1));
    }
  };
  let busy = false;
  addEventListener('scroll', () => { if (!busy) { busy = true; requestAnimationFrame(() => { busy = false; where(); }); } }, { passive: true });
  addEventListener('resize', where);
  where();
}

if (document.body.classList.contains('home')) home(); else task();

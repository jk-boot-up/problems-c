// Opens each animation page in headless Chromium, runs every scenario and renders every step, and fails on tracer
// or page errors. A few pages work side by side, and each
// loads one animation after the other, because opening a page takes far longer than playing an animation. Usage: node tools/check_animations.js <project-dir>...
const { chromium } = require('playwright');
const path = require('path');
const PAGES = 4;

async function check(page, errors, dir) {
  errors.length = 0;
  await page.goto('file://' + path.resolve(dir, 'animation/index.html'));
  const { res, cx, code } = await page.evaluate(() => {
    document.querySelector('[data-tab="walk"]').click();
    const res = (window.__scenarios || []).map(run => {
      const fr = run();
      for (let i = 0; i < fr.length; i++) document.getElementById('next').click();
      const err = fr.find(f => f.say.startsWith('Tracer error'));
      return { n: fr.length, err: err ? err.say : '' };
    });
    return { res, cx: [PROBLEM.time, PROBLEM.space, PROBLEM.tc, PROBLEM.sc].join(' '), code: document.getElementById('srccode').textContent };
  });
  const bad = res.filter(r => r.n < 4 || r.err);
  const ok = res.length > 0 && !bad.length && !errors.length && !cx.includes('?') && code.includes('#include');
  console.log(`${ok ? 'OK  ' : 'FAIL'} ${path.basename(path.dirname(path.resolve(dir)))}/${path.basename(dir)} steps=${res.map(r => r.n).join('/')} ${errors.join(' | ')} ${bad.map(b => b.err).join(' | ')}`);
  return ok;
}

(async () => {
  const browser = await chromium.launch({ channel: process.env.BROWSER_CHANNEL || undefined });
  const context = await browser.newContext();
  const queue = process.argv.slice(2);
  let failed = 0;
  await Promise.all(Array.from({ length: PAGES }, async () => {
    const page = await context.newPage(), errors = [];
    page.on('pageerror', e => errors.push(e.message));
    page.on('console', m => m.type() === 'error' && errors.push(m.text()));
    while (queue.length) if (!(await check(page, errors, queue.shift()))) failed++;
  }));
  await browser.close();
  process.exit(failed ? 1 : 0);
})();

// Prints RUNNING.html to RUNNING.pdf. Links to files point to GitHub, so the PDF also works on its own.
// Usage: node tools/make_pdf.js (needs Playwright and Google Chrome)
const { chromium } = require('playwright');
const path = require('path');

const ROOT = path.resolve(__dirname, '..');
const REPO = 'https://github.com/jk-boot-up/problems-c/blob/main/';

(async () => {
  const browser = await chromium.launch({ channel: 'chrome' });
  const page = await browser.newPage();
  await page.goto('file://' + path.join(ROOT, 'RUNNING.html'));
  await page.click('button[data-theme="light"]');
  await page.evaluate(repo => document.querySelectorAll('a[href]').forEach(a => {
    const h = a.getAttribute('href');
    if (!h.startsWith('#') && !h.startsWith('http')) a.href = repo + h.replace('animation/index.html', 'README.md');
  }), REPO);
  await page.pdf({
    path: path.join(ROOT, 'RUNNING.pdf'), format: 'A4', printBackground: true, outline: true, tagged: false,
    margin: { top: '14mm', bottom: '16mm', left: '12mm', right: '12mm' }, displayHeaderFooter: true, headerTemplate: '<span></span>',
    footerTemplate: '<div style="width:100%;text-align:center;font-size:8px;color:#5d6880"><span class="pageNumber"></span> / <span class="totalPages"></span></div>',
  });
  await browser.close();
})();

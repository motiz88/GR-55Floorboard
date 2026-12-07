// Runs the WebAssembly build in headless Chromium with a Web MIDI port called
// "GR-55" connected to fake_gr55.py, and records what crosses it.
//
//   node web_run.mjs BUILD_DIR OUT_DIR [seconds] [actions.json]
//
// Writes OUT_DIR/app_midi.jsonl (each message as the page sent or received it,
// with performance.now() timestamps), OUT_DIR/fake_gr55.jsonl (the fake
// device's own log), OUT_DIR/console.log and screenshots. actions.json is an
// optional list of actions at given seconds: {"at": s, "click": [x, y]},
// {"at": s, "key": "Enter"}, {"at": s, "shot": name}, and "chooseFile": path
// alongside a click that opens the browser's file chooser.
import { chromium } from 'playwright';
import { spawn } from 'node:child_process';
import http from 'node:http';
import fs from 'node:fs';
import path from 'node:path';
import readline from 'node:readline';
import { fileURLToPath } from 'node:url';

const [buildArg, outDir, secondsArg, actionsFile] = process.argv.slice(2);
const buildDir = path.resolve(buildArg);
const seconds = Number(secondsArg ?? 40);
const actions = actionsFile ? JSON.parse(fs.readFileSync(actionsFile, 'utf8')) : [];
fs.mkdirSync(outDir, { recursive: true });
const here = path.dirname(fileURLToPath(import.meta.url));

// Static server with the headers Qt's threaded WebAssembly build needs.
const types = { '.html': 'text/html', '.js': 'text/javascript', '.wasm': 'application/wasm', '.svg': 'image/svg+xml' };
const server = http.createServer((req, res) => {
  const file = path.join(buildDir, decodeURIComponent(new URL(req.url, 'http://x').pathname));
  if (!file.startsWith(buildDir) || !fs.existsSync(file) || fs.statSync(file).isDirectory()) {
    res.writeHead(404); res.end(); return;
  }
  res.writeHead(200, {
    'Content-Type': types[path.extname(file)] ?? 'application/octet-stream',
    'Cross-Origin-Opener-Policy': 'same-origin',
    'Cross-Origin-Embedder-Policy': 'require-corp',
  });
  fs.createReadStream(file).pipe(res);
});
await new Promise(r => server.listen(8765, '127.0.0.1', r));

const fake = spawn('python3', ['-I', path.join(here, 'fake_gr55.py'), '--stdio', '--log', path.join(outDir, 'fake_gr55.jsonl')],
                   { stdio: ['pipe', 'pipe', 'pipe'] });
// A device that answers late makes the editor retry, so start it first.
await new Promise((resolve, reject) => {
  readline.createInterface({ input: fake.stderr }).on('line', line => {
    if (line.includes('ready')) resolve(); else process.stderr.write(line + '\n');
  });
  fake.on('exit', code => reject(new Error(`fake_gr55.py exited with ${code}`)));
});

const browser = await chromium.launch({ args: ['--enable-features=SharedArrayBuffer'] });
const page = await browser.newPage({ viewport: { width: 1920, height: 1080 } });
const consoleLog = fs.createWriteStream(path.join(outDir, 'console.log'));
page.on('console', m => consoleLog.write(`[${m.type()}] ${m.text()}\n`));
page.on('pageerror', e => consoleLog.write(`[pageerror] ${e.stack ?? e}\n`));

await page.exposeFunction('__gr55Send', hex => { fake.stdin.write(hex + '\n'); });
readline.createInterface({ input: fake.stdout }).on('line', line => {
  page.evaluate(h => window.__gr55Deliver(h), line.trim()).catch(() => {});
});

// A Web MIDI implementation with one input and one output, both "GR-55".
// GR55_NO_SAVE_PICKER=1 takes away Chrome's File System Access API, whose
// Save dialog a test cannot answer, so that saving goes to downloads as in
// browsers without it.
if (process.env.GR55_NO_SAVE_PICKER) await page.addInitScript(() => {
  delete window.showOpenFilePicker;
  delete window.showSaveFilePicker;
});

await page.addInitScript(() => {
  Error.stackTraceLimit = 100;
  const log = window.__gr55Log = [];
  const hex = data => Array.from(data, b => b.toString(16).padStart(2, '0')).join('').toUpperCase();
  const input = { id: 'gr55-in', name: 'GR-55', manufacturer: 'Roland', type: 'input', state: 'connected',
                  connection: 'open', onmidimessage: null, addEventListener() {}, removeEventListener() {} };
  const output = { id: 'gr55-out', name: 'GR-55', manufacturer: 'Roland', type: 'output', state: 'connected',
                   connection: 'open', addEventListener() {}, removeEventListener() {},
                   send(data) {
                     const h = hex(data);
                     log.push({ t: performance.now(), dir: 'out', hex: h });
                     window.__gr55Send(h);
                   } };
  window.__gr55Deliver = h => {
    const data = new Uint8Array(h.match(/../g).map(x => parseInt(x, 16)));
    const t = performance.now();
    log.push({ t, dir: 'in', hex: h });
    if (input.onmidimessage) {
      try { input.onmidimessage({ data, timeStamp: t }); }
      catch (e) { console.error('onmidimessage threw', e && e.stack || e); }
    } else {
      console.warn('MIDI input not open; dropped ' + h);
    }
  };
  const access = { inputs: new Map([[input.id, input]]), outputs: new Map([[output.id, output]]),
                   sysexEnabled: true, onstatechange: null, addEventListener() {}, removeEventListener() {} };
  navigator.requestMIDIAccess = async () => access;
});

// Files the page offers for download land in OUT_DIR/downloads.
page.on('download', d => d.saveAs(path.join(outDir, 'downloads', d.suggestedFilename())));

const t0 = Date.now();
await page.goto('http://127.0.0.1:8765/GR-55FloorBoard.html');
const done = new Set();
while ((Date.now() - t0) / 1000 < seconds) {
  const now = (Date.now() - t0) / 1000;
  for (const [i, a] of actions.entries()) {
    if (done.has(i) || a.at > now) continue;
    done.add(i);
    if (a.chooseFile) page.once('filechooser', chooser => chooser.setFiles(a.chooseFile));
    if (a.click) await page.mouse.click(a.click[0], a.click[1]);
    if (a.key) await page.keyboard.press(a.key);
    if (a.shot) await page.screenshot({ path: path.join(outDir, a.shot + '.png') });
  }
  await new Promise(r => setTimeout(r, 100));
}
await page.screenshot({ path: path.join(outDir, 'final.png') });
const log = await page.evaluate(() => window.__gr55Log);
fs.writeFileSync(path.join(outDir, 'app_midi.jsonl'), log.map(e => JSON.stringify(e)).join('\n') + '\n');
await browser.close();
fake.kill();
server.close();
console.log(`${log.length} messages; logs in ${outDir}`);

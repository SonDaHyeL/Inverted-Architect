// 잠수함 큐브의 모델을 만든다: node Tools/make_sub_meshes.js <출력 폴더>
// 단위와 방향은 make_reef_meshes.js와 같다. 큰 장식(Big*)과 외장(Case*)은 실제의 다섯 배로 저장한다.
const { Mesh, polar, unit } = require('./mesh.js');
Mesh.out = process.argv[2];
require('fs').mkdirSync(Mesh.out, { recursive: true });
const { curve, blob } = require('./nature.js');
const { surface, place, box, pipe, rod, put, rivet, gear, porthole } = require('./sea.js');
const make = name => new Mesh('SM_Sub_' + name);
const S = 5;
let m;
const SIDES = [[1, 0, 0], [-1, 0, 0], [0, 1, 0], [0, -1, 0], [0, 0, 1], [0, 0, -1]];

// 몸통. 못을 박은 철판이고, 돌기는 테를 두른 철판 상자이다. 한 변이 100이다.
const studs = (m, face, at, r) => { for (const n of SIDES) put(m, m => { for (const x of [-at, at]) for (const y of [-at, at]) blob(m, [x, y, 0], [r, r, r * 0.6], 10); }, n.map(v => v * face), n); };
m = make('Core'); box(m, [0, 0, 0], [50, 50, 50], 4, 3); studs(m, 50, 38, 4.4); m.save();
m = make('Plate'); box(m, [0, 0, 0], [44, 44, 44], 2); for (const a of [-1, 1]) for (const b of [-1, 1]) { box(m, [a * 42, b * 42, 0], [8, 8, 49], 3); box(m, [a * 42, 0, b * 42], [8, 49, 8], 3); box(m, [0, a * 42, b * 42], [49, 8, 8], 3); }
studs(m, 50, 42, 3.6); for (const n of SIDES) put(m, m => m.lathe([[24, -1], [24, 2.5], [20, 4], [0, 4.5]], 40, 35), n.map(v => v * 44), n); m.save();

// 부품. 파란 부품은 끝(+z)이 뾰족하고 노란 부품은 둥글다.
m = make('PartValve'); { const P = Array.from({ length: 73 }, (_, i) => [...polar(37, i * 5), 6, 7]); m.tube(P, 16, [0, 0, 1], true); m.lathe([[0, -30], [16, -30], [16, -22], [9, -18], [9, 6], [12, 10], [12, 16], [0, 20]], 40, 40); for (let i = 0; i < 5; i++) { const [c, s] = polar(1, i * 72); m.tube([[c * 8, s * 8, 8, 5], [c * 36, s * 36, 6, 4.4]], 14, [0, 0, 1], true); } } m.save();
m = make('PartTorpedo').lathe([[0, -42], [9, -42], [15, -30], [21, -14], [22, 4], [20, 20], [14, 36], [6, 46], [0, 50]], 48, 45); m.lathe([[20, -6], [23.6, -5], [23.6, 1], [20, 2]], 48, 35); for (let i = 0; i < 4; i++) { const from = m.v.length, [c, s] = polar(1, i * 90 + 45); box(m, [22, 0, -34], [13, 2.4, 11], 2); m.map(from, ([x, y, z]) => [x * c - y * s, x * s + y * c, z - (x - 10) * 0.3]); } m.save();
m = make('PartPorthole').lathe([[30, -16], [44, -16], [46, -10], [46, 4], [42, 11], [34, 11], [30, 5]], 72, 40); m.lathe([[0, -14], [31, -14], [31, 0], [22, 10], [10, 15], [0, 16]], 64, 60); for (let i = 0; i < 8; i++) { const [x, y] = polar(38.4, i * 45 + 22.5); blob(m, [x, y, 11], [4.4, 4.4, 3], 14); } m.save();
m = make('PartGauge').lathe([[0, -20], [36, -20], [43, -14], [43, 8], [39, 13], [34, 13], [33, 7], [0, 7]], 72, 40); for (let i = 0; i < 7; i++) { const [c, s] = polar(1, -30 + i * 40); rod(m, [c * 23, s * 23, 8], [c * 29, s * 29, 8], 2, 10); } rod(m, [-8, -7, 10], [19, 16, 10], 3, 12); m.ball([0, 0, 9], 6, 18); { const from = m.v.length; m.lathe([[0, 0], [8, 0], [8, 7], [0, 7]], 24, 40); m.map(from, ([x, y, z]) => [x, -41 - z, y - 4]); } m.save();
m = make('PartDrill').lathe([[0, -46], [24, -46], [27, -42], [27, -32], [24, -28], [0, -28]], 48, 40); { const N = 96, K = 90, f = (u, v) => { const a = u * 2 * Math.PI, turn = v * 3.4 - u, w = turn - Math.floor(turn), r = 31 * Math.pow(1 - v, 0.9) * (0.8 + 0.26 * Math.pow(Math.sin(Math.PI * w), 0.8)) + 0.2; return [r * Math.cos(a), r * Math.sin(a), -30 + 80 * v]; }; surface(m, f, N, K, p => [p[0], p[1], 0.3]); m.lathe([[0, -30], [30, -30], [30, -29.6]], 40, 40); } m.save();
const blades = (m, n, r0, r1, wide, twist, thick) => { for (let i = 0; i < n; i++) { const from = m.v.length; for (const s of [1, -1]) surface(m, (u, v) => { const r = r0 + (r1 - r0) * v, w = wide * Math.pow(Math.sin(Math.PI * Math.min(0.14 + v * 0.84, 1)), 0.7), q = (u * 2 - 1) * w, tw = twist - 0.45 * v; return [r, q * Math.cos(tw), -q * Math.sin(tw) + s * thick * Math.sqrt(Math.max(1 - (u * 2 - 1) ** 2, 0))]; }, 16, 16, [0, 0, s]); const [c, s] = polar(1, i * 360 / n + 20); m.map(from, ([x, y, z]) => [x * c - y * s, x * s + y * c, z]); } };
m = make('PartPropeller'); blades(m, 4, 8, 47, 18, 0.8, 3.4); m.lathe([[0, -18], [12, -18], [13, -10], [13, 8], [9, 18], [0, 23]], 40, 45); m.save();

// 큐브에 붙는 큰 장식. 뿌리가 원점이고 z가 바깥이다.
{ const [ring, glass] = porthole(5.6); m = make('BigPorthole'); ring(m); m.scaled(S).save(); m = make('BigPortholeGlass'); glass(m); m.scaled(S).save(); }
m = make('BigPipe'); pipe(m, [[-6, 0, 0], [-6, 0, 3.4], [-4.6, 0, 5.4], [0, 0, 5.8], [4.6, 0, 5.4], [6, 0, 3.4], [6, 0, 0]], 1.7, 18, 7, [0, 1, 0]); for (const x of [-6, 6]) m.lathe([[0, 0], [2.7, 0], [2.7, 1], [1.8, 1.4]], 28, 35, [x, 0]); { const f = m.v.length; m.lathe([[1.6, -1.6], [2.3, -1.3], [2.3, 1.3], [1.6, 1.6]], 28, 35); m.map(f, ([x, y, z]) => [z, x, y + 5.8]); } m.scaled(S).save();
m = make('BigValve'); m.lathe([[0, 0], [2.4, 0], [2.4, 0.9], [1.1, 1.4], [1.1, 4], [0, 4.2]], 28, 40); m.tube(Array.from({ length: 49 }, (_, i) => [...polar(3.5, i * 7.5), 3.9, 0.62]), 12, [0, 0, 1], true); for (let i = 0; i < 4; i++) { const [c, s] = polar(3.5, i * 90 + 45); rod(m, [0, 0, 3.7], [c, s, 3.9], 0.45); } m.scaled(S).save();
m = make('BigStack'); m.lathe([[0, 0], [3.6, 0], [3.6, 0.9], [2.3, 1.4], [2.3, 8], [3, 8.4], [3, 10], [2.2, 10.2], [1.8, 9.4], [0, 9.2]], 32, 40); m.scaled(S).save();

// 외장. +x가 뱃머리이고 큐브의 가운데가 원점이다. origin이 있으면 그 자리가 모델의 원점이 된다.
const finish = (m, [ox, oy, oz] = [0, 0, 0]) => m.map(0, ([x, y, z]) => [x - ox, y - oy, z - oz]).scaled(S).save();
const HR = 47, prof = x => x < -30 ? HR * Math.pow(Math.max(1 - Math.pow((-30 - x) / 64, 2.1), 0), 0.62) : x > 34 ? HR * Math.sqrt(Math.max(1 - Math.pow((x - 34) / 50, 2), 0)) : HR;
const alongX = (m, from) => m.map(from, ([x, y, z]) => [z, x, y]);
const hull = (m, a, b, o = 0, n = 90) => { const f = m.v.length; m.lathe(Array.from({ length: n + 1 }, (_, i) => { const x = a + (b - a) * i / n; return [Math.max(prof(x) + o, 0), x]; }), 192, 60); return alongX(m, f); };
// 안쪽 벽까지 있어서 유리 너머로 속이 비어 보이지 않는다. 큐브의 앞면만 네모난 틀 사이로 드러난다.
m = make('CaseHull'); hull(m, -93.6, 35); { const N = 96, X = 31.2; for (let i = 0; i < N; i++) { const at = k => { const a = 2 * Math.PI * k / N, c = [Math.cos(a), Math.sin(a)], s = 30.6 / Math.max(Math.abs(c[0]), Math.abs(c[1])); return [[X, c[0] * s, c[1] * s], [X, c[0] * (HR - 0.4), c[1] * (HR - 0.4)], [35, c[0] * (HR - 0.4), c[1] * (HR - 0.4)], [0, -c[0], -c[1]]]; }, a = at(i), b = at(i + 1); m.quad([a[0], a[1], b[1], b[0]], Array(4).fill([1, 0, 0])); m.quad([a[1], a[2], b[2], b[1]], [a[3], a[3], b[3], b[3]]); } }
{ const f = m.v.length; m.lathe([[19, 40], [18, 49], [17, 60], [0, 60]], 48, 40); m.map(f, ([x, y, z]) => [x * 1.25, y * 0.86, z]); }
pipe(m, [[-34, 14, 42, 3.4], [-34, 14, 52, 3.2], [-34, 14, 60, 3]], 3, 20);
for (const d of [45, 135, 225, 315]) { const f = m.v.length, [c, s] = polar(1, d); box(m, [-76, 0, 27], [10, 1.2, 13], 1); m.map(f, ([x, y, z]) => [x - (z - 20) * 0.35, y * c + z * s, -y * s + z * c]); } finish(m);
const band = (m, x, w, o) => { const f = m.v.length, r = prof(x); m.lathe([[r - 1, x - w], [prof(x - w) + o * 0.8, x - w], [prof(x - w * 0.6) + o, x - w * 0.6], [prof(x + w * 0.6) + o, x + w * 0.6], [prof(x + w) + o * 0.8, x + w], [r - 1, x + w]], 96, 40); alongX(m, f); for (let i = 0; i < 30; i++) { const [y, z] = polar(r + o, i * 12 + 6); rivet(m, [x, y, z], unit([0, y, z]), 1.15); } };
const spots = []; for (const s of [1, -1]) for (const [x, d, R] of [[-15, 8, 10], [18, 8, 10], [-46, 10, 7.6]]) { const [c, q] = polar(1, d); spots.push([[x, s * c * (prof(x) - 0.4), q * prof(x)], unit([x < -40 ? -0.25 : 0, s * c, q]), R]); }
m = make('CaseBronze');
for (const x of [-62, -31, 1, 35]) band(m, x, x === 35 ? 3.6 : 2.6, x === 35 ? 2.4 : 1.5);
for (let i = 0; i < 8; i++) m.tube(Array.from({ length: 13 }, (_, j) => { const x = 35 + j * (83.2 - 35) / 12; return [x, ...polar(prof(x) + 0.5, i * 45 + 22.5), 1.5]; }), 10, [0, ...polar(1, i * 45 + 112.5)], true); { const f = m.v.length, r = prof(70); m.lathe([[r - 1, 68.4], [r + 2, 68.4], [r + 0.6, 71.6], [r - 2, 71.6]], 64, 30); alongX(m, f); }
for (const [a, n, R] of spots) put(m, porthole(R)[0], a, n);
{ const f = m.v.length; m.lathe([[17, 58.4], [19.4, 58.4], [19.4, 61], [17, 62.4], [0, 62.8]], 48, 35); m.lathe([[19, 44.4], [20.6, 45], [20.6, 48], [18.6, 48.6]], 48, 35); m.map(f, ([x, y, z]) => [x * 1.25, y * 0.86, z]); }
m.lathe([[3, 58.6], [4.6, 58.6], [5, 62], [2.4, 62], [2.4, 59.6]], 28, 35, [-34, 14]); m.lathe([[0, 62], [7, 62], [7, 65], [5.4, 66.4], [4.6, 70], [0, 70]], 36, 35); for (const x of [-14, 14]) pipe(m, [[x, -10, 62.4], [x, -10, 67], [x, 0, 67.6], [x, 10, 67], [x, 10, 62.4]], 0.9);
for (const s of [1, -1]) pipe(m, [[-20, s * 43, -18], [-24, s * 48, -20], [-34, s * 48, -20], [-44, s * 45, -19], [-50, s * 38, -17]], 2.2, 16);
{ const f = m.v.length; m.lathe([[0, -103], [4.4, -103], [4.6, -99], [7, -95], [11, -88], [12.4, -82]], 40, 45); alongX(m, f); }
m.lathe([[0, -86], [36, -86], [37, -84], [37, -81], [33, -79], [26, -77], [14, -74], [9.6, -69], [8.6, -62], [10, -56], [15, -50], [21, -44], [21, -40]], 72, 40); for (let i = 0; i < 16; i++) rivet(m, [...polar(33.6, i * 22.5), -79.2], [0, 0, 1], 1.3); m.lathe([[8, -66], [11, -65], [11, -62.6], [8, -61.6]], 48, 50); finish(m);
m = make('CaseGlass'); hull(m, 35, 83.6, -0.6, 26); finish(m);
m = make('CaseLights'); for (const [a, n, R] of spots) put(m, porthole(R)[1], a, n); for (const [y, z] of [[-36, 0], [36, 0], [0, 36], [0, -36]]) m.ball([33, y, z], 2.4, 20); finish(m);
// 스스로 도는 것들. 저마다의 축이 원점이다.
m = make('CaseGearBig'); gear(m, 12, 16, 3.4); finish(m);
m = make('CaseGearSmall'); gear(m, 7, 11, 3); finish(m);
m = make('CaseScope'); pipe(m, [[0, 0, -4, 3.2], [0, 0, 10, 3.2], [0, 0, 18, 3.2], [2.6, 0, 23, 3.2], [8, 0, 25, 3.4], [12, 0, 25, 4]], 3.2, 24, 7, [0, 1, 0]); { const f = m.v.length; m.lathe([[4, 0], [6.4, 0], [7.6, 5], [7.6, 7], [6.4, 7.4], [6.4, 5.4], [4, 4]], 40, 35); m.map(f, ([x, y, z]) => [z + 11, x, y + 25]); } for (const z of [6, 14]) m.lathe([[3, z - 1], [4.3, z - 0.6], [4.3, z + 0.6], [3, z + 1]], 28, 50); finish(m);
m = make('CaseScopeLens').lathe([[6.6, 0], [4, 1.6], [0, 2.2]], 36, 60); m.map(0, ([x, y, z]) => [z + 16.2, x, y + 25]); finish(m);
m = make('CasePropeller'); blob(m, [0, 0, 1], [5, 5, 6], 28); blades(m, 4, 3, 24, 7.6, 0.95, 0.8); m.map(0, ([x, y, z]) => [-z, x, y]); finish(m);

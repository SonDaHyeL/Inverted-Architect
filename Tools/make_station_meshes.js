// 우주 정거장 큐브의 모델을 만든다: node Tools/make_station_meshes.js <출력 폴더>
const { polar, curve, blob, begin, finish, smooth, torus, pillow, collar, lamp, foot } = require('./alien.js');
const { surface, box, place } = require('./sea.js');
const make = begin('Station');
let m;
// 도톰한 날개. 뿌리 [x0, z0]에서 끝까지 xz 평면에 눕는다.
const wing = (m, x0, x1, z0, z1, h0, h1, t) => surface(m, (u, v) => { const a = 2 * Math.PI * u, end = Math.sqrt(Math.max(1 - Math.pow(Math.max(v - 0.8, 0) / 0.2, 2), 0)), h = h0 + (h1 - h0) * v; return [x0 + (x1 - x0) * v, t * end * Math.sin(a), z0 + (z1 - z0) * v + h * (0.3 + 0.7 * end) * Math.cos(a)]; }, 32, 20, ([, y]) => [0, y, 0]);

// 부품. 파란 부품은 끝(+z)이 뾰족하고 노란 부품은 둥글다.
m = make('PartPanel'); foot(m, 34); m.tube([[0, 0, -36, 5], [0, 0, 30, 5]], 24); for (const x of [-20, 20]) for (const z of [-13, 16]) box(m, [x, 0, z], [18, 4.4, 13], 3, 3); m.lathe([[0, 28], [9, 29], [10, 33], [0, 50]], 40, 40); m.save();
m = make('PartShuttle'); smooth(m, [[0, -33], [15, -32], [18, -22], [19, 0], [16, 22], [8, 40], [0, 50]], 56); for (const x of [-12, 0, 12]) { const y = x ? -5 : 7; m.lathe([[4, -28], [5, -34], [8, -45], [8.6, -46], [6.6, -46], [0, -36]], 32, 45, [x, y]); } for (const s of [1, -1]) wing(m, s * 12, s * 42, -10, -26, 20, 9, 4); { const f = m.v.length; wing(m, 12, 36, -16, -29, 13, 7, 3.6); m.map(f, ([x, y, z]) => [-y, x, z]); } blob(m, [0, 14, 20], [8, 7, 11], 32); m.save();
m = make('PartArm'); foot(m, 34); m.ball([0, 0, -28], 13, 36); m.tube([[0, 0, -28, 8], [-17, 0, -4, 7.4]], 28, [0, 1, 0]); m.ball([-17, 0, -4], 10.5, 36); m.tube([[-17, 0, -4, 7], [2, 0, 16, 6.4]], 28, [0, 1, 0]); m.ball([2, 0, 17], 9, 32); for (const s of [1, -1]) m.tube(curve([[2 + s * 4, 0, 20, 5], [2 + s * 15, 0, 30, 5], [2 + s * 12, 0, 40, 4], [2 + s * 4, 0, 49, 1]], 7), 20, [0, 1, 0], true); m.save();
m = make('PartPorthole'); m.ball([0, 0, -3], 38, 72); torus(m, [0, 0, 24], 27, 6, 80, 18); m.lathe([[24, 25], [22, 33], [14, 37], [0, 39]], 56, 60); torus(m, [0, 0, -14], 37, 4, 88, 14); m.save();
m = make('PartSprout'); m.lathe([[0, -45], [32, -45], [37, -41], [38, -34], [36, -28], [30, -25], [27, -22], [16, -18], [0, -17]], 72, 45); m.tube(curve([[0, 0, -20, 6], [2, 0, -6, 5.6], [0, 0, 8, 5]], 6), 24, [0, 1, 0], true); for (const s of [1, -1]) { const f = m.v.length; blob(m, [18, 0, 0], [19, 15, 6], 40); m.map(f, ([x, y, z]) => [s * x, y, 8 + z + 0.018 * x * x]); } blob(m, [0, 0, 18], [9, 9, 12], 36); m.save();
m = make('PartDock'); torus(m, [0, 0, 8], 32, 11, 88, 24); m.lathe([[20, -44], [30, -44], [33, -41], [33, 6]], 72, 40); m.lathe([[22, 8], [22, -20], [0, -20]], 64, 40); for (let i = 0; i < 3; i++) { const [c, s] = polar(1, 90 + i * 120); blob(m, [c * 27, s * 27, 22], [9, 9, 13], 32); } m.lathe([[33, -30], [37, -29], [37, -21], [33, -20]], 72, 40); m.save();
m = collar(make('Collar')); m.save();
m = lamp(make('Lamp')); m.save();

// 외장. +x가 앞이고 큐브의 가운데가 원점이다. 고리의 축은 x이다.
const R = 62, r = 8;
const face = (m, from) => m.map(from, ([x, y, z]) => [z, x, y]);	// z축을 앞으로 눕힌다.
const at = (deg, k) => { const [c, s] = polar(k, deg); return [0, c, s]; };
m = make('CaseRing'); torus(m, [0, 0, 0], R, r, 160, 28); face(m, 0); for (const d of [45, 135, 225, 315]) m.tube([[...at(d, 38), 6], [...at(d, 57), 6]], 28, [1, 0, 0]); finish(m);
m = make('CaseSteel'); for (const d of [45, 135, 225, 315]) { for (const [k, w] of [[41, 7.6], [51.5, 7.6]]) { const f = m.v.length; m.lathe([[w - 2, -3], [w, -3], [w + 0.5, -2], [w + 0.5, 2], [w, 3], [w - 2, 3]], 48, 45); place(m, f, at(d, k), at(d, 1), [1, 0, 0]); } } for (const d of [22.5, 67.5, 112.5, 157.5, 202.5, 247.5, 292.5, 337.5]) { const f = m.v.length; torus(m, [0, 0, 0], r + 0.1, 0.8, 56, 10); const [c, s] = polar(1, d); place(m, f, at(d, R), [0, -s, c], [1, 0, 0]); }
for (const s of [1, -1]) { const f = m.v.length; m.lathe([[0, -2], [8, -2], [9, 0], [8, 3], [4, 4.6], [3, 10], [0, 10]], 48, 45); place(m, f, [0, s * (R + r - 1.6), 0], [0, s, 0], [1, 0, 0]); } m.lathe([[0, R + r - 3], [15, R + r - 3], [16, R + r - 1.6], [16, R + r + 1.4], [14.4, R + r + 2.6], [0, R + r + 2.6]], 72, 45);
for (const d of [40, 140, 205, 335]) { const f = m.v.length; m.lathe([[0, -2], [6.8, -2], [7.2, -0.6], [6, 1], [0, 1]], 48, 45); place(m, f, at(d, R + r - 0.4), at(d, 1), [1, 0, 0]); } finish(m);
m = make('CaseLamps'); for (const d of [40, 140, 205, 335]) { const f = m.v.length; blob(m, [0, 0, 0], [5.4, 5.4, 6], 36); place(m, f, at(d, R + r + 0.4), at(d, 1), [1, 0, 0]); } finish(m);
// 고리 앞면의 둥근 창. 가운데가 원점이고 앞을 본다. 차례로 켜지도록 하나씩 놓는다.
m = make('CaseWindow'); blob(m, [0, 0, 0], [3.1, 3.1, 1.2], 32); face(m, 0); finish(m);
m = make('CaseWindowRims'); for (let i = 0; i < 16; i++) { const f = m.v.length, [c, s] = polar(R, 11.25 + i * 22.5); torus(m, [c, s, r - 0.2], 3.4, 0.8, 36, 10); } face(m, 0); finish(m);
// 태양 전지판. 축은 y이고 붙는 곳이 원점이며 +y로 뻗는다.
m = make('CasePanel'); for (const y of [13, 32]) for (const z of [-9.6, 9.6]) box(m, [0, y, z], [1.5, 9, 9], 1.2, 3); finish(m);
m = make('CasePanelFrame'); m.tube([[0, -3, 0, 2], [0, 41, 0, 1.6]], 20, [1, 0, 0]); m.ball([0, 0, 0], 3.6, 32); finish(m);
// 꼭대기의 온실
m = make('CaseSoil'); m.lathe([[12.6, 72], [11.6, 74.4], [6, 75.4], [0, 75.6]], 56, 60); finish(m);
m = make('CaseSprout'); m.tube(curve([[0, 0, 74, 1], [0.4, 0.4, 80, 0.9], [0, 0, 86, 0.7]], 6), 14, [1, 0, 0], true); for (const [d, z, l] of [[80, 85, 1], [260, 85.6, 1], [10, 80.4, 0.8], [190, 79.6, 0.85]]) { const f = m.v.length, [c, s] = polar(1, d); blob(m, [4.6, 0, 0], [4.8, 2.7, 0.8], 24); m.map(f, ([x, y, h]) => [(x * c - y * s) * l, (x * s + y * c) * l, z + h + 0.09 * x * x * l]); } finish(m);
m = make('CaseGlass'); m.lathe([[13.4, 72], [13.4, 82], ...Array.from({ length: 20 }, (_, i) => { const a = (i + 1) / 20 * Math.PI / 2; return [13.4 * Math.cos(a), 82 + 12.6 * Math.sin(a)]; })], 72, 70); finish(m);
// 셔틀. 가운데가 원점이고 +x로 난다.
const nose = m => m.map(0, ([x, y, z]) => [z, x, y]);
m = make('CaseShuttle'); smooth(m, [[0, -13], [4.6, -13], [6, -9], [6.2, 0], [5.4, 7], [3, 13], [0, 15.6]], 48); for (const s of [1, -1]) wing(m, s * 4, s * 14, -4, -9, 6.6, 3, 1); { const f = m.v.length; wing(m, 4, 12.6, -7, -11, 4, 2.2, 0.9); m.map(f, ([x, y, z]) => [-y, x, z]); } nose(m); finish(m);
m = make('CaseShuttleDark'); m.lathe([[0, -13], [2.4, -13], [3.8, -16.6], [3.2, -16.8], [0, -14]], 32, 45); blob(m, [0, 3.4, 8], [3.4, 3, 3.6], 28); for (const s of [1, -1]) for (const z of [-3, 0.6, 4]) blob(m, [s * 5.9, 1.6, z], [0.6, 1, 1], 14); nose(m); finish(m);
m = make('CaseFlame'); smooth(m, [[0, -31], [1.6, -27], [3, -20], [2.6, -16], [0, -15]], 32, 6, 80); nose(m); finish(m);
// 받침. 고리는 완성되면 이 위로 떠오른다.
m = make('CaseBase'); m.lathe([[0, -92], [57, -92], [60, -89.6], [60, -84], [57, -80], [36, -74.4], [24, -73.6], [21, -71], [18, -70.4], [0, -70.4]], 144, 35); finish(m);
m = make('CaseBaseGlow'); torus(m, [0, 0, -74.6], 30, 1.3, 112, 14); blob(m, [0, 0, -70.4], [15, 15, 1.4], 48); finish(m);

// 큐브의 몸통
require('./alien_body.js').Station(make);

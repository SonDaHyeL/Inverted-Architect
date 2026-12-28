// 웜홀 큐브의 모델을 만든다: node Tools/make_wormhole_meshes.js <출력 폴더>
const { polar, unit, curve, blob, begin, finish, smooth, torus, pillow, rock, gem, collar, lamp, foot } = require('./alien.js');
const { surface, place, loop } = require('./sea.js');
const make = begin('Wormhole');
let m;

// 부품. 파란 부품은 끝(+z)이 뾰족하고 노란 부품은 둥글다.
m = make('PartRing'); foot(m, 28); m.tube([[0, 0, -36, 8], [0, 0, -22, 8]], 32); { const f = m.v.length; torus(m, [0, 0, 0], 23, 8.5, 80, 22); m.map(f, ([x, y, z]) => [x, z, y + 2]); } for (const [x, z] of [[-31, 2], [31, 2]]) m.ball([x, 0, z], 11, 32); m.lathe([[0, 26], [10, 28], [12, 33], [0, 50]], 40, 40); m.save();
m = make('PartCrystal'); m.lathe([[0, -47], [30, -47], [34, -44], [34, -37], [28, -33], [22, -24], [20, -20], [0, -20]], 64, 40); gem(m, [0, 0, -30], 24, 80, [0, 0, 1], 8, 0.2); for (let i = 0; i < 4; i++) { const [c, s] = polar(1, 45 + i * 90); m.tube(curve([[c * 24, s * 24, -36, 6.4], [c * 33, s * 33, -20, 6], [c * 29, s * 29, -3, 4]], 7), 20, [-s, c, 0], true); } m.save();
m = make('PartNeedle'); torus(m, [0, 0, -22], 34, 8, 88, 22); m.lathe([[0, -46], [22, -46], [25, -43], [25, -38], [12, -32], [0, -32]], 56, 40); { const L = [[0, -34], [17, -6], [0, 50]]; const f = m.v.length; m.lathe(L, 4, 10); m.map(f, ([x, y, z]) => [x * 1.15, y * 0.6, z]); } m.ball([0, 0, -6], 12, 36); m.save();
m = make('PartLens'); m.lathe([[0, -44], [26, -44], [30, -41], [31, -20]], 72, 40); torus(m, [0, 0, 0], 33, 10, 96, 24); torus(m, [0, 0, 14], 24, 6, 80, 18); m.lathe(Array.from({ length: 21 }, (_, i) => { const a = i / 20 * Math.PI / 2; return [21 * Math.cos(a), 15 + 24 * Math.sin(a)]; }), 72, 60); m.save();
m = make('PartHelmet'); blob(m, [0, 3, -2], [41, 40, 37], 60); { const f = m.v.length; surface(m, (u, v) => { const a = 2 * Math.PI * u, k = Math.pow(v, 0.7), x = 27 * k * Math.cos(a), y = 20 * k * Math.sin(a); return [x, y + 4, 37 * Math.sqrt(Math.max(1 - (x / 41) ** 2 - ((y + 1) / 40) ** 2, 0)) - 2 + 5.4 * Math.sqrt(1 - v * v * 0.98)]; }, 72, 20, [0, 0, 1]); } for (const s of [1, -1]) { const f = m.v.length; m.lathe([[0, 0], [12, 0], [13, 2], [13, 7], [10, 9], [0, 9]], 44, 45); place(m, f, [s * 37, 2, -4], [s, 0, 0], [0, 1, 0]); } m.lathe([[0, -44], [28, -44], [33, -41], [34, -35], [30, -31]], 64, 45); m.save();
m = make('PartSphere'); m.ball([0, 0, 0], 34, 72); for (const [n, z, o] of [[1, 1, 0], [5, 0.45, 0], [5, -0.45, 36], [1, -1, 0]]) for (let i = 0; i < n; i++) { const [c, s] = polar(Math.sqrt(1 - z * z), o + i * 72); blob(m, [c * 35, s * 35, z * 35], [10.5, 10.5, 10.5], 28); } m.save();
m = collar(make('Collar')); m.save();
m = lamp(make('Lamp')); m.save();

// 외장. +x가 앞이고 큐브의 가운데가 원점이다. 큰 고리의 축은 x이고 큐브는 그 안에 떠 있다.
const R = 72, W = 9, T = 8;	// 고리의 반지름, 앞뒤와 안팎 두께의 절반
const face = (m, from) => m.map(from, ([x, y, z]) => [z, x, y]);
const rim = a => { const c = Math.cos(a), s = Math.sin(a), k = Math.pow(Math.pow(Math.abs(c), 4) + Math.pow(Math.abs(s), 4), -1 / 4); return [R + T * k * c, W * k * s]; };
m = make('CaseRing'); m.lathe(Array.from({ length: 41 }, (_, i) => rim(-Math.PI / 2 + 2 * Math.PI * i / 40)), 176, 50); face(m, 0); finish(m);
// 금빛 줄. 앞면을 따라 넷으로 나뉘어 흐르고, 등이 있는 곳에서 안팎으로 갈라진다.
m = make('CaseGold'); for (const s of [1, -1]) for (let q = 0; q < 4; q++) { const P = []; const a0 = q * 90 + 9, a1 = q * 90 + 81; for (let i = 0; i <= 40; i++) { const a = a0 + (a1 - a0) * i / 40; P.push([...polar(R + 4, a), s * (W - 0.1), 0.62]); } for (let i = 1; i <= 4; i++) P.push([...polar(R + 4 - 2 * i, a1), s * (W - 0.1), 0.62]); for (let i = 0; i <= 40; i++) { const a = a1 + (a0 - a1) * i / 40; P.push([...polar(R - 4, a), s * (W - 0.1), 0.62]); } for (let i = 1; i <= 4; i++) P.push([...polar(R - 4 + 2 * i, a0), s * (W - 0.1), 0.62]); m.tube(P, 10, [0, 0, 1]); }
for (const s of [1, -1]) for (let i = 0; i < 4; i++) { const [c, d] = polar(R, i * 90); torus(m, [c, d, s * (W - 0.2)], 4.8, 0.9, 40, 10); } face(m, 0); finish(m);
m = make('CaseLamps'); for (const s of [1, -1]) for (let i = 0; i < 4; i++) { const [c, d] = polar(R, i * 90); blob(m, [c, d, s * W], [4.4, 4.4, 1.6], 32); } face(m, 0); finish(m);
// 고리를 붙드는 두 집게와 받침
const G = -86;
// 다리의 가운데 선. 받침에서 곧게 올라와 고리를 따라 휘며 감싼다. t에서의 자리와 바깥쪽을 준다.
const TOP = 52, leg = (s, t) => { const [ey, ez] = polar(R + 1, TOP - 90), P = [[39, G], [42, -64], [ey, ez]], q = k => (1 - t) ** 2 * P[0][k] + 2 * t * (1 - t) * P[1][k] + t * t * P[2][k], d = k => 2 * (1 - t) * (P[1][k] - P[0][k]) + 2 * t * (P[2][k] - P[1][k]), [, ty, tz] = unit([0, d(0), d(1)]); return [[s * q(0), q(1)], [s * tz, -ty]]; };
const legPoint = (s, t, a, grow = 0) => { const k = Math.pow(Math.pow(Math.abs(Math.cos(a)), 5) + Math.pow(Math.abs(Math.sin(a)), 5), -1 / 5), [[y, z], [oy, oz]] = leg(s, t), flare = (1 - t) ** 3, o = (11.4 + 3 * flare + grow) * k * Math.cos(a); return [(12.6 + 4.5 * flare + grow) * k * Math.sin(a), y + oy * o, z + oz * o]; };
m = make('CaseClamps'); for (const s of [1, -1]) { for (let u = 0; u < 72; u++) for (let v = 0; v < 24; v++) { const q = [[u, v], [u + 1, v], [u + 1, v + 1], [u, v + 1]].map(([i, j]) => { const a = 2 * Math.PI * (i + 0.5) / 72, t = j / 24, p = legPoint(s, t, a), [[y, z], [oy, oz]] = leg(s, t), nc = Math.sign(Math.cos(a)) * Math.pow(Math.abs(Math.cos(a)), 4), ns = Math.sign(Math.sin(a)) * Math.pow(Math.abs(Math.sin(a)), 4); return [p, unit([ns, oy * nc, oz * nc])]; }); m.quad(q.map(x => x[0]), q.map(x => x[1])); } const [[y, z], [oy, oz]] = leg(s, 1), c = [0, y, z], cap = unit([0, s * Math.abs(oz), Math.abs(oy)]); for (let u = 0; u < 72; u++) { const a = 2 * Math.PI * (u + 0.5) / 72, b = 2 * Math.PI * (u + 1.5) / 72, w = 2 * Math.PI * (u + 1) / 72; m.quad([c, legPoint(s, 1, a), legPoint(s, 1, w), legPoint(s, 1, b)], [cap, cap, cap, cap]); } } finish(m);
m = make('CaseTrim'); for (const s of [1, -1]) for (const [t, r, g] of [[1, 1.3, 0.3], [0.04, 1.3, 0.3]]) { const [, [oy, oz]] = leg(s, t); loop(m, k => legPoint(s, t, 2 * Math.PI * k, g), r, 128, [0, -oz, oy], 12); } torus(m, [0, 0, G + 0.6], 60, 0.8, 144, 10); torus(m, [0, 0, G - 8.4], 67.6, 0.9, 160, 10); finish(m);
m = make('CaseBase').lathe([[0, G - 16], [65, G - 16], [68, G - 13], [68, G - 5], [64, G - 1], [58, G + 0.4], [0, G + 0.4]], 160, 35); finish(m);
// 고리 안의 소용돌이. 팔마다 바깥으로 갈수록 가늘어진다.
m = make('CaseSwirl'); for (let k = 0; k < 5; k++) { const P = Array.from({ length: 49 }, (_, i) => { const t = i / 48, a = k * 72 + 150 * t, d = 20 + 43 * t; return [...polar(d, a), 0, 0.4 + 3.4 * Math.sin(Math.PI * Math.pow(t, 0.8)) ]; }); const f = m.v.length; m.tube(P, 14, [0, 0, 1], true); m.map(f, ([x, y, z]) => [x, y, z * 0.35]); } face(m, 0); finish(m);
m = make('CaseDisc'); surface(m, (u, v) => { const [c, s] = polar(64.5 * v, 360 * u); return [c, s, -7 * (1 - v * v)]; }, 96, 10, [0, 0, 1]); face(m, 0); finish(m);
// 큐브를 감싸고 도는 빛의 띠. z를 축으로 돌고, 굵기가 달라 도는 것이 보인다.
m = make('CaseRibbon'); for (const [d, w, k] of [[96, 2.6, 0], [90.5, 1.3, 30], [101, 1, -30]]) { const P = Array.from({ length: 121 }, (_, i) => { const t = i / 120; return [...polar(d, k + 215 * t), 1.6 * Math.sin(t * 9 + k), 0.2 + w * Math.pow(Math.sin(Math.PI * t), 0.8)]; }); m.tube(P, 14, [0, 0, 1], true); } finish(m);
m = make('CaseRockA'); rock(m, [0, 0, 0], [9.6, 8.4, 8], 1.3, 40, 0.13); finish(m);
m = make('CaseRockB'); rock(m, [0, 0, 0], [6.6, 7.4, 6], 5.1, 36, 0.15); finish(m);
// 고리가 있는 작은 행성
m = make('CasePlanet'); m.ball([0, 0, 0], 7.6, 48); finish(m);
m = make('CasePlanetRing'); { m.lathe([[10, 0], [11, 0.6], [14, 0.6], [15, 0], [14, -0.6], [11, -0.6], [10, 0]], 80, 50); m.map(0, ([x, y, z]) => [x, y * Math.cos(0.45) - z * Math.sin(0.45), y * Math.sin(0.45) + z * Math.cos(0.45)]); } finish(m);
// 떠다니는 우주인. 배가 원점이고 +x를 본다. 흔드는 팔은 어깨가 원점이다.
m = make('CaseSuit'); blob(m, [0, 0, 0], [6.4, 7, 7.4], 40); blob(m, [0, 0, 12.6], [8.8, 9.2, 8.6], 48); pillow(m, [-7, 0, 1.6], [3.6, 6, 7], 4, 14); for (const s of [1, -1]) { m.tube(curve([[0, s * 3.4, -5, 3.6], [3, s * 5, -11, 3.4], [2, s * 5.8, -16, 3.2]], 6), 22, [1, 0, 0], true); blob(m, [3.4, s * 5.9, -17.6], [4.6, 3.4, 2.8], 24); } m.tube(curve([[0, -5.4, 4, 3], [2, -11, 0, 2.8], [6, -13, 1, 2.6]], 6), 20, [1, 0, 0], true); m.ball([7.4, -13.2, 1.4], 3, 24); for (const s of [1, -1]) blob(m, [0, s * 9, 12.6], [2.8, 1.6, 2.8], 24); finish(m);
m = make('CaseSuitArm'); m.tube(curve([[0, 0, 0, 3], [1, 6, 2, 2.8], [2, 8.6, 8, 2.6]], 6), 20, [1, 0, 0], true); m.ball([2.2, 9, 10], 3.1, 24); finish(m);
m = make('CaseVisor'); blob(m, [3.6, 0, 13], [6.4, 6.8, 5.8], 44); finish(m);
m = make('CaseSuitTrim'); { const f = m.v.length; torus(m, [0, 0, 5.8], 5, 1.2, 48, 12); } for (const [y, c] of [[-2, 0], [2, 0]]) blob(m, [6.2, y, 0.6], [0.8, 1.1, 1.1], 16); finish(m);

m = make('CaseIsland'); rock(m, [0, 0, 0], [92, 92, 30], 2, 112, 0.13); finish(m);
// 큐브의 몸통
require('./alien_body.js').Wormhole(make);

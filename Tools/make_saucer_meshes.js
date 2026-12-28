// 비행접시 큐브의 모델을 만든다: node Tools/make_saucer_meshes.js <출력 폴더>
// 단위와 방향은 make_reef_meshes.js와 같다. 외장(Case*)은 실제의 다섯 배로 저장한다.
const { Mesh, polar } = require('./mesh.js');
Mesh.out = process.argv[2];
require('fs').mkdirSync(Mesh.out, { recursive: true });
const { curve, blob } = require('./nature.js');
const { surface, box, place, loop } = require('./sea.js');
// 머리처럼 큰 공이 각져 보이지 않도록 위아래로도 촘촘하게 나눈다.
Mesh.prototype.ball = function ([x, y, z], r, sides = 24) { const n = Math.max(12, Math.round(sides / 2)); return this.lathe(Array.from({ length: n + 1 }, (_, i) => { const a = Math.PI * (i / n - 0.5); return [r * Math.cos(a), z + r * Math.sin(a)]; }), sides, 60, [x, y]); };
const make = name => new Mesh('SM_Saucer_' + name);
const S = 5;
let m;
const smooth = (m, points, sides = 64, steps = 8, crease = 50) => m.lathe(curve(points, steps).map(([r, z]) => [Math.max(r, 0), z]), sides, crease);
// 가운데가 at인 도넛. z를 축으로 돈다.
const torus = (m, [x, y, z], R, r, sides = 72, n = 20) => m.lathe(Array.from({ length: n + 1 }, (_, i) => { const a = -Math.PI / 2 + 2 * Math.PI * i / n; return [R + r * Math.cos(a), z + r * Math.sin(a)]; }), sides, 70, [x, y]);

// 부품. 파란 부품은 끝(+z)이 뾰족하고 노란 부품은 둥글다. 통로의 입구(반지름 43.6)보다 가늘다.
m = make('PartAntenna'); smooth(m, [[36, -47], [37, -40], [33, -25], [22, -12], [13, -7]]); m.lathe([[0, -47], [36, -47]], 64, 30); torus(m, [0, 0, -3], 14, 6.5); torus(m, [0, 0, 11], 10.5, 5.5); m.lathe([[13, -8], [10, 14], [0, 50]], 56, 40); m.save();
m = make('PartLeg').lathe([[0, -47], [34, -47], [37, -44], [37, -36], [34, -33], [18, -33]], 64, 40); m.ball([0, 0, -20], 21, 48); m.lathe([[13, -8], [13, 14]], 48, 30); torus(m, [0, 0, 14], 14, 5.5); m.lathe([[15.5, 16], [13, 26], [0, 50]], 56, 30); m.save();
m = make('PartLever'); m.lathe([[0, -47], [35, -47], [38, -44], [38, -37], [35, -34], [0, -34]], 64, 40); for (const y of [-13, 13]) { const f = m.v.length; m.lathe([[0, -5], [17, -5], [19, -3], [19, 3], [17, 5], [0, 5]], 56, 40); m.map(f, ([a, b, c]) => [a, y + c, -24 - b]); } { const f = m.v.length; m.lathe([[0, -21], [6, -21], [7, -19], [7, 19], [6, 21], [0, 21]], 40, 40); m.map(f, ([a, b, c]) => [a, c, -24 - b]); } m.lathe([[6.5, -26], [6.5, 0]], 40, 30); smooth(m, [[0, -4], [9, -3], [13, 6], [14.5, 16], [11, 30], [5, 43], [0, 50]], 56); m.save();
m = make('PartDome'); m.lathe([[0, -38], [36, -38], [42, -33], [43, -25], [42, -17], [36, -12], [33, -12]], 80, 45); m.lathe(Array.from({ length: 25 }, (_, i) => { const a = i / 24 * Math.PI / 2; return [35 * Math.cos(a), -13 + 55 * Math.sin(a)]; }), 80, 60); m.save();
m = make('PartAlien'); blob(m, [0, -2, 0], [38, 34, 34], 60); for (const s of [1, -1]) { const f = m.v.length; blob(m, [0, 0, 0], [9.5, 13, 8], 36); m.map(f, ([x, y, z]) => { const a = -s * 0.35, X = x * Math.cos(a) - y * Math.sin(a), Y = x * Math.sin(a) + y * Math.cos(a); return [s * 15 + X, 1 + Y, 29.5 + z - Math.abs(x) * 0.15]; }); m.tube(curve([[s * 13, 27, 0, 3.6], [s * 17, 34, 2, 3.2], [s * 20, 38, 3, 3]], 6), 18, [0, 0, 1], true); m.ball([s * 21, 39.5, 3], 6, 28); }
m.tube(curve([[-7, -15, 30.5, 1.8], [0, -18, 31, 2.2], [7, -15, 30.5, 1.8]], 8), 14, [0, 0, 1], true); m.save();
m = make('PartLens'); torus(m, [0, 0, 6], 30, 13, 88, 28); smooth(m, [[0, -40], [24, -39], [30, -30], [31, -6]], 72); m.ball([0, 0, 10], 24, 56); m.save();

// 끼운 구멍을 두르는 테와 등. 부품이 지나가도록 2보다 낮다.
m = make('Collar').lathe([[16.4, 0], [16.4, 0.7], [15.6, 1.3], [14.4, 1.3], [13.8, 0.8], [13.2, 0.8], [12.6, 1.3], [11.8, 0.8], [11.6, 0]], 96, 45); m.save();
m = make('Lamp'); blob(m, [0, 0, 1.0], [1.9, 1.9, 0.9], 28); m.save();

// 외장. +x가 앞이고 큐브의 가운데가 원점이다.
const finish = m => m.scaled(S).save();
const cabin = m => finish(m.map(0, ([x, y, z]) => [x * CABIN, y * CABIN, 41 + (z - 41) * CABIN]));	// 조종실의 것은 바닥을 기준으로 함께 키운다.
const CABIN = 1.15;
const HULL = curve([[34, -39], [48, -35.5], [62, -25], [74, -11], [78.5, 0], [74.5, 10.5], [65, 24], [56, 34], [47, 40]], 12);
const radius = z => { for (let i = 0; i + 1 < HULL.length; i++) if (z <= HULL[i + 1][1]) { const [a, b] = [HULL[i], HULL[i + 1]]; return a[0] + (b[0] - a[0]) * (z - a[1]) / (b[1] - a[1]); } return HULL.at(-1)[0]; };
// 큐브의 앞면이 보이도록 뚫은 모서리 둥근 창
const frame = (a, A, B, n = 5) => { const r = Math.pow(Math.pow(Math.abs(Math.cos(a)) / A, n) + Math.pow(Math.abs(Math.sin(a)) / B, n), -1 / n); return [r * Math.cos(a), r * Math.sin(a)]; };
const OW = 38.5, OH = 32.5, edge = a => { const [y, z] = frame(a, OW, OH); return [Math.sqrt(Math.max(radius(z) ** 2 - y * y, 0)), y, z]; };
const open = (y, z) => Math.pow(Math.abs(y) / OW, 5) + Math.pow(Math.abs(z) / OH, 5) < 1;
m = make('CaseHull').lathe(HULL, 240, 60); m.v = m.v.filter((_, i) => { const t = m.v.slice(i - i % 3, i - i % 3 + 3).map(p => p[0]), mean = k => (t[0][k] + t[1][k] + t[2][k]) / 3; return mean(0) < 0 || !open(mean(1), mean(2)); }); finish(m);
m = make('CaseLining'); surface(m, (u, v) => { const a = 2 * Math.PI * u, [y0, z0] = frame(a, 31.5, 31.5, 9), [x1, y1, z1] = edge(a); return [24 + (x1 - 24) * v, y0 + (y1 - y0) * v, z0 + (z1 - z0) * v]; }, 160, 12, ([, y, z]) => [0, -y, -z]);
m.lathe([[14, -39.6], [34, -39.6]].reverse().map(p => p), 96, 30); m.lathe([[45, 41], [0, 41]], 96, 30); finish(m);
m = make('CaseSteel'); loop(m, t => edge(2 * Math.PI * t), 1.8, 240, [1, 0, 0], 16); m.lathe([[49.5, 37], [51, 39.5], [50.5, 43.5], [47.5, 45.5], [44.5, 45], [43.5, 41]], 128, 55); torus(m, [0, 0, -39], 34, 2.6, 112); torus(m, [0, 0, -40], 16.5, 3.4, 96); torus(m, [0, 0, 0], 78.2, 1.5, 200, 14);
m.v = m.v.filter((_, i) => { const t = m.v.slice(i - i % 3, i - i % 3 + 3).map(p => p[0]), mean = k => (t[0][k] + t[1][k] + t[2][k]) / 3; return !(mean(0) > 60 && Math.hypot(mean(0), mean(1)) > 76 && Math.abs(mean(2)) < 1.6 && Math.abs(mean(1)) < OW - 0.5); });
for (const a of [0, Math.PI]) m.ball(edge(a), 2.8, 28);	// 허리띠가 창틀에 닿는 끝
// 등은 위에 여섯, 아래에 넷. 테는 쇠이다.
const LAMPS = [...[58, 103, 150, -58, -103, -150].map(d => [d, 66, 23.4, 0.82, 10]), ...[72, 140, -72, -140].map(d => [d, 63, -24, -0.8, 7.4])];
const onHull = (m, from, [deg, r, z, tilt]) => { const [c, s] = polar(1, deg); return place(m, from, [r * c, r * s, z], [c * Math.cos(tilt), s * Math.cos(tilt), Math.sin(tilt)], [-c * Math.sin(tilt), -s * Math.sin(tilt), Math.cos(tilt)]); };
for (const L of LAMPS) { const f = m.v.length; torus(m, [0, 0, 0.4], L[4] + 0.4, 1.5, 56, 14); onHull(m, f, L); }
// 다리는 짧고 발이 둥글다.
const LEGS = [48, -48, 180];
for (const d of LEGS) { const f = m.v.length, [c, s] = polar(1, d); m.tube([[c * 38, s * 38, -34, 5], [c * 47, s * 47, -52, 4]], 28, [0, 0, 1], true); m.ball([c * 47, s * 47, -51], 5.4, 28); }
finish(m);
m = make('CaseFeet'); for (const d of LEGS) { const [c, s] = polar(1, d); m.lathe([[0, -57], [8.5, -57], [10, -55.6], [9.6, -53.6], [6, -51.4], [0, -50.6]], 48, 50, [c * 47, s * 47]); } finish(m);
m = make('CaseLamps'); for (const L of LAMPS) { const f = m.v.length; blob(m, [0, 0, 0], [L[4], L[4], 4.6], 40); onHull(m, f, L); } finish(m);
m = make('CaseGlass'); m.lathe(Array.from({ length: 29 }, (_, i) => { const a = i / 28 * Math.PI / 2; return [45 * Math.cos(a), 43 + 53 * Math.sin(a)]; }), 96, 70); finish(m);
// 조종석: 등받이가 둥근 의자와 휘어진 계기판
m = make('CaseSeat'); { const f = m.v.length; blob(m, [0, 0, 0], [5.5, 14.5, 17], 48); m.map(f, ([x, y, z]) => [-13 + x - (z > 0 ? z * 0.12 : 0), y, 56 + z]); } for (const y of [-14, 14]) blob(m, [0, y, 48.5], [11, 3.6, 3.6], 32); blob(m, [-2, 0, 44], [13, 13, 4], 40); cabin(m);
m = make('CasePanel'); surface(m, (u, v) => { const a = (u - 0.5) * 2.3, r = [31.5, 32, 25, 21, 20.5][Math.round(v * 4)], z = [41, 45.5, 47, 44, 41][Math.round(v * 4)]; return [r * Math.cos(a), r * Math.sin(a), z]; }, 48, 4, ([x, y]) => [x * 0.01, y * 0.01, 1]); cabin(m);
m = make('CaseScreens'); for (const d of [-46, 0, 46]) { const f = m.v.length, [c, s] = polar(1, d); blob(m, [0, 0, 0], [6, 3.2, 1], 28); place(m, f, [23.4 * c, 23.4 * s, 45.9], [-c * 0.55, -s * 0.55, 0.84], [c, s, 0.65]); } cabin(m);
// 외계인. 손을 흔드는 팔은 어깨가 원점이다.
m = make('CaseAlien'); blob(m, [0, 0, 66], [13.2, 14.6, 13], 60); blob(m, [-1, 0, 50], [7, 8, 8.5], 40); m.tube(curve([[2, -7, 53, 2.6], [8, -11, 49, 2.4], [14, -9, 49, 2.6]], 6), 20, [0, 0, 1], true); for (const s of [1, -1]) { m.tube(curve([[-1, s * 5, 77, 1.3], [-1, s * 6.4, 79.4, 1.1], [0, s * 7.6, 81, 1]], 6), 16, [1, 0, 0], true); } cabin(m);
m = make('CaseAlienTips'); for (const s of [1, -1]) m.ball([0, s * 7.8, 82], 2.5, 28); cabin(m);
m = make('CaseAlienArm'); m.tube(curve([[0, 0, 0, 2.6], [3, 4, 0.5, 2.4], [4, 7, 5, 2.3]], 6), 20, [0, 0, 1], true); m.ball([4.2, 7.4, 6.6], 3.2, 28); for (const [y, z] of [[4.8, 9.6], [7.6, 11], [10.4, 9.4]]) m.ball([4.4, y, z], 1.6, 20); finish(m.scaled(CABIN));
m = make('CaseAlienEyes'); for (const s of [1, -1]) { const f = m.v.length; blob(m, [0, 0, 0], [3, 4, 5.2], 36); m.map(f, ([x, y, z]) => { const a = s * 0.3, Y = y * Math.cos(a) + z * Math.sin(a), Z = -y * Math.sin(a) + z * Math.cos(a); return [11.2 + x - 0.25 * Math.abs(y), s * 6 + Y, 66 + Z]; }); } m.tube(curve([[12.4, -2.6, 58.9, 0.5], [12.5, 0, 57.8, 0.7], [12.4, 2.6, 58.9, 0.5]], 6), 12, [1, 0, 0], true); cabin(m);
m = make('CaseAlienShine'); for (const s of [1, -1]) m.ball([13.7, s * 6 - 1.3, 68.3], 1.15, 16); cabin(m);

// 풀밭. 발이 닿는 높이는 -57이다.
const G = -57;
m = make('CaseBase').lathe([[0, G - 11], [69, G - 11], [72, G - 9], [72, G - 2], [70, G + 0.4], [67, G + 0.8], [65, G - 0.6], [0, G - 0.6]], 144, 40); finish(m);
m = make('CaseTurf').lathe(curve([[66, G - 1], [65, G + 0.6], [60, G + 1.2], [30, G + 0.4], [0, G]], 8).map(([r, z]) => [Math.max(r, 0), z]), 128, 70); finish(m);
const blade = (m, x, y, deg, len, lean) => { const [c, s] = polar(1, deg); m.tube(curve([[x, y, G, 2], [x + c * lean * 0.35, y + s * lean * 0.35, G + len * 0.55, 1.9], [x + c * lean, y + s * lean, G + len, 0.25]], 7), 16, [-s, c, 0], true); };
m = make('CaseTufts'); for (const [d, r, k] of [[28, 55, 1], [-34, 56, 0.9], [112, 54, 1.1], [205, 52, 1], [285, 55, 0.85]]) { const [x, y] = polar(r, d); for (const [a, l, w] of [[d - 80, 10, 6], [d, 14, 3.5], [d + 85, 11, 6]]) blade(m, x, y, a, l * k, w * k); } finish(m);
m = make('CaseBush'); for (const [x, y, z, r] of [[-22, 48, 6, 11], [-33, 44, 4, 8], [-12, 53, 3.4, 7.4], [-24, 55, 3, 7]]) m.ball([x, y, G + z], r, 40); finish(m);
const DAISIES = [[56, 8], [40, -45], [6, 59], [48, 38]];
m = make('CasePetals'); for (const [x, y] of DAISIES) for (let i = 0; i < 7; i++) { const [c, s] = polar(1, i * 360 / 7), f = m.v.length; blob(m, [0, 0, 0], [2.2, 1.35, 0.6], 16); m.map(f, ([a, b, h]) => [x + c * (a + 2.7) - s * b, y + s * (a + 2.7) + c * b, G + 2.6 + h + a * 0.12]); } finish(m);
m = make('CaseHearts'); for (const [x, y] of DAISIES) blob(m, [x, y, G + 2.9], [1.8, 1.8, 1.1], 20); finish(m);
// 아기 양. 배의 가운데가 원점이고 +x를 본다. 털은 큰 덩어리 몇 개로 뭉친다.
m = make('CaseWool'); for (const [x, y, z, r] of [[0, 0, 0, 9], [-6.5, 0, 1, 8], [5.5, 0, 0.6, 7.8], [-1, 5.4, 2, 6.6], [-1, -5.4, 2, 6.6], [-6, 4.4, -1.5, 6], [-6, -4.4, -1.5, 6], [5, 4.4, -1.5, 6], [5, -4.4, -1.5, 6], [0, 0, 5.4, 6.8], [-12.6, 0, 3.4, 3.4]]) m.ball([x, y, z], r, 32); for (const [x, y, z, r] of [[12, 0, 15.2, 4.4], [10, 3.8, 13.6, 3.8], [10, -3.8, 13.6, 3.8], [8, 0, 13.6, 5]]) m.ball([x, y, z], r, 28); finish(m);
m = make('CaseLamb'); blob(m, [13, 0, 8.6], [6.6, 6, 6.4], 40); for (const s of [1, -1]) { const f = m.v.length; blob(m, [0, 0, 0], [1.6, 4.4, 2.4], 24); m.map(f, ([x, y, z]) => [10.6 + x, s * 8.6 + y, 9.4 + z - s * y * 0.35]); } for (const x of [-6, 5.5]) for (const y of [-4, 4]) m.tube([[x, y, -5, 2.1], [x, y, -13, 2]], 20, [1, 0, 0], true); finish(m);
m = make('CaseLambDark'); for (const s of [1, -1]) blob(m, [18.1, s * 2.7, 10], [0.9, 1.1, 1.5], 20); for (const x of [-6, 5.5]) for (const y of [-4, 4]) m.lathe([[0, -15.4], [2.1, -15.4], [2.4, -14.8], [2.3, -12.8], [0, -12.6]], 24, 50, [x, y]); blob(m, [19.4, 0, 7.4], [0.7, 0.9, 0.6], 16); finish(m);
// 빛. 위가 원점이고 M_Beam이 +x의 끝(100)에서 사라지므로 +x로 눕혀 만든다. 고리는 풀밭에 비친 자리이다.
m = make('CaseBeam').lathe([[14.5, 0], [38, 100]], 72, 60).map(0, ([x, y, z]) => [z, y, -x]).save();
m = make('CaseSpot'); torus(m, [0, 0, G + 1], 30, 0.7, 112, 10); finish(m);
m = make('CaseEmitter'); blob(m, [0, 0, -40], [14.5, 14.5, 2.4], 48); finish(m);

// 큐브의 몸통
require('./alien_body.js').Saucer(make);

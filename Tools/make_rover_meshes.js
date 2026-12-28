// 탐사차 큐브의 모델을 만든다: node Tools/make_rover_meshes.js <출력 폴더>
const { polar, curve, blob, begin, finish, smooth, torus, pillow, frame, inFrame, tilt, rock, gem, collar, lamp, foot } = require('./alien.js');
const { box, rod, loop, surface } = require('./sea.js');
const make = begin('Rover');
let m;

// 부품. 파란 부품은 끝(+z)이 뾰족하고 노란 부품은 둥글다.
m = make('PartDrill'); foot(m, 34); m.lathe([[24, -36], [24, -27], [30, -24], [30, -18], [27, -16], [0, 50]], 64, 30); m.tube(Array.from({ length: 121 }, (_, i) => { const t = i / 120, a = t * Math.PI * 7, r = 27.5 * (1 - t) + 0.6; return [r * Math.cos(a), r * Math.sin(a), -15 + 62 * t, 5.2 * (1 - t) + 1.2]; }), 16, [0, 0, 1], true); m.save();
m = make('PartCrystal'); rock(m, [0, 0, -36], [37, 35, 13], 2, 40, 0.1); gem(m, [0, 0, -34], 15, 84, [0, 0, 1]); for (const [d, r, h] of [[20, 10, 54], [140, 9, 46], [260, 11, 58]]) { const [c, s] = polar(1, d); gem(m, [c * 15, s * 15, -34], r, h, [c * 0.42, s * 0.42, 1]); } m.save();
m = make('PartFlag'); foot(m, 34); m.tube([[-17, 0, -40, 5], [-17, 0, 32, 5]], 24); m.lathe([[0, 30], [9, 31], [9, 35], [0, 50]], 40, 40, [-17, 0]);
surface(m, (u, v) => { const a = 2 * Math.PI * v, x = u * 52, h = 21 * (1 - u) + 2.5; return [-14 + x, 4 * Math.sin(u * 5) + 4.4 * Math.sin(a), 8 + h * Math.cos(a)]; }, 32, 24, ([, y]) => [0, y, 0]); m.ball([38, 4 * Math.sin(5), 8], 4.6, 20); m.save();
const tyre = (m, R, w, lugs = 12) => { smooth(m, [[R * 0.6, -w * 0.72], [R * 0.72, -w], [R * 0.9, -w * 0.9], [R * 0.985, -w * 0.5], [R, 0], [R * 0.985, w * 0.5], [R * 0.9, w * 0.9], [R * 0.72, w], [R * 0.6, w * 0.72]], 72, 4, 70); for (let i = 0; i < lugs; i++) for (const s of [1, -1]) { const a = (i + (s > 0 ? 0 : 0.5)) * 360 / lugs, P = (r, d, z, t) => [...polar(r, a + d), s * z, t]; m.tube(curve([P(R * 0.86, -7, w * 0.98, R * 0.045), P(R * 0.965, -4, w * 0.72, R * 0.066), P(R * 1.0, 3, w * 0.3, R * 0.07), P(R * 0.99, 8, w * 0.02, R * 0.05)], 3), 8, [...polar(1, a), 0], true); } return m; };
const hub = (m, R, w) => { m.lathe([[0, w * 0.55], [R * 0.36, w * 0.55], [R * 0.52, w * 0.74], [R * 0.62, w * 0.9], [R * 0.66, w * 0.82], [R * 0.66, -w * 0.5], [0, -w * 0.5]].reverse(), 72, 40); return m.lathe([[R * 0.3, w * 0.5], [R * 0.3, w * 0.82], [R * 0.24, w * 0.95], [0, w]], 56, 45); };
m = make('PartWheel'); tyre(m, 42, 25); hub(m, 42, 25); m.save();
m = make('PartDish'); foot(m, 30); m.lathe([[12, -36], [9, -24], [12, -14]], 48, 60); smooth(m, [[0, -18], [18, -14], [33, 0], [42, 18]], 80, 8, 70); m.lathe([[42, 18], [44, 20], [43.5, 23], [40.5, 23.5], [38, 20]], 80, 60); smooth(m, [[38, 20], [29, 4], [15, -8], [0, -11]], 80, 8, 70); m.lathe([[4.4, -11], [4, 20]], 32, 40); m.ball([0, 0, 24], 10, 40); m.save();
m = make('PartHeadlight'); smooth(m, [[0, -47], [20, -45], [32, -34], [38, -14], [40, 6]], 80); torus(m, [0, 0, 10], 38, 6.5, 80); m.lathe(Array.from({ length: 21 }, (_, i) => { const a = i / 20 * Math.PI / 2; return [34 * Math.cos(a), 12 + 27 * Math.sin(a)]; }), 80, 60); m.save();
m = collar(make('Collar')); m.save();
m = lamp(make('Lamp')); m.save();

// 외장. +x가 앞이고 큐브의 가운데가 원점이다. 큐브가 짐칸이고 그 앞에 운전실이 붙는다.
const C = [49, 0, -3], H = [19, 30, 30], P = 5.5;	// 운전실
const solve = (d, h) => Math.pow(Math.max(1 - d, 0), 1 / P) * h, near = (v, h) => Math.pow(Math.abs(v) / h, P);
const slope = m => m.map(0, ([x, y, z]) => [x - 0.16 * Math.max(z + 6, 0) * Math.max((x - 32) / 36, 0), y, z]);	// 앞유리가 뒤로 조금 눕는다.
const FW = 23, FH = 11.5, FZ = 10, SW = 11, SH = 11, SX = 49;
const front = (y, z) => inFrame(y, z - FZ, FW, FH), side = (x, z) => inFrame(x - SX, z - FZ, SW, SH);
m = make('CaseCab'); pillow(m, C, H, P, 56, { keep: ([x, y, z]) => !(x > 60 && front(y, z)) && !(Math.abs(y) > 24 && side(x, z)) });
for (const s of [1, -1]) { surface(m, (u, v) => { const a = Math.PI * (0.06 + 0.88 * u), b = 2 * Math.PI * v; const r = 25.5 + 2.6 * Math.cos(b); return [38 + r * Math.cos(a), s * (39 + 9.5 * Math.sin(b)), -38 + r * Math.sin(a)]; }, 40, 20, ([x, y, z]) => { const l = Math.hypot(x - 38, z + 38) || 1; return [(x - 38) / l * (l - 25.5), y - s * 39, (z + 38) / l * (l - 25.5)]; }); }
pillow(m, [-37, 0, -8], [7, 20, 21], 5, 20); slope(m); finish(m);
m = make('CaseCabin'); pillow(m, C, H.map(h => h - 1.4), P, 40, { inside: true, keep: ([x, y, z]) => !(x > 60 && front(y, z)) && !(Math.abs(y) > 24 && side(x, z)) }); slope(m); finish(m);
m = make('CaseSeat'); pillow(m, [37, 0, 4], [4, 17, 17], 4, 16); pillow(m, [44, 0, -10], [11, 18, 5], 4, 16); { const f = m.v.length; torus(m, [0, 0, 0], 6.6, 1.2, 48, 12); m.map(f, ([x, y, z]) => [56 + x * 0.6 - z * 0.8, y, -2.4 + x * 0.8 + z * 0.6]); } rod(m, [56, 0, -2.4], [60, 0, -7], 1.3, 16); finish(m);
m = make('CaseFrames'); loop(m, t => { const [y, z] = frame(2 * Math.PI * t, FW, FH); return [C[0] + solve(near(y, H[1]) + near(z + FZ - C[2], H[2]), H[0]), y, z + FZ]; }, 1.7, 160, [1, 0, 0], 14); for (const s of [1, -1]) loop(m, t => { const [x, z] = frame(2 * Math.PI * t, SW, SH); return [x + SX, s * solve(near(x + SX - C[0], H[0]) + near(z + FZ - C[2], H[2]), H[1]), z + FZ]; }, 1.5, 120, [0, 1, 0], 14);
slope(m); for (const y of [-17, 17]) { const f = m.v.length; torus(m, [0, 0, 0], 7.4, 1.9, 56, 14); m.lathe([[6, -4], [8.4, -3], [8.4, 0]], 48, 40); m.map(f, ([a, b, c]) => [68 + c, y + a, -13 + b]); }
pillow(m, [68, 0, -31], [6, 34, 6], 4, 24); for (const y of [-14, 14]) pillow(m, [68, y, -31], [7.4, 4, 7.4], 5, 14); for (let i = 0; i < 4; i++) m.tube([[67.8, -7, -10 - i * 3.4, 1.1], [67.8, 7, -10 - i * 3.4, 1.1]], 14); for (let i = 0; i < 4; i++) m.tube([[-43.6, -11, 4 - i * 6, 1.2], [-43.6, 11, 4 - i * 6, 1.2]], 14);
box(m, [8, 0, -36.5], [52, 21, 4.6], 2, 3); for (const x of [38, -38]) m.tube([[x, -38, -38, 3.4], [x, 38, -38, 3.4]], 20); m.lathe([[0, 30], [7, 30], [7, 33], [5, 35], [0, 35]], 40, 40, [-21, 20]); m.lathe([[0, 30], [4.4, 30], [4.4, 32], [0, 32]], 32, 40, [-22, -21]); finish(m);
m = make('CaseHeadlights'); for (const y of [-17, 17]) { const f = m.v.length; blob(m, [0, 0, 0], [6.8, 6.8, 4], 40); m.map(f, ([a, b, c]) => [67.6 + c, y + a, -13 + b]); } finish(m);
m = make('CaseLamps'); blob(m, [-22, -21, 32], [3.6, 3.6, 5], 32); for (const y of [-15, 15]) blob(m, [-43, y, -20], [3, 3.4, 3.4], 28); finish(m);
// 작은 외계인 운전사. 비행접시의 외계인과 닮았다.
m = make('CaseDriver'); blob(m, [47, 0, 9], [8.6, 10, 8.8], 48); blob(m, [46, 0, -2], [5, 7, 7], 32); for (const s of [1, -1]) { m.tube(curve([[47, s * 6, -1, 2], [52, s * 8, -3, 1.8], [57, s * 5.8, -1, 1.8]], 6), 16, [0, 0, 1], true); m.tube(curve([[47, s * 3, 16, 0.9], [47, s * 4.4, 18.6, 0.8]], 5), 12, [1, 0, 0], true); m.ball([47, s * 5, 19.4], 1.5, 20); } finish(m);
m = make('CaseDriverEyes'); for (const s of [1, -1]) { const f = m.v.length; blob(m, [0, 0, 0], [2, 2.7, 3.5], 28); m.map(f, ([x, y, z]) => { const a = s * 0.3; return [54.4 + x - 0.25 * Math.abs(y), s * 4 + y * Math.cos(a) + z * Math.sin(a), 9 - y * Math.sin(a) + z * Math.cos(a)]; }); } finish(m);
// 바퀴는 축이 원점이고 y를 축으로 구른다. 허브가 +y를 본다.
const roll = m => finish(m.map(0, ([x, y, z]) => [x, z, -y]));
m = make('CaseTyre'); tyre(m, 21, 9.5); roll(m);
m = make('CaseHub'); hub(m, 21, 9.5); roll(m);
// 접시는 기둥 끝이 원점이고 +x를 본다.
m = make('CaseDish'); smooth(m, [[0, -1.6], [8, 0], [15, 6], [19.4, 14]], 72, 8, 70); smooth(m, [[18.6, 14.4], [14, 7.4], [7.4, 1.6], [0, 0.2]], 72, 8, 70); { const lift = 6; m.map(0, ([x, y, z]) => { const a = 0.95, X = z * Math.sin(a) - x * Math.cos(a), Z = z * Math.cos(a) + x * Math.sin(a); return [X + 5, y, Z + lift]; }); } finish(m);
m = make('CaseDishRim'); torus(m, [0, 0, 14.4], 19, 1.5, 88, 14); m.lathe([[1.5, 0], [1.1, 12]], 20, 40); m.ball([0, 0, 13], 3.2, 32); m.map(0, ([x, y, z]) => { const a = 0.95, X = z * Math.sin(a) - x * Math.cos(a), Z = z * Math.cos(a) + x * Math.sin(a); return [X + 5, y, Z + 6]; }); m.tube([[0, 0, -8, 2.6], [1, 0, 2, 2.4], [4, 0, 6, 3]], 24, [0, 1, 0], true); finish(m);

// 붉은 흙의 작은 행성. 가운데가 원점이고 받침 위로 윗부분만 보인다. 바퀴가 닿는 높이가 -59가 되게 놓는다.
const R = 150, RIM = 84;
m = make('CaseLand'); m.lathe(Array.from({ length: 25 }, (_, i) => { const a = (1 - i / 24) * Math.asin(RIM / R); return [R * Math.sin(a), R * Math.cos(a)]; }), 144, 70); finish(m);
m = make('CaseBase').lathe([[0, -13], [85, -13], [88, -10.6], [88, -1.4], [86.4, 0.8], [83.8, 0.8], [83, -2], [83, -6]], 160, 40); finish(m);
// 흙 위의 것들. 땅에 닿는 곳이 원점이다.
m = make('CaseRock'); rock(m, [0, 0, 2.6], [9, 8, 7], 1, 32); rock(m, [9, 5, 0.6], [4, 3.6, 3], 4, 24); finish(m);
m = make('CaseCrater'); smooth(m, [[14, -0.6], [12.4, 0.8], [10.6, 1.9], [8.8, 1.2], [6.6, 0], [0, -0.3]], 64, 6, 80); finish(m);
m = make('CaseGem'); gem(m, [0, 0, -1], 5.4, 19); gem(m, [5, 3, -1], 3.2, 10, [0.4, 0.25, 1]); gem(m, [-4.6, 2.6, -1], 3.6, 12, [-0.35, 0.2, 1]); finish(m);
m = make('CasePlant'); m.tube(curve([[0, 0, -1, 1.7], [2, 0, 6, 1.6], [0, 0, 13, 1.4], [-5, 0, 16, 1.3], [-8, 0, 13, 1.2]], 8), 18, [0, 1, 0], true); m.ball([-8, 0, 11.4], 3.2, 32); for (const [d, l] of [[30, 6], [150, 7], [270, 6]]) { const [c, s] = polar(1, d); m.tube(curve([[0, 0, -0.5, 1.6], [c * l * 0.6, s * l * 0.6, 3.6, 1.4], [c * l * 1.3, s * l * 1.3, 4.4, 0.3]], 6), 14, [-s, c, 0], true); } finish(m);

// 큐브의 몸통
require('./alien_body.js').Rover(make);

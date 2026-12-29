// 사계절 큐브의 모델을 만든다: node Tools/make_seasons_meshes.js <출력 폴더>
// 단위와 방향은 make_garden_meshes.js와 같다. 외장(SM_Seasons_Case*)은 실제의 다섯 배로 저장하고, 방을 채우는 풍경(SM_Seasons_Land*)은 실제 크기로 저장한다.
const { Mesh, polar, unit } = require('./mesh.js');
Mesh.out = process.argv[2];
require('fs').mkdirSync(Mesh.out, { recursive: true });
const { makeRandom, curve, leaf, blob, moss, collar } = require('./nature.js');
const { cushion, put, surface } = require('./diorama.js');
const { Sculpt } = require('./sculpt.js');
const rng = makeRandom(83), { between } = rng;
const make = name => new Mesh('SM_Seasons_' + name);
const rad = Math.PI / 180, clamp = t => Math.min(Math.max(t, 0), 1), smoothstep = t => { t = clamp(t); return t * t * (3 - 2 * t); };
const smooth = (points, steps = 5) => curve(points, steps).map(([r, z]) => [Math.max(r, 0), z]);
let m, clay;

// 도톰한 판. outline은 가운데에서 본 [각도, 거리]의 목록이고, 가운데가 두껍다. 원점에 놓이고 z를 본다. bend는 바깥이 들리는 높이이다.
function puff(m, outline, thick, bend = 0, n = 120) {
	const at = deg => { const k = outline.findIndex(([a]) => a > deg), [a, r] = outline[(k - 1 + outline.length) % outline.length], [b, s] = outline[k < 0 ? 0 : k], from = k === 0 ? a - 360 : a, to = k < 0 ? b + 360 : b, t = (deg - from) / (to - from); const p = polar(r, a), q = polar(s, b); return [p[0] + (q[0] - p[0]) * t, p[1] + (q[1] - p[1]) * t]; };
	const far = Math.max(...outline.map(([, r]) => r));
	for (const side of [1, -1]) surface(m, (u, v) => { const [x, y] = at(((u % 1 + 1) % 1) * 360 - 180), w = clamp(v), d = Math.hypot(x, y) * w / far; return [x * w, y * w, side * thick * Math.sqrt(Math.max(1 - Math.pow(w, 5), 0)) + bend * d * d]; }, n, 8, [0, 0, side]);
	return m;
}
const around = points => points.map(([x, y]) => [Math.atan2(y, x) / rad, Math.hypot(x, y)]).sort((a, b) => a[0] - b[0]);
// 단풍잎의 테두리. 끝이 +x이고 크기는 50이다.
const half = [[6, 34], [14, 39], [12, 19], [25, 31], [28, 23], [43, 24], [37, 12], [42, 5], [22, -9], [25, -20], [5, -15]];
const maple = k => around([[50, 0], [-16, 0], ...half.flatMap(([x, y]) => [[y, x], [y, -x]])].map(([x, y]) => [x * k, y * k]));
const mapleLeaf = (m, k, thick, bend = 0) => { puff(m, maple(k), thick, bend); return m.tube(curve([[-12 * k, 0, 0, 2.6 * k], [-28 * k, 2 * k, 0, 2.2 * k], [-42 * k, 6 * k, 0, 2.6 * k]], 4), 10, [0, 0, 1]); };
// 끝이 갈라진 벚꽃 잎. 끝이 +x이다.
const petalLine = R => around(Array.from({ length: 48 }, (_, i) => { const a = i * 7.5, notch = Math.exp(-Math.pow((((a + 180) % 360) - 180) / 11, 2)); return [R * (0.29 * Math.cos(a * rad) * (1 - 0.32 * notch)), R * 0.3 * Math.sin(a * rad) * (1 + 0.18 * Math.cos(a * rad))]; }));
function sakura(m, R, thick, lift = 14) {
	const petal = petalLine(R);
	for (let i = 0; i < 5; i++) { const from = m.v.length, a = i * 72 * rad, l = Math.sin(lift * rad), k = Math.cos(lift * rad), c = Math.cos(a), s = Math.sin(a); puff(m, petal, thick, R * 0.05, 60).map(from, ([x, y, z]) => { const r = R * 0.38 + x, d = r * k - z * l, h = r * l + z * k; return [d * c - y * s, d * s + y * c, h]; }); }
	return m;
}
// 눈꽃. 가운데가 원점이고 z를 본다.
function flake(m, R, r, flat = 1) {
	const from = m.v.length;
	for (let i = 0; i < 6; i++) { const at = (d, side, w = r) => { const [x, y] = polar(1, i * 60), k = d * R, s = side * R; return [x * k - y * s, y * k + x * s, 0, w]; }; m.tube([at(0, 0), at(0.96, 0, r * 0.85)], 10, [0, 0, 1]); for (const s of [1, -1]) { m.tube([at(0.42, 0, r * 0.85), at(0.66, 0.24 * s, r * 0.75)], 10, [0, 0, 1]); m.tube([at(0.68, 0, r * 0.75), at(0.86, 0.17 * s, r * 0.65)], 10, [0, 0, 1]); } }
	return m.map(from, ([x, y, z]) => [x, y, z * flat]);
}

// 부품. 파란 부품은 끝이 뾰족하고 노란 부품은 둥글다.
m = make('PartBlossom'); { const f = m.v.length; sakura(m, 49, 7, 9).map(f, ([x, y, z]) => [x, y, z - 2]); } blob(m, [0, 0, -20], [17, 17, 20], 32); blob(m, [0, 0, 10], [10, 10, 8], 20); for (let i = 0; i < 5; i++) { const [x, y] = polar(17, i * 72 + 36); m.tube([[0, 0, 8, 1.8], [x, y, 18, 1.6], [x, y, 18, 4]], 10, [0.1, 0.9, 0.2]); } m.save();
m = make('PartFirefly').lathe(smooth([[0, -46], [13, -43], [22, -30], [22, -14], [15, -4], [16, 4], [15, 12], [18, 20], [16, 30], [8, 38], [0, 50]]), 48, 45); m.ring(18, 25, -19, -15, 48); m.ring(18, 25, -31, -27, 48); for (const s of [1, -1]) { put(m, m => blob(m, [0, 0, 20], [11, 3.4, 22], 24), [s * 11, -4, 4], [s, -0.2, -0.35], [0, 1, 0]); put(m, m => blob(m, [0, 0, 14], [8, 3, 16], 20), [s * 11, -4, -2], [s, -0.2, -1.1], [0, 1, 0]); blob(m, [s * 9, 13, 26], [5, 5, 6], 14); } m.save();
m = make('PartMaple'); mapleLeaf(m, 1, 9).map(0, ([x, y, z]) => [z, y, x]); m.save();
clay = new Sculpt(1.5, 2.6); clay.ball([0, 0, -8], [40, 38, 26]).ball([-8, -8, -4], [30, 28, 26]).ball([22, 20, 2], [21, 20, 19]).ball([34, 29, -4], [11, 11, 9]).ball([8, 34, 12], [7.5, 7.5, 8]).ball([31, 6, 14], [7.5, 7.5, 8]).ball([36, -10, -18], [12, 15, 9]).ball([4, 40, -18], [14, 9, 9]).ball([-37, -20, -4], [7, 7, 7]); m = clay.build(make('PartBear')); blob(m, [42, 36, -1], [5, 5, 4], 14); m.save();
m = make('PartSnowflake'); flake(m, 48, 5.5); m.lathe([[0, -40], [15, -8], [17, 0], [14, 9], [0, 50]].flatMap(p => [p]), 6, 20); m.save();
clay = new Sculpt(1.5, 2.6); clay.ball([0, 4, 0], [26, 27, 26]).ball([0, -20, 6], [16, 18, 17]).ball([0, 0, -26], [22, 20, 18]); for (const s of [1, -1]) { clay.ball([s * 31, 13, -2], [17, 7.5, 9], { yaw: s * 22 }); clay.limb([[s * 10, 22, 6, 5], [s * 14, 33, 6, 4.4], [s * 25, 41, 6, 4.6]]); clay.limb([[s * 13, 32, 6, 4.2], [s * 9, 44, 6, 4.8]]); } m = clay.build(make('PartDeer')); blob(m, [0, -33, 15], [7, 6, 6], 16); for (const s of [1, -1]) blob(m, [s * 12, 0, 23], [4.5, 5.5, 5], 14); m.save();

// 모든 면의 바탕: 귀퉁이의 풀(계절마다 색이 다르다), 구멍의 테, 흩어진 잎
moss(make('Grass'), rng).save();
collar(make('Collar')).save();
// 1 벚꽃 가지
m = make('BlossomTwig').tube(curve([[0, 0, 0.7, 0.55], [3.6, 0.7, 0.9, 0.5], [7.6, 0, 0.9, 0.4]], 4), 9, [0, 0, 1], true); leaf(m, [2, 0.4, 0.8], 58, 4.8, 2.3, t => 0.5 * Math.sin(t * 2.4)); leaf(m, [3, -0.2, 0.8], -56, 4.2, 2, t => 0.5 * Math.sin(t * 2.4)); m.save();
m = make('BlossomPetals'); sakura(m, 5.6, 0.42, 9).map(0, ([x, y, z]) => [x + 8, y, z + 1.1]); m.save();
m = make('BlossomHeart'); blob(m, [8, 0, 1.6], [1.05, 1.05, 0.6], 14); for (let i = 0; i < 5; i++) { const [x, y] = polar(2, i * 72 + 36); m.tube([[8, 0, 1.6, 0.13], [8 + x, y, 2.3, 0.13], [8 + x, y, 2.3, 0.36]], 7, [0, 0, 1]); } m.save();
// 2 반딧불이와 풀잎. 날개는 등이 경첩이다.
m = make('Blade'); for (const [d, l] of [[0, 9], [26, 7], [-24, 7.6]]) leaf(m, [0, 0, 0.7], d, l, 2.1, t => 0.7 * Math.sin(t * 2.4), { tip: 0.35, cup: 0.1 }); m.save();
m = make('FlyBody'); blob(m, [0.9, 0, 0.1], [1.7, 1.25, 1.1], 18); blob(m, [2.9, 0, 0.2], [1.15, 1.2, 1], 18); for (const s of [1, -1]) m.tube(curve([[3.4, s * 0.4, 0.7, 0.16], [4.6, s * 0.9, 1.1, 0.14], [5, s * 1.4, 1.1, 0.28]], 3), 7, [0, 0, 1]); m.save();
m = make('FlyGlow'); blob(m, [-1.9, 0, 0], [2.1, 1.5, 1.3], 20); m.save();
m = make('FlyWing'); put(m, m => blob(m, [0, 2.7, 0], [1.25, 2.7, 0.16], 18), [0.8, 0.5, 0.6], [0, 0, 1], [-0.25, 1, 0]); m.save();
// 3 단풍잎. 자루의 밑이 원점이다.
m = make('MapleRing'); mapleLeaf(m, 0.1, 0.5, 0.6).map(0, ([x, y, z]) => [x + 4.6, y, z + 1]); m.save();
// 4 잠든 새끼 곰의 얼굴. 귀가 바깥(+x)을 본다.
clay = new Sculpt(0.24, 0.3); clay.ball([0, 0, 0.4], [3.2, 3.6, 1.7]); for (const s of [1, -1]) clay.ball([2.7, s * 2.6, 0.4], [1.2, 1.2, 1]); clay.build(make('CubFace')).save();
m = make('CubMuzzle'); blob(m, [-1.2, 0, 1.6], [1.15, 1.5, 0.8], 16); for (const s of [1, -1]) blob(m, [2.8, s * 2.65, 1], [0.62, 0.62, 0.5], 12); m.save();
m = make('CubNose'); blob(m, [-0.75, 0, 2.3], [0.5, 0.62, 0.3], 12); for (const s of [1, -1]) m.tube(curve([[0.75, s * 0.9, 1.95, 0.17], [0.35, s * 1.45, 1.88, 0.17], [0.75, s * 2, 1.68, 0.17]], 4), 7, [0, 0, 1]); m.save();
m = make('Acorn').tube([[1, 0, 0.9, 1.3], [2.6, 0, 0.9, 1.25], [3.9, 0, 0.9, 0.35]], 14, [0, 0, 1], true); m.save();
m = make('AcornCap'); blob(m, [0.6, 0, 0.95], [1.1, 1.65, 1.2], 14); m.save();
// 5 눈꽃과 얼음 기둥
flake(make('FlakeRing'), 4.2, 0.46, 0.9).map(0, ([x, y, z]) => [x, y, z + 1]).save();
m = make('Ice'); for (const [y, l, r] of [[0, 5.4, 1.1], [1.7, 3.4, 0.8], [-1.6, 3.9, 0.85]]) put(m, m => m.lathe([[r * 0.8, 0], [r, l * 0.62], [0, l]], 6, 20), [0, y, 0.8], [1, y * 0.13, 0.08]); m.save();
// 6 흰 사슴의 얼굴과 전나무 가지. 뿔이 바깥(+x)을 본다.
clay = new Sculpt(0.24, 0.3); clay.ball([0.2, 0, 0.5], [2.3, 2, 1.4]).ball([-2, 0, 0.7], [1.6, 1.2, 1.1]); for (const s of [1, -1]) clay.ball([1.1, s * 2.9, 0.5], [0.75, 1.6, 0.6], { yaw: s * 14 }); clay.build(make('DeerFace')).save();
m = make('DeerNose'); blob(m, [-3.2, 0, 1.1], [0.55, 0.7, 0.6], 12); for (const s of [1, -1]) blob(m, [0, s * 1.2, 1.55], [0.42, 0.36, 0.4], 10); m.save();
m = make('Antler'); for (const s of [1, -1]) { m.tube(curve([[1.8, s * 0.7, 0.9, 0.36], [3.6, s * 1.5, 1, 0.32], [5.4, s * 1.7, 1, 0.34]], 4), 9, [0, 0, 1], true); m.tube([[3.2, s * 1.35, 1, 0.3], [4.1, s * 3, 1, 0.32]], 9, [0, 0, 1], true); } m.save();
m = make('Fir').tube([[0, 0, 0.8, 0.4], [8.4, 0, 0.9, 0.25]], 8, [0, 0, 1], true); for (let i = 0; i < 7; i++) for (const s of [1, -1]) { const x = 0.8 + i * 1.1, l = 3.4 - i * 0.3; m.tube([[x, 0, 0.9, 0.42], [x + l * 0.7, s * l * 0.75, 0.8, 0.2]], 8, [0, 0, 1], true); } m.save();
m = make('Berry'); for (const [x, y] of [[0.2, 0.9], [0.2, -0.9], [1.6, 0]]) blob(m, [x, y, 1.1], [0.95, 0.95, 0.95], 14); m.save();

// 외장. +x가 앞, z가 위이고 큐브 중심이 원점이다. y는 가져올 때 뒤집혀 앞에서 볼 때 오른쪽이 +y이다.
const S = 5, FLOOR = -61;
m = make('CaseBase').lathe([[0, -72], [66, -72], [67.5, -70.5], [67.5, -64], [66, -62.4], [0, -62.4]], 128, 40).scaled(S).save();
m = make('CaseBrass'); for (const [r, z, w] of [[67.6, -63.2, 1.5], [67.6, -71.2, 1.5]]) m.tube(Array.from({ length: 129 }, (_, i) => [...polar(r, i * 360 / 128), z, w]), 14, [0, 0, 1]); for (const a of [45, 135, 225, 315]) m.lathe([[0, -76.4], [4.4, -76.4], [5.4, -74.8], [5.4, -72], [0, -72]], 32, 40, polar(54, a)); m.scaled(S).save();
// 네 계절의 땅. 방향은 앞이 0도이고 오른쪽으로 돈다. 경계는 구불거리고 가장자리는 도톰하게 말려 내려간다.
const border = [r => -4 - 9 * Math.sin(r * 0.07) - r * 0.02, r => -99 + 8 * Math.sin(r * 0.09 + 1), r => -180 + 9 * Math.sin(r * 0.08), r => 98 + 8 * Math.sin(r * 0.085 + 2), r => 10 - 9 * Math.sin(r * 0.07 + 0.25) + r * 0.05];
function quarter(m, from, to, rise, lumps) {
	const R = 65.2, f = (u, v) => { const r = 1 + (R - 1) * clamp(v), a0 = from(r), a = a0 + (to(r) - a0) * clamp(u), wide = (to(r) - a0) * rad * r, edge = Math.min(clamp(u) * wide, (1 - clamp(u)) * wide, (1 - clamp(v)) * R), t = clamp(edge / 4.5), [x, y] = polar(r, a); return [x, y, FLOOR - 1.6 + (rise + lumps(x, y)) * Math.sqrt(Math.max(1 - (1 - t) * (1 - t), 0))]; };
	return surface(m, f, 90, 60);
}
const wave = (x, y, k, p) => Math.sin(x * k + p) * Math.cos(y * k * 1.2 + p * 2);
quarter(make('CaseSpring'), border[1], border[0], 3.4, (x, y) => 0.9 * wave(x, y, 0.11, 1)).scaled(S).save();
quarter(make('CaseSummer'), border[2], border[1], 3.8, (x, y) => 1.1 * wave(x, y, 0.1, 2)).scaled(S).save();
quarter(make('CaseAutumn'), r => border[3](r), r => border[2](r) + 360, 3.4, (x, y) => 0.9 * wave(x, y, 0.12, 3)).scaled(S).save();
quarter(make('CaseWinter'), border[4], border[3], 5.2, (x, y) => 1.7 * wave(x, y, 0.1, 0.4)).scaled(S).save();
m = make('CaseStream'); surface(m, (u, v) => { const r = 2 + 64.6 * clamp(u), a = border[0](r) - 3 + (border[4](r) - border[0](r) + 6) * clamp(v); return [...polar(r, a), FLOOR + 0.1 + 0.25 * Math.sin(r * 0.5 + v * 3)]; }, 60, 10); m.v.uv = ([x, y]) => [Math.hypot(x, y) / S / 66, clamp((Math.atan2(y, x) / rad + 20) / 40)]; m.scaled(S).save();
m = make('CaseStones'); for (const [r, a, k] of [[30, -14, 3.4], [47, 11, 3], [58, -13, 4], [18, 12, 2.4]]) blob(m, [...polar(r, a), FLOOR + 1.4], [k, k * 0.85, k * 0.7], 20); m.scaled(S).save();

// 큐브를 감싸 오르는 나무 네 그루. 뿌리가 갈라진 밑동에서 휘어 올라 큐브 위로 모인다. 도는 큐브에 닿지 않게 옆에서는 반지름 50 밖에 있다.
const bark = { ridges: 5, depth: 0.26, twist: 0.05 }, twigBark = { ridges: 3, depth: 0.14, twist: 0.06 }, spots = {};
function tree(name, at, drift, high = 0) {
	clay = new Sculpt(0.62, 1.3);
	const p = (r, a, z, w) => [...polar(r, at + a * drift), z, w];
	clay.limb([p(50, 0, -63, 8.6), p(52, 0, -52, 7), p(57, 2, -38, 5.9), p(60.5, 6, -20, 5.3), p(60.5, 11, 0, 4.8), p(57, 17, 20, 4.2), p(49, 24, 38 + high, 3.4), p(37, 32, 51 + high, 2.6), p(26, 40, 57 + high, 1.7)], { bark });
	for (const a of [10, 82, 150, 222, 295]) { const [x, y] = polar(50, at), d = (q, z, w, s = 0) => [x + Math.cos((a + at) * rad) * q - Math.sin((a + at) * rad) * s, y + Math.sin((a + at) * rad) * q + Math.cos((a + at) * rad) * s, z, w]; const reach = a < 60 || a > 270 ? 12.5 : 17; clay.limb([d(1, -48, 4.6), d(6, -55, 4.4), d(reach * 0.68, -58.4, 2.8, 1.5), d(reach, -60.6, 1, -1)], { bark: twigBark }); }
	const twigs = [[[p(60, 9, -12, 3.2), p(65, 4, -2, 2.6), p(67, 0, 9, 2)]], [[p(59, 14, 11, 3.2), p(63, 22, 22, 2.6), p(62, 27, 33, 2)]], [[p(52, 21, 32 + high, 3), p(55, 17, 45 + high, 2.4), p(52, 14, 56 + high, 1.8)]]];
	for (const [t] of twigs) clay.limb(t, { bark: twigBark });
	clay.build(make('Case' + name + 'Tree')).scaled(S).save();
	spots[name] = [[...twigs.map(([t]) => t.at(-1).slice(0, 3))], p(26, 40, 57 + high, 0).slice(0, 3), p(47, 25, 41 + high, 0).slice(0, 3), [...polar(50, at), -62]];
	return { p, twigs, high };
}
tree('Spring', -58, -1); tree('Summer', -128, 1, 8); tree('Autumn', 128, -1, 8);
// 겨울나무는 가지 위에 눈이 앉고 고드름이 달린다.
{
	const { p, twigs, high } = tree('Winter', 58, 1);
	clay = new Sculpt(0.6, 1.2);
	const snow = (list, w) => clay.limb(list.map(([x, y, z, r], i) => [x, y, z + r * 0.5, i && i < list.length - 1 ? w * r : w * r * 0.55]));
	snow([p(58.5, 14, 14, 4.6), p(55.5, 19, 26, 4), p(49, 24, 38 + high, 3.6), p(37, 32, 51 + high, 3), p(26, 40, 57 + high, 2.4)], 1.12);
	for (const [t] of twigs) snow([...t.slice(1), [t[2][0], t[2][1], t[2][2] + 1.6, t[2][3]]], 1.35);
	for (const [q, a, k] of [[8, 200, 5], [9, 80, 4.4], [8, 320, 4.6]]) { const [x, y] = polar(50, 58), [c, s] = polar(q, a); clay.ball([x + c, y + s, -58.4], [k * 1.25, k * 1.25, k * 0.8]); }
	clay.build(make('CaseSnow')).scaled(S).save();
	m = make('CaseIcicles'); const main = curve([p(57, 17, 20, 4.2), p(49, 24, 38 + high, 3.4), p(37, 32, 51 + high, 2.6), p(26, 40, 57 + high, 1.7)], 8);
	for (const [k, l] of [[9, 9], [12, 13], [15, 8], [18, 11], [21, 7]]) { const [x, y, z, r] = main[k]; m.lathe(smooth([[0, z - r - l], [0.5, z - r - l * 0.7], [1.15, z - r - l * 0.3], [1.7, z - r + 1], [0, z - r + 1.4]], 4), 14, 60, [x, y]); }
	m.scaled(S).save();
}
// 가지 끝에 달리는 잎 뭉치와 꽃, 잎. 가운데가 원점이다.
clay = new Sculpt(0.55, 0.9); clay.ball([0, 0, 0], [9.6, 9.2, 7.6]); for (const [a, r, z, k] of [[10, 7, -1.2, 6.2], [82, 7.4, 0.2, 5.6], [150, 7, -1.6, 6.4], [222, 7.4, 0.4, 5.8], [292, 7, -1, 6], [40, 4, 5, 5.4], [170, 4, 5.2, 5.2], [285, 3.8, 5.4, 5]]) clay.ball([...polar(r, a), z], [k, k, k * 0.9]); clay.build(make('CaseCrown')).scaled(S).save();
sakura(make('CaseBlossom'), 7.4, 0.75, 16).scaled(S).save();
m = make('CaseHeart'); blob(m, [0, 0, 0.9], [1.4, 1.4, 1], 16); for (let i = 0; i < 5; i++) { const [x, y] = polar(2.7, i * 72 + 36); m.tube([[0, 0, 0.8, 0.2], [x, y, 2.4, 0.2], [x, y, 2.4, 0.55]], 8, [0.2, 0.1, 1]); } m.scaled(S).save();
m = make('CaseLeaf'); for (const s of [1, -1]) surface(m, (u, v) => { const t = clamp(u), w = (clamp(v) * 2 - 1), h = 3.5 * Math.pow(Math.sin(Math.PI * Math.pow(t, 0.8)), 0.8); return [t * 13, h * w, 1.6 * Math.sin(t * 2.6) + s * 0.55 * Math.sqrt(Math.max(1 - w * w, 0)) * Math.sin(Math.PI * t) + 0.5 * Math.abs(w) * h * 0.3]; }, 24, 12, [0, 0, s]); m.tube([[-2, 0, -0.4, 0.4], [1, 0, 0.3, 0.4]], 8, [0, 1, 0]); m.scaled(S).save();
mapleLeaf(make('CaseMaple'), 0.17, 0.9, 1.6).scaled(S).save();
puff(make('CasePetal'), petalLine(9), 0.4, 1).scaled(S).save();
// 눈밭에서 자는 새끼 곰. 배가 원점에 닿고 머리가 +x이다.
clay = new Sculpt(0.42, 0.75); clay.ball([-2, 0, 5.4], [9.4, 7.8, 6.4]).ball([-7, 0, 5.2], [6.4, 7.4, 5.6]).ball([8, 2.2, 5.8], [6.2, 6.6, 5.8]).ball([6.6, 7.2, 10.8], [1.8, 2.3, 2.3]).ball([7.2, -2.8, 11], [1.8, 2.3, 2.3]).ball([10.4, -5.6, 1.7], [4, 2.1, 1.7], { yaw: 24 }).ball([10.4, 9.4, 1.6], [3.8, 2.1, 1.6], { yaw: -24 }).ball([-6, 7.6, 2.4], [4, 2.6, 2.4]).ball([-6, -7.6, 2.4], [4, 2.6, 2.4]).ball([-13.2, 0, 6.4], [1.8, 1.8, 1.8]); clay.build(make('CaseBear')).scaled(S).save();
m = make('CaseBearMuzzle'); blob(m, [13.2, 2.4, 4.2], [2.7, 3.1, 2.4], 22); for (const y of [7.4, -3]) blob(m, [8.1, y, 11], [0.8, 1.35, 1.35], 14); m.scaled(S).save();
m = make('CaseBearFace'); blob(m, [15.7, 2.4, 5.2], [0.9, 1.3, 0.85], 14); for (const s of [1, -1]) { const y = 2.3 + s * 3.3; m.tube(curve([[13.1, y - 1.1, 7.6, 0.36], [13.5, y, 7, 0.38], [13.1, y + 1.1, 7.6, 0.36]], 4), 8, [1, 0, 0]); } m.scaled(S).save();
// 흰 사슴. 발이 원점에 닿고 머리가 +x이다.
clay = new Sculpt(0.42, 0.8); clay.ball([-1, 0, 14.6], [8.4, 4.7, 4.9]).ball([-6, 0, 14.4], [4.6, 4.7, 4.8]).ball([5, 0, 15], [4.6, 4.2, 4.6]).limb([[5.4, 0, 16, 4], [8, 0, 20.4, 3], [9.6, 0, 24, 2.6]]).ball([10.6, 0, 25.6], [3.6, 3, 3.1], { pitch: -8 }).ball([14, 0, 24.6], [2.5, 1.7, 1.6], { pitch: -10 }).ball([-10.6, 0, 16.4], [2.2, 1.3, 1.6], { pitch: -40 });
for (const s of [1, -1]) { clay.ball([8.6, s * 3.9, 27.2], [1, 2.5, 1.2], { yaw: s * 18 }); for (const [x, k] of [[5.4, 0.5], [-6.6, -0.7]]) clay.limb([[x, s * 2.4, 12, 2.4], [x + k, s * 2.5, 7, 1.5], [x - k * 0.4, s * 2.5, 2.4, 1.2], [x, s * 2.5, 0.9, 1.35]]); }
clay.build(make('CaseDeer')).scaled(S).save();
m = make('CaseAntlers'); for (const s of [1, -1]) { m.tube(curve([[9.4, s * 1.5, 28, 0.75], [8, s * 3.6, 31.6, 0.65], [8.6, s * 5, 35.4, 0.6]], 5), 12, [1, 0, 0.1], true); m.tube(curve([[8.3, s * 3, 30.6, 0.6], [10.8, s * 4, 33, 0.55]], 4), 10, [0, 1, 0.1], true); m.tube(curve([[8, s * 4.2, 33, 0.55], [5.6, s * 5, 35, 0.55]], 4), 10, [0, 1, 0.1], true); } m.scaled(S).save();
m = make('CaseDeerFace'); blob(m, [16.3, 0, 24.7], [0.8, 0.95, 0.8], 14); for (const s of [1, -1]) { blob(m, [12.1, s * 2.55, 26.2], [0.8, 0.5, 0.95], 14); for (const x of [5.4, -6.6]) blob(m, [x + 0.2, s * 2.5, 0.7], [1.6, 1.35, 0.9], 12); } m.scaled(S).save();
// 떠다니는 눈꽃
flake(make('CaseFlake'), 4.4, 0.42).scaled(S).save();

// 방을 채우는 풍경. 큐브의 가운데가 원점이고 땅은 받침의 발밑이다. 뒤쪽(-x)이 화면의 가운데이고 오른쪽이 +y이다.
const GROUND = -76, turn = (x, y) => Math.atan2(y, -x) / rad;
// 왼쪽부터 봄, 여름, 가을, 겨울이 26도마다 이어지고 카메라 뒤에서 겨울과 봄이 만난다.
const brook = r => -32 + 19 * Math.sin(r * 0.013 + 0.4) - 14 * Math.exp(-r / 90);
function land(x, y) {
	const r = Math.hypot(x, y), a = turn(x, y), far = smoothstep((r - 210) / 330), back = smoothstep((x + 90) / -120);
	let z = 7 * smoothstep((r - 80) / 90) * wave(x, y, 0.017, 1) + 3 * wave(x, y, 0.045, 2) * smoothstep((r - 75) / 40);
	const hill = 50 * Math.exp(-Math.pow((a + 46) / 15, 2)) + 30 * Math.exp(-Math.pow((a + 11) / 10, 2)) + 48 * Math.exp(-Math.pow((a - 17) / 8, 2)) + 150 * Math.exp(-Math.pow((a - 35) / 6, 2)) * (0.8 + 0.2 * Math.abs(Math.sin(a * 0.42))) + 120 * Math.exp(-Math.pow((a - 50) / 7.5, 2)) + 24;
	z += far * back * hill * (1 + 0.12 * wave(x, y, 0.03, 4));
	const d = (a - brook(r)) * rad * r, bed = Math.exp(-Math.pow(d / (17 + r * 0.09), 2)) * smoothstep((r - 60) / 20) * smoothstep((-x - 5) / 30);
	return GROUND + 0.6 + (z) * (1 - 0.8 * bed * (1 - far * 0.7)) - 6 * bed;
}
m = make('LandGround'); surface(m, (u, v) => { const x = (u - 0.5) * 1300, y = (v - 0.5) * 1300; return [x, y, land(x, y)]; }, 210, 210); m.save();
m = make('LandStream'); surface(m, (u, v) => { const r = 78 + 400 * clamp(u), a = (180 - brook(r)) , [x, y] = polar(r, a), w = (clamp(v) - 0.5) * (22 + r * 0.03), n = polar(1, a + 90); const p = [x + n[0] * w, y + n[1] * w]; return [...p, land(x, y) + 3.4]; }, 160, 8); m.v.uv = ([x, y]) => [clamp(1 - (Math.hypot(x, y) - 78) / 400), clamp(0.5 + (turn(x, y) - brook(Math.hypot(x, y))) * rad * Math.hypot(x, y) / (22 + Math.hypot(x, y) * 0.03))]; m.save();
// 활엽수의 줄기와 잎 뭉치, 눈 덮인 전나무. 밑동이 원점이다.
clay = new Sculpt(1.6, 3); clay.limb([[0, 0, -4, 11], [1, 1, 12, 7.4], [4, -1, 34, 6], [2, 1, 58, 5]], { bark: { ridges: 5, depth: 0.24, twist: 0.02 } }); for (const a of [20, 95, 170, 245, 310]) { const [x, y] = polar(1, a); clay.limb([[x * 3, y * 3, 9, 5], [x * 12, y * 12, 1, 3.6], [x * 21, y * 21, -4, 1.6]]); } for (const [a, z, l] of [[40, 40, 26], [165, 46, 24], [280, 36, 28]]) { const [x, y] = polar(1, a); clay.limb([[2, 0, z - 8, 4.6], [x * l * 0.6, y * l * 0.6, z + 6, 3.6], [x * l, y * l, z + 22, 2.4]]); } clay.build(make('LandTrunk')).save();
clay = new Sculpt(2.1, 4); clay.ball([0, 0, 84], [36, 36, 30]); for (const [a, r, z, k] of [[15, 31, 72, 22], [80, 32, 78, 21], [140, 31, 70, 23], [200, 32, 76, 22], [260, 31, 70, 23], [320, 32, 77, 21], [50, 17, 104, 20], [170, 17, 106, 19], [285, 16, 103, 20]]) clay.ball([...polar(r, a), z], [k, k, k * 0.86]); clay.build(make('LandCrown')).save();
const tiers = [[34, 14, 46], [28, 36, 40], [21, 57, 35], [13, 76, 32]], frill = (r, k) => a => r * (1 + 0.075 * Math.cos(a * 9 + k * 2));
m = make('LandFir'); tiers.forEach(([r, z, h], k) => m.lathe([[0, z + 4], [frill(r * 0.7, k), z + 1], [frill(r, k), z - 2], [frill(r * 0.96, k), z + 2], [r * 0.5, z + h * 0.45], [0, z + h]], 72, 50)); m.lathe([[7, -4], [5, 16], [0, 16]], 20, 40); m.save();
m = make('LandFirSnow'); tiers.forEach(([r, z, h], k) => { const hem = q => a => r * q * (0.8 + 0.1 * Math.cos(a * 5 + k)); m.lathe([[hem(0.86), z + h * 0.2], [hem(1), z + h * 0.16], [hem(0.94), z + h * 0.27], [r * 0.45, z + h * 0.62], [r * 0.14, z + h * 1.0], [0, z + h * 1.06]], 72, 60); }); m.save();
m = make('LandTuft'); for (let i = 0; i < 7; i++) leaf(m, [0, 0, 0], i * 51 + 12, between(5, 8), 2.4, t => 9 * Math.sin(t * 1.7), { tip: 0.4, cup: 0.1 }); m.save();
m = make('LandDrift'); clay = new Sculpt(1.6, 3.4); clay.ball([0, 0, 0], [34, 22, 9]).ball([20, 8, 0], [20, 16, 7]).ball([-19, -8, 0], [20, 15, 11]); clay.build(m).save();

// C++에 옮겨 적을 자리(Y는 뒤집었다)
const flip = p => '{' + [p[0], -p[1], p[2]].map(x => +x.toFixed(1)).join(', ') + '}';
for (const [name, [tips, end, bend, foot]] of Object.entries(spots)) console.log('spot', name, 'tips', tips.map(flip).join(' '), 'end', flip(end), 'bend', flip(bend), 'foot', flip(foot));
if (process.argv[3]) for (const p of process.argv[3].split(' ')) { const [r, a] = p.split(',').map(Number), x = -r * Math.cos(a * rad), y = r * Math.sin(a * rad); console.log('land', p, flip([x, y, land(x, y)])); }

// 물레방아 큐브의 모델을 만든다: node Tools/make_watermill_meshes.js <출력 폴더>
// 단위와 방향은 make_garden_meshes.js와 같다. 외장(SM_Watermill_Case*)은 실제의 다섯 배로 저장한다.
const { Mesh, polar } = require('./mesh.js');
Mesh.out = process.argv[2];
require('fs').mkdirSync(Mesh.out, { recursive: true });
const { makeRandom, curve, leaf, lay, lobes, blob, moss, collar, box } = require('./nature.js');
const rng = makeRandom(17), { between } = rng;
const make = name => new Mesh('SM_Watermill_' + name);
let m;

// 부품. 파란 부품은 끝이 뾰족하고 노란 부품은 둥글다.
m = make('PartSwallow').lathe(curve([[0, -34], [10, -26], [17, -8], [18, 10], [13, 24], [9, 32], [0, 50]], 5).map(([r, z]) => [Math.max(r, 0), z]), 40, 45);
for (const s of [1, -1]) { m.prism([[s * 8, 14], [s * 48, -18], [s * 40, -20], [s * 12, -8]][s > 0 ? 'reverse' : 'slice'](), -4, 4); m.prism(s > 0 ? [[2, -26], [22, -50], [12, -24]] : [[-2, -26], [-12, -24], [-22, -50]], -3, 3); }
m.save();
m = make('PartFrog'); blob(m, [0, 0, -12], [44, 40, 32], 40); blob(m, [0, 0, 16], [34, 34, 22], 36);
for (const s of [1, -1]) { blob(m, [s * 18, 14, 36], [11, 11, 11], 20); blob(m, [s * 36, -8, -30], [13, 22, 14], 20); blob(m, [s * 26, 30, -36], [9, 13, 8], 16); }
m.save();
m = make('PartWheat').tube([[0, 0, -50, 4], [0, 0, -10, 4]], 12);
for (let k = 0; k < 6; k++) for (let i = 0; i < 6; i++) { const [x, y] = polar(17 - k * 1.6, i * 60 + k * 30), from = m.v.length; m.lathe([[0, -13], [7, -4], [8, 3], [0, 17]], 12, 50).map(from, ([a, b, c]) => [x + a + (c > 0 ? x * c * 0.012 : 0), y + b + (c > 0 ? y * c * 0.012 : 0), -26 + k * 11 + c]); }
m.lathe([[0, 26], [8, 30], [0, 50]], 16, 40).save();
m = make('PartDuck'); blob(m, [0, 0, -16], [36, 46, 27], 40); blob(m, [0, 20, 22], [21, 21, 20], 32); blob(m, [0, 44, 18], [10, 13, 4], 20); blob(m, [0, -42, 0], [13, 15, 9], 20);
for (const s of [1, -1]) { blob(m, [s * 34, -4, -8], [9, 28, 15], 20); blob(m, [s * 13, 34, 30], [4, 4, 5], 12); }
m.save();
m = make('PartPinwheel').lathe([[0, 34], [9, 34], [0, 50]], 24, 40).tube([[0, 0, -50, 4.5], [0, 0, 34, 4.5]], 14);
for (let i = 0; i < 4; i++) { const from = m.v.length, a = i * Math.PI / 2, c = Math.cos(a), s = Math.sin(a); m.prism([[4, 0], [44, 0], [44, 14], [26, 26]], -4, 4).map(from, ([x, y, z]) => [x * c - (z + x * 0.0) * s, x * s + z * c, y + 0 * z - 2]); }
m.save();
m = make('PartWheel').ring(33, 42, -16, -10, 64).ring(33, 42, 10, 16, 64).disc(13, -20, 20, 40);
for (let i = 0; i < 10; i++) { const a = i * 36; m.bar(polar(30, a), polar(49, a), 5, 5, -15, 15); if (i % 2) m.bar([0, 0], polar(35, a), 6, 6, -14, -10).bar([0, 0], polar(35, a), 6, 6, 10, 14); }
m.save();

// 모든 면의 바탕: 풀, 조약돌, 귀퉁이의 토끼풀
moss(make('Grass'), rng).save();
collar(make('Pebbles')).save();
m = make('Clover');	// 이끼 위의 큼직한 토끼풀
for (const [x, y, s] of [[24.4, 24.6, 1], [-25, -24.6, 0.85]]) for (let i = 0; i < 3; i++) { const [p, q] = polar(2 * s, i * 120 + x); blob(m, [x + p, y + q, 1.6], [1.8 * s, 1.8 * s, 0.4], 16); }
m.save();

// 1 제비. 머리가 +x이고 몸통이 날개의 경첩이다.
m = make('SwallowBody').tube([[-3.4, 0, 0, 0.2], [-1.6, 0, 0, 0.75], [0.6, 0, 0.1, 1], [2.4, 0, 0.2, 0.85], [3.4, 0, 0.2, 0.4], [4.2, 0, 0.1, 0.08]], 14, [0, 0, 1], true);
for (const s of [1, -1]) leaf(m, [-2.6, 0, 0], 180 - s * 17, 4.6, 0.9, () => 0, { tip: 0.4, cup: 0 });
m.save();
leaf(make('SwallowWing'), [0.9, 0.4, 0.1], 108, 7.4, 2.8, () => 0, { tip: 0.35, cup: 0, n: 10 }).save();
m = make('SwallowBelly'); blob(m, [0.6, 0, 0.55], [2.2, 0.72, 0.6]); blob(m, [2.8, 0, 0.65], [0.5, 0.5, 0.35]); m.save();
// 2 개구리. 바깥을 보고 앉는다.
m = make('FrogBody'); blob(m, [3, 0, 0.7], [3, 2.3, 1.05], 24); blob(m, [5.6, 0, 0.9], [1.9, 2, 0.9], 20);
for (const s of [1, -1]) { blob(m, [1.1, s * 2.3, 0.5], [2, 0.95, 0.7]); m.tube([[1, s * 3, 0.4, 0.42], [2.6, s * 3.7, 0.4, 0.36], [3.4, s * 3.4, 0.3, 0.42]], 8, [0, 0, 1]); m.tube([[4.6, s * 1.9, 0.4, 0.4], [6, s * 3, 0.3, 0.32], [6.8, s * 3.1, 0.3, 0.42]], 8, [0, 0, 1]); }
m.save();
m = make('FrogEyes'); for (const s of [1, -1]) blob(m, [6.2, s * 1.25, 1.55], [0.62, 0.62, 0.5]); m.save();
// 3 오리. 머리가 +x이다.
m = make('DuckBody'); blob(m, [0, 0, 0.7], [3.6, 2.2, 1.15], 24); blob(m, [3.5, 0, 1.1], [1.45, 1.35, 0.85], 20); leaf(m, [-2.8, 0, 0.9], 180, 2.4, 1.9, t => 0.5 * t, { cup: 0 }); m.save();
m = make('DuckBill'); blob(m, [5.1, 0, 1], [0.95, 0.6, 0.28]); m.save();
m = make('DuckWing'); for (const s of [1, -1]) blob(m, [-0.5, s * 1.35, 1.25], [2.1, 0.75, 0.6]); m.save();
make('Ripple').lathe([[0.965, 0], [1, 0], [1, 0.7], [0.985, 0.9], [0.965, 0.7], [0.965, 0]], 72, 30).save();
// 4 밀. 줄기와 이삭
m = make('WheatStalk').tube(curve([[0, 0, 0.7, 0.32], [5, 0.3, 1, 0.28], [9, 0, 1.1, 0.24]], 5), 8, [0, 0, 1], true); leaf(m, [1, 0, 0.7], 24, 7, 1, t => 0.5 * Math.sin(t * 2.4)); leaf(m, [2, 0, 0.7], -22, 6, 0.9, t => 0.5 * Math.sin(t * 2.4)); m.save();
m = make('WheatEar'); for (let k = 0; k < 6; k++) { for (const s of [1, -1]) leaf(m, [8.4 + k * 1.05, s * 0.2, 1.1], s * 24, 2.2, 1, t => 0.5 * Math.sin(t * 2.6), { n: 5, tip: 0.1 }); m.tube([[9 + k, 0, 1.2, 0.1], [12.3 + k * 0.7, (k % 2 ? 1 : -1) * 1.3, 1.3, 0.04]], 5, [0, 0, 1]); } blob(m, [11.6, 0, 1.2], [3.4, 0.55, 0.5]); m.save();
// 5 바람개비. 가운데가 원점이다.
for (const [name, off] of [['PinA', 0], ['PinB', 45]]) { m = make(name); for (let i = 0; i < 4; i++) { const a = i * 90 + off, p = polar(1, a), q = polar(1, a + 42); m.prism([[0, 0], [p[0] * 7, p[1] * 7], [q[0] * 5.2, q[1] * 5.2]], off ? 0.7 : 0.9, off ? 1 : 1.25); } m.save(); }
m = make('PinHub'); blob(m, [0, 0, 1.3], [1.1, 1.1, 0.6]); m.save();
// 6 구멍을 감싸는 물레바퀴. 살과 물받이가 하나씩 돈다.
m = make('Paddle').bar([-0.6, 0], [15.6, 0], 1.5, 1.5, 0.3, 1.2); box(m, 11.6, 16.2, -2.4, 2.4, 0.3, 1.9); m.save();
make('WheelRims').ring(10.8, 12.6, 0, 1.6, 72).ring(19.4, 20.8, 0.2, 1.6, 72).ring(24.6, 26, 0.2, 1.6, 72).save();

// 외장. +x가 앞, z가 위이고 큐브 중심이 원점이다. y는 가져올 때 뒤집혀 앞에서 볼 때 오른쪽이 +y이다.
const { stone, cushion, clump, box: block, pipe, put } = require('./diorama.js');
const S = 5, SIDES = [0, 90, 180, 270], GROUND = -34, WHEEL_Y = 54;
const turned = (m, deg, fn) => { const from = m.v.length, c = Math.round(Math.cos(deg * Math.PI / 180)), s = Math.round(Math.sin(deg * Math.PI / 180)); fn(m); return m.map(from, ([x, y, z]) => [x * c - y * s, x * s + y * c, z]); };
block(make('CaseGround'), [6, 13, -41], [60, 64, 5], 3.4, 4).scaled(S).save();
m = block(make('CaseTurf'), [6, 13, -36], [58.6, 62.6, 2], 1.9, 4);
for (const [x, y, r] of [[52, -38, 9], [56, -20, 6], [44, 26, 7], [-44, -44, 9], [-46, 66, 9], [10, -44, 8], [-20, -45, 6], [-48, 6, 7], [8, 70, 6]]) cushion(m, [x, y, -35], r, 3.4, rng, 6);
m.scaled(S).save();
// 문 앞의 디딤돌, 기둥을 받치는 돌, 웅덩이를 두른 돌
m = make('CaseStones');
for (const [x, y, r] of [[43, 0, 6], [48, -13, 5], [54, 6, 6], [60, -8, 4.6]]) blob(m, [x, y, -34], [r, r * 1.25, 1.6], 24);
for (const [px, py] of [[1, 1], [1, -1], [-1, 1], [-1, -1]]) for (let row = 0; row < 3; row++) for (let i = 0; i < 4; i++) { const [x, y] = polar(5.2, i * 90 + row * 45); stone(m, [px * 36 + x, py * 36 + y, -31 + row * 6.2], [between(3.9, 4.6), between(3.7, 4.4), 3.3], i * 90 + row * 45 + between(-9, 9)); }
for (let i = 0; i < 13; i++) { const [x, y] = polar(17.4, i * 360 / 13); stone(m, [44 + x, WHEEL_Y + y, -32], [between(3.6, 4.4), 4.5, between(4.4, 5.2)], i * 360 / 13 + between(-6, 6)); }
for (const x of [-10, 10]) stone(m, [x, WHEEL_Y + 11, -30], [5, 4, 5], between(-8, 8));
m.scaled(S).save();
// 통나무 기둥과 들보
m = make('CaseFrame');
for (const x of [1, -1]) for (const y of [1, -1]) block(m, [x * 36, y * 36, 4], [3.3, 3.3, 37], 1);
for (const d of SIDES) turned(m, d, m => { block(m, [36.6, 0, 39], [3, 41, 3], 1); for (const s of [1, -1]) pipe(m, [[36.4, s * 33.5, 20], [36.4, s * 29, 30], [36.4, s * 19, 37]], 2, 14, 5); });
m.scaled(S).save();
// 네 쪽의 박공. 회벽 위에 나무를 댄다.
m = make('CaseGable'); for (const d of SIDES) turned(m, d, m => { const a = m.v.length; m.prism([[-37, 40], [37, 40], [0, 76]], 34, 37).map(a, ([y, z, x]) => [x, y, z]); }); m.scaled(S).save();
m = make('CaseBeams');
for (const d of SIDES) turned(m, d, m => { block(m, [38, 0, 57], [1.8, 2.4, 19], 0.8); for (const s of [1, -1]) { pipe(m, [[38, s * 3, 43], [38, s * 9, 52], [38, s * 19, 58]], 1.9, 14, 5); const a = m.v.length; block(m, [0, 0, 0], [2.4, 27, 2.6], 0.9).map(a, ([x, y, z]) => { const k = 0.7071; return [39.4 + x, s * (20 + y * k * 1.06 + z * k * 0.9), 58.4 - y * k * 0.98 + z * k]; }); } });
m.scaled(S).save();
// 두툼한 짚단을 비늘처럼 얹은 지붕. 용마루 둘이 가운데에서 엇갈린다.
const RIDGE = 82, SLOPE = 0.93, EAVE = 48, OUT = 50, LEN = Math.hypot(1, SLOPE);
const thatch = [make('CaseThatch'), make('CaseThatchDark')];
for (const d of SIDES) for (const side of [1, -1]) {
	turned(thatch[1], d, m => { const P = (u, v, drop) => [u, side * v, RIDGE - v * SLOPE - drop], up = [0, side * SLOPE / LEN, 1 / LEN], down = up.map(x => -x), out = [0, side, 0], q = [[0, 0], [OUT, 0], [OUT, EAVE], [EAVE, EAVE]]; m.quad(q.map(([u, v]) => P(u, v, 0)), Array(4).fill(up)); m.quad(q.map(([u, v]) => P(u, v, 5)), Array(4).fill(down)); m.quad([P(OUT, EAVE, 0), P(EAVE - 6, EAVE, 0), P(EAVE - 6, EAVE, 5), P(OUT, EAVE, 5)], Array(4).fill(out)); m.quad([P(OUT, 0, 0), P(OUT, EAVE, 0), P(OUT, EAVE, 5), P(OUT, 0, 5)], Array(4).fill([1, 0, 0])); });
	for (let row = 0; row < 5; row++) {
		const v = EAVE - 4 - row * 9.6;
		for (let u = OUT - 3.4 - (row % 2) * 4.6; u > v - 7; u -= 9.4) {
			const w = between(4.9, 5.5), long = between(7.4, 8.4), lift = between(1.2, 2.2), m = thatch[rng.random() < 0.6 ? 0 : 1], tilt = Math.atan(SLOPE) - 0.13, c = Math.cos(tilt), s = Math.sin(tilt), x = u + between(-0.6, 0.6);
			turned(m, d, m => { const from = m.v.length; block(m, [0, 0, 0], [w, long, 2.1], 1.9, 3).map(from, ([a, b, h]) => [x + a, side * (v + b * c + h * s), RIDGE - v * SLOPE + lift - b * s + h * c]); });
		}
	}
}
for (const m of thatch) m.scaled(S).save();
m = make('CaseRidge').tube([[-55, 0, RIDGE + 2.4, 3.6], [55, 0, RIDGE + 2.4, 3.6]], 24, [0, 1, 0]); m.tube([[0, -55, RIDGE + 2.4, 3.7], [0, 55, RIDGE + 2.4, 3.7]], 24, [1, 0, 0]); m.scaled(S).save();
m = make('CaseRope'); for (const d of SIDES) turned(m, d, m => { for (const u of [24, 46]) { const a = m.v.length; for (const o of [-1.1, 1.1]) m.lathe([[3.6, o - 1], [4.6, o - 0.6], [4.6, o + 0.6], [3.6, o + 1]], 28, 60); m.map(a, ([x, y, z]) => [z + u, x, y + RIDGE + 2.4]); } }); m.scaled(S).save();
// 용마루 앞에 달린 황동 바람개비. 축은 x이고 가운데가 원점이다.
m = make('CasePinwheel');
for (let i = 0; i < 5; i++) { const { surface } = require('./diorama.js'), f = lift => (u, v) => { const r = 2 + 19 * u, a = (i * 72 + v * (58 - 26 * u) - 8) * Math.PI / 180, k = r * (1 - 0.2 * u * v); return [1 + lift + 7 * v * v * (0.3 + 0.7 * u), k * Math.cos(a), k * Math.sin(a)]; }; surface(m, f(0.35), 10, 10, [1, 0, 0]); surface(m, f(-0.35), 10, 10, [-1, 0, 0]); }
blob(m, [2.4, 0, 0], [3, 3.6, 3.6], 24); m.scaled(S).save();
// 커다란 물레바퀴. 축은 y이고 가운데가 원점이다.
m = make('CaseWheel');
for (const s of [1, -1]) { m.ring(21, 27, s * 5.2 - 1.3, s * 5.2 + 1.3, 72); for (let i = 0; i < 8; i++) m.bar(polar(3, i * 45), polar(22, i * 45), 3.2, 2.8, s * 5.2 - 1, s * 5.2 + 1); }
for (let i = 0; i < 14; i++) { const a = i * 360 / 14; m.bar(polar(20, a), polar(28.4, a - 5), 1.6, 1.6, -5, 5); }
m.map(0, ([x, y, z]) => [x, z, y]).scaled(S).save();
m = make('CaseAxle').disc(5.4, -7.4, 7.4, 32).disc(2.4, -16, 13, 24); for (const s of [1, -1]) for (let i = 0; i < 8; i++) { const [x, y] = polar(24, i * 45 + 22); blob(m, [x, y, s * 6.5], [1.1, 1.1, 0.8], 12); } m.map(0, ([x, y, z]) => [x, z, y]).scaled(S).save();
// 물길: 지붕 옆의 나무 홈통과 다리, 바퀴의 축을 받치는 다리
m = make('CaseChute'); block(m, [-24, WHEEL_Y, 24.6], [30, 7, 1.1], 0.6); for (const s of [1, -1]) block(m, [-24, WHEEL_Y + s * 7, 28], [31, 1.3, 4], 0.7);
for (const s of [1, -1]) { block(m, [-44, WHEEL_Y + s * 6, -5], [2, 2, 30], 0.7); pipe(m, [[s * 9, WHEEL_Y + 11, -30], [s * 3, WHEEL_Y + 11, -7]], 2.2, 14, 2); } block(m, [-44, WHEEL_Y, 8], [1.6, 8, 1.6], 0.6); block(m, [0, WHEEL_Y + 11, -7], [4.4, 2.6, 4.4], 1.2);
pipe(m, [[-14, 38, 14], [-14, 45, 20], [-14, 52, 24]], 2, 14, 4); m.scaled(S).save();
m = make('CaseStream'); box(m, -54, 5, WHEEL_Y - 5.6, WHEEL_Y + 5.6, 26, 29.6); m.scaled(S); m.v.uv = ([x, y]) => [(x / S + 54) / 60, (y / S - WHEEL_Y + 5.6) / 11.2]; m.save();	// 물결은 U를 따라 흐른다.
// 홈통에서 바퀴를 타고 웅덩이로 쏟아지는 물. 홈통의 끝이 원점이다.
m = make('CaseFall'); { const L = curve([[-2, 0], [6, -0.6], [15, -4], [23, -11], [28.4, -22], [30.6, -36], [31.4, -62]], 7); for (let i = 0; i + 1 < L.length; i++) { const [x0, z0] = L[i], [x1, z1] = L[i + 1], nn = (a, b) => { const l = Math.hypot(b[0] - a[0], b[1] - a[1]); return [-(b[1] - a[1]) / l * 1.6, (b[0] - a[0]) / l * 1.6]; }, n0 = nn(L[Math.max(i - 1, 0)], L[i + 1]), n1 = nn(L[i], L[Math.min(i + 2, L.length - 1)]), a = m.v.length; m.prism([[x0, z0], [x1, z1], [x1 + n1[0], z1 + n1[1]], [x0 + n0[0], z0 + n0[1]]], -5.6, 5.6).map(a, ([x, z, y]) => [x, -y, z]); } } m.scaled(S); m.v.uv = ([x, y, z]) => [(x - z) / S / 94, y / S / 11.4 + 0.5]; m.save();
m = make('CasePool').disc(16.5, -35, -31.4, 48, [44, WHEEL_Y]); m.scaled(S).save();
m = make('CaseFoam'); for (let i = 0; i < 16; i++) { const [x, y] = polar(between(2, 6.5), i * 137.5); blob(m, [x * 0.8, y, between(0, 1)], [between(1.8, 3), between(1.8, 3), between(1.2, 2.2)], 16); } m.scaled(S).save();
// 둘레의 둥근 덤불과 밀 이삭
m = make('CaseBushes'); for (const [x, y, r] of [[-38, -48, 12], [-20, -49, 8.5], [-52, 60, 11], [-34, 71, 8], [24, 71, 7], [-50, -30, 8]]) clump(m, [x, y, GROUND + r * 0.55], [r, r, r * 0.95]); m.scaled(S).save();
m = make('CaseWheat');
for (const [x, y, h, lx] of [[52, -42, 26, 2], [47, -46, 30, -2], [56, -47, 22, 4], [43, -42, 21, -4], [50, -50, 19, 1]]) { m.tube(curve([[x, y, GROUND, 0.75], [x, y + lx * 0.3, GROUND + h * 0.5, 0.7], [x, y + lx, GROUND + h, 0.6]], 4), 10, [1, 0, 0], true); for (let k = 0; k < 4; k++) for (const s of [1, -1]) put(m, m => blob(m, [0, 0, 1.7], [1.15, 1.15, 2.2], 14), [x, y + lx + s * 1.1, GROUND + h - 3 + k * 2.7], [0, s * 0.75, 1]); blob(m, [x, y + lx, GROUND + h + 9], [1.1, 1.1, 2.6], 14); }
m.scaled(S).save();

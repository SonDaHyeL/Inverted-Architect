// 물레방아 큐브의 모델을 만든다: node Tools/make_watermill_meshes.js <출력 폴더>
// 단위와 방향은 make_garden_meshes.js와 같다. 외장(SM_Watermill_Case*)은 실제의 다섯 배로 저장한다.
const { Mesh, polar } = require('./mesh.js');
Mesh.out = process.argv[2];
require('fs').mkdirSync(Mesh.out, { recursive: true });
const { makeRandom, curve, leaf, lay, lobes, blob, meadow, pebbles, box } = require('./nature.js');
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
meadow(make('Grass'), rng).save();
pebbles(make('Pebbles'), rng).save();
m = make('Clover');
for (const sx of [1, -1]) for (const sy of [1, -1]) for (const [x, y] of [[25.5, 25.5], [21, 27], [27, 20.5]]) for (let i = 0; i < 3; i++) leaf(m, [sx * x, sy * y, 1], i * 120 + x * 31, 2.6, 2.7, t => 0.6 * Math.sin(t * 2.4), { n: 5, tip: -0.15 });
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

// 외장. +x가 앞, z가 위이다. 가져올 때 Y가 뒤집힌다.
const S = 5;
// 벽 한 면의 나무 뼈대. 정원이 보이도록 가운데를 비운다.
m = make('CaseFrame');
for (const s of [1, -1]) { box(m, s > 0 ? 29 : -33.5, s > 0 ? 33.5 : -29, -33, 33, 0.4, 4.4); box(m, -33, 33, s > 0 ? 29.4 : -33, s > 0 ? 33 : -29.4, 0.6, 4); for (const t of [1, -1]) m.bar([s * 30, t * 16], [s * 16, t * 30], 2.6, 2.6, 1.4, 3.6); }
m.scaled(S).save();
// 짚을 얹은 지붕. 용마루는 x를 따라간다. 짚단이 아래에서 위로 겹친다.
m = make('CaseThatch');
const EAVE = 45, RIDGE = 78, WIDE = 45, at = (t, lift) => [WIDE * (1 - t) - lift * 0.05, 38 + (RIDGE - 38) * t + lift];
for (const s of [1, -1]) {
	const from = m.v.length;
	{ const [y0, z0] = at(0, 0), a = m.v.length; m.prism([[0, RIDGE], [y0, z0], [y0 - 5, z0], [0, RIDGE - 5]].reverse(), -EAVE + 1, EAVE - 1).map(a, ([p, q, r]) => [r, p, q]); }
	for (let row = 0; row < 7; row++) for (let i = 0; i < 40; i++) {
		const x = -EAVE + (i + between(0.1, 0.9)) * 2 * EAVE / 40, t0 = row / 7 - 0.035 + between(-0.02, 0.02), t1 = Math.min(t0 + 0.25, 1.01), [y0, z0] = at(t0, 1.7 + between(-0.3, 0.6)), [y1, z1] = at(t1, 0.7);
		m.tube([[x, y0, z0, 1.35], [x + between(-0.6, 0.6), (y0 + y1) / 2, (z0 + z1) / 2 + 0.5, 1.45], [x, y1, z1, 0.8]], 6, [1, 0, 0]);
	}
	if (s < 0) m.map(from, ([x, y, z]) => [-x, -y, z]);
}
m.tube([[-EAVE - 1, 0, RIDGE + 1, 3], [0, 0, RIDGE + 1.6, 3.2], [EAVE + 1, 0, RIDGE + 1, 3]], 14, [0, 1, 0]);
m.scaled(S).save();
m = make('CaseRope'); for (let i = -4; i <= 4; i++) { const a = m.v.length; m.ring(3.1, 3.9, -0.7, 0.7, 24).map(a, ([x, y, z]) => [z + i * 10, x, y + RIDGE + 1.4]); } m.scaled(S).save();
// 박공 벽과 들보, 불 켜진 둥근 창
m = make('CaseGable'); for (const s of [1, -1]) { const a = m.v.length; m.prism([[-33, 39], [33, 39], [0, 72]], 34, 36).map(a, ([y, z, x]) => [s * x, s * y, z]); } m.scaled(S).save();
m = make('CaseBeams');
for (const s of [1, -1]) { const a = m.v.length; m.bar([-36, 41], [36, 41], 3.4, 3.4, 35, 38).bar([0, 39], [0, 72], 3, 3, 35, 37.4).bar([-34, 40], [0, 74], 3.4, 3.4, 35, 38).bar([34, 40], [0, 74], 3.4, 3.4, 35, 38).ring(6, 8, 36, 39, 40, [0, 53]).map(a, ([y, z, x]) => [s * x, s * y, z]); }
for (const x of [1, -1]) for (const y of [1, -1]) box(m, x * 34.5 - 3.2, x * 34.5 + 3.2, y * 34.5 - 3.2, y * 34.5 + 3.2, -33, 40);
m.scaled(S).save();
m = make('CaseWindow'); for (const s of [1, -1]) { const a = m.v.length; m.disc(6.2, 36, 38, 40, [0, 53]).map(a, ([y, z, x]) => [s * x, s * y, z]); } m.scaled(S).save();
// 커다란 물레바퀴. 축은 y이고 가운데가 원점이다.
m = make('CaseWheel');
for (const s of [1, -1]) { m.ring(24.5, 28.5, s * 4.5 - 0.9, s * 4.5 + 0.9, 72); for (let i = 0; i < 8; i++) m.bar(polar(3, i * 45), polar(26, i * 45), 2.2, 2, s * 4.5 - 0.7, s * 4.5 + 0.7); }
for (let i = 0; i < 16; i++) { const a = i * 22.5; m.bar(polar(23, a), polar(30.5, a - 5), 0.9, 0.9, -4.4, 4.4); }
m.map(0, ([x, y, z]) => [x, z, y]).scaled(S).save();
m = make('CaseAxle').disc(3.6, -7, 7, 32).disc(1.8, -13, 9, 24); m.map(0, ([x, y, z]) => [x, z, y]).scaled(S).save();
// 물길: 지붕 옆의 나무 홈통, 받침 다리, 바퀴 아래의 돌 수로
m = make('CaseChute'); box(m, -62, 2, 41, 53, 25, 26.4); box(m, -62, 2, 40, 41.4, 25, 30.5); box(m, -62, 2, 52.6, 54, 25, 30.5);
for (const x of [-58, -36]) for (const y of [40.6, 53.4]) box(m, x - 1.5, x + 1.5, y - 1.5, y + 1.5, -50, 25.4); for (const x of [-58, -36]) box(m, x - 1.2, x + 1.2, 39, 55, 20.6, 24);
m.scaled(S).save();
m = make('CaseTrough'); box(m, -64, 48, 36, 40, -50, -39); box(m, -64, 48, 54, 58.5, -50, -39); box(m, -64, 48, 38, 57, -50, -45.5); box(m, -64, -60.5, 38, 57, -50, -39); m.scaled(S).save();
m = make('CaseStream'); box(m, -60.5, 47.6, 40, 54, -46, -42); box(m, -61.8, 2.4, 41.4, 52.6, 26, 28.8); m.scaled(S); m.v.uv = ([x, y]) => [(x / S + 62) / 110, (y / S - 40) / 14]; m.save();	// 물결은 U를 따라 흐른다.
// 홈통에서 바퀴로 쏟아지는 물. 홈통의 끝이 원점이고 아래로 떨어진다.
m = make('CaseFall'); { const L = curve([[0, 0], [5, -1], [9, -5], [11.4, -12], [12.4, -22]], 5); for (let i = 0; i + 1 < L.length; i++) { const [x0, z0] = L[i], [x1, z1] = L[i + 1], l = Math.hypot(x1 - x0, z1 - z0), n = [-(z1 - z0) / l * 1.1, (x1 - x0) / l * 1.1], a = m.v.length; m.prism([[x0, z0], [x1, z1], [x1 + n[0], z1 + n[1]], [x0 + n[0], z0 + n[1]]], -5.4, 5.4).map(a, ([x, z, y]) => [x, -y, z]); } } m.scaled(S); m.v.uv = ([x, y, z]) => [(x - z) / S / 35, y / S / 11 + 0.5]; m.save();
m = make('CaseFoam'); for (let i = 0; i < 26; i++) blob(m, [between(-9, 9), between(-5.5, 5.5), between(0, 1.4)], [between(1, 2.4), between(1, 2.2), between(0.6, 1.5)], 10); m.scaled(S).save();
// 받침 둘레의 덤불
m = make('CaseBushes');
for (const [x, y, r] of [[42, -40, 8], [45, -27, 6], [30, -44, 6.5], [-41, -41, 8], [44, 31, 5.5], [-20, -45, 5]]) { blob(m, [x, y, -45 + r * 0.6], [r * 0.8, r * 0.8, r * 0.75]); for (let i = 0; i < 70; i++) { const u = between(-0.2, 1), a = rng.random() * 360, k = Math.sqrt(Math.max(0, 1 - u * u)) * r * 0.75, [p, q] = polar(k, a); leaf(m, [x + p, y + q, -45 + r * 0.6 + u * r * 0.7], a, between(2.2, 3.6), 1.7, t => (u + 0.3) * 2.4 * t, { n: 4, tip: 0.1 }); } }
m.scaled(S).save();
m = make('CaseBlooms'); for (const [x, y, r] of [[42, -40, 8], [45, -27, 6], [30, -44, 6.5], [-41, -41, 8], [44, 31, 5.5]]) for (let i = 0; i < 7; i++) { const u = between(0.1, 0.95), a = rng.random() * 360, k = Math.sqrt(1 - u * u) * r * 1.05, [p, q] = polar(k, a); blob(m, [x + p, y + q, -45 + r * 0.6 + u * r], [1.1, 1.1, 0.9], 10); } m.scaled(S).save();

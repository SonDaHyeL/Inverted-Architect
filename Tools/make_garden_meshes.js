// 정원 큐브의 모델을 만든다: node Tools/make_garden_meshes.js <출력 폴더>
// 단위와 방향은 make_clock_meshes.js와 같다. 외장(SM_Garden_Case*)은 실제의 다섯 배로 저장한다.
const { Mesh, polar, unit } = require('./mesh.js');
Mesh.out = process.argv[2];
require('fs').mkdirSync(Mesh.out, { recursive: true });
const { makeRandom, curve, leaf, lay, lobes, blob, moss, collar } = require('./nature.js');
const rng = makeRandom(9), { between } = rng;

// 부품. 파란 부품은 끝이 뾰족하고 노란 부품은 둥글다.
let m = new Mesh('SM_Garden_PartSeed').lathe(curve([[0, -46], [22, -43], [40, -28], [46, -6], [40, 14], [24, 28], [0, 32]], 5).map(([r, z]) => [Math.max(r, 0), z]), 48, 60);
m.lathe([[44, -10], [48, -10], [48, -3], [44, -3], [44, -10]], 48, 30);
m.tube(curve([[0, 0, 28, 5], [0, 0, 38, 4]], 3), 14);
for (const s of [0, 180]) { const from = m.v.length; m.ball([0, 0, 0], 1).map(from, ([x, y, z]) => [x * 13 + (s ? -13 : 13), y * 8, z * 5 + 42]); }
m.save();
m = new Mesh('SM_Garden_PartMushroom').lathe([[0, -48], [18, -48], [21, -40], [17, -20], [16, -4], [40, -8], [46, -4], [47, 4], [42, 20], [30, 34], [14, 42], [0, 44]], 56, 45);
for (const [r, d, z, w] of [[0, 0, 41, 9], [30, 20, 29, 8], [32, 140, 27, 9], [29, 255, 30, 7], [42, 80, 11, 7], [42, 200, 12, 7], [42, 320, 11, 8]]) m.ball([...polar(r, d), z], w, 16);
m.save();
new Mesh('SM_Garden_PartTulip').lathe([[0, -44], [8, -44], [9, -34], [lobes(3, 26, 0.08), -32], [lobes(3, 40, 0.12), -18], [lobes(3, 42, 0.14), 0], [lobes(3, 34, 0.2), 20], [lobes(3, 19, 0.3), 36], [0, 50]], 72, 45).save();
m = new Mesh('SM_Garden_PartFern');	// 겹겹의 잎이 위로 좁아진다.
for (const [z, r] of [[-46, 44], [-28, 38], [-10, 30], [6, 22], [20, 14]]) m.lathe([[0, z - 2], [lobes(9, r, 0.3), z], [lobes(9, r * 0.92, 0.3), z + 4], [r * 0.3, z + 20], [0, z + 22]], 108, 30);
m.lathe([[0, 30], [8, 30], [0, 50]], 24, 40).save();
m = new Mesh('SM_Garden_PartSunflower').lathe([[0, -18], [lobes(12, 48, 0.24), -14], [lobes(12, 49, 0.24), -4], [lobes(12, 40, 0.16), 6], [28, 8], [27, 14], [20, 20], [0, 23]], 192, 40);
for (let i = 0; i < 40; i++) { const r = 24 * Math.sqrt(i / 40), a = i * 137.5; m.ball([...polar(r, a), 23 - r * r * 0.016], 2.6, 8); }
m.save();
new Mesh('SM_Garden_PartChrysalis').lathe([[0, -50], [6, -48], [10, -38], [26, -32], [33, -22], [28, -17], [36, -9], [31, -3], [36, 5], [29, 11], [30, 18], [21, 24], [18, 34], [0, 50]], 40, 38).save();

// 끼운 면의 귀퉁이에 앉는 이끼와 그 위의 큰 데이지. 구멍의 가운데가 원점이다.
moss(new Mesh('SM_Garden_Grass'), rng).save();
const DAISIES = [[24.6, 24.2, 1], [-25.4, -24.6, 0.86]];
m = new Mesh('SM_Garden_Daisies');
for (const [x, y, s] of DAISIES) for (let i = 0; i < 9; i++) { const from = m.v.length, [c, d] = polar(1, i * 40); blob(m, [2.7 * s, 0, 1.6], [1.7 * s, 0.86 * s, 0.34], 12).map(from, ([p, q, z]) => [x + p * c - q * d, y + p * d + q * c, z]); }
m.save();
m = new Mesh('SM_Garden_DaisyHearts');
for (const [x, y, s] of DAISIES) blob(m, [x, y, 1.6], [1.25 * s, 1.25 * s, 0.6], 16);
m.save();
collar(new Mesh('SM_Garden_Pebbles')).save();

// 1 새싹 하나. 뿌리가 원점이고 +x로 자란다.
m = new Mesh('SM_Garden_Sprout').tube(curve([[0, 0, 0.7, 0.5], [3, 0.4, 1, 0.42], [6.4, 0, 1.2, 0.34]], 5), 10, [0, 0, 1], true);
leaf(m, [6, 0.1, 1.2], 38, 5.4, 3.6, t => 0.5 * Math.sin(t * 2.6), { tip: 0.1 }); leaf(m, [6, -0.1, 1.2], -38, 5.4, 3.6, t => 0.5 * Math.sin(t * 2.6), { tip: 0.1 });
m.save();
// 2 옆모습으로 돋는 버섯. 뿌리가 원점이고 키는 10이다.
m = new Mesh('SM_Garden_MushroomStem').lathe([[0, 0], [1.7, 0], [1.9, 1], [1.4, 3.4], [1.3, 6.4], [0, 6.6]], 28, 50); lay(m, 0, 0.45).save();
m = new Mesh('SM_Garden_MushroomCap').lathe([[0, 5.4], [3.6, 4.6], [4.5, 5], [4.6, 5.8], [3.9, 7.8], [2.4, 9.3], [0, 9.9]], 40, 45); lay(m, 0, 0.36, 1.1).save();
m = new Mesh('SM_Garden_MushroomDots');
for (const [x, y, r] of [[7.9, 0.4, 0.75], [6.3, -2.5, 0.6], [6.2, 2.6, 0.65], [8.7, -1.7, 0.4], [6.7, 0.2, 0.42]]) { const from = m.v.length; m.ball([0, 0, 0], 1, 14).map(from, ([p, q, z]) => [x + p * r, y + q * r, 1.1 + 0.36 * Math.sqrt(Math.max(0, 20 - y * y - Math.pow(Math.max(x - 5.6, 0) * 1.05, 2))) + z * 0.3]); }
m.save();
// 3 튤립. 줄기의 뿌리와 꽃의 밑이 저마다 원점이다.
m = new Mesh('SM_Garden_TulipStem').tube(curve([[0, 0, 0.8, 0.45], [4, 0.3, 1, 0.42], [8, 0, 1.1, 0.4]], 5), 10, [0, 0, 1], true);
leaf(m, [0.4, 0, 0.7], 30, 7.4, 1.9, t => 0.7 * Math.sin(t * 2.4), { tip: 0.2 }); leaf(m, [0.4, 0, 0.7], -26, 6.4, 1.8, t => 0.6 * Math.sin(t * 2.4), { tip: 0.2 });
m.save();
m = new Mesh('SM_Garden_TulipBloom').lathe([[0, 0], [1.6, 0.2], [2.7, 1.4], [lobes(5, 3.05, 0.06), 3], [lobes(5, 2.95, 0.14), 4.8], [lobes(5, 2.8, 0.4), 6.6], [lobes(5, 2.2, 0.5), 6.2], [1.6, 4], [0, 3.4]], 60, 50); lay(m, 0, 0.42, 0.95).save();
// 4 끝이 말린 고사리 잎. 뿌리가 원점이다.
m = new Mesh('SM_Garden_Frond');
{
	const spine = curve([[0, 0, 0.7, 0.5], [5, 1.6, 1, 0.45], [10, 1.6, 1.2, 0.4], [13.6, -0.6, 1.2, 0.36], [14.2, -3.6, 1.1, 0.32], [12, -5, 1.1, 0.3], [10.4, -3.6, 1.1, 0.28], [11.2, -2.4, 1.1, 0.24]], 7);
	m.tube(spine, 10, [0, 0, 1], true);
	for (let i = 4; i < 33; i += 2) { const p = spine[i], q = spine[i + 1], d = Math.atan2(q[1] - p[1], q[0] - p[0]) * 180 / Math.PI, k = Math.sin(Math.PI * Math.min((i + 3) / 38, 1)); for (const s of [1, -1]) if (i < 22 || s > 0) leaf(m, [p[0], p[1], p[2]], d + s * 62, 3.6 * k, 1.5 * k + 0.3, t => 0.35 * Math.sin(t * 2.4), { n: 4, tip: 0.1 }); }
}
m.save();
// 5 나비. 머리가 +x이고 날개는 +y로 뻗으며 몸통이 경첩이다.
m = new Mesh('SM_Garden_ButterflyBody').tube([[-2.4, 0, 0, 0.18], [-1, 0, 0, 0.42], [0.6, 0, 0, 0.5], [1.7, 0, 0, 0.46], [2.2, 0, 0, 0.3]], 12, [0, 0, 1], true);
for (const s of [1, -1]) m.tube([[2.1, s * 0.15, 0.1, 0.07], [3.3, s * 0.8, 0.4, 0.06], [4, s * 1.4, 0.4, 0.14]], 6, [0, 0, 1], true);
m.save();
const wing = (mesh, k, z) => {
	leaf(mesh, [0.7, 0.2, z], 62, 6.4 * k, 4.8 * k, () => 0, { tip: -0.1, cup: 0, n: 10 });
	return leaf(mesh, [-0.3, 0.2, z], 118, 4.8 * k, 4 * k, () => 0, { tip: -0.15, cup: 0, n: 10 });
};
wing(new Mesh('SM_Garden_ButterflyWing'), 1, 0).save();
wing(new Mesh('SM_Garden_ButterflyMark'), 0.72, 0.09).save();
// 6 구멍을 감싸는 커다란 해바라기
m = new Mesh('SM_Garden_SunPetal');
leaf(m, [0, 0, 0.5], 0, 14.4, 5.2, t => 1.1 * Math.sin(t * 2.6), { tip: 0.05, n: 12 }).save();
m = new Mesh('SM_Garden_SunDisc').ring(10.7, 14.6, 0, 1.2, 72);
for (const [r, n] of [[11.5, 36], [12.8, 40], [14, 44]]) for (let i = 0; i < n; i++) m.ball([...polar(r, i * 360 / n + r * 40), 1.2], 0.52, 8);
m.save();

// 온실이 열리면 자라나는 해바라기. 뿌리가 원점이고 -y가 앞이다.
m = new Mesh('SM_Garden_TallStem').tube(curve([[0, 0, 0, 1.3], [0.6, 0.4, 12, 1.15], [-0.4, 0.8, 24, 1], [0, 0, 34, 1]], 6), 16, [1, 0, 0], true);
for (const [z, deg, long] of [[9, 20, 13], [13, 165, 13], [19, -25, 11], [23, 205, 10]]) leaf(m, [0, 0, z], deg, long, 7, t => 5 * Math.sin(t * 2.5), { tip: 0.2, n: 10 });
m.save();
// 꽃송이. 목이 원점이고 -y를 본다.
const face = (mesh, from) => mesh.map(from, ([x, y, z]) => [x, -z, y]);
m = new Mesh('SM_Garden_TallHeart').lathe([[0, -1.8], [6, -1.4], [7.4, 0.6], [6.4, 2.6], [3.4, 2.2], [0, 1.8]], 48, 60);
for (let i = 0; i < 18; i++) m.ball([...polar(5.9, i * 20), 2.3], 0.85, 10);
face(m, 0).save();
m = new Mesh('SM_Garden_TallPetals');
for (const [z, long, off] of [[0.6, 9.6, 0], [-0.4, 11, 12.86]]) for (let i = 0; i < 14; i++) { const from = m.v.length, [c, s] = polar(1, i * 360 / 14 + off); blob(m, [0, 0, 0], [long / 2, 2.5, 0.75], 16).map(from, ([x, y, w]) => { const r = 6 + long / 2 + x, k = y * (1 - Math.max(x, 0) / long); return [r * c - k * s, r * s + k * c, z + w + 0.012 * r * r - 0.6]; }); }
face(m, 0).save();

// 외장. +x가 앞, z가 위이고 큐브 중심이 원점이다. y는 가져올 때 뒤집혀 앞에서 볼 때 오른쪽이 +y이다.
const { plate, cushion, petals: petalRing, rose, bigLeaf, box, pipe, put } = require('./diorama.js');
const SCALE = 5, POST = 38, SIDES = [0, 90, 180, 270];
const turned = (m, deg, fn) => { const from = m.v.length, c = Math.round(Math.cos(deg * Math.PI / 180)), s = Math.round(Math.sin(deg * Math.PI / 180)); fn(m); return m.map(from, ([x, y, z]) => [x * c - y * s, x * s + y * c, z]); };
plate(new Mesh('SM_Garden_CaseBase'), 51, -47, -37, { round: 2.6 }).scaled(SCALE).save();
// 온실의 뼈대: 기둥과 아래 도리, 면마다 하나씩 있는 둥근 아치, 위 도리
m = new Mesh('SM_Garden_CasePosts');
for (const x of [1, -1]) for (const y of [1, -1]) box(m, [x * POST, y * POST, 2], [2.5, 2.5, 39.5], 0.8);
for (const d of SIDES) turned(m, d, m => box(m, [POST, 0, -35.2], [2.3, 37, 2], 0.7));
m.scaled(SCALE).save();
m = new Mesh('SM_Garden_CaseArches');
for (const d of SIDES) turned(m, d, m => m.tube(Array.from({ length: 41 }, (_, i) => { const a = Math.PI * i / 40, c = Math.cos(a), s = Math.sin(a); return [POST, 35 * Math.sign(c) * Math.pow(Math.abs(c), 0.62), 10 + 28 * Math.pow(s, 0.62), 0.95]; }), 12, [1, 0, 0]));
m.scaled(SCALE).save();
m = new Mesh('SM_Garden_CaseEaves');
for (const d of SIDES) turned(m, d, m => box(m, [POST, 0, 40.4], [2.9, 40.8, 2.2], 0.8));
m.scaled(SCALE).save();
m = new Mesh('SM_Garden_CaseBrass');
for (const d of SIDES) turned(m, d, m => { const L = [[-35, -32.6], [35, -32.6], [35, 37.8], [-35, 37.8], [-35, -32.6]]; for (let i = 0; i < 4; i++) m.tube([[POST + 1.5, ...L[i], 0.55], [POST + 1.5, ...L[i + 1], 0.55]], 10, [1, 0, 0]); });
m.scaled(SCALE).save();
m = new Mesh('SM_Garden_CaseGlass'); for (const d of SIDES) turned(m, d, m => box(m, [POST - 0.6, 0, 2.6], [0.12, 35.6, 35.2], 0.05, 1)); m.scaled(SCALE).save();
// 꽃잎처럼 열리는 지붕 한 짝. 처마의 경첩이 원점이고 닫히면 곧게 선다. 바깥이 +x이다.
const WING = 36, RISE = 46, rim = Array.from({ length: 49 }, (_, i) => { const a = Math.PI * i / 48, c = Math.cos(a), s = Math.sin(a); return [WING * Math.sign(c) * Math.pow(Math.abs(c), 0.8), 1 + RISE * Math.pow(s, 0.86)]; });
m = new Mesh('SM_Garden_CaseRoofFrame').tube(rim.map(([y, z]) => [0, y, z, 1.5]), 14, [1, 0, 0]);
m.tube([[0, -WING, 1, 1.5], [0, WING, 1, 1.5]], 14, [1, 0, 0]).scaled(SCALE).save();
m = new Mesh('SM_Garden_CaseRoofBars');
for (const line of [[[0, 1], [0, RISE + 1]], [[0, 20], [-31, 29]], [[0, 20], [31, 29]], [[0, 20], [-20, 2]], [[0, 20], [20, 2]]]) m.tube(line.map(([y, z]) => [0.2, y, z, 0.7]), 10, [1, 0, 0]);
m.scaled(SCALE).save();
m = new Mesh('SM_Garden_CaseRoofPane');
for (let i = 0; i + 1 < rim.length; i++) for (const s of [1, -1]) m.tri([[0.1 * s, 0, 1], [0.1 * s, ...rim[i]], [0.1 * s, ...rim[i + 1]]], Array(3).fill([s, 0, 0]));
m.scaled(SCALE).save();
// 큐브 위의 꽃밭과 온실 바닥 네 귀의 이끼
m = new Mesh('SM_Garden_CaseMoss');
for (let i = 0; i < 9; i++) { const [x, y] = [(i % 3 - 1) * 19, (Math.floor(i / 3) - 1) * 19]; cushion(m, [x, y, 31], between(11, 13), between(4.5, 6.5), rng, 5); }
for (const [x, y] of [[1, 1], [1, -1], [-1, 1], [-1, -1]]) cushion(m, [x * 31, y * 31, -37], 8.5, 7, rng, 5);
m.scaled(SCALE).save();
// 귀퉁이에 핀 큰 데이지
const BLOOMS = [[34, 25, -30, 4.6, [1, 0.15, 0.25]], [34, -26, -31, 4, [1, -0.1, 0.3]], [25, 34, -31, 4.2, [0.1, 1, 0.3]], [-24, 34, -30, 4.4, [0, 1, 0.25]], [25, -34, -30, 4.2, [0.1, -1, 0.3]], [-25, -34, -31, 4.4, [0, -1, 0.3]]];
m = new Mesh('SM_Garden_CaseDaisies'); for (const [x, y, z, r, out] of BLOOMS) put(m, m => petalRing(m, 9, r * 0.62, [r * 0.42, r * 0.2, r * 0.12], { lift: 8 }), [x, y, z], out); m.scaled(SCALE).save();
m = new Mesh('SM_Garden_CaseHearts'); for (const [x, y, z, r, out] of BLOOMS) put(m, m => blob(m, [0, 0, r * 0.08], [r * 0.3, r * 0.3, r * 0.22], 18), [x, y, z], out); m.scaled(SCALE).save();
// 기둥을 타고 오르는 굵은 장미
m = new Mesh('SM_Garden_CaseVine');
const roses = new Mesh('SM_Garden_CaseRoses');
[[1, 1, 200], [1, -1, 20], [-1, 1, 110], [-1, -1, 290]].forEach(([sx, sy, start], k) => {
	const at = t => { const [x, y] = polar(4.4 - t, start + t * 470); return [sx * POST + x, sy * POST + y, -36 + t * (k < 2 ? 62 : 54)]; };
	m.tube(Array.from({ length: 41 }, (_, i) => [...at(i / 40), 1.05 - i / 40 * 0.45]), 12, [1, 0, 0], true);
	const face = Math.atan2(sy, sx) * 180 / Math.PI;
	[0.08, 0.22, 0.34, 0.5, 0.62, 0.78, 0.9, 1].forEach((t, i) => { const p = at(t); bigLeaf(m, p, face + (i % 2 ? 62 : -58) + between(-14, 14), between(7, 9), 5, 2.6); });
	[[0.3, 5.4], [0.68, 4.8]].forEach(([t, r], i) => { const p = at(t), [x, y] = polar(5, face + (i ? 34 : -28)); put(roses, m => rose(m, r), [sx * POST + x, sy * POST + y, p[2]], [...polar(1, face + (i ? 34 : -28)), 0.25]); });
});
m.scaled(SCALE).save(); roses.scaled(SCALE).save();

// 연못 큐브의 모델을 만든다: node Tools/make_pond_meshes.js <출력 폴더>
// 단위와 방향은 make_garden_meshes.js와 같다. 외장(SM_Pond_Case*)은 실제의 다섯 배로 저장한다.
const { Mesh, polar } = require('./mesh.js');
Mesh.out = process.argv[2];
require('fs').mkdirSync(Mesh.out, { recursive: true });
const { makeRandom, curve, leaf, lobes, blob, moss, collar } = require('./nature.js');
const rng = makeRandom(23), { random, between } = rng;
const make = name => new Mesh('SM_Pond_' + name);
let m;
// 한쪽이 갈라진 연잎. 가운데가 at이고 갈라진 곳이 deg를 본다.
function pad(m, at, r, deg, thick = 0.4, cup = 0.35) {
	const N = 40, P = i => { const a = deg + 14 + (332 * i) / N, [x, y] = polar(r * (1 + 0.02 * Math.cos(a * 0.2)), a); return [at[0] + x, at[1] + y]; }, up = [0, 0, 1], down = [0, 0, -1];
	for (let i = 0; i < N; i++) {
		const p = P(i), q = P(i + 1), z = at[2];
		m.tri([[at[0], at[1], z + thick - cup], [...p, z + thick], [...q, z + thick]], [up, up, up]);
		m.tri([[at[0], at[1], z], [...p, z], [...q, z]], [down, down, down]);
		const n = [(p[0] - at[0]) / r, (p[1] - at[1]) / r, 0]; m.quad([[...p, z], [...q, z], [...q, z + thick], [...p, z + thick]], [n, n, n, n]);
	}
	return m;
}

// 부품. 파란 부품은 끝이 뾰족하고 노란 부품은 둥글다.
m = make('PartLilyPad'); pad(m, [0, 0, -14], 47, 90, 9, 5); pad(m, [6, -6, 4], 31, 210, 8, 4); blob(m, [0, 0, 14], [14, 14, 16], 24);
for (let i = 0; i < 6; i++) { const [x, y] = polar(12, i * 60); blob(m, [x, y, 14], [7, 7, 13], 14); } m.save();
m = make('PartCattail').lathe([[0, -50], [5, -50], [5, -26], [17, -26], [20, -20], [20, 16], [17, 22], [5, 24], [4, 34], [0, 50]], 32, 50);
for (const [a, h] of [[20, 26], [140, 18], [260, 30]]) { const [x, y] = polar(24, a); m.tube(curve([[x * 0.3, y * 0.3, -48, 5], [x, y, -16, 6], [x * 1.25, y * 1.25, h, 1]], 5), 10, [1, 0, 0.1], true); } m.save();
m = make('PartSnail'); blob(m, [0, 0, -34], [20, 48, 12], 28); blob(m, [0, 38, -14], [13, 13, 20], 20);
for (const s of [1, -1]) m.tube([[s * 6, 42, 0, 3], [s * 10, 46, 14, 3], [s * 11, 47, 20, 5]], 10);
{ const L = Array.from({ length: 60 }, (_, i) => { const t = i / 59, a = t * 900, [y, z] = polar(27 * (1 - t) + 2, a); return [Math.sin(t * 9) * 2 * (1 - t) + t * 0, y - 6, z + 8, 14 * (1 - t) + 4]; }); m.tube(L, 18, [1, 0, 0], true); } m.save();
m = make('PartKoi').lathe(curve([[0, -34], [9, -28], [22, -8], [26, 12], [21, 30], [11, 42], [0, 46]], 5).map(([r, z]) => [Math.max(r, 0), z]), 40, 45);
for (const s of [1, -1]) { blob(m, [s * 12, 0, -42], [15, 5, 13], 18); blob(m, [s * 28, 4, 8], [14, 4, 9], 16); blob(m, [s * 15, 12, 32], [5, 5, 5], 12); } blob(m, [0, 24, 2], [4, 12, 18], 16); m.save();
m = make('PartDragonfly').lathe(curve([[0, -34], [13, -28], [14, -16], [17, -8], [14, 4], [7, 12], [6, 30], [0, 50]], 5).map(([r, z]) => [Math.max(r, 0), z]), 32, 45);
for (const s of [1, -1]) { blob(m, [s * 9, 6, -34], [9, 9, 9], 18); blob(m, [s * 29, 0, -10], [22, 3.5, 7], 20); blob(m, [s * 26, 0, 6], [20, 3.5, 7], 20); } m.save();
m = make('PartLotus').lathe([[0, -30], [10, -30], [lobes(8, 40, 0.3), -18], [lobes(8, 49, 0.3), 6], [lobes(8, 40, 0.3), 2], [24, -4], [lobes(8, 32, 0.3), 26], [lobes(8, 22, 0.3), 24], [14, 12], [14, 22], [0, 24]], 96, 40); m.save();

// 모든 면의 바탕: 이끼, 조약돌, 물 위의 개구리밥
moss(make('Moss'), rng).save();
collar(make('Pebbles')).save();
m = make('Duckweed');	// 귀퉁이에 뜬 작은 잎
for (const [x, y, s] of [[25, 24, 2.3], [21, 27, 1.4], [-25.4, -25, 2.1], [-27, -20.6, 1.3]]) pad(m, [x, y, 1.6], s, x * 9, 0.35, 0.15);
m.save();

// 1 연잎과 꽃봉오리. 뿌리가 원점이다.
m = make('Pad'); pad(m, [6.8, 0, 0.9], 5.6, 180, 0.45, 0.3); m.tube([[0, 0, 0.6, 0.35], [6.6, 0, 0.8, 0.35]], 8, [0, 0, 1]); m.save();
m = make('PadVeins'); for (let i = -3; i <= 3; i++) m.bar([6.8, 0], [6.8 + polar(4.9, i * 42)[0], polar(4.9, i * 42)[1]], 0.3, 0.12, 1.1, 1.42); m.save();
m = make('Bud'); for (const a of [0, 32, -32, 62, -62]) leaf(m, [9.4, 1.6, 1.4], a + 10, 3.6, 1.8, t => 0.7 * Math.sin(t * 2.2), { tip: 0.1, n: 6 }); blob(m, [9.6, 1.7, 1.5], [0.9, 0.9, 0.5]); m.save();
// 2 부들
m = make('ReedStem').tube(curve([[0, 0, 0.7, 0.3], [6, 0.3, 1, 0.26], [15, 0, 1.1, 0.14]], 5), 8, [0, 0, 1], true); leaf(m, [0.2, 0, 0.7], 17, 13, 1.1, t => 0.6 * Math.sin(t * 2.4)); leaf(m, [0.2, 0, 0.7], -15, 11, 1, t => 0.5 * Math.sin(t * 2.4)); m.save();
m = make('ReedHead'); m.tube([[8.6, 0.1, 1.1, 0.62], [9.4, 0.1, 1.1, 0.78], [12.4, 0, 1.1, 0.78], [13, 0, 1.1, 0.6]], 14, [0, 0, 1], true); m.save();
// 3 달팽이. 머리가 +x이다.
m = make('SnailBody').tube(curve([[-4.4, 0, 0.3, 0.2], [-1, 0, 0.5, 0.85], [2, 0, 0.5, 0.9], [4, 0, 0.8, 0.7]], 4), 12, [0, 0, 1], true);
for (const s of [1, -1]) m.tube([[4.1, s * 0.3, 1, 0.16], [5.4, s * 0.9, 1.4, 0.14], [5.6, s * 1, 1.5, 0.28]], 8, [0, 0, 1]); m.save();
m = make('SnailShell'); { const L = Array.from({ length: 50 }, (_, i) => { const t = i / 49, [x, y] = polar(2.2 * (1 - t) + 0.05, 200 + t * 1000); return [x - 0.6, y, 0.95 + 0.45 * t, 1.05 * (1 - t) + 0.28]; }); m.tube(L, 12, [0, 0, 1], true); m.map(0, ([x, y, z]) => [x, y, 0.2 + z * 0.85]); } m.save();
// 4 잉어. 머리가 +x이다.
m = make('KoiBody'); m.tube(curve([[-4.6, 0.6, 0.7, 0.25], [-2.6, 0.3, 0.7, 0.75], [0, -0.1, 0.75, 1.35], [2.4, 0, 0.75, 1.2], [4, 0.1, 0.7, 0.65]], 5), 16, [0, 0, 1], true).map(0, ([x, y, z]) => [x, y, 0.15 + z * 0.7]);
for (const s of [1, -1]) { leaf(m, [-4.2, 0.5, 0.6], 172 + s * 24, 3.6, 1.7, () => 0, { cup: 0 }); leaf(m, [1.8, s * 0.9, 0.5], s * 125, 2.8, 1.5, () => 0, { cup: 0 }); } m.save();
m = make('KoiMarks'); for (const [x, y, a, b] of [[2.6, 0.1, 0.95, 0.75], [0.2, -0.3, 1.1, 0.8], [-2.4, 0.3, 0.75, 0.42]]) blob(m, [x, y, x > 2 ? 1.35 : x > -1 ? 1.42 : 1.08], [a, b, 0.24]); m.save();
make('Ripple').lathe([[0.965, 0], [1, 0], [1, 0.7], [0.985, 0.9], [0.965, 0.7], [0.965, 0]], 72, 30).save();
// 5 잠자리. 몸통이 날개의 경첩이다.
m = make('FlyBody').tube([[-5.6, 0, 0, 0.18], [-1, 0, 0, 0.26], [0.2, 0, 0.1, 0.62], [1.6, 0, 0.1, 0.6], [2.1, 0, 0.1, 0.3]], 12, [0, 0, 1], true); for (const s of [1, -1]) blob(m, [2.5, s * 0.42, 0.2], [0.5, 0.48, 0.45], 12); m.save();
m = make('FlyWing'); leaf(m, [1.2, 0.3, 0.2], 80, 6.2, 1.5, () => 0, { tip: -0.1, cup: 0 }); leaf(m, [0.2, 0.3, 0.2], 106, 5.8, 1.7, () => 0, { tip: -0.1, cup: 0 }); m.save();
// 6 구멍을 감싸는 연꽃
leaf(make('PetalOut'), [0, 0, 0.4], 0, 15.4, 7.4, t => 1.2 * Math.sin(t * 2.3), { tip: 0.02, n: 12 }).save();
leaf(make('PetalIn'), [0, 0, 1], 0, 11.4, 5.8, t => 0.9 * Math.sin(t * 2.3), { tip: 0.02, n: 12 }).save();
m = make('Stamens').ring(10.7, 12.4, 0, 1.4, 72); for (let i = 0; i < 48; i++) { const [x, y] = polar(12, i * 7.5), [p, q] = polar(14.2 + (i % 2), i * 7.5 + 3); m.tube([[x, y, 1.4, 0.16], [p, q, 1.9, 0.14], [p, q, 1.9, 0.34]], 6, [0, 0, 1]); } m.save();

// 외장. +x가 앞, z가 위이고 큐브 중심이 원점이다. y는 가져올 때 뒤집혀 앞에서 볼 때 오른쪽이 +y이다.
const { stone, bamboo, box, put, square, pipe } = require('./diorama.js');
const S = 5, POST = 41, BEAM = 53, WATER = -25;
m = make('CaseBasin').lathe([[0, -42], [77, -42], [78.4, -40.6], [78.4, -37], [75, -35], [0, -35]], 96, 40); m.scaled(S).save();
m = make('CaseRocks'); for (let i = 0; i < 20; i++) stone(m, [...polar(71.4, i * 18), -29 + between(-0.6, 0.6)], [between(6.2, 7.6), 11.2, between(7.6, 8.8)], i * 18 + between(-3, 3), 0.42); m.scaled(S).save();
m = make('CaseWater').lathe([[69, WATER], [0, WATER]], 96, 30); m.scaled(S).save();
m = make('CasePads'); for (const [r, a, s] of [[60, 14, 6.6], [60.5, 30, 4.4], [60, 74, 6.4], [60, 158, 6.6], [60, 200, 6.6], [60.5, 216, 4.4], [60, 292, 6.6], [60.5, 340, 5]]) pad(m, [...polar(r, a), WATER + 0.2], s, a * 3.7, 1, 0.5); m.scaled(S).save();
// 굵은 부들 한 포기
m = make('CaseReeds'); const heads = make('CaseHeads');
for (const [a, r, h, lean] of [[112, 62, 58, 3], [118, 66, 48, 6], [106, 65, 44, -4], [124, 61, 38, 2]]) { const [x, y] = polar(r, a), z = WATER - 3; m.tube(curve([[x, y, z, 1.1], [x, y + lean * 0.4, z + h * 0.5, 1], [x, y + lean, z + h, 0.8]], 5), 12, [1, 0, 0], true); heads.tube([[x, y + lean * 0.76, z + h * 0.7, 2.3], [x, y + lean * 0.96, z + h * 0.96, 2.3]], 18, [1, 0, 0]); }
for (let i = 0; i < 8; i++) { const [x, y] = polar(63 + between(-3, 3), 104 + i * 3), [p, q] = polar(between(5, 11), i * 137.5), h = between(20, 32); m.tube(curve([[x, y, WATER - 2, 1.3], [x + p * 0.3, y + q * 0.3, WATER + h * 0.55, 1.2], [x + p, y + q, WATER + h, 0.15]], 5), 10, [1, 0, 0], true); }
m.scaled(S).save(); heads.scaled(S).save();
// 대나무 정자. 기둥 넷 위에 도리를 엇갈려 얹고, 가운데로 연꽃을 받친다.
m = make('CaseBamboo'); for (const x of [1, -1]) for (const y of [1, -1]) bamboo(m, [x * POST, y * POST, -36], [x * POST, y * POST, BEAM + 9], 3.7);
for (const s of [1, -1]) { bamboo(m, [-52, s * POST, BEAM], [52, s * POST, BEAM], 3); bamboo(m, [s * POST, -52, BEAM], [s * POST, 52, BEAM], 3); }
bamboo(m, [-POST, 0, BEAM + 1], [POST, 0, BEAM + 1], 2.4); bamboo(m, [0, -POST, BEAM + 1], [0, POST, BEAM + 1], 2.4); m.scaled(S).save();
m = make('CaseTies'); for (const x of [1, -1]) for (const y of [1, -1]) for (const z of [-4.2, 4.2]) for (const o of [-0.8, 0.8]) m.lathe([[3.7, BEAM + z + o - 0.8], [4.7, BEAM + z + o - 0.4], [4.7, BEAM + z + o + 0.4], [3.7, BEAM + z + o + 0.8]], 28, 60, [x * POST, y * POST]); m.scaled(S).save();
// 돌 등롱. 가운데의 등은 불빛이 비치도록 따로이다.
const [LX, LY] = polar(67, 252), half = (h, p = 8) => square(h, p);
m = make('CaseLantern');
for (const x of [1, -1]) for (const y of [1, -1]) pipe(m, [[LX + x * 6, LY + y * 6, -22], [LX + x * 5.4, LY + y * 5.4, -16], [LX + x * 3, LY + y * 3, -11]], 2.4, 14, 4);
m.lathe([[0, -12], [half(7), -12], [half(7.6), -10.6], [half(7), -9], [0, -9]], 64, 40, [LX, LY]);
for (const x of [1, -1]) for (const y of [1, -1]) box(m, [LX + x * 4.4, LY + y * 4.4, -4], [1.4, 1.4, 6], 0.5);
m.lathe([[0, 1], [half(11, 5), 1], [half(11.6, 5), 2.6], [half(8, 5), 5.4], [half(3.4, 4), 8.4], [2.6, 9.4], [3.2, 10.8], [2.4, 12.8], [0, 13.6]], 64, 50, [LX, LY]); m.scaled(S).save();
m = make('CaseLamp'); box(m, [LX, LY, -4], [3.7, 3.7, 5], 0.6); m.scaled(S).save();
// 꼭대기에 피는 큰 연꽃의 꽃잎 하나. 밑이 원점이고 위로 서며 +x가 바깥이다. 오목하고 도톰하다.
m = make('CasePetal'); { const { surface } = require('./diorama.js'), L = 36, W = 23, f = thick => (t, v) => { const w = v * 2 - 1, h = W / 2 * Math.pow(Math.max(Math.sin(Math.PI * Math.pow(t * 0.985 + 0.008, 0.8)), 0), 0.72) * w; return [-0.034 * h * h + 7 * Math.sin(t * 2.7) + thick * (1 - w * w) * Math.sin(Math.PI * Math.min(t + 0.05, 1)), h, t * L]; }; surface(m, f(0.9), 20, 14, [1, 0, -0.2]); surface(m, f(-0.5), 20, 14, [-1, 0, 0.2]); }
m.scaled(S).save();
m = make('CaseSeedpod').lathe([[0, 0], [5, 0], [9.6, 8], [10.2, 10.4], [9, 11.6], [0, 11.8]], 40, 50); for (let i = 0; i < 8; i++) { const [x, y] = i ? polar(5.8, i * 360 / 7) : [0, 0]; blob(m, [x, y, 11.7], [1.5, 1.5, 0.9], 14); } m.scaled(S).save();
m = make('CaseStamens'); for (let i = 0; i < 30; i++) { const a = i * 12, r = 13.4 + (i % 2) * 2.4, [x, y] = polar(8, a), [p, q] = polar(r, a), h = 9 + (i % 3) * 1.4; m.tube(curve([[x, y, 2, 0.6], [(x + p) / 2, (y + q) / 2, h * 0.7, 0.55], [p, q, h, 0.5]], 3), 8, [0, 0, 1]); blob(m, [p, q, h + 0.6], [1.1, 1.1, 1.5], 12); } m.scaled(S).save();
m = make('CaseLeaves'); for (let i = 0; i < 8; i++) { const a = i * 45 + 22.5, from = m.v.length, c = Math.cos(a * Math.PI / 180), s = Math.sin(a * Math.PI / 180); blob(m, [0, 0, 0], [15, 7.4, 1.3], 28).map(from, ([x, y, z]) => { const r = 22 + x, w = y * (1 - Math.max(0, x) / 26), h = BEAM + 3.6 + z - 0.006 * r * r + 1.6; return [r * c - w * s, r * s + w * c, h]; }); } m.scaled(S).save();
// 연못을 도는 통통한 잉어. 헤엄치는 쪽이 +x이다.
m = make('CaseKoi').tube(curve([[-14, 2, 0, 1], [-9, 1, 0, 2.6], [-1, -0.4, 0, 4.6], [7, 0, 0, 4.2], [12, 0.3, 0, 2.6]], 6), 26, [0, 0, 1], true);
for (const s of [1, -1]) { put(m, m => blob(m, [0, 0, 5], [1.1, 2.8, 5.6], 16), [-14, 2, 0], [-1, s * 0.55, 0.3], [0, 0, 1]); put(m, m => blob(m, [0, 0, 3.4], [0.8, 2.2, 4], 16), [4, s * 3.6, -1], [-0.6, s, 0.1], [0, 0, 1]); } blob(m, [-2, -0.2, 4.6], [5, 0.9, 2.6], 18); m.scaled(S).save();
m = make('CaseKoiMarks'); for (const [x, y, z, a, b, c] of [[8, 0.1, 1.6, 4, 3.6, 2.9], [-1.5, 0.9, 1.9, 4.4, 3.8, 3], [-10, 1.2, 0.8, 2.8, 2.1, 2]]) blob(m, [x, y, z], [a, b, c], 24); m.scaled(S).save();
m = make('CaseKoiEyes'); for (const s of [1, -1]) blob(m, [11, 0.2 + s * 2.7, 1.2], [0.9, 0.6, 0.9], 14); m.scaled(S).save();
// 물 위를 도는 잠자리. 머리가 +x이다.
m = make('CaseDragonfly').tube([[-15, 0, 0.6, 0.7], [-3, 0, 0, 0.95], [-1, 0, 0, 2], [3, 0, 0, 2.2], [4.6, 0, 0, 1.4]], 16, [0, 0, 1], true); for (const s of [1, -1]) blob(m, [6.4, s * 1.5, 0.4], [1.7, 1.6, 1.6], 16); m.scaled(S).save();
m = make('CaseDragonWing'); for (const x of [2.6, -0.6]) blob(m, [x, 8.4, 1.4], [1.9, 7.6, 0.24], 20); m.scaled(S).save();

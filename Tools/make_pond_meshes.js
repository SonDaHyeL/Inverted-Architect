// 연못 큐브의 모델을 만든다: node Tools/make_pond_meshes.js <출력 폴더>
// 단위와 방향은 make_garden_meshes.js와 같다. 외장(SM_Pond_Case*)은 실제의 다섯 배로 저장한다.
const { Mesh, polar } = require('./mesh.js');
Mesh.out = process.argv[2];
require('fs').mkdirSync(Mesh.out, { recursive: true });
const { makeRandom, curve, leaf, lobes, blob, meadow, pebbles } = require('./nature.js');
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
meadow(make('Moss'), rng, { count: 1300, long: [1.2, 2.4], wide: [0.7, 1.2], high: [0.4, 1.1] }).save();
pebbles(make('Pebbles'), rng, 20).save();
m = make('Duckweed');
for (let i = 0; i < 150;) { const x = between(-29, 29), y = between(-29, 29); if (Math.hypot(x, y) < 25 || Math.max(Math.abs(x), Math.abs(y)) > 29.2) continue; pad(m, [x, y, 1 + between(0, 0.4)], between(0.5, 1.15), random() * 360, 0.25, 0.1); i++; } m.save();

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

// 외장. +x가 앞, z가 위이다.
const S = 5;
// 돌을 두른 연못과 그 가운데의 받침
m = make('CaseBasin').lathe([[0, -50], [64, -50], [66, -48], [66, -43], [60, -43], [59, -47], [0, -47]], 96, 30); m.lathe([[24, -47], [26, -44], [25, -36], [29, -33], [0, -33]], 48, 40); m.scaled(S).save();
m = make('CaseRocks');
for (let i = 0; i < 40; i++) { const a = i * 9 + between(-2, 2), [x, y] = polar(62.5 + between(-1.5, 1.5), a), r = between(4, 6.4), from = m.v.length; m.lathe(Array.from({ length: 9 }, (_, k) => { const b = Math.PI * (k / 8 - 0.5); return [q => Math.cos(b) * (1 + 0.12 * Math.sin(q * 3 + i) + 0.07 * Math.sin(q * 5 + i * 2)), Math.sin(b)]; }), 18, 28).map(from, ([p, q, z]) => [x + p * r, y + q * r, -43.5 + z * r * 0.62]); } m.scaled(S).save();
m = make('CaseWater').lathe([[0, -44.4], [60, -44.4]].reverse().map(([r, z]) => [r, z]), 96, 30); m.scaled(S).save();
m = make('CasePads'); for (const [r, a, s] of [[46, 20, 7], [52, 34, 4.6], [42, 75, 6], [50, 118, 7.4], [44, 160, 5], [51, 205, 6.6], [43, 245, 7], [52, 262, 4.4], [47, 305, 6.6], [53, 333, 5]]) pad(m, [...polar(r, a), -44.1], s, random() * 360, 0.6, 0.3); m.scaled(S).save();
m = make('CaseReeds'); const heads = make('CaseHeads');
for (const c of [135, 225, 60]) for (let i = 0; i < 11; i++) { const [x, y] = polar(between(48, 57), c + between(-13, 13)), h = between(26, 52), lx = between(-4, 4), ly = between(-4, 4); m.tube(curve([[x, y, -47, 0.7], [x + lx * 0.4, y + ly * 0.4, -47 + h * 0.6, 0.6], [x + lx, y + ly, -47 + h, 0.3]], 4), 7, [1, 0, 0], true); if (i % 2) heads.tube([[x + lx * 0.72, y + ly * 0.72, -47 + h * 0.78, 1.2], [x + lx * 0.76, y + ly * 0.76, -47 + h * 0.8, 1.6], [x + lx * 0.94, y + ly * 0.94, -47 + h * 0.94, 1.6], [x + lx * 0.96, y + ly * 0.96, -47 + h * 0.96, 1.1]], 10, [1, 0, 0], true); else { const w = between(3, 7); for (const s of [1, -1]) m.tube(curve([[x, y, -47, 0.7], [x + s * w * 0.4, y + w * 0.3, -47 + h * 0.5, 0.8], [x + s * w * 1.4, y + w * 0.8, -47 + h * 0.8, 0.1]], 4), 6, [1, 0, 0], true); } }
m.scaled(S).save(); heads.scaled(S).save();
// 모서리를 받치는 대나무
m = make('CaseBamboo'); for (const x of [1, -1]) for (const y of [1, -1]) { m.lathe([[0, -34], [2.6, -34], ...Array.from({ length: 5 }, (_, i) => { const z = -34 + i * 14; return [[2.6, z + 1], [2.4, z + 12.2], [3.1, z + 13.2], [2.6, z + 14]]; }).flat().map(([r, z]) => [r, Math.min(z, 36)]), [0, 36]], 24, 25, [x * 33.6, y * 33.6]); }
for (const z of [-32.5, 32.5]) for (const s of [1, -1]) { m.tube([[-36, s * 33.6, z, 1.7], [36, s * 33.6, z, 1.7]], 14, [0, 0, 1]); m.tube([[s * 33.6, -36, z, 1.7], [s * 33.6, 36, z, 1.7]], 14, [0, 0, 1]); } m.scaled(S).save();
// 꼭대기에 피는 큰 연꽃의 꽃잎 하나. 밑이 원점이고 위로 서며 +x가 바깥이다.
m = make('CasePetal'); { const L = 34, W = 21, N = 16, K = 8, at = (t, w) => { const h = W / 2 * Math.pow(Math.max(Math.sin(Math.PI * Math.pow(t, 0.72)), 0), 0.62) * w; return [-0.02 * h * h * (1 - t * 0.3) + 5.5 * Math.sin(t * 2.6) + (t > 0.85 ? (t - 0.85) * 8 : 0), h, t * L]; };
	for (let i = 0; i < N; i++) for (let j = -K; j < K; j++) { const q = [at(i / N, j / K), at(i / N, (j + 1) / K), at((i + 1) / N, (j + 1) / K), at((i + 1) / N, j / K)], w = (j + 0.5) / K, n = [1, w * 0.45, -0.25]; m.quad(q, Array(4).fill(n)); m.quad(q.map(([x, y, z]) => [x - 0.35, y, z]), Array(4).fill(n.map(v => -v))); } }
m.scaled(S).save();
m = make('CaseSeedpod').lathe([[0, 0], [4, 0], [9, 9], [9.6, 11], [8.6, 12], [0, 12]], 40, 40); for (let i = 0; i < 13; i++) { const r = i ? (i < 5 ? 3.4 : 6.6) : 0, a = i < 5 ? i * 90 : i * 45; m.ball([...polar(r, a), 12], 1.1, 10); } m.scaled(S).save();
m = make('CaseStamens'); for (let i = 0; i < 60; i++) { const a = i * 6, r = between(12, 16), [x, y] = polar(6, a), [p, q] = polar(r, a), h = between(7, 12); m.tube([[x, y, 1, 0.3], [p, q, h, 0.24], [p, q, h, 0.65]], 6, [0, 0, 1]); } m.scaled(S).save();
m = make('CaseLeaves'); for (let i = 0; i < 7; i++) { const a = i * 360 / 7 + 12; pad(m, [...polar(27, a), 33.5 + (i % 2) * 0.9], 11.5, a + 180, 0.8, 0.6); } m.scaled(S).save();
// 연못을 도는 잉어. 헤엄치는 쪽이 +x이다.
m = make('CaseKoi'); m.tube(curve([[-8.6, 1, 0, 0.5], [-5, 0.5, 0, 1.4], [0, -0.2, 0, 2.6], [4.6, 0, 0, 2.3], [7.6, 0.2, 0, 1.1]], 5), 18, [0, 0, 1], true); for (const s of [1, -1]) { leaf(m, [-8, 0.9, 0.2], 172 + s * 24, 7, 3.4, () => 0, { cup: 0 }); leaf(m, [3.4, s * 1.8, 0.2], s * 125, 5.4, 3, () => 0, { cup: 0 }); } m.scaled(S).save();
m = make('CaseKoiMarks'); for (const [x, y, a, b, z] of [[5, 0.1, 1.8, 1.5, 1.6], [0.4, -0.5, 2.2, 1.7, 1.9], [-4.6, 0.5, 1.5, 0.9, 0.9]]) blob(m, [x, y, z], [a, b, 0.8]); m.scaled(S).save();

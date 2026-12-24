// 폭포섬 큐브의 모델을 만든다: node Tools/make_island_meshes.js <출력 폴더>
// 단위와 방향은 make_garden_meshes.js와 같다. 외장(SM_Island_Case*)은 실제의 다섯 배로 저장한다.
const { Mesh, polar } = require('./mesh.js');
Mesh.out = process.argv[2];
require('fs').mkdirSync(Mesh.out, { recursive: true });
const { makeRandom, curve, leaf, lay, lobes, blob, meadow } = require('./nature.js');
const rng = makeRandom(57), { random, between } = rng;
const make = name => new Mesh('SM_Island_' + name);
let m;
const smooth = (points, steps = 5) => curve(points, steps).map(([r, z]) => [Math.max(r, 0), z]);
// 야자 잎. 등줄기를 따라 작은 잎이 갈라진다.
function frond(m, spine, long, count) {
	m.tube(spine, 8, [0, 0, 1], true);
	for (let i = 1; i < count; i++) { const t = i / count, k = t * (spine.length - 1), a = spine[Math.floor(k)], b = spine[Math.min(Math.floor(k) + 1, spine.length - 1)], d = Math.atan2(b[1] - a[1], b[0] - a[0]) * 180 / Math.PI; for (const s of [1, -1]) leaf(m, [a[0], a[1], a[2] + 0.05], d + s * (58 - 26 * t), long * (0.55 + Math.sin(Math.PI * Math.min(t + 0.15, 1)) * 0.6), long * 0.17, u => -long * 0.09 * u * u, { n: 4, tip: 0.35, cup: 0.1 }); }
	return m;
}

// 부품. 파란 부품은 끝이 뾰족하고 노란 부품은 둥글다.
m = make('PartConch').lathe(Array.from({ length: 81 }, (_, i) => { const t = i / 80, z = -40 + 90 * t, r = 38 * Math.pow(1 - t, 0.85) * (t < 0.08 ? t / 0.08 : 1); return [r * (0.86 + 0.14 * Math.abs(Math.sin(t * 15))), z]; }).concat([[0, 50]]), 48, 50); for (let i = 0; i < 9; i++) { const [x, y] = polar(33, i * 40); blob(m, [x, y, -22], [7, 7, 8], 12); } m.save();
m = make('PartCrab'); blob(m, [0, 0, -12], [44, 30, 24], 40); for (const s of [1, -1]) { blob(m, [s * 34, 30, 0], [14, 17, 13], 20); blob(m, [s * 28, 44, 4], [5, 8, 6], 12); m.tube([[s * 10, 18, 6, 3], [s * 12, 20, 26, 3], [s * 12, 20, 30, 7]], 12); for (const y of [-4, -16]) m.tube([[s * 34, y, -18, 5], [s * 46, y - 6, -24, 4], [s * 44, y - 8, -38, 3]], 10); } m.save();
m = make('PartTurtle'); m.lathe([[0, -26], [38, -26], [43, -20], [42, -14], [lobes(6, 38, 0.04), -4], [lobes(6, 27, 0.06), 12], [lobes(6, 13, 0.06), 22], [0, 24]], 72, 25); blob(m, [0, 42, -8], [12, 13, 11], 20); for (const s of [1, -1]) { blob(m, [s * 36, 24, -22], [15, 10, 6], 16); blob(m, [s * 32, -28, -22], [11, 11, 6], 16); } m.save();
m = make('PartGull').lathe(smooth([[0, -46], [8, -38], [17, -16], [19, 4], [14, 18], [13, 27], [9, 34], [4, 38], [0, 50]]), 40, 45); for (const s of [1, -1]) { const a = m.v.length; blob(m, [0, 0, 0], [22, 5, 9], 20).map(a, ([x, y, z]) => [s * (28 + x), y - 2, 2 + z - Math.abs(x) * 0.35 - (28 + x) * 0.25 + 4]); } m.save();
m = make('PartHibiscus').lathe([[0, -48], [8, -48], [12, -34], [lobes(5, 22, 0.1), -22], [lobes(5, 47, 0.28), 0], [lobes(5, 44, 0.28), 7], [lobes(5, 18, 0.2), -4], [6, 0], [5, 30], [0, 50]], 100, 40); for (let i = 0; i < 12; i++) { const [x, y] = polar(8, i * 137.5); blob(m, [x, y, 8 + i * 2.2], [3.4, 3.4, 3.4], 8); } m.save();
m = make('PartPalm'); blob(m, [0, 0, 0], [43, 43, 45], 48); for (const [x, y] of [[0, 14], [12, -8], [-12, -8]]) blob(m, [x, y, 40], [6, 6, 5], 14); for (let i = 0; i < 18; i++) { const [x, y] = polar(1, i * 20); m.tube(curve([[x * 25, y * 25, -36, 1.4], [x * 43.4, y * 43.4, -4, 1.7], [x * 30, y * 30, 32, 1.2]], 4), 6, [-y, x, 0]); } m.save();

// 모든 면의 바탕: 모래밭, 갯풀, 조개껍데기
m = make('Sand'); for (let i = 0; i < 72; i++) { const at = (k, r) => { const a = k * 5 * Math.PI / 180, c = Math.cos(a), s = Math.sin(a), o = 29.4 / Math.max(Math.abs(c), Math.abs(s)), R = 11 + (o - 11) * r, x = c * R, y = s * R; return [x, y, (r === 0 || r === 1 ? 0.15 : 0.62 + 0.22 * Math.sin(x * 0.9 + Math.sin(y * 0.35) * 2))]; }; const N = 14; for (let j = 0; j < N; j++) { const q = [at(i, j / N), at(i, (j + 1) / N), at(i + 1, (j + 1) / N), at(i + 1, j / N)], n = p => { const d = 0.22 * 0.9 * Math.cos(p[0] * 0.9 + Math.sin(p[1] * 0.35) * 2), l = Math.hypot(d, 1); return [-d / l, 0, 1 / l]; }; m.quad(q, q.map(n)); } } m.save();
m = make('Tufts'); for (const sx of [1, -1]) for (const sy of [1, -1]) for (let i = 0; i < 26; i++) { const [x, y] = polar(between(0, 5.6), random() * 360); if (Math.max(Math.abs(24.4 + x), Math.abs(24.4 + y)) < 28.6) leaf(m, [sx * (24.4 + x), sy * (24.4 + y), 0.6], random() * 360, between(2.4, 4.4), between(0.5, 0.8), (h => t => h * Math.sin(t * 2.2))(between(0.5, 1.2)), { n: 4, tip: 0.3 }); } m.save();
m = make('Shells'); for (let i = 0; i < 26; i++) { const [x, y] = polar(between(11.8, 13), i * 360 / 26 + between(-3, 3)); blob(m, [x, y, 0.8], [between(0.5, 0.95), between(0.5, 0.95), 0.5], 9); } m.save();

// 1 부채 조개. 뿌리가 원점이고 +x로 벌어진다.
const scallop = (m, z, k, h) => { const N = 45, up = t => h * Math.sin(Math.PI * Math.pow(t, 0.7)) + 0.3; for (let i = 0; i < N; i++) for (let j = 0; j < 8; j++) { const at = (a, b) => { const deg = -66 + 132 * a / N, rib = Math.cos(a / N * Math.PI * 18), r = 8 * k * (b / 8) * (1 - 0.0016 * Math.abs(deg) + 0.03 * rib * b / 8), [x, y] = polar(r, deg); return [x, y, z + up(b / 8) + 0.16 * rib * b / 8]; }; const q = [at(i, j), at(i, j + 1), at(i + 1, j + 1), at(i + 1, j)], s = Math.sin((i + 0.5) / N * Math.PI * 18) * 0.7; m.quad(q, Array(4).fill([0, s * 0.6, 1])); } return m; };
scallop(make('Scallop'), 0.4, 1, 0.9).save();
m = make('ScallopRim'); for (const s of [1, -1]) blob(m, [0.4, s * 1.3, 0.7], [1, 1.3, 0.5], 12); m.save();
// 2 게. 옆(+x)으로 걷는다. 집게는 바깥(-y)에 있다.
m = make('CrabBody'); blob(m, [0, 0, 0.8], [2.9, 2.1, 1], 24); for (const s of [1, -1]) { for (const y of [0.9, 0, -0.8]) m.tube([[s * 2.3, y, 0.7, 0.28], [s * 3.9, y * 1.5 + 0.3, 1, 0.24], [s * 4.5, y * 1.9 + 0.8, 0.3, 0.14]], 7, [0, 0, 1], true); m.tube([[s * 2, -1.3, 0.8, 0.4], [s * 3.2, -2.6, 0.9, 0.42]], 8, [0, 0, 1]); blob(m, [s * 2.9, -3.7, 0.95], [1, 1.3, 0.7], 14); blob(m, [s * 1.9, -4.6, 0.95], [0.4, 0.9, 0.4], 10); } m.save();
m = make('CrabEyes'); for (const s of [1, -1]) blob(m, [s * 0.9, -2, 1.5], [0.46, 0.46, 0.45], 10); m.save();
// 3 거북. 머리가 +x이다.
m = make('TurtleShell').lathe([[0, 0.3], [3.3, 0.3], [3.5, 0.7], [lobes(6, 3.1, 0.04), 1.1], [lobes(6, 2, 0.06), 1.65], [0, 1.9]], 48, 25); m.map(0, ([x, y, z]) => [x * 1.08, y * 0.92, z]); m.save();
m = make('TurtleSkin'); blob(m, [4.6, 0, 0.8], [1.3, 1.05, 0.75], 16); for (const s of [1, -1]) { leaf(m, [2.2, s * 2, 0.6], s * 66, 4.4, 2, t => -0.2 * t, { cup: 0, tip: 0 }); leaf(m, [-2.2, s * 1.8, 0.6], s * 140, 3, 1.6, t => -0.2 * t, { cup: 0, tip: 0 }); } m.save();
// 4 갈매기. 몸통이 날개의 경첩이다.
m = make('GullBody').tube([[-3.8, 0, 0, 0.3], [-1.6, 0, 0, 0.85], [0.8, 0, 0.1, 1.05], [2.6, 0, 0.2, 0.8], [3.4, 0, 0.2, 0.5]], 14, [0, 0, 1], true); leaf(m, [-3, 0, 0], 180, 2.8, 2, () => 0, { tip: -0.3, cup: 0 }); m.save();
m = make('GullWing'); leaf(m, [0.8, 0.4, 0.1], 100, 8.4, 2.7, () => 0, { tip: 0.2, cup: 0, n: 10 }); m.save();
m = make('GullTip'); leaf(m, [-0.25, 6.2, 0.18], 104, 3, 1.5, () => 0, { tip: 0.2, cup: 0 }); m.save();
m = make('GullBeak').tube([[3.6, 0, 0.2, 0.32], [5, 0, 0.1, 0.08]], 8, [0, 0, 1], true).save();
// 5 히비스커스
m = make('HibiscusLeaf'); leaf(m, [0, 0, 0.6], 34, 7, 3.4, t => 0.4 * Math.sin(t * 2.5), { tip: 0.1 }); leaf(m, [0, 0, 0.6], -34, 7, 3.4, t => 0.4 * Math.sin(t * 2.5), { tip: 0.1 }); m.save();
m = make('HibiscusPetals'); for (let i = 0; i < 5; i++) leaf(m, [7.6 + polar(0.5, i * 72 + 36)[0], polar(0.5, i * 72 + 36)[1], 1 + (i % 2) * 0.12], i * 72 + 36, 5.9, 5.4, t => 0.7 * Math.sin(t * 2), { tip: -0.3, cup: 0.14, n: 9 }); m.save();
m = make('HibiscusHeart').tube([[7.6, 0, 1.3, 0.42], [11.4, 0.6, 1.8, 0.24]], 8, [0, 0, 1], true); for (let i = 0; i < 8; i++) blob(m, [9.4 + i * 0.28, 0.3 + (i % 2 ? 0.55 : -0.35), 1.75], [0.26, 0.26, 0.24], 6); m.save();
// 6 구멍을 감싸는 야자 잎과 열매
frond(make('Frond'), curve([[0, 0, 0.8, 0.5], [6, 0.7, 1.3, 0.4], [16, 0, 0.9, 0.16]], 6), 4.6, 15).save();
m = make('Coconut'); blob(m, [1.6, 0, 1], [1.75, 1.75, 0.95], 18); m.save();

// 외장. +x가 앞, z가 위이다.
const S = 5;
// 하늘에 뜬 섬의 밑: 아래로 갈수록 좁아지는 바위
m = make('CaseRock');
const crag = (cx, cy, r, z0, z1, seed) => m.lathe(Array.from({ length: 12 }, (_, k) => { const t = k / 11; return [a => Math.max(0, r * Math.pow(t, 0.62) * (1 + 0.1 * Math.sin(a * 3 + seed + k * 0.5) + 0.07 * Math.sin(a * 7 + seed * 2 - k)) * (k ? 1 : 0)), z0 + (z1 - z0) * t]; }).concat([[0, z1]]), 40, 22, [cx, cy]);
crag(0, 0, 45, -88, -33, 1); crag(24, 18, 17, -72, -36, 2); crag(-22, 20, 18, -78, -36, 3); crag(18, -24, 18, -76, -36, 4); crag(-24, -20, 16, -69, -36, 5); m.scaled(S).save();
m = make('CaseTurf').square([[0, -36], [40, -36], [42, -34], [42, -32], [40, -30.6], [0, -30.6]]); for (let i = 0; i < 260; i++) { const s = i % 4, t = between(-41, 41), h = between(4, 10), a = s * 90, [x, y] = polar(41.5, a), [p, q] = polar(t, a + 90), w = between(0.9, 1.7); m.tube([[x + p, y + q, -32.5, w], [x * 1.03 + p, y * 1.03 + q, -34 - h * 0.5, w * 0.8], [x * 1.01 + p, y * 1.01 + q, -34 - h, 0.2]], 6, [y ? 1 : 0, y ? 0 : 1, 0], true); } m.scaled(S).save();
// 네 귀의 바위 기둥과 꼭대기의 모래밭
m = make('CasePillars');
for (const x of [1, -1]) for (const y of [1, -1]) {
	const at = x * 2 + y, rough = (a, z) => 1 + 0.13 * Math.sin(a * 3 + z * 0.09 + at) + 0.09 * Math.sin(a * 5 - z * 0.21 + at * 2) + 0.05 * Math.sin(a * 11 + z * 0.5);
	m.lathe([[0, -36], ...Array.from({ length: 24 }, (_, i) => { const z = -36 + i * 3.1, t = i / 23; return [a => (6.4 - 1.3 * Math.sin(Math.PI * t) + 0.5 * Math.sin(i * 1.9 + at)) * rough(a, z), z]; }), [0, 36.6]], 40, 24, [x * 36, y * 36]);
}
m.scaled(S).save();
m = make('CaseBeach').square([[30.6, 31.6], [39, 31.6], [40.5, 33.6], [39, 36], [33, 37.2], [30.6, 35.4], [30.6, 31.6]]).panel(31.4, 12.2, 33.6, 35); m.scaled(S).save();
m = make('CaseScrub'); for (let i = 0; i < 210; i++) { const s = i % 4, t = between(-37, 37), [x, y] = polar(between(33, 38.5), s * 90), [p, q] = polar(t, s * 90 + 90); leaf(m, [x + p, y + q, 35.4], random() * 360, between(1.6, 3), between(0.8, 1.2), (h => u => h * u * (1.6 - 0.6 * u))(between(3, 6.5)), { n: 3, tip: 0.2, cup: 0.1 }); } m.scaled(S).save();
// 귀퉁이에서 쏟아지는 폭포. 꼭대기의 물길 끝이 원점이고 +x로 넘쳐 아래로 떨어진다.
m = make('CaseFall'); { const L = curve([[-9, 1], [0, 0.8], [4.4, -2], [6.6, -10], [7.6, -30], [8, -60], [8.2, -104]], 6); for (let i = 0; i + 1 < L.length; i++) for (let j = 0; j < 10; j++) { const at = (k, w) => { const t = k / (L.length - 1), half = 5.6 + 1.6 * t; return [L[k][0] + 0.5 * Math.cos(w * 9) * Math.min(1, t * 3), half * w, L[k][1]]; }, a = -1 + j / 5, b = a + 0.2, q = [at(i, a), at(i, b), at(i + 1, b), at(i + 1, a)], d = [L[i + 1][0] - L[i][0], L[i + 1][1] - L[i][1]], l = Math.hypot(...d), n = w => [-d[1] / l, Math.sin(w * 9) * 0.5, d[0] / l]; m.quad(q, [n(a), n(b), n(b), n(a)]); m.quad(q.map(([x, y, z]) => [x - 0.5, y, z - 0.2]), Array(4).fill([d[1] / l, 0, -d[0] / l])); } } m.scaled(S); m.v.uv = ([x, y, z]) => [(1 - z / S) / 105 + (x < 0 ? x / S / 105 : 0), y / S / 14.4 + 0.5]; m.save();	// 물결은 U를 따라 흐른다.
// 섬을 받치는 구름
m = make('CaseCloud');
for (let i = 0; i < 95; i++) { const far = 60 * Math.sqrt((i + 0.5) / 95), [x, y] = polar(far, i * 137.508), r = between(7, 12) * (1.25 - far / 95); blob(m, [x, y, -106 + r * 0.7 + (1 - far / 60) * 5], [r * 1.15, r * 1.15, r], 26); }
m.scaled(S).save();
// 꼭대기의 야자수. 뿌리가 원점이고 조금 휘어 자란다.
m = make('CaseTrunk'); { const L = curve([[0, 0, 0, 3.6], [1, 0, 12, 2.7], [4, 0, 26, 2.3], [9, 0, 42, 2]], 8); m.tube(L, 16, [0, 1, 0], true); for (let i = 2; i < L.length - 1; i += 2) { const p = L[i]; m.lathe([[p[3] - 0.2, p[2] - 0.9], [p[3] + 0.55, p[2] + 0.4], [p[3] - 0.2, p[2] + 0.7]], 20, 30, [p[0], p[1]]); } } m.scaled(S).save();
frond(make('CaseFrond'), curve([[0, 0, 0, 0.9], [9, 0, 5, 0.7], [20, 0, 3.6, 0.5], [31, 0, -6, 0.2]], 7), 9.5, 24).scaled(S).save();
m = make('CaseCoconuts'); for (let i = 0; i < 4; i++) { const [x, y] = polar(2.8, i * 90 + 20); blob(m, [x, y, -2.2], [2.4, 2.4, 2.6], 16); } m.scaled(S).save();
m = make('CaseGull').tube([[-3.8, 0, 0, 0.3], [-1.6, 0, 0, 0.85], [0.8, 0, 0.1, 1.05], [2.6, 0, 0.2, 0.8], [3.6, 0, 0.2, 0.45]], 14, [0, 0, 1], true); leaf(m, [-3, 0, 0], 180, 2.8, 2, () => 0, { tip: -0.3, cup: 0 }); m.scaled(S).save();
m = make('CaseGullWing'); leaf(m, [0.8, 0.4, 0.1], 97, 10.5, 2.7, () => 0, { tip: 0.25, cup: 0, n: 10 }); m.scaled(S).save();

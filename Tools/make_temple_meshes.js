// 해저 신전 큐브의 모델을 만든다: node Tools/make_temple_meshes.js <출력 폴더>
// 단위와 방향은 make_reef_meshes.js와 같다. 큰 장식(Big*)과 금줄, 외장(Case*)은 실제의 다섯 배로 저장한다.
const { Mesh, polar, unit } = require('./mesh.js');
Mesh.out = process.argv[2];
require('fs').mkdirSync(Mesh.out, { recursive: true });
const { curve, blob, makeRandom } = require('./nature.js');
const { box, pipe, put, loop, starfish } = require('./sea.js');
const { Sculpt } = require('./sculpt.js');
const make = name => new Mesh('SM_Temple_' + name);
const S = 5, rad = Math.PI / 180, rng = makeRandom(23);
let m, clay;

// 몸통 한 칸은 모서리를 둥글린 대리석이고, 돌기는 위아래에 네모난 돌을 댄 짧은 기둥이다. 한 변이 100이다.
m = make('Core'); box(m, [0, 0, 0], [50, 50, 50], 3.2, 3).save();
// 세로로 골이 진 기둥. 골 사이의 모서리가 살아 있다.
const flute = (r, n, depth) => a => r - depth * Math.pow(Math.abs(Math.sin(a * n / 2)), 0.8);
m = make('Block'); for (const s of [1, -1]) { box(m, [0, 0, s * 42.5], [50, 50, 7.5], 2.6); const f = m.v.length; m.lathe([[0, 22], [41, 22], [43.6, 24.6], [44.6, 28], [43.6, 31.4], [41, 34], [45, 34.6], [46, 36], [0, 36]], 64, 40).map(f, ([x, y, z]) => [x, y * s, z * s]); } m.lathe([[flute(41.5, 14, 4.4), -24], [flute(40, 14, 4.4), 0], [flute(41.5, 14, 4.4), 24]], 168, 60); m.save();
// 돌 사이의 금줄. 부품이 지나가도록 얇다.
m = make('Gold'); for (let a = 0; a < 3; a++) for (const s of [1, -1]) for (const t of [-10, 10]) for (const turn of [1, 2]) { const at = [0, 0, 0], half = [0, 0, 0], u = (a + turn) % 3, w = (a + 3 - turn) % 3; at[a] = s * 29.95; at[u] = t; half[a] = 0.42; half[u] = 0.5; half[w] = 29.6; box(m, at, half, 0.3); }
for (let a = 0; a < 3; a++) for (const s of [1, -1]) for (const t of [1, -1]) { const at = [0, 0, 0], half = [0.8, 0.8, 0.8]; at[(a + 1) % 3] = s * 29.55; at[(a + 2) % 3] = t * 29.55; half[a] = 30.2; box(m, at, half, 0.5); } m.scaled(S).save();

// 부품. 파란 부품은 끝(+z)이 뾰족하고 노란 부품은 둥글다.
m = make('PartAmphora').lathe(curve([[0, -46], [15, -46], [17, -42], [12, -37], [16, -30], [29, -12], [34, 6], [29, 19], [17, 27], [13, 33], [14, 39], [21, 43], [21, 47], [15, 48], [0, 46]], 5).map(([r, z]) => [Math.max(r, 0), z]), 56, 50);
for (const z of [-6, 13]) m.lathe([[30, z - 3], [36 - (z > 0 ? 1 : 0), z - 2.4], [36 - (z > 0 ? 1 : 0), z + 2.4], [30, z + 3]], 56, 40); for (const s of [1, -1]) pipe(m, [[s * 13, 0, 36], [s * 27, 0, 40], [s * 37, 0, 32], [s * 38, 0, 20], [s * 29, 0, 11]], 5.4, 18, 8, [0, 1, 0]); m.save();
const prong = (m, s, k = 1, r = 5) => { m.tube(curve(s ? [[0, 0, -6, r], [s * 14, 0, -5, r * 1.05], [s * 27, 0, 4, r], [s * 29, 0, 18, r * 0.9], [s * 27, 0, 28, r * 0.8]] : [[0, 0, -8, r], [0, 0, 32, r * 0.9]], 6), 18, [0, 1, 0], true); const top = s ? 25 : 28, x = s * 27, from = m.v.length; m.lathe([[0, 0], [r * 2.1, -3], [r * 1.5, 5], [r * 0.7, 14], [0, s ? 21 : 22]], 24, 40).map(from, ([a, b, c]) => [a + x, b * 0.62, c + top]); };
m = make('PartTrident'); for (const s of [-1, 0, 1]) prong(m, s, 1, 5.4); m.lathe(curve([[0, -50], [6, -49], [7.4, -45], [5, -40], [5, -18], [9, -13], [10, -8], [8, -2], [0, 1]], 4).map(([r, z]) => [Math.max(r, 0), z]), 28, 50); m.save();
// 돌 물고기. 넓은 옆면이 구멍 밖(+z)을 보고 머리가 +x이다.
clay = new Sculpt(1.7, 2.6); clay.ball([4, 0, 0], [33, 23, 17]).ball([22, -1, 0], [17, 16, 14]).ball([-26, 0, 0], [13, 8, 8]).ball([-40, 11, 0], [13, 7, 6], { yaw: -48 }).ball([-40, -11, 0], [13, 7, 6], { yaw: 48 }).ball([2, 23, 0], [19, 9, 5.5], { yaw: -10 }).ball([-4, -21, 0], [9, 8, 5], { yaw: 24 }).ball([35, -3, 0], [8, 8, 9]);
m = make('PartStoneFish'); clay.build(m); for (const s of [1, -1]) { blob(m, [24, 5, s * 12.6], [5.4, 5.4, 3.4], 20); put(m, m => blob(m, [0, 0, 0], [11, 6, 3], 16), [2, -5, s * 17], [0, 0.2, s], [0.5, 1, 0]); } m.save();
// 두 가지가 아래에서 묶여 물방울 모양으로 오르다가 위에서 뾰족하게 모이는 월계관
m = make('PartLaurel'); for (const s of [1, -1]) { const way = curve([[s * 1, 0, -36, 4.4], [s * 17, 0, -31, 4.2], [s * 30, 0, -15, 3.8], [s * 31, 0, 4, 3.3], [s * 19, 0, 24, 2.8], [s * 1, 0, 38, 2.2]], 6); m.tube(way, 14, [0, 1, 0], true);
	for (let k = 5; k < 29; k += 5) { const p = way[k].slice(0, 3), q = way[k + 1], d = unit([q[0] - p[0], 0, q[2] - p[2]]), side = [d[2] * s, 0, -d[0] * s]; for (const o of [1, -1]) put(m, m => blob(m, [0, 10, 0], [5.6, 12.5, 4.6], 18), p, [0, 1, 0.001], unit([0, 1, 2].map(j => d[j] + side[j] * o * 0.72))); } }
{ const f = m.v.length; m.lathe([[0, 0], [7.4, 2], [6, 8], [0, 21]], 24, 40).map(f, ([x, y, z]) => [x, y * 0.8, z + 31]); }
for (const s of [1, -1]) { blob(m, [s * 9, 0, -41], [8.5, 5, 5.4], 18); } blob(m, [0, 0, -39], [5.4, 6.4, 6.4], 18); m.save();
m = make('PartMedal').lathe([[0, -11], [40, -11], [44, -8], [45, 0], [44, 8], [40, 11], [36, 11], [34, 7.4], [0, 7.4]], 80, 35); { const f = m.v.length; m.lathe([[34, 7.4], [36, 11], [40, 11]].reverse(), 80, 35).map(f, ([x, y, z]) => [x, -y, -z - 0.01]); }
for (let i = 0; i < 20; i++) blob(m, [...polar(30, i * 18), 8], [2.6, 2.6, 2.4], 10); { const f = m.v.length; starfish(m, 25, 9).map(f, ([x, y, z]) => [x, y, z + 9.5]); } m.save();
m = make('PartOrb'); blob(m, [0, 0, 10], [35, 35, 35], 48); m.lathe(curve([[0, -46], [30, -46], [32, -42], [27, -37], [18, -33], [17, -28], [23, -22], [27, -17], [24, -13], [0, -12]], 4).map(([r, z]) => [Math.max(r, 0), z]), 56, 45); for (let i = 0; i < 3; i++) { const [c, s] = polar(1, i * 120 + 30); m.tube(curve([[21 * c, 21 * s, -20, 4], [33 * c, 33 * s, -6, 4], [36.4 * c, 36.4 * s, 8, 3.4], [33 * c, 33 * s, 20, 2.4]], 5), 12, [s, -c, 0.1], true); } m.save();

// 큐브에 붙는 큰 장식. 뿌리가 원점이고 z가 바깥이다.
const broken = (r, h, tilt, seed) => a => h + tilt * Math.cos(a + seed) + 0.09 * r * Math.sin(a * 3 + seed * 2) + 0.05 * r * Math.sin(a * 7 + seed);
// 위가 비스듬히 부러진 기둥. 가운데가 원점이고 z는 0에서 시작한다.
function stump(m, r, h, tilt, seed) {
	const base = r * 1.42; box(m, [0, 0, r * 0.2], [base, base, r * 0.22], r * 0.08); m.lathe([[0, r * 0.4], [r * 1.36, r * 0.4], [r * 1.42, r * 0.56], [r * 1.34, r * 0.74], [r * 1.12, r * 0.8], [r * 1.22, r * 0.9], [r * 1.18, r * 1.04], [r * 1.02, r * 1.12]], 56, 45);
	const from = m.v.length, top = broken(r, h, tilt, seed); m.lathe([[flute(r, 14, r * 0.085), 0], [flute(r * 0.95, 14, r * 0.085), 1], [r * 0.86, 1.05], [0, 1.02]], 126, 30);
	return m.map(from, ([x, y, z]) => { const a = Math.atan2(y, x), k = Math.hypot(x, y) / r, t = r + (h - r) * z; return [x, y, z < 0.5 ? r : h + (top(a) - h) * Math.min(k * 1.05, 1) + (z - 1) * r * 1.6 + 0.12 * r * Math.sin(x * 9 / r) * (k < 0.9 ? 1 : 0)]; });
}
m = make('BigUrn').lathe(curve([[0, 0], [1.7, 0], [2, 0.4], [1.6, 1], [2.4, 2.2], [3.7, 4.8], [3.9, 6.6], [3, 8.4], [1.8, 9.4], [1.6, 10.3], [2.5, 11], [2.3, 11.4], [1.5, 11], [1.2, 9.6], [0, 9]], 5).map(([r, z]) => [Math.max(r, 0), z]), 48, 60); for (const s of [1, -1]) pipe(m, [[s * 1.7, 0, 10], [s * 3.4, 0, 10.4], [s * 4.5, 0, 9], [s * 3.4, 0, 7.4]], 0.6, 12, 7, [0, 1, 0]); m.scaled(S).save();

// 외장. +x가 앞, z가 위이고 큐브의 가운데가 원점이다. 앞쪽 OPEN 각도만큼은 돔이 무너져 트여 있다.
const FLOOR = -45, R = 55, EAVE = 43, OPEN = 39;
// 단면을 앞이 트인 만큼만 돌린다. ragged는 부러진 끝의 들쭉날쭉한 각도이고, 양 끝도 막는다.
function sweep(m, profile, a0, a1, ragged = () => 0, n = 120) {
	const K = profile.length, at = (k, t) => { const [r, z] = profile[k % K], g = ragged(r, z), a = (a0 + g + (a1 - a0 - 2 * g) * t) * rad; return [r * Math.cos(a), r * Math.sin(a), z]; };
	const edge = k => { const p = profile[k % K], q = profile[(k + 1) % K]; return unit([q[1] - p[1], p[0] - q[0], 0]); };
	for (let k = 0; k < K; k++) { const e = edge(k), near = (o, i) => { const d = edge((k + o + K) % K); return d[0] * e[0] + d[1] * e[1] > 0.8 ? unit([d[0] + e[0], d[1] + e[1], 0]) : e; }, na = near(-1), nb = near(1);
		for (let i = 0; i < n; i++) { const N = (v, t) => { const a = (a0 + (a1 - a0) * t) * rad; return [v[0] * Math.cos(a), v[0] * Math.sin(a), v[1]]; }, s = i / n, t = (i + 1) / n; m.quad([at(k, s), at(k, t), at(k + 1, t), at(k + 1, s)], [N(na, s), N(na, t), N(nb, t), N(nb, s)]); } }
	const mid = [0, 1].map(j => profile.reduce((s, p) => s + p[j], 0) / K);
	for (const [t, w] of [[0, -1], [1, 1]]) { const a = (t ? a1 : a0) * rad, d = [-Math.sin(a) * w, Math.cos(a) * w, 0], g = ragged(...mid), b = (t ? a1 - g : a0 + g) * rad, c = [mid[0] * Math.cos(b), mid[0] * Math.sin(b), mid[1]]; for (let k = 0; k < K; k++) m.tri([c, at(k, t), at(k + 1, t)], [d, d, d]); }
	return m;
}

m = make('CaseSteps'); [[80, -62.4], [73, -56.6], [66, -50.8]].forEach(([r, z], i) => m.lathe([[0, z], [r - 0.8, z], [r, z + 0.8], [r, z + 4.4], [r - 0.5, z + 5.2], [r - 1.3, z + 5.8], [0, z + 5.8]], 120, 40)); m.scaled(S).save();
// 단마다 돌 사이의 이음매. 짙은 색으로 얇게 두른다.
m = make('CaseJoints'); [[80, -62.4, 14], [73, -56.6, 12], [66, -50.8, 11]].forEach(([r, z, n], i) => { for (let k = 0; k < n; k++) { const a = (k + i * 0.5) * 360 / n, [c, s] = polar(1, a), from = m.v.length; box(m, [r - 3.4, 0, z + 2.95], [3.5, 0.22, 2.95], 0.1).map(from, ([x, y, w]) => [x * c - y * s, x * s + y * c, w]); } }); m.scaled(S).save();
m = make('CaseSand').lathe([[a => 61 + 1.2 * Math.sin(a * 5) + 0.8 * Math.sin(a * 8 + 1), -45.6], [59, -44.4], [46, -43.4], [22, -41.6], [0, -41]], 120, 70); { const f = 0; m.map(f, ([x, y, z]) => [x, y, z + (z > -45 ? 0.6 * Math.sin(x * 0.13 + 1) * Math.cos(y * 0.17) : 0)]); } m.scaled(S).save();
// 기둥 일곱. 앞은 비우고, 앞의 두 자리에는 부러진 밑동만 남는다.
const pillars = [62, 101, 140, 180, 220, 259, 298];
m = make('CasePillars');
for (const a of pillars) {
	const c = polar(R, a), from = m.v.length, r = 5;
	box(m, [0, 0, FLOOR + 1.1], [7.4, 7.4, 1.5], 0.5); m.lathe([[0, -42.6], [6.9, -42.6], [7.2, -41.6], [6.9, -40.6], [5.8, -40.2], [6.3, -39.5], [6, -38.7], [5.2, -38.3]], 48, 45);
	m.lathe([[flute(5.2, 14, 0.5), -38.6], [flute(5.2, 14, 0.5), -10], [flute(4.7, 14, 0.46), 34.6]], 112, 60);
	m.lathe([[4.6, 34], [5.3, 34.4], [5.3, 35.6], [4.8, 36], [5.4, 37], [6.7, 39.2], [6.9, 40], [0, 40]], 48, 45); box(m, [0, 0, 41.4], [7.3, 7.3, 1.7], 0.5);
	const [x, y] = polar(1, a); m.map(from, ([u, v, z]) => [c[0] + u * x - v * y, c[1] + u * y + v * x, z]);
} m.scaled(S).save();
m = make('CaseStump'); stump(m, 5.2, 24, 3, 1).scaled(S).save();
m = make('CaseStumpLow'); stump(m, 5.2, 16, 2.6, 2.4).scaled(S).save();
const jag = (r, z) => 1.6 * Math.sin(z * 0.62 + r * 0.3) + 0.9 * Math.sin(z * 1.7 + r * 0.8);
m = make('CaseEave'); sweep(m, [[48, EAVE], [61.4, EAVE], [61.4, 46], [60.4, 46.4], [60.4, 50.6], [62, 51.4], [64, 52.4], [64.6, 53.4], [64.6, 55.6], [63.8, 56.4], [48, 56.4]], OPEN, 360 - OPEN, jag);
// 처마 아래의 무늬돌
for (let i = 0; i < 23; i++) { const a = OPEN + 8 + i * (360 - 2 * OPEN - 16) / 22, [c, s] = polar(1, a), from = m.v.length; for (const o of [-1.1, 1.1]) box(m, [60.7, o, 48.5], [0.8, 0.7, 1.9], 0.3); m.map(from, ([x, y, z]) => [x * c - y * s, x * s + y * c, z]); } m.scaled(S).save();
const DOME = 58, RISE = 34, dome = (t, o = 0) => [(DOME + o) * Math.cos(t), 56 + (RISE + o) * Math.sin(t)], top = 1.36;
m = make('CaseDome'); { const N = 18, P = [...Array(N + 1).keys()].map(i => dome(i / N * top)), Q = [...Array(N + 1).keys()].map(i => dome((1 - i / N) * top, -4.4)); sweep(m, [...P, ...Q], OPEN, 360 - OPEN, (r, z) => -3 * Math.pow(Math.max(z - 56, 0) / RISE, 2) * 1.5 + 1.4 * Math.sin(z * 0.5) + 0.8 * Math.sin(z * 1.3 + 1)); } m.scaled(S).save();
// 돔의 돌 이음매와 꼭대기의 둥근 돌
m = make('CaseRibs'); for (let i = 0; i < 9; i++) { const a = (OPEN + 16 + i * (360 - 2 * OPEN - 32) / 8) * rad; m.tube(Array.from({ length: 19 }, (_, k) => { const [r, z] = dome(0.03 + k / 18 * (top - 0.05), -0.12); return [r * Math.cos(a), r * Math.sin(a), z, 0.42]; }), 8, [-Math.sin(a), Math.cos(a), 0]); }
for (const [t, w] of [[0.5, 3], [0.98, 6]]) { const [r, z] = dome(t, -0.12); m.tube(Array.from({ length: 97 }, (_, i) => [...polar(r, OPEN + w + i / 96 * (360 - 2 * OPEN - 2 * w)), z, 0.42]), 8, [0, 0, 1]); } m.scaled(S).save();
m = make('CaseCrown').lathe([[0, 86], [15, 86], [16.4, 87.2], [16.4, 90.4], [15.4, 91.6], [12, 92.2], [11, 93.6], [9.6, 94.4], [0, 94.6]], 72, 40); m.scaled(S).save();
// 금빛 삼지창. 받침이 원점이다.
m = make('CaseTrident').lathe(curve([[0, 0], [6.4, 0], [6.8, 1], [5.4, 2], [2.6, 3.4], [2.4, 5], [4, 6.4], [4, 7.6], [2, 9], [0, 9.6]], 5).map(([r, z]) => [Math.max(r, 0), z]), 40, 50);
for (const s of [1, -1]) { m.tube(curve([[0, 0, 8, 1.4], [s * 4.6, 0, 8.6, 1.5], [s * 8.2, 0, 11.6, 1.4], [s * 8.8, 0, 17, 1.2], [s * 8.2, 0, 23, 1]], 7), 16, [0, 1, 0], true); const f = m.v.length; m.lathe([[0, 0], [2.7, -0.9], [1.7, 1.6], [0, 6.6]], 20, 40).map(f, ([x, y, z]) => [x + s * 8.1, y * 0.6, z + 22.4]); }
m.tube([[0, 0, 19.6, 1.3], [0, 0, 28, 1.1]], 16, [1, 0, 0]); { const f = m.v.length; m.lathe([[0, 0], [3.3, -1.1], [2, 2], [0, 8.6]], 20, 40).map(f, ([x, y, z]) => [x, y * 0.6, z + 27]); } m.map(0, ([x, y, z]) => [y, x, z]).scaled(S).save();
m = make('CaseOrb'); blob(m, [0, 0, 0], [5.6, 5.6, 5.6], 36).scaled(S).save();
// 돔에서 내리는 빛. 위가 원점이고 아래로 퍼진다. M_Beam은 +x의 끝(100)에서 사라지므로 +x로 눕혀 만든다.
m = make('CaseBeam').lathe([[7, 0], [17, 50], [27, 100]], 64, 60).map(0, ([x, y, z]) => [z, y, -x]).save();
// 바닥의 조약돌과 떨어진 돌 조각
m = make('CasePebbles'); for (const [a, r, s] of [[24, 50, 2.6], [-22, 47, 2.1], [-6, 55, 1.6], [36, 60, 1.9], [80, 38, 2.4], [150, 40, 2.8], [205, 42, 2.2], [285, 40, 2.6], [12, 41, 1.5]]) blob(m, [...polar(r, a), -43.4], [s * 1.25, s, s * 0.72], 18); m.scaled(S).save();

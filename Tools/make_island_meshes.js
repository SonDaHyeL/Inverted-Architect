// 폭포섬 큐브의 모델을 만든다: node Tools/make_island_meshes.js <출력 폴더>
// 단위와 방향은 make_garden_meshes.js와 같다. 외장(SM_Island_Case*)은 실제의 다섯 배로 저장한다.
const { Mesh, polar } = require('./mesh.js');
Mesh.out = process.argv[2];
require('fs').mkdirSync(Mesh.out, { recursive: true });
const { makeRandom, curve, leaf, lay, lobes, blob, moss, collar } = require('./nature.js');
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
moss(make('Sand'), rng).save();
m = make('Tufts'); for (const [x, y] of [[24.6, 24.6], [-25, -25]]) for (let i = 0; i < 6; i++) leaf(m, [x, y, 0.9], i * 60 + 15, 4.4, 1.7, t => 1 * Math.sin(t * 2.4), { tip: 0.2, cup: 0.05, n: 6 }); m.save();
collar(make('Shells')).save();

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

// 외장. +x가 앞, z가 위이고 큐브 중심이 원점이다. y는 가져올 때 뒤집혀 앞에서 볼 때 오른쪽이 +y이다.
const { stone, cushion, petals, bigLeaf, facets, box, put, surface } = require('./diorama.js');
const S = 5, CUBE = 30.4, TIP = -10, rad = Math.PI / 180, smoothstep = t => { t = Math.min(Math.max(t, 0), 1); return t * t * (3 - 2 * t); };
// 섬은 큐브의 등 뒤를 초승달처럼 감싼다. u는 한쪽 끝에서 반대쪽 끝까지, v는 큐브에서 바깥까지이다.
const inner = u => { const a = (180 + (u * 2 - 1) * 108.2) * rad, c = Math.cos(a), s = Math.sin(a), k = CUBE / Math.max(Math.abs(c), Math.abs(s)); return [Math.min(c * k, TIP), s * k]; };
const outer = (u, k = 1) => { const a = (180 + (u * 2 - 1) * 99.4) * rad, r = 63 + 2.6 * Math.sin(u * 17) + 1.8 * Math.sin(u * 31 + 1); return [Math.min(Math.cos(a) * r - 4 * Math.sin(u * Math.PI), TIP), Math.sin(a) * r].map((x, i) => inner(u)[i] + (x - inner(u)[i]) * k); };
const mix = (u, v, k = 1) => { const a = inner(u), b = outer(u, k); return [a[0] + (b[0] - a[0]) * v, a[1] + (b[1] - a[1]) * v]; };
const rough = (u, v) => 1 + 0.09 * Math.sin(u * 61 + v * 9) + 0.07 * Math.sin(u * 37 - v * 14);
const taper = v => 1.0 - 0.94 * Math.pow(v, 1.7), away = p => [p[0] + 4, p[1], 0];
m = make('CaseRock');
facets(m, (u, v) => [...mix(u, 1, taper(v) * (v > 0 && v < 1 && u > 0 && u < 1 ? rough(u, v) : 1)), 27 - 66 * v], 26, 6, away);
// 초승달의 양 끝. 잘린 듯 납작하지 않게 앞으로 불룩하고, 폭포가 지나는 안쪽은 덜 나온다.
for (const u of [0, 1]) facets(m, (w, v) => {
	const [x, y] = mix(u, w, taper(v)), far = Math.abs(y), swell = Math.pow(Math.max(Math.sin(Math.PI * Math.min(w, 1)), 0), 0.5) * Math.pow(Math.max(Math.sin(Math.PI * Math.pow(v, 0.7)), 0), 0.6);
	return [x + Math.min(5 + Math.max(far - 49, 0) * 0.8, 10) * swell * (0.85 + 0.25 * Math.sin(w * 23 + v * 17 + u * 2)), y, 27 - 66 * v];
}, 6, 8, () => [1, 0, 0]);
// 큐브 아래의 뾰족한 바위
facets(m, (u, v) => { const a = u * 360, r = [35, 34, 27, 17, 7, 0][Math.round(v * 5)] * (v > 0 && v < 1 ? 1 + 0.1 * Math.sin(a * rad * 3 + v * 9) : 1), q = v < 0.25 ? Math.min(1.24, 1 / Math.max(Math.abs(Math.cos(a * rad)), Math.abs(Math.sin(a * rad)))) : 1; return [...polar(r * q, a), -33 - [0, 7, 19, 32, 45, 53][Math.round(v * 5)]]; }, 18, 5, p => [p[0], p[1], -6]);
m.scaled(S).save();
// 큐브를 받치는 황동 띠
m = make('CaseBand'); for (const s of [1, -1]) { box(m, [s * 32.4, 0, -33], [2, 34.4, 2.6], 0.9); box(m, [0, s * 32.4, -33], [34.4, 2, 2.6], 0.9); }
for (const [x, y] of [[1, 0], [0, 1], [0, -1]]) put(m, m => { const f = m.v.length; box(m, [0, 0, 0], [4, 4, 1.4], 0.7).map(f, ([a, b, c]) => [(a - b) * 0.7071, (a + b) * 0.7071, c]); }, [x * 34.6, y * 34.6, -34], [x, y, 0]); m.scaled(S).save();
// 꼭대기의 모래밭. 안쪽은 물에 잠기고 바깥은 둥글게 넘어간다.
m = make('CaseSand'); const sandTop = (u, v) => { const [x, y] = mix(u, v, 1.05); return [x, y, 27 + 8.4 * smoothstep((v - 0.3) / 0.3) * Math.pow(Math.max(1 - Math.pow(v, 9), 0), 0.5) + 0.5 * Math.sin(u * 40) * v * (1 - v) * 4]; };
surface(m, sandTop, 90, 30); surface(m, (u, v) => [...mix(u, 1.0 + 0.02 * Math.sin(v * 3.1), 1.05), 27 - 3 * v - 1.2 * v * Math.sin(u * 70)], 90, 3, p => [p[0] + 4, p[1], 0]);
for (const u of [0, 1]) for (let i = 0; i < 30; i++) { const a = sandTop(u, i / 30), b = sandTop(u, (i + 1) / 30); m.quad([a, b, [b[0], b[1], 24], [a[0], a[1], 24]], Array(4).fill([1, 0, 0])); }
m.scaled(S).save();
m = make('CaseLagoon'); surface(m, (u, v) => [...mix(u, v * 0.56), 31.4], 60, 4); m.scaled(S).save();
// 섬 양 끝의 절벽에 층층이 튀어나온 바위 턱 [x, |y|, z, 크기]. 위에 이끼와 잎이 자라고 가장자리에서 덩굴이 늘어진다.
const LEDGES = [[-9, 57.5, 9, 7.6], [-9, 51.5, -5, 6.6], [-10, 45.5, -19, 5.6]], SIDES = [1, -1], cliffRng = makeRandom(91);
const ledgeAt = ([x, y, z, s], side) => [x + (side > 0 ? 0 : 1), side * (y + (side > 0 ? 0 : 1)), z + (side > 0 ? 0 : -3), s];
// 늘어진 덩굴. at에서 out 쪽으로 넘어가 long만큼 내려온다.
function vine(m, [x, y, z], out, long, k) {
	const o = polar(1, out), at = (r, h, w = 0) => [x + o[0] * r - o[1] * w, y + o[1] * r + o[0] * w, z + h];
	const L = curve([[...at(-5, 0), 0.5], [...at(1, 0.6), 0.6], [...at(6, -5), 0.6], [...at(7.6, -long * 0.5, 0.8), 0.5], [...at(7.2, -long, -0.6), 0.3]], 8); m.tube(L, 8, [o[0], o[1], 0.3], true);
	const n = Math.round(long / k / 0.95); for (let i = 1; i <= n; i++) { const p = L[Math.min(Math.round(4 + (L.length - 5) * i / n), L.length - 1)], s = i % 2 ? 1 : -1, q = k * (1.12 - 0.4 * i / n), d = i === n ? 0 : s; put(m, m => blob(m, [0, q * 0.85, 0], [q * 0.62, q, q * 0.24], 10), p, [o[0], o[1], 0.45], [-o[1] * d, o[0] * d, -0.8]); }
}
// 바위와 풀, 큰 꽃. 모래밭의 자리는 큐브 가운데에서의 거리와 각도로 적는다.
m = make('CaseBoulders'); for (const [r, a, s, h] of [[58, 206, 9, 1.15], [55, 146, 11, 1.3], [58, 130, 6.5, 1], [60, 226, 5.5, 0.9], [57, 176, 5, 0.8]]) { const [x, y] = polar(r, a); facets(m, (u, v) => { const t = v * Math.PI / 2, k = Math.pow(Math.cos(t), 0.55) * (1 + (v < 1 ? 0.1 * Math.sin(u * 6 * Math.PI + a) : 0)); return [x + Math.cos(u * 2 * Math.PI) * s * k, y + Math.sin(u * 2 * Math.PI) * s * k, 33 + s * h * Math.sin(t) * 1.15]; }, 8, 4, p => [p[0] - x, p[1] - y, p[2] - 33]); }
for (const side of SIDES) for (const ledge of LEDGES) { const [x, y, z, s] = ledgeAt(ledge, side); facets(m, (u, v) => { const t = (v - 0.5) * Math.PI, k = Math.pow(Math.max(Math.cos(t), 0), 0.5) * (1 + (v > 0 && v < 1 ? 0.1 * Math.sin(u * 6 * Math.PI + z) : 0)) * (v < 0.5 ? 0.55 + 0.9 * v : 1); return [x + Math.cos(u * 2 * Math.PI) * s * k, y + Math.sin(u * 2 * Math.PI) * s * 1.1 * k, z + s * 0.72 * Math.sin(t)]; }, 9, 5, p => [p[0] - x, p[1] - y, p[2] - z]); }
m.scaled(S).save();
const FLOWERS = [[54, 218, 6.4, [0.5, -0.35, 1]], [51, 157, 7, [0.6, 0.2, 1]], [52, 121, 7.4, [0.7, 0.45, 1]]];
const CLIFF = [[1, 1, 5.4], [-1, 0, 5.8]].map(([side, i, s]) => { const [x, y, z, r] = ledgeAt(LEDGES[i], side); return [[x + r * 0.55, y, z + r * 0.95], s, [1, side * 0.15, 0.5]]; });	// 바위 턱에 핀 꽃
const GRASS = [[60, 214], [50, 226], [57, 160], [52, 113], [60, 122], [58, 192]];
m = make('CaseLeaves'); for (const [r, a, s] of FLOWERS) for (let i = 0; i < 4; i++) bigLeaf(m, [...polar(r, a), 34.6], a + i * 90 + 30, s * 1.7, s * 0.8, 2.4); for (const [r, a] of GRASS) for (let i = 0; i < 6; i++) { const [x, y] = polar(r, a), [p, q] = polar(between(2.6, 5), i * 60 + a); m.tube(curve([[x, y, 33.6, 1], [x + p * 0.4, y + q * 0.4, 38.4, 0.85], [x + p, y + q, 42 + between(-1, 2), 0.12]], 4), 10, [1, 0, 0.1], true); }
for (const side of SIDES) {
	LEDGES.forEach((ledge, i) => { const [x, y, z, s] = ledgeAt(ledge, side), top = z + s * 0.6; cushion(m, [x + 0.6, y, top], s * 0.66, s * 0.3, cliffRng); if (i !== (side > 0 ? 1 : 0)) for (let k = 0; k < 5; k++) bigLeaf(m, [x + 1, y, top + 1], (k - 2) * 42 + side * 14, s * 1.45, s * 0.62, 3.4); });
	for (const [y, long, k] of side > 0 ? [[51, 21, 2.9], [55.5, 40, 3.2], [60, 27, 3]] : [[52, 38, 3.2], [57, 24, 2.9], [61, 34, 3]]) vine(m, [-9.5, side * y, y > 59 ? 33 : 35], 0, long, k);
}
// 등 뒤의 벽에도 몇 줄기 늘어진다.
for (const [a, long] of [[128, 30], [141, 20], [168, 34], [186, 22], [213, 32], [229, 24]]) vine(m, [...polar(63, a), 30.5], a, long, 3.2);
m.scaled(S).save();
m = make('CaseFlowers'); for (const [r, a, s, out] of FLOWERS) put(m, m => petals(m, 5, s * 0.66, [s * 0.62, s * 0.5, s * 0.13], { lift: 20 }), [...polar(r, a), 38.4], out); for (const [at, s, out] of CLIFF) put(m, m => petals(m, 5, s * 0.66, [s * 0.62, s * 0.5, s * 0.13], { lift: 20 }), at, out); m.scaled(S).save();
m = make('CaseStamens'); for (const [at, s, out] of [...FLOWERS.map(([r, a, s, out]) => [[...polar(r, a), 38.4], s, out]), ...CLIFF]) put(m, m => { m.tube([[0, 0, 0, 0.8], [0.4, 0, s * 0.95, 0.6]], 10, [0, 1, 0]); for (let i = 0; i < 6; i++) { const [x, y] = polar(1, i * 60); blob(m, [0.4 + x, y, s * (0.6 + i * 0.07)], [0.65, 0.65, 0.65], 10); } }, at, out); m.scaled(S).save();
// 큐브 양옆으로 쏟아지는 폭포. 물가의 끝이 원점이고 +x로 넘쳐 아래로 떨어진다. 도톰하고 결이 굵다.
m = make('CaseFall'); { const L = curve([[-10, 0.4], [-3, 0.4], [3, -0.6], [7.6, -5], [9.6, -16], [10.4, -50], [11, -118]], 8), f = back => (u, w) => { const k = u * (L.length - 1), i = Math.min(Math.floor(k), L.length - 2), t = k - i, p = [0, 1].map(j => L[i][j] + (L[i + 1][j] - L[i][j]) * t), e = w * 2 - 1, half = 7.6 + 1.4 * u, thick = back ? -1.4 : 2.2 * Math.sqrt(Math.max(1 - e * e, 0)) + 0.4 * Math.cos(e * 11) * Math.min(1, u * 3); const d = [L[i + 1][0] - L[i][0], L[i + 1][1] - L[i][1]], l = Math.hypot(...d); return [p[0] - d[1] / l * thick, half * e, p[1] + d[0] / l * thick]; }; surface(m, f(false), 48, 20, [1, 0, 1]); surface(m, f(true), 48, 4, [-1, 0, -1]); } m.scaled(S); m.v.uv = ([x, y, z]) => [(4 - z / S) / 124 + (x < 0 ? x / S / 124 : 0), y / S / 18.4 + 0.5]; m.save();	// 물결은 U를 따라 흐른다.
// 섬을 두른 구름 고리와 폭포가 닿는 자리의 물안개
m = make('CaseCloud');
for (let i = 0; i < 15; i++) { const [x, y] = polar(57, i * 24 + between(-3, 3)), r = [16.5, 13, 14.5][i % 3]; blob(m, [x - 6, y, -92 + between(-1, 1)], [r * 1.08, r * 1.08, r], 36); }
for (let i = 0; i < 22; i++) { const [x, y] = polar(57 + (i % 2 ? 13 : -11), i * 360 / 22), r = between(7, 10); blob(m, [x - 6, y, -98 + between(0, 5)], [r, r, r * 0.9], 26); } m.scaled(S).save();
m = make('CaseMist'); for (const s of [1, -1]) for (let i = 0; i < 9; i++) { const [x, y] = polar(i ? between(6, 11) : 0, i * 137.5), r = between(4, 6.6); blob(m, [2 + x, s * 41 + y, -80 + between(-2, 3)], [r, r, r * 0.95], 22); } m.scaled(S).save();
// 꼭대기의 야자수. 뿌리가 원점이고 조금 휘어 자란다.
m = make('CaseTrunk'); { const L = curve([[0, 0, 0, 5.2], [0.6, 0, 11, 3.9], [3.4, 0, 25, 3.3], [9, 0, 40, 3]], 8); m.tube(L, 20, [0, 1, 0], true); for (let i = 1; i < L.length - 1; i += 3) { const p = L[i]; m.lathe([[p[3] - 0.3, p[2] - 1.6], [p[3] + 0.8, p[2] + 0.8], [p[3] - 0.3, p[2] + 1.5]], 24, 30, [p[0], p[1]]); } } m.scaled(S).save();
// 넓적한 잎 하나. 가장자리가 톱니처럼 갈라진다.
m = make('CaseFrond'); { const f = d => (u, v) => { const w = v * 2 - 1, teeth = 1 - 0.3 * Math.pow(Math.abs(w), 3) * (0.5 + 0.5 * Math.cos(u * 2 * Math.PI * 7)), half = 8.6 * Math.pow(Math.max(Math.sin(Math.PI * Math.pow(u * 0.97 + 0.015, 0.75)), 0), 0.6) * teeth, sweep = Math.abs(w) * 3.4 * Math.min(u * 3, 1); return [31 * u + sweep * (1 - u), half * w, 8.5 * Math.sin(u * 2.35) - 11 * u * u - Math.abs(w) * Math.abs(w) * 3 + d]; }; surface(m, f(0.35), 84, 16); surface(m, f(-0.35), 84, 16, [0, 0, -1]); m.tube(Array.from({ length: 15 }, (_, i) => { const p = f(0.4)(i / 14, 0.5); return [...p, 0.9 - i / 14 * 0.7]; }), 10, [0, 1, 0], true); } m.scaled(S).save();
m = make('CaseCoconuts'); for (let i = 0; i < 3; i++) { const [x, y] = polar(4, i * 120 + 20); blob(m, [x, y, -3], [3.6, 3.6, 3.9], 22); } m.scaled(S).save();
// 통통한 갈매기. 머리가 +x이다.
m = make('CaseGull'); blob(m, [0, 0, 0], [4.4, 2.3, 2.2], 24); blob(m, [4.2, 0, 1.6], [1.9, 1.7, 1.7], 20); put(m, m => blob(m, [0, 0, 2], [0.6, 1.9, 2.8], 16), [-3.4, 0, 0.3], [-1, 0, 0.15], [0, 1, 0]); m.scaled(S).save();
m = make('CaseGullWing'); { const from = m.v.length; blob(m, [0, 6, 0], [2.4, 6.6, 0.5], 24).map(from, ([x, y, z]) => [x + 0.8 - 0.03 * y * y, y, z + 0.8 + 0.06 * y]); } m.scaled(S).save();
m = make('CaseGullBeak'); put(m, m => m.lathe([[0.8, 0], [0.6, 1.4], [0, 2.8]], 14, 60), [5.8, 0, 1.4], [1, 0, -0.1]); m.scaled(S).save();

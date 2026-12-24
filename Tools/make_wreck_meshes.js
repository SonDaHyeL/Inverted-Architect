// 난파선 큐브의 모델을 만든다: node Tools/make_wreck_meshes.js <출력 폴더>
// 단위와 방향은 make_reef_meshes.js와 같다. 큰 장식(Big*)과 쇠붙이, 외장(Case*, Ship*, Chest*, Lock*)은 실제의 다섯 배로 저장한다.
const { Mesh, polar, unit } = require('./mesh.js');
Mesh.out = process.argv[2];
require('fs').mkdirSync(Mesh.out, { recursive: true });
const { curve, blob, makeRandom } = require('./nature.js');
const { surface, place, loop, square, box, pipe, rod, put, rivet, gear } = require('./sea.js');
const make = name => new Mesh('SM_Wreck_' + name);
const S = 5;
let m;

// 몸통. 한 칸은 널빤지 셋이고, 돌기는 테를 두른 나무 궤짝이다. 한 변이 100이다.
m = make('Core'); for (const k of [-1, 0, 1]) box(m, [0, 0, k * 33.4], [50, 50, 16.4], 3.4, 3); m.save();
m = make('Crate'); for (const k of [-1, 0, 1]) box(m, [0, 0, k * 29], [44, 44, 14], 2.5);
for (const a of [-1, 1]) for (const b of [-1, 1]) { box(m, [a * 43, b * 43, 0], [7, 7, 50], 2.5); box(m, [a * 43, 0, b * 43], [7, 50, 7], 2.5); box(m, [0, a * 43, b * 43], [50, 7, 7], 2.5); } m.save();
// 큐브의 귀퉁이를 감싼 쇠. 부품이 지나가도록 얇다.
m = make('Irons');
for (const c of [0, 1, 2, 3, 4, 5, 6, 7].map(i => [i & 1 ? 1 : -1, i & 2 ? 1 : -1, i & 4 ? 1 : -1])) for (let a = 0; a < 3; a++) {
	const L = 8.4, u = (a + 1) % 3, w = (a + 2) % 3, half = [L / 2, L / 2, L / 2], at = c.map(v => v * (30.5 - L / 2)); half[a] = 0.45; at[a] = c[a] * 30.1;
	box(m, at, half, 0.35); const n = [0, 0, 0]; n[a] = c[a];
	for (const [p, q] of [[2.3, 2.3], [6, 2.3], [2.3, 6]]) { const o = [0, 0, 0]; o[a] = c[a] * 30.5; o[u] = c[u] * (30.5 - p); o[w] = c[w] * (30.5 - q); rivet(m, o, n, 0.8); }
} m.scaled(S).save();

// 부품. 파란 부품은 끝(+z)이 뾰족하고 노란 부품은 둥글다.
m = make('PartHelm').ring(24, 35, -9, 9, 72); m.lathe([[0, -14], [11, -14], [12, -6], [12, 6], [9, 13], [0, 16]], 40, 40);
for (let i = 0; i < 8; i++) { const [c, s] = polar(1, i * 45); rod(m, [6 * c, 6 * s, 0], [36 * c, 36 * s, 0], 3.6, 14); m.tube(curve([[34 * c, 34 * s, 0, 3.2], [41 * c, 41 * s, 0, 5.2], [46 * c, 46 * s, 0, 3.6]], 4), 14, [0, 0, 1], true); } m.save();
m = make('PartAnchor').tube(curve([[0, 0, -30, 6], [0, 0, 0, 7], [0, 0, 26, 8], [0, 0, 40, 5], [0, 0, 50, 0.5]], 5), 20, [1, 0, 0], true);
{ const from = m.v.length; m.ring(6, 12, -4, 4, 36); place(m, from, [0, 0, -38], [0, 1, 0], [0, 0, 1]); } rod(m, [-25, 0, -20], [25, 0, -20], 5, 18);
m.tube(curve([[-42, 0, -6, 2], [-35, 0, 14, 7], [-18, 0, 30, 8], [0, 0, 35, 9], [18, 0, 30, 8], [35, 0, 14, 7], [42, 0, -6, 2]], 7), 18, [0, 1, 0], true);
for (const s of [1, -1]) blob(m, [s * 34, 0, 8], [10, 9, 6], 18); m.save();
m = make('PartBarrel').lathe([[0, -40], [27, -40], [28, -45], [31, -45], [37, -24], [40, 0], [37, 24], [31, 45], [28, 45], [27, 40], [0, 40]], 48, 40);
for (const [z, r] of [[-33, 35.4], [-13, 40.6], [13, 40.6], [33, 35.4]]) m.lathe([[r - 3, z - 4.4], [r + 1.4, z - 4], [r + 1.4, z + 4], [r - 3, z + 4.4]], 48, 40); m.save();
m = make('PartBell').lathe(curve([[43, -40], [36, -28], [30, -10], [27, 10], [21, 26], [0, 33]], 6).map(([r, z]) => [Math.max(r, 0), z]), 64, 50); m.lathe([[0, -30], [34, -30], [38, -42], [43, -44], [46, -41], [43, -38]], 64, 40);
m.lathe([[32, -14], [34.4, -13], [34.4, -7], [31, -6]], 64, 40); m.ball([0, 0, -40], 9, 24); { const from = m.v.length; m.ring(5, 11, -4, 4, 32); place(m, from, [0, 0, 40], [0, 1, 0], [0, 0, 1]); } m.save();
m = make('PartKey'); { const from = m.v.length; m.ring(9, 19, -6, 6, 48); place(m, from, [0, 0, -30], [0, 1, 0], [0, 0, 1]); } m.lathe([[0, -14], [10, -14], [11, -10], [7, -6], [6.4, 30], [8, 32], [5, 38], [0, 50]], 32, 40);
for (const [z, w] of [[8, 22], [23, 27]]) box(m, [w / 2 + 3, 0, z], [w / 2, 4.6, 5], 1.6); m.ball([0, 0, -49], 6, 18); for (const s of [1, -1]) m.ball([s * 20, 0, -30], 6, 18); m.save();
m = make('PartChest'); box(m, [0, 0, -18], [44, 33, 20], 4); { const from = m.v.length; m.arch(0, 32, -43, 43, 0); m.map(from, ([x, y, z]) => [x, y, z * 0.9 + 4]); for (const x of [-30, 30]) { const g = m.v.length; m.arch(31, 36, x - 5, x + 5, 0); m.map(g, ([x, y, z]) => [x, y, z * 0.9 + 4]); box(m, [x, 0, -18], [5, 36, 21.5], 2); } }
box(m, [0, -35, 2], [8, 4, 10], 2.4); m.save();

// 큐브에 붙는 큰 장식. 뿌리가 원점이고 z가 바깥이다.
m = make('BigGear'); gear(m, 6.2, 12, 1.9); m.map(0, ([x, y, z]) => [x, y, z - 0.1]); m.scaled(S).save();
m = make('BigRope'); m.tube(Array.from({ length: 181 }, (_, i) => { const t = i / 180, a = t * Math.PI * 7.4, r = 5.2 - 1.1 * t; return [r * Math.cos(a), r * Math.sin(a), 0.8 + 3.6 * t, 0.85]; }), 12, [0, 0, 1], true); pipe(m, [[5.2, 0, 0.8], [6.4, -3, 0.8], [5.2, -6.4, 0.7], [7, -8.6, 0.7]], 0.85); m.scaled(S).save();
const anchor = m => { m.ring(1.5, 2.6, -0.7, 0.7, 30, [0, 11.6]); box(m, [0, 0, 0], [1, 9.4, 1], 0.6); box(m, [0, 6.4, 0], [5, 0.9, 0.9], 0.5); m.tube(curve([[-8.4, -3.4, 0, 0.5], [-6.6, -7, 0, 1.1], [0, -9.8, 0, 1.5], [6.6, -7, 0, 1.1], [8.4, -3.4, 0, 0.5]], 6), 14, [0, 0, 1], true); for (const s of [1, -1]) blob(m, [s * 8, -4, 0], [1.7, 2.2, 0.8], 16); };
m = make('BigAnchor'); put(m, anchor, [0, 0, 7.4], [0, -1, 0.35], [0.15, 0.3, 1]); m.map(0, ([x, y, z]) => [x * 0.8, y * 0.8, z * 0.8]).scaled(S).save();
m = make('BigBarrel').lathe([[0, 0], [3.3, 0], [4.3, 3], [4.5, 5], [4.3, 7], [3.4, 10], [3, 10], [2.8, 9.4], [0, 9.4]], 40, 40); m.scaled(S).save();
m = make('BigBarrelHoops'); for (const [z, r] of [[1.4, 3.8], [3.4, 4.45], [6.6, 4.45], [8.6, 3.8]]) m.lathe([[r - 0.4, z - 0.45], [r + 0.2, z - 0.4], [r + 0.2, z + 0.4], [r - 0.4, z + 0.45]], 40, 40); m.scaled(S).save();

// 외장. 앞이 -y, z가 위인 채로 만들고 마지막에 앞을 +x로 돌린다. origin이 있으면 그 자리가 모델의 원점이 된다.
const finish = (m, [ox, oy, oz] = [0, 0, 0]) => m.map(0, ([x, y, z]) => [-(y - oy), x - ox, z - oz]).scaled(S).save();
const ringOf = (R, z) => t => { const a = t * 2 * Math.PI, r = R(a); return [r * Math.cos(a), r * Math.sin(a), z]; };
const G = 41;
m = make('CaseGlass'); for (const n of [[1, 0, 0], [-1, 0, 0], [0, 1, 0], [0, -1, 0]]) put(m, m => box(m, [0, 0, 0], [G - 3, 37.6, 0.4], 0.3), n.map(v => v * G), n); finish(m);
m = make('CaseWood').square([[0, -53], [53, -53], [54, -51], [54, -47.6], [51, -45.6], [48.6, -42], [48, -39.4], [45.4, -37.4], [0, -37.4]]); m.square([[0, 37.4], [45.4, 37.4], [48, 39], [48.6, 42], [51, 44], [51, 47.4], [46.4, 47.4], [45.6, 45.6], [0, 45.6]]); for (const x of [-47, 47]) for (const y of [-47, 47]) box(m, [x, y, -54.6], [5.4, 5.4, 2.4], 1); finish(m);
m = make('CaseBrass');
for (const x of [-G, G]) for (const y of [-G, G]) { m.lathe([[0, -37.6], [5, -37.6], [5, -35], [3.6, -33.6], [3.1, -31], [2.7, 0], [3.1, 31], [3.6, 33.6], [5, 35], [5, 37.6], [0, 37.6]], 32, 35, [x, y]); for (const z of [-28, 0, 28]) m.lathe([[3, z - 1.2], [3.9, z - 0.6], [3.9, z + 0.6], [3, z + 1.2]], 32, 50, [x, y]); m.ball([Math.sign(x) * 48.6, Math.sign(y) * 48.6, 50], 3, 24); }
for (const [z, s] of [[-46.2, 51.6], [47.6, 49]]) loop(m, ringOf(square(s, 14), z), 0.8, 240);
for (const x of [-26, 26]) { box(m, [x, -51.6, 45.6], [3, 1, 3.6], 0.5); box(m, [x, -49, 49], [3, 3.4, 0.8], 0.5); box(m, [x, -53.6, -49.6], [3, 1, 3.4], 0.5); for (const z of [43.8, 47.4]) rivet(m, [x, -52.6, z], [0, -1, 0], 0.8); for (const z of [-51.2, -48]) rivet(m, [x, -54.6, z], [0, -1, 0], 0.8); }
for (const x of [-1, 1]) for (const y of [-1, 1]) { box(m, [x * 46.6, y * 51.4, 45.6], [5.6, 0.9, 3.4], 0.5); box(m, [x * 51.4, y * 46.6, 45.6], [0.9, 5.6, 3.4], 0.5); box(m, [x * 48.6, y * 54.2, -49.6], [6, 0.9, 3.2], 0.5); box(m, [x * 54.2, y * 48.6, -49.6], [0.9, 6, 3.2], 0.5); }
box(m, [0, -51.8, 41.6], [6, 1, 8.4], 0.8, 3); for (const [x, z] of [[-4, 47.8], [4, 47.8], [-4, 41], [4, 41]]) rivet(m, [x, -52.8, z], [0, -1, 0], 0.9); { const f = m.v.length; loop(m, t => [2.6 * Math.cos(t * 6.28319), 2.6 * Math.sin(t * 6.28319), 0], 0.9, 40); m.map(f, ([x, y, z]) => [z, -54.6 + x, 36.6 + y]); } finish(m);
m = make('CaseSand').lathe([[square(43, 10), -37.6], [square(42.6, 10), -34.6], [square(30, 6), -30.6], [0, -30.2]], 96, 60); { const f = m.v.length; m.lathe([[square(45.6, 12), 45], [square(45.2, 12), 48.6], [square(37, 6), 50.4], [square(20), 52], [0, 52.4]], 120, 70); m.map(f, ([x, y, z]) => [x, y, z + (z > 49 ? 1.1 * Math.sin(x * 0.16) * Math.cos(y * 0.2) : 0)]); } finish(m);

// 모래에 비스듬히 얹힌 배. +x가 뱃머리이고 갑판의 가운데가 원점이다.
{
	const deck = u => 2.4 * Math.pow(Math.abs(u - 0.45) * 2, 2.2), half = u => Math.max(11 * Math.pow(Math.sin(Math.PI * Math.min(0.2 + u * 0.8, 1)), 0.72), 0.15), keel = u => -13 + 12.4 * Math.pow(Math.max(u - 0.62, 0) / 0.38, 2);
	const H = (u, v, o = 0) => { const a = v * Math.PI / 2, top = deck(u) + 3, k = keel(u); return [-33 + 66 * u - 7 * Math.pow(Math.max(u - 0.7, 0) / 0.3, 2) * (1 - Math.sin(a)), (half(u) + o) * Math.pow(Math.sin(a), 0.62) * (1 - 0.07 * v * v), k + (top - k) * (1 - Math.cos(a)) - o * 0.5 * Math.cos(a)]; };
	const rad = Math.PI / 180, [cr, sr, cp, sp, cy, sy] = [-14, 11, -20].flatMap(d => [Math.cos(d * rad), Math.sin(d * rad)]), big = 1.32;
	const ship = (name, fn) => { m = make('Ship' + name); fn(m); m.map(0, ([x, y, z]) => { [y, z] = [y * cr - z * sr, y * sr + z * cr]; [x, z] = [x * cp - z * sp, x * sp + z * cp]; [x, y] = [x * cy - y * sy, x * sy + y * cy]; return [x * big - 3, y * big + 17, z * big + 74]; }); finish(m); };
	ship('Hull', m => {
		for (const s of [1, -1]) { surface(m, (u, v) => { const p = H(u, v); return [p[0], s * p[1], p[2]]; }, 60, 16, [0, s, -0.2]); surface(m, (u, v) => { const p = H(u, v, -0.7); return [p[0], s * p[1], p[2]]; }, 60, 16, [0, -s, 0.4]); for (const v of [0.5, 0.66, 0.82]) loop(m, t => { const p = H(0.01 + t * 0.97, v, 0.15); return [p[0], s * p[1], p[2]]; }, 0.42, 48, [0, 0, 1], 8); }
		box(m, [-26.4, 0, 9.5], [7.4, 8.6, 5.4], 0.8); box(m, [-26.8, 0, 15.4], [8.4, 9.6, 0.8], 0.5);
		for (const s of [1, -1]) { for (let i = 0; i < 5; i++) rod(m, [-34 + i * 3.7, s * 9, 16], [-34 + i * 3.7, s * 9, 19], 0.45); rod(m, [-34.6, s * 9, 19.2], [-18.8, s * 9, 19.2], 0.6); } rod(m, [-34.6, -9, 19.2], [-34.6, 9, 19.2], 0.6);
	});
	ship('Deck', m => { surface(m, (u, v) => [H(u, 1)[0], (v * 2 - 1) * half(u) * 0.93, deck(u) + 0.6], 40, 6); for (const s of [1, -1]) loop(m, t => { const p = H(0.005 + t * 0.985, 1); return [p[0], s * p[1], p[2] + 0.3]; }, 0.85, 60, [0, 0, 1], 10); });
	ship('Spars', m => {
		m.tube([[29, 0, 5, 1.3], [44, 0, 13, 0.7]], 12, [0, 1, 0], true); m.tube(curve([[-32, 0, -12, 1], [-20, 0, -13.8, 1], [8, 0, -14, 1], [24, 0, -10, 1.1], [31, 0, -1, 1.1], [34, 0, 6, 1.1]], 6), 10, [0, 1, 0], true);
		for (const [x, h, r] of [[-21, 38, 1.1], [-1, 48, 1.4], [17, 40, 1.2]]) { m.tube([[x, 0, 0, r], [x, 0, h * 0.6, r * 0.8], [x, 0, h, r * 0.45]], 12, [1, 0, 0], true); for (const [k, w] of [[0.46, 12], [0.86, 8.5]]) rod(m, [x + 0.9, -w, h * k], [x + 0.9, w, h * k], 0.55); if (x === -1) m.lathe([[0, h * 0.69], [2.6, h * 0.69], [3.3, h * 0.75], [2.9, h * 0.75], [2.4, h * 0.7]], 20, 30, [x, 0]); }
	});
	ship('Sails', m => {
		const both = (f, nu, nv, up) => { surface(m, f, nu, nv, up); surface(m, (u, v) => f(u, v).map((x, i) => x - up[i] * 0.12), nu, nv, up.map(x => -x)); };
		const sail = (x, z0, z1, w0, w1, ph) => both((u, v) => { const tear = v < 0.12 ? 1.6 * Math.pow(Math.abs(Math.sin(u * 9 + ph)), 3) * (0.12 - v) / 0.12 : 0, w = w1 + (w0 - w1) * v, b = Math.sin(Math.PI * Math.min(0.12 + v * 0.88, 1)) * (1 - Math.pow(u * 2 - 1, 2) * 0.75); return [x + 1.6 + 5 * b, (u * 2 - 1) * w, z0 + (z1 - z0) * v + tear * 1.4 + 0.8 * Math.pow(u * 2 - 1, 2) * (1 - v)]; }, 36, 14, [1, 0, 0]);
		sail(-21, 18.5, 32, 7.6, 9, 1); sail(-1, 8, 21.6, 11.4, 12.4, 0.4); sail(-1, 25, 41, 8, 10.6, 2); sail(17, 7.5, 18, 11, 11.8, 2.6); sail(17, 20.6, 34, 7.8, 10, 0);
		both((u, v) => { const a = [19, 0, 34], b = [43, 0, 13.6], c = [25, 0, 9]; return [0, 1, 2].map(i => c[i] * v + (a[i] * (1 - u) + b[i] * u) * (1 - v) + (i === 1 ? 2.6 * Math.sin(Math.PI * u) * Math.sin(Math.PI * v) : 0)); }, 20, 12, [0, -1, 0]);
	});
	ship('Ropes', m => {
		for (const [x, h] of [[-21, 38], [-1, 48], [17, 40]]) for (const s of [1, -1]) for (const o of [-4, 0, 4]) rod(m, [x, s * 0.4, h * 0.88], [x + o - 1, s * 10.4 * (x === -21 ? 0.86 : 1), deck((x + 33) / 66) + 3], 0.17, 6);
		for (const [a, b] of [[[-21, 0, 37], [-1, 0, 46]], [[-1, 0, 47], [17, 0, 39]], [[17, 0, 39], [43.6, 0, 13]], [[-21, 0, 37], [-34, 0, 19]]]) rod(m, a, b, 0.17, 6);
		put(m, m => m.lathe([[a => 4.6 + 1.3 * Math.sin(a * 5) + 0.7 * Math.cos(a * 8), 0], [0, 0.3]], 50, 50), [7, -10.6, -3.4], [0.08, -1, -0.42], [0, 0, 1]);	// 뱃바닥의 깨진 자리
	});
	ship('Flag', m => { for (const k of [1, -1]) surface(m, (u, v) => [-1 - 9 * u, 1.1 * Math.sin(u * 6) * u - (k < 0 ? 0 : 0.15), 44 + 4 * v + (v - 0.5) * -1.2 * u], 16, 3, [0, -k, 0]); });
	ship('Windows', m => { for (const y of [-4.6, 0, 4.6]) box(m, [-34, y, 9.6], [0.5, 1.5, 2], 0.3); for (const s of [1, -1]) for (const x of [-29.6, -23.6]) box(m, [x, s * 8.7, 9.6], [1.5, 0.5, 1.9], 0.3); });
}
// 보물 상자. 뚜껑은 경첩이 원점이고 닫힌 채로 만든다. 여는 것은 게임이 맡는다.
{
	const W = 13, D = 8.4, HH = 9, at = [25, -27, 50.4], [c, s] = polar(1, 20), turn = ([x, y, z]) => [x * c - y * s + at[0], x * s + y * c + at[1], z + at[2]];
	const chest = (name, fn) => { m = make('Chest' + name); fn(m); m.map(0, turn); finish(m); }, band = [-W + 0.3, -4.6, 4.6, W - 0.3];
	const lid = (name, fn) => { m = make('Chest' + name); fn(m); m.map(0, ([x, y, z]) => [x * c - y * s, x * s + y * c, z]); finish(m); };
	console.log('chest hinge', [turn([0, D, HH])].map(([x, y, z]) => [-y, x, z]));
	chest('Box', m => { for (const [p, h] of [[[0, 0, 0.8], [W, D, 0.8]], [[0, D - 0.7, HH / 2], [W, 0.7, HH / 2]], [[0, 0.7 - D, HH / 2], [W, 0.7, HH / 2]], [[W - 0.7, 0, HH / 2], [0.7, D, HH / 2]], [[0.7 - W, 0, HH / 2], [0.7, D, HH / 2]]]) box(m, p, h, 0.4); });
	lid('Lid', m => { m.arch(D - 1, D, -W, W, 0); for (const s of [1, -1]) m.arch(0, D - 0.5, s * W - 0.7, s * W + 0.7, 0); m.map(0, ([x, y, z]) => [x, y - D, z * 0.8]); });
	chest('Bands', m => { for (const x of band) for (const y of [D, -D]) box(m, [x, y, HH / 2], [1.2, 0.5, HH / 2 + 0.2], 0.3); for (const y of [D, -D]) for (const z of [0.8, HH - 0.6]) box(m, [0, y, z], [W + 0.8, 0.5, 0.9], 0.3); for (const x of [W, -W]) for (const z of [0.8, HH - 0.6]) box(m, [x, 0, z], [0.5, D + 0.6, 0.9], 0.3); box(m, [0, -D - 0.8, HH - 1.8], [2, 0.7, 2.2], 0.5); });
	lid('LidBands', m => { for (const x of band) m.arch(D - 0.2, D + 0.7, x - 1.2, x + 1.2, 0); m.map(0, ([x, y, z]) => [x, y - D, z * 0.8]); box(m, [0, -2 * D, 0.4], [W + 0.6, 0.6, 0.8], 0.3); });
	const r = makeRandom(3), coin = (m, at, n, R = 1.9) => put(m, m => m.lathe([[0, 0], [R, 0], [R, 0.6], [R * 0.82, 0.6], [R * 0.78, 0.42], [0, 0.42]], 20, 30), at, n);
	m = make('ChestCoins'); blob(m, [0, 0, HH - 1.6], [W - 1.6, D - 1.4, 3.2], 30); for (let i = 0; i < 70; i++) { const x = r.between(-W + 2.4, W - 2.4), y = r.between(-D + 2, D - 2), q = Math.min((x / W) ** 2 + (y / D) ** 2, 1); coin(m, [x, y, HH - 1.7 + 3.4 * Math.sqrt(1 - q)], unit([r.between(-0.7, 0.7), r.between(-0.9, 0.5), 1])); } m.map(0, turn);
	for (let i = 0; i < 22; i++) { const [x, y] = polar(r.between(12, 18), r.between(150, 350)), X = at[0] + x * 1.05, Y = at[1] + y * 0.75; if (Math.abs(X) < 43 && Y > -43) coin(m, [X, Y, 51 + r.between(0, 0.3)], unit([r.between(-0.2, 0.2), r.between(-0.2, 0.2), 1])); } finish(m);
	for (const [name, spots] of [['Red', [[-6, -2, 12.6], [5, 1, 13]]], ['Green', [[0, -4, 12], [8, -3, 11.2]]], ['Blue', [[-2, 2, 13.4]]]]) chest('Gem' + name, m => spots.forEach(p => m.lathe([[0, p[2] - 1.4], [1.7, p[2]], [1.2, p[2] + 0.9], [0, p[2] + 1]], 8, 10, [p[0], p[1]])));
}
m = make('CaseAnchor'); put(m, anchor, [-31, -26, 60.6], unit([-0.25, -1, 0.35]), [0.25, 0.1, 1]); finish(m);
// 진열장 앞에 걸린 자물쇠. 고리에 걸리는 곳이 원점이다.
const LOCK = [0, -55.6, 36];
m = make('LockShackle'); pipe(m, [[-5.6, -55.6, 26], [-5.6, -55.6, 31], [-4.4, -55.6, 35], [0, -55.6, 37], [4.4, -55.6, 35], [5.6, -55.6, 31], [5.6, -55.6, 26]], 1.35, 16, 8, [0, 1, 0]); finish(m, LOCK);
m = make('LockBody'); m.lathe([[0, -3.4], [square(9.4, 5), -3.4], [square(10.4, 5), -2.4], [square(10.4, 5), 2.4], [square(9.4, 5), 3.4], [square(7.6, 5), 3.4], [square(7.2, 5), 2.8], [0, 2.8]], 80, 30); m.map(0, ([x, y, z]) => [x, -55.8 - z, 19.6 + y * 0.84]); for (const x of [-8, 8]) for (const z of [13, 26.4]) rivet(m, [x, -59, z], [0, -1, 0], 0.9); { const g = m.v.length; m.lathe([[2.6, 2.6], [4.4, 2.6], [4.4, 3.7], [2.6, 3.7]], 40, 30); m.map(g, ([x, y, z]) => [x, -55.8 - z, 20 + y]); } finish(m, LOCK);
m = make('LockKeyhole'); put(m, m => { blob(m, [0, 0.8, 0], [1.7, 1.7, 0.6], 18); box(m, [0, -1.8, 0], [0.8, 2, 0.5], 0.2); }, [0, -58.8, 20], [0, -1, 0], [0, 0, 1]); finish(m, LOCK);

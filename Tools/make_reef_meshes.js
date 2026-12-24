// 산호초 큐브의 모델을 만든다: node Tools/make_reef_meshes.js <출력 폴더>
// 단위와 방향은 make_garden_meshes.js와 같다. 외장(SM_Reef_Case*)은 실제의 다섯 배로 저장한다.
const { Mesh, polar } = require('./mesh.js');
Mesh.out = process.argv[2];
require('fs').mkdirSync(Mesh.out, { recursive: true });
const { makeRandom, curve, leaf, lobes, blob } = require('./nature.js');
const { sheet, scallop, snail, starfish } = require('./sea.js');
const rng = makeRandom(41), { random, between } = rng;
const make = name => new Mesh('SM_Reef_' + name);
let m;

// 부품. 파란 부품은 끝이 뾰족하고 노란 부품은 둥글다.
m = make('PartScallop'); scallop(m, 44, 24, 0.7); m.save();
m = make('PartSeahorse').tube(curve([[0, 34, -26, 5], [0, 22, -30, 7], [0, 6, -34, 14], [0, -8, -22, 13], [0, -12, -4, 19], [0, -6, 12, 14], [0, 4, 26, 9], [0, 4, 38, 5], [0, 0, 50, 0.6]], 6), 20, [1, 0, 0], true);
for (let i = 0; i < 5; i++) blob(m, [0, -26 + i * 2.4 + (i === 0 ? 8 : 0), -34 + i * 11], [3, 8, 4.5], 10); for (const s of [1, -1]) { blob(m, [s * 11, 4, -36], [4, 4.5, 4.5], 14); blob(m, [s * 17, -14, -4], [11, 3, 9], 14); } m.save();
m = make('PartStarfish'); starfish(m, 48, 19).save();
m = make('PartClownfish').lathe(curve([[0, -34], [10, -28], [25, -8], [29, 10], [23, 30], [11, 42], [0, 45]], 5).map(([r, z]) => [Math.max(r, 0), z]), 40, 45);
for (const z of [-14, 16]) { const r = z < 0 ? 22.5 : 29.4; m.lathe([[r - 2, z - 5], [r + 1.6, z - 4], [r + 2, z + 4], [r - 3, z + 5]], 40, 40); }
for (const s of [1, -1]) { blob(m, [s * 13, 0, -42], [13, 5, 9], 18); blob(m, [s * 32, 4, 6], [13, 4, 10], 16); blob(m, [s * 15, 14, 32], [6, 6, 6], 14); } blob(m, [0, 27, 2], [4, 13, 18], 16); m.save();
m = make('PartCoral').tube([[0, 0, -48, 15], [0, 0, -20, 12], [0, 0, 14, 9], [0, 0, 50, 0.8]], 24, [1, 0, 0], true);
for (const [a, z, r, h] of [[10, -34, 34, -6], [130, -30, 36, 0], [250, -26, 34, 6], [70, -8, 27, 22], [190, -4, 26, 26], [310, -10, 27, 20]]) { const [x, y] = polar(r, a); m.tube(curve([[0, 0, z, 9], [x * 0.7, y * 0.7, z + 7, 7], [x, y, h, 5.5]], 4), 14, [1, 0, 0.1], true); m.ball([x, y, h + 1], 6.6, 14); } m.save();
m = make('PartJellyfish').lathe([[0, 8], [22, 6], [30, -2], [lobes(8, 45, 0.12), -8], [lobes(8, 46, 0.1), -2], [42, 14], [32, 30], [17, 40], [0, 43]], 72, 50);
for (let i = 0; i < 8; i++) { const [x, y] = polar(i % 2 ? 30 : 16, i * 45), w = i % 2 ? 1 : -1; m.tube(curve([[x, y, 4, 5.5], [x + 4 * w, y - 3 * w, -14, 5], [x - 3 * w, y + 3 * w, -30, 4.4], [x + 2 * w, y, -46, 3]], 4), 10, [1, 0, 0.1], true); } m.save();

// 외장. +x가 앞, z가 위이다.
const S = 5;
// 어항. 유리는 바깥 한 겹이고 입구는 따로 두른다.
const wall = Array.from({ length: 25 }, (_, i) => { const z = -47 + i * 4; return [Math.sqrt(68 * 68 - z * z), z]; });
m = make('CaseBowl').lathe([[0, -50], [44, -50], [47.6, -48.6], ...wall], 96, 60); m.scaled(S).save();
m = make('CaseRim'); { const N = 96, P = Array.from({ length: N + 1 }, (_, i) => [...polar(47.6, i * 360 / N), 49.4, 1.5]); m.tube(P, 14, [0, 0, 1]); } m.scaled(S).save();
m = make('CaseSand').lathe([[0, -49], [45, -49], [51, -44], [a => 53.6 + 0.4 * Math.sin(a * 5), a => 0], [0, -40]].map(([r, z]) => [r, typeof z === 'function' ? -41.4 : z]), 96, 50); m.lathe([[25, -42], [24, -33], [22, -30.4], [0, -30.4]], 10, 30); m.scaled(S).save();
m = make('CaseRocks'); for (let i = 0; i < 26; i++) { const [x, y] = polar(between(33, 51), i * 14 + between(-4, 4)), r = between(2.2, 5.4), from = m.v.length; m.lathe(Array.from({ length: 9 }, (_, k) => { const b = Math.PI * (k / 8 - 0.5); return [q => Math.cos(b) * (1 + 0.13 * Math.sin(q * 3 + i) + 0.07 * Math.sin(q * 5 + i * 2)), Math.sin(b)]; }), 16, 28).map(from, ([p, q, z]) => [x + p * r, y + q * r, -40.6 + z * r * 0.7]); } m.scaled(S).save();
// 큐브와 어항을 함께 꾸미는 큰 것들. 뿌리가 원점이고 위로 자란다. 높이는 13쯤이고 외장처럼 다섯 배로 저장한다.
// 가지산호. 굵고 매끈한 가지 몇 개가 서로 다른 높이에서 갈라져 위로 휘어 오르고 끝은 둥글다. 한 점에서 부채처럼 갈라지면 손처럼 보인다.
// 가지마다 [x, y, z, 굵기]의 점을 적는다. 끝만 다른 색으로 칠하면 손톱처럼 보이므로 한 색이다.
const coral = (name, limbs) => {
	const out = make(name);
	for (const limb of limbs) out.tube(curve(limb, 7), 20, [0, 1, 0.02], true);
	out.lathe([[2.6, -0.2], [2.3, 0.25], [1.6, 0.8], [1.1, 1.7]], 32, 80).scaled(S).save();
};
coral('BigCoral', [
	[[0, 0, -0.4, 1.25], [0.3, 0, 3, 1.02], [-0.2, 0.2, 6.5, 0.9], [0.5, 0.3, 10, 0.8], [0.3, 0.3, 13, 0.86]],
	[[0.2, 0, 2.2, 0.95], [2.6, 0.6, 3.6, 0.85], [5, 1, 5.6, 0.78], [5.7, 1.1, 8.9, 0.84]],
	[[0, 0.1, 4.2, 0.9], [-2.4, -0.5, 5.4, 0.82], [-4.4, -0.9, 7.4, 0.75], [-4.7, -1, 10.8, 0.82]],
	[[4.2, 0.9, 4.8, 0.72], [6.6, 0.4, 5, 0.68], [8.3, 0, 6.4, 0.74]],
	[[-3.4, -0.7, 6.2, 0.7], [-5.8, -0.4, 6.1, 0.66], [-7.4, 0, 7.4, 0.72]],
	[[0, 0.2, 7.4, 0.74], [1.9, -0.7, 8.6, 0.68], [3.1, -1.2, 11, 0.74]]]);
coral('BigCoralLow', [
	[[0, 0, -0.4, 1.2], [-0.4, 0, 2.2, 1], [-1.9, 0.3, 4.8, 0.88], [-2.1, 0.4, 8.6, 0.88]],
	[[-0.2, 0, 1.6, 0.95], [2.2, 0.5, 2.9, 0.85], [4, 0.8, 4.9, 0.78], [4.1, 0.9, 7.6, 0.84]],
	[[-1.3, 0.2, 3.6, 0.82], [-4, -0.5, 4, 0.74], [-5.7, -0.7, 6, 0.8]],
	[[3.1, 0.6, 3.6, 0.74], [5.6, 0, 3.5, 0.68], [7.1, -0.3, 4.9, 0.74]],
	[[-1.9, 0.3, 5.4, 0.74], [-0.2, -0.6, 6.3, 0.68], [0.8, -0.9, 8, 0.74]]]);
// 잎산호. 물결치는 얇은 잔이 겹겹이 벌어진다.
m = make('BigLeaf'); for (const [k, h, waves, turn] of [[1, 3.8, 7, 0], [0.72, 5.6, 6, 0.6], [0.42, 6.8, 5, 1.7]]) { const cup = d => (u, v) => { const a = u * 2 * Math.PI, w = v * v, r = 0.6 + (5.6 * k) * Math.pow(v, 0.8) + 0.55 * k * Math.sin(waves * a + turn) * w - d; return [r * Math.cos(a), r * Math.sin(a), h * Math.pow(v, 1.35) + 0.75 * Math.sin(waves * a + turn + 1.2) * w + d]; }; sheet(m, cup(0), 96, 14, [0, 0, -1]); sheet(m, cup(0.16), 96, 14); } m.scaled(S).save();
// 부채산호. 골이 얕게 진 도톰한 부채 한 장이다. y를 따라 넓게 서고 앞은 +x이다.
m = make('BigFan'); { const N = 48, R = a => 6.3 * (1 + 0.05 * Math.cos(a * 7)); for (const f of [1, -1]) sheet(m, (u, v) => { const a = (u - 0.5) * 3.5, r = R(a) * v; return [f * (0.45 + 0.28 * Math.cos(a * 14) * v) * Math.sqrt(1 - v * v * 0.9) + 0.6 * v * v * Math.sin(a * 1.5), Math.sin(a) * r, 2.2 + Math.cos(a) * r + 1.6 * v]; }, N, 12, [f, 0, 0]); m.tube(curve([[0, 0, -0.4, 0.9], [0, 0, 1.4, 0.65], [0, 0, 4, 0.5]], 4), 16, [1, 0, 0.02], true); } m.scaled(S).save();
// 매끈한 바위 세 개와, 뿌리에서 흩어져 자라는 해초
m = make('BigRock'); blob(m, [0, 0, 0.9], [3.9, 3.2, 2.3], 24); blob(m, [3.6, 2.1, 0.4], [2.2, 1.9, 1.4], 20); blob(m, [-2.2, 3.4, 0.2], [1.6, 1.7, 1.0], 18); m.scaled(S).save();
m = make('BigWeed'); for (const [d, off, h, w] of [[10, 0.4, 14, 1.5], [80, 1.5, 10.5, 1.4], [150, 1.7, 12, 1.4], [215, 1.4, 8, 1.3], [285, 1.7, 11, 1.4], [340, 2, 7, 1.2]]) { const [x, y] = polar(off, d); for (const f of [1, -1]) sheet(m, (u, v) => { const turn = (d + v * 110) * Math.PI / 180, b = (u - 0.5) * w * Math.pow(Math.sin(Math.PI * Math.min(0.1 + v * 0.9, 1)), 0.55), out = 2.4 * v * v + 0.7 * Math.sin(v * 7 + d); const [c, s] = polar(1, d); return [x + c * out + Math.cos(turn) * b, y + s * out + Math.sin(turn) * b, v * h - 0.2]; }, 2, 20, [f * Math.cos((d + 90) * Math.PI / 180), f * Math.sin((d + 90) * Math.PI / 180), 0]); } m.scaled(S).save();
// 헤엄치는 해마. 위로 서고 +x가 앞이다. 가운데가 원점이다.
m = make('BigSeahorse').tube(curve([[1.2, 0, -3.9, 0.2], [0.5, 0, -3.5, 0.26], [0.9, 0, -4.6, 0.32], [-0.2, 0, -4.9, 0.42], [-1, 0, -3.6, 0.58], [-0.6, 0, -1.6, 0.95], [0.3, 0, 0.2, 1.3], [0, 0, 2, 1], [-0.3, 0, 3.3, 0.75], [0.4, 0, 4.4, 0.95], [1.3, 0, 4.4, 0.72], [2.3, 0, 3.95, 0.36], [3, 0, 3.6, 0.36]], 6), 18, [0, 1, 0], true); for (const [x, z] of [[-0.2, 5.5], [-0.8, 4.9], [-1.1, 4]]) blob(m, [x, 0, z], [0.45, 0.22, 0.45], 10); blob(m, [-1.5, 0, 0.5], [0.8, 0.14, 1.2], 14); m.scaled(S).save();
m = make('BigSeahorseEyes'); for (const s of [1, -1]) m.ball([0.75, s * 0.72, 4.65], 0.26, 12); m.scaled(S).save();
// 속이 빈 대롱 모양의 해면. 안쪽은 따로 짙게 칠한다.
const tubes = (name, list) => { const out = make(name), hole = make(name + 'Mouth'); for (const [d, off, r, h, k] of list) { const [x, y] = polar(off, d), [c, s] = polar(k, d); const lean = ([p, q, z]) => [x + p + c * z * (0.6 + z * 0.04), y + q + s * z * (0.6 + z * 0.04), z]; let a = out.v.length; out.lathe([[r * 0.72, -0.3], [r * 0.8, h * 0.3], [r * 0.92, h * 0.7], [r * 1.1, h * 0.93], [r * 1.08, h], [r * 0.9, h * 1.02], [r * 0.74, h * 0.96], [r * 0.66, h * 0.86]], 28, 70).map(a, lean); a = hole.v.length; hole.lathe([[0, h * 0.86], [r * 0.68, h * 0.87]].reverse(), 28, 40).map(a, lean); } out.scaled(S).save(); hole.scaled(S).save(); };
tubes('BigTubes', [[0, 0.4, 1.9, 10.5, 0.02], [75, 3, 1.6, 7.6, 0.14], [160, 3.1, 1.5, 6, 0.2], [235, 2.9, 1.7, 8.4, 0.13], [310, 3.2, 1.35, 4.8, 0.22]]);
tubes('BigFingers', [[20, 0.3, 1.25, 9, 0.04], [100, 2.1, 1.15, 7.2, 0.2], [185, 2.2, 1.2, 8, 0.17], [265, 2.1, 1.05, 5.4, 0.26], [335, 2.3, 1.1, 6.6, 0.22]]);
m = make('BigStarfish'); starfish(m, 5.6, 1.6).map(0, ([x, y, z]) => [x, y, z + 0.4]).scaled(S).save();
m = make('BigScallop'); scallop(m, 4.4, 2.2).map(0, ([x, y, z]) => [x, y, z + 0.1]).scaled(S).save();
m = make('BigSnail'); snail(m, 3.6).scaled(S).save();
m = make('BigTurtle'); for (const [a, l] of [[38, 4.6], [-38, 4.6], [145, 3.4], [-145, 3.4]]) { const [x, y] = polar(3, a), [p, q] = polar(l * 0.5, a + (a > 0 ? 12 : -12)), from = m.v.length; blob(m, [0, 0, 0], [l * 0.62, 1.15, 0.45], 16); const [c, s] = polar(1, a + (a > 0 ? 12 : -12)); m.map(from, ([u, v, z]) => [x + p + u * c - v * s, y + q + u * s + v * c, z + 0.8]); } blob(m, [5.5, 0, 1.7], [1.7, 1.35, 1.25], 18); blob(m, [0, 0, 1], [4.4, 3.7, 0.9], 28); m.scaled(S).save();
m = make('BigTurtleShell').lathe([[lobes(12, 4.2, 0.05), 1], [lobes(12, 4, 0.05), 1.7], [3.3, 2.7], [2, 3.5], [0, 3.8]], 72, 60).map(0, ([x, y, z]) => [x * 1.05, y * 0.88, z]); m.scaled(S).save();
// 돌 블록에 새긴 무늬. 블록의 겉면이 z = 0이다.
const carved = (name, cut) => { m = make(name); m.lathe([[5.4, -0.2], [5.4, 0.35], [5.7, 0.6], [6.4, 0.6], [6.7, 0.35], [6.7, -0.2]].reverse(), 64, 40); cut(m); m.scaled(S).save(); };
carved('CarveSnail', m => snail(m, 4.6, 0.3)); carved('CarveScallop', m => scallop(m, 4.3, 0.9)); carved('CarveStar', m => starfish(m, 4.6, 0.7));
// 떠다니는 해파리. 갓의 가운데가 원점이고 다리는 아래로 늘어진다.
m = make('JellyBell').lathe([[0, 1.4], [2, 1], [3.4, -0.4], [lobes(8, 4.4, 0.08), -1.6], [lobes(8, 4.7, 0.07), -0.9], [4.4, 0.8], [3.4, 2.6], [1.8, 3.7], [0, 4]], 72, 70); m.scaled(S).save();
m = make('JellyHeart'); for (let i = 0; i < 4; i++) blob(m, [...polar(1.05, i * 90 + 45), 1.9], [0.85, 0.85, 0.6], 14); m.scaled(S).save();
m = make('JellyArms'); for (let i = 0; i < 8; i++) { const a = i * 45, r = i % 2 ? 3 : 1.5, l = i % 2 ? 9 : 7, w = i % 2 ? 1 : -1, [x, y] = polar(r, a); m.tube(curve([[x, y, 0, 0.3], [x + 0.7 * w, y - 0.5 * w, -l * 0.3, 0.27], [x - 0.6 * w, y + 0.6 * w, -l * 0.65, 0.2], [x + 0.4 * w, y, -l, 0.07]], 6), 8, [1, 0, 0.1], true); } m.scaled(S).save();
// 어항의 큐브 위에 얹는 모래 언덕
m = make('CaseMound').lathe([[24, 0], [23, 1.6], [17, 3.4], [9, 4.6], [0, 5]], 72, 50); m.map(0, ([x, y, z]) => [x * (1 + 0.03 * Math.sin(y * 0.4)), y * (1 + 0.04 * Math.sin(x * 0.35)), z]).scaled(S).save();
// 바닥에 뿌리를 두고 흔들리는 해초. 뿌리가 원점이고 위로 자란다.
m = make('CaseKelp'); for (const [d, h, w] of [[0, 62, 5], [120, 50, 4.4], [240, 56, 4.6]]) { const N = 22, [x, y] = polar(2, d), at = (t, s) => { const b = w / 2 * Math.pow(Math.sin(Math.PI * Math.min(t * 0.9 + 0.08, 1)), 0.6), turn = d + t * 150, [c, e] = polar(1, turn), sway = 3 * Math.sin(t * 6 + d); return [x + c * b * s + sway * t, y + e * b * s + sway * t * 0.6, t * h]; }, n = t => { const [c, e] = polar(1, d + t * 150 + 90); return [c, e, 0.2]; }; for (let i = 0; i < N; i++) { const p = i / N, q = (i + 1) / N, Q = [at(p, -1), at(p, 1), at(q, 1), at(q, -1)]; m.quad(Q, [n(p), n(p), n(q), n(q)]); const o = Q.map(([a, b, c]) => [a - n(p)[0] * 0.3, b - n(p)[1] * 0.3, c]); m.quad(o, [n(p), n(p), n(q), n(q)].map(v => v.map(u => -u))); } } m.scaled(S).save();
// 어항을 도는 물고기. 헤엄치는 쪽이 +x이다.
m = make('CaseFish'); m.tube(curve([[-4.6, 0, 0, 0.7], [-2, 0, 0, 1.9], [1.2, 0, 0, 2.7], [4, 0, 0, 2], [5.8, 0, 0, 0.8]], 5), 18, [0, 1, 0], true).map(0, ([x, y, z]) => [x, y * 0.6, z]);
{ const from = m.v.length; for (const s of [1, -1]) leaf(m, [-4.4, 0, 0], 180 + s * 28, 4.4, 3, () => 0, { cup: 0, tip: -0.2 }); leaf(m, [-1.6, 2.2, 0], 62, 4, 2.4, () => 0, { cup: 0, tip: -0.2 }); leaf(m, [0, -2.2, 0], -120, 3, 2, () => 0, { cup: 0, tip: -0.2 }); m.map(from, ([x, y, z]) => [x, -z, y]); for (const s of [1, -1]) leaf(m, [1.6, s * 1.3, -0.4], s * 130, 3.2, 2, () => 0, { cup: 0, tip: -0.2 }); } m.scaled(S).save();
m = make('CaseFishBands'); for (const [x, r] of [[-2.6, 1.72], [0.7, 2.68], [3.7, 2.16]]) { const from = m.v.length; m.lathe([[r - 0.3, -0.5], [r + 0.1, -0.42], [r + 0.1, 0.42], [r - 0.3, 0.5]], 28, 40).map(from, ([p, q, z]) => [x + z, p * 0.62, q]); } for (const s of [1, -1]) m.ball([4.6, s * 0.98, 0.5], 0.42, 10); m.scaled(S).save();
m = make('CaseBubble').ball([0, 0, 0], 1, 28); m.scaled(S).save();

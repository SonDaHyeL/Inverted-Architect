// 큰 나무 큐브의 모델을 만든다: node Tools/make_tree_meshes.js <출력 폴더>
// 단위와 방향은 make_garden_meshes.js와 같다. 외장(SM_Tree_Case*)은 실제의 다섯 배로 저장한다. 큐브는 위아래로 두 칸 더 길다.
const { Mesh, polar } = require('./mesh.js');
Mesh.out = process.argv[2];
require('fs').mkdirSync(Mesh.out, { recursive: true });
const { makeRandom, curve, leaf, lobes, blob, meadow, pebbles } = require('./nature.js');
const rng = makeRandom(41), { random, between } = rng;
const make = name => new Mesh('SM_Tree_' + name);
let m;
const smooth = (points, steps = 5) => curve(points, steps).map(([r, z]) => [Math.max(r, 0), z]);

// 부품. 파란 부품은 끝이 뾰족하고 노란 부품은 둥글다.
m = make('PartAcorn').lathe(smooth([[0, -46], [8, -44], [26, -30], [33, -8], [33, 8]]), 48, 40); m.lathe(smooth([[30, 4], [42, 6], [43, 14], [34, 28], [16, 36], [0, 38]]), 48, 40);
for (let k = 0; k < 4; k++) for (let i = 0; i < 16 - k * 3; i++) { const [x, y] = polar([41, 37, 29, 19][k], (i + k / 2) * 360 / (16 - k * 3)); blob(m, [x, y, [11, 20, 28, 33][k]], [6, 6, 5], 10); } m.tube([[0, 0, 36, 5], [2, 0, 48, 4]], 12); m.save();
m = make('PartLeaf').lathe([[0, -50], [4, -50], [4, -34], [lobes(5, 24, 0.25), -30], [lobes(5, 40, 0.3), -10], [lobes(5, 36, 0.3), 8], [lobes(5, 20, 0.3), 30], [0, 50]], 80, 35);
for (let i = 0; i < 5; i++) { const [x, y] = polar(1, i * 72); m.tube(curve([[x * 14, y * 14, -34, 2.5], [x * 41, y * 41, -9, 2.5], [x * 20, y * 20, 30, 1.6], [0, 0, 49, 1]], 5), 8, [-y, x, 0]); } m.save();
m = make('PartLadybug'); blob(m, [0, 0, -14], [43, 46, 34], 48); blob(m, [0, 40, -10], [20, 14, 16], 24); m.tube([[0, 34, 14, 1.8], [0, 4, 21, 1.8], [0, -36, 6, 1.8]], 8);
for (const s of [1, -1]) { for (const [x, y, z, r] of [[18, 16, 15, 9], [28, -10, 10, 9], [13, -26, 12, 8]]) blob(m, [s * x, y, z], [r, r, 5], 16); m.tube([[s * 8, 48, 0, 2], [s * 16, 50, 16, 2], [s * 17, 49, 22, 4]], 8); } m.save();
m = make('PartWoodpecker').lathe(smooth([[0, -50], [7, -44], [18, -24], [24, -4], [18, 12], [17, 20], [15, 28], [5, 33], [0, 50]]), 40, 45); for (const s of [1, -1]) { blob(m, [s * 20, 0, -12], [8, 15, 24], 18); blob(m, [s * 14, 8, 23], [4, 4, 4], 10); } blob(m, [0, -13, 28], [5, 12, 11], 16); m.save();
m = make('PartBlossom').lathe([[0, -50], [5, -50], [5, -36], [18, -32], [26, -22], [lobes(5, 31, 0.1), -10], [lobes(5, 33, 0.12), 6], [lobes(5, 24, 0.2), 28], [0, 50]], 80, 40);
for (let i = 0; i < 5; i++) { const [x, y] = polar(24, i * 72 + 36); blob(m, [x, y, -22], [9, 9, 15], 12); } m.save();
m = make('PartApple').lathe(smooth([[0, -34], [12, -40], [28, -36], [42, -10], [44, 10], [34, 28], [16, 32], [4, 24], [0, 22]]), 56, 45).tube(curve([[0, 0, 22, 4], [2, 0, 36, 3.4], [7, 0, 48, 4]], 4), 12); blob(m, [22, 0, 40], [16, 8, 3.4], 20); m.save();

// 모든 면의 바탕: 이끼 풀, 조약돌, 떨어진 잎
meadow(make('Grass'), rng, { count: 1050 }).save();
pebbles(make('Pebbles'), rng, 24).save();
m = make('Litter'); for (let i = 0; i < 34;) { const x = between(-27.5, 27.5), y = between(-27.5, 27.5); if (Math.hypot(x, y) < 24) continue; leaf(m, [x, y, 1.2], random() * 360, between(2.2, 3.4), between(1.3, 1.9), (h => t => h * Math.sin(t * 2.6))(between(0.2, 0.6)), { n: 5, tip: 0.1 }); i++; } m.save();

// 1 도토리 나무의 싹. 뿌리가 원점이고 +x로 자란다.
m = make('AcornNut').tube([[2.6, 0, 0.9, 1.1], [4.4, 0, 1, 1.75], [6, 0, 1, 1.5], [7.6, 0, 0.9, 0.5]], 16, [0, 0, 1], true).map(0, ([x, y, z]) => [x, y, 0.3 + z * 0.62]); m.save();
m = make('AcornCap'); blob(m, [2.6, 0, 1], [1.7, 2.2, 1.05], 18); m.tube([[0, 0, 0.7, 0.35], [1.6, 0, 0.9, 0.35]], 8, [0, 0, 1]); m.save();
m = make('AcornLeaf'); leaf(m, [0.6, 0.6, 0.8], 40, 7, 3, t => 0.6 * Math.sin(t * 2.5)); leaf(m, [0.6, -0.6, 0.8], -40, 7, 3, t => 0.6 * Math.sin(t * 2.5)); m.save();
// 2 새잎이 달린 가지
m = make('Twig').tube(curve([[0, 0, 0.7, 0.5], [6, 0.5, 1, 0.4], [14, 0, 1.1, 0.22]], 5), 9, [0, 0, 1], true); m.save();
m = make('TwigLeaves'); for (const [x, d, l] of [[3, 52, 5.6], [4.4, -50, 5.8], [7, 46, 5.2], [8.4, -44, 5], [11, 38, 4], [12, -36, 3.8], [13.6, 0, 3.6]]) leaf(m, [x, 0.3, 1.1], d, l, l * 0.5, t => 0.5 * Math.sin(t * 2.5), { tip: 0.1 }); m.save();
// 3 무당벌레. 머리가 +x이다.
m = make('BugShell'); blob(m, [0, 0, 0.7], [2.9, 2.6, 1.2], 24); m.save();
m = make('BugSpots'); blob(m, [2.7, 0, 0.75], [1.2, 1.3, 0.75], 16); m.bar([-2.7, 0], [2, 0], 0.22, 0.22, 1.5, 1.95); for (const s of [1, -1]) { for (const [x, y, z] of [[1.1, 1.2, 1.62], [-0.6, 1.5, 1.6], [-1.6, 0.8, 1.5]]) blob(m, [x, s * y, z], [0.55, 0.55, 0.22], 10); for (const x of [1.4, 0, -1.4]) m.tube([[x, s * 2.2, 0.5, 0.2], [x * 1.2, s * 3.3, 0.2, 0.18]], 6, [0, 0, 1]); m.tube([[3.5, s * 0.5, 0.9, 0.12], [4.7, s * 1.1, 1.1, 0.1]], 6, [0, 0, 1]); } m.save();
// 4 딱따구리. 구멍 쪽(-x)을 쪼며, 꼬리가 +x이다.
m = make('PeckerBody').tube(curve([[1.8, 0, 1, 0.9], [4, 0, 1, 1.5], [7, 0, 0.9, 1.8], [10.4, 0, 0.8, 0.8], [13, 0, 0.7, 0.3]], 4), 14, [0, 0, 1], true).map(0, ([x, y, z]) => [x, y, 0.25 + z * 0.68]); for (const s of [1, -1]) leaf(m, [4.4, s * 1.1, 1.3], s * 9, 6.6, 2.1, t => 0.3 * Math.sin(t * 3), { tip: 0.2, cup: 0.1 }); leaf(m, [10, 0, 0.8], 0, 5.4, 1.8, () => 0, { tip: 0, cup: 0 }); m.save();
m = make('PeckerHead'); blob(m, [2, 0, 1.15], [1.6, 1.3, 0.9], 18); leaf(m, [1.6, 0.6, 1.4], 40, 3.2, 1.6, t => 0.3 * t, { cup: 0 }); m.save();
m = make('PeckerBeak').tube([[0.9, 0, 0.95, 0.5], [-1.8, 0, 0.9, 0.1]], 10, [0, 0, 1], true); for (const s of [1, -1]) blob(m, [1.8, s * 0.95, 1.55], [0.34, 0.34, 0.34], 8); m.save();
// 5 벚꽃. 꽃자루의 밑이 원점이고 꽃은 8만큼 떨어져 핀다.
m = make('BlossomStem').tube(curve([[0, 0, 0.6, 0.35], [4, 0.6, 0.8, 0.3], [8, 0, 0.8, 0.3]], 4), 8, [0, 0, 1], true); leaf(m, [2, 0.3, 0.8], -48, 4.6, 2, t => 0.5 * Math.sin(t * 2.4)); m.save();
m = make('BlossomPetals'); for (let i = 0; i < 5; i++) leaf(m, [8 + polar(0.7, i * 72)[0], polar(0.7, i * 72)[1], 1], i * 72, 4.9, 4.1, t => 0.7 * Math.sin(t * 2), { tip: -0.25, cup: 0.12, n: 8 }); m.save();
m = make('BlossomHeart'); blob(m, [8, 0, 1.3], [0.9, 0.9, 0.5]); for (let i = 0; i < 10; i++) { const [x, y] = polar(2, i * 36); m.tube([[8, 0, 1.3, 0.08], [8 + x, y, 1.8, 0.08], [8 + x, y, 1.8, 0.24]], 5, [0, 0, 1]); } m.save();
// 6 사과
m = make('AppleBody'); { const f = m.v.length; m.lathe(smooth([[0, -3.4], [1.4, -3.9], [3.4, -2.8], [4.2, 0], [3.8, 2.2], [1.8, 3], [0, 2.4]]), 32, 45).map(f, ([x, y, z]) => [7.6 - z, y, 0.95 + x * 0.24]); } m.save();
m = make('AppleLeaf').tube(curve([[0, 0, 0.7, 0.42], [3, 0.3, 0.9, 0.36], [5.2, 0, 1, 0.32]], 4), 8, [0, 0, 1], true); leaf(m, [2.4, 0.2, 0.9], 52, 6, 3, t => 0.6 * Math.sin(t * 2.5), { tip: 0.1 }); m.save();
m = make('AppleShine'); blob(m, [6.4, -1.8, 1.72], [1, 0.6, 0.22]); m.save();

// 외장. +x가 앞, z가 위이다. 몸통은 z가 -50에서 50까지이다.
const S = 5;
// 풀 덮인 둔덕과 네 모서리를 타고 오르는 밑동
m = make('CaseMound').lathe([[0, -74], [a => 66 + 3 * Math.sin(a * 3) + 2 * Math.sin(a * 7), -74], [a => 67 + 3 * Math.sin(a * 3) + 2 * Math.sin(a * 7), -70], [a => 60 + 3 * Math.sin(a * 3 + 1), -65], [a => 50 + 2 * Math.sin(a * 5), -59], [38, -54.5], [0, -53]], 96, 50).scaled(S).save();
m = make('CaseTurf'); for (let i = 0; i < 900; i++) { const a = random() * 360, r = between(33, 64), z = r > 60 ? -67 : r > 50 ? -59 - (r - 50) * 0.7 : -54 - (r - 33) * 0.27; leaf(m, [...polar(r, a), z], random() * 360, between(1.8, 3.4), between(0.8, 1.3), (h => t => h * t * (1.6 - 0.6 * t))(between(3, 6)), { n: 3, tip: 0.2, cup: 0.1 }); } m.scaled(S).save();
m = make('CaseTrunk');
for (const [cx, cy] of [[1, 1], [1, -1], [-1, 1], [-1, -1]]) {
	const c = 34, w = (k, a) => between(-a, a);
	for (let k = 0; k < 5; k++) { const [ox, oy] = polar(k ? 3.6 : 0, k * 90 + 30), p = k * 1.3; m.tube(curve([[cx * (c + 24 + k * 2.4) * (k % 2 ? 1 : 0.82), cy * (c + 24 - k * 2) * (k % 2 ? 0.78 : 1), -71, 1.4], [cx * (c + 12), cy * (c + 12), -64, 3.4], [cx * (c + 3) + ox, cy * (c + 3) + oy, -48, 3.7], [cx * (c + 1.4) + ox * Math.cos(p), cy * (c + 1.4) + oy, -15 + w(k, 5), 3.1], [cx * (c + 1.6) + ox, cy * (c + 1.6) + oy * Math.cos(p), 20 + w(k, 5), 3], [cx * (c + 1) + ox * 0.8, cy * (c + 1) + oy * 0.8, 50, 3.6], [cx * (c - 8 + k * 3), cy * (c - 6 - k * 2), 64, 3], [cx * (c - 16 + k * 9), cy * (c - 20 + ((k * 7) % 5) * 7), 80, 1.2]], 5), 11, [cy, -cx, 0.05], true); }
}
m.scaled(S).save();
// 가지가 만나는 꼭대기의 나무 테두리
m = make('CaseCrown').square([[30.5, 51], [36, 51], [38, 53], [37, 57], [33, 58], [30.5, 56], [30.5, 51]]); m.scaled(S).save();
// 모서리를 타는 담쟁이
m = make('CaseIvy'); for (const [cx, cy] of [[1, 1], [1, -1], [-1, 1], [-1, -1]]) for (let i = 0; i < 46; i++) { const t = i / 46, a = t * 1200 + cx * 60 + cy * 30, [x, y] = polar(6.6, a); leaf(m, [cx * 35.5 + x, cy * 35.5 + y, -50 + t * 96], a + between(-60, 60), between(3, 4.6), 3, t => 1.4 * Math.sin(t * 2.4), { tip: 0, n: 5 }); } m.scaled(S).save();
// 우듬지의 잎 뭉치 하나와 그 위의 꽃과 열매. 가운데가 원점이고 반지름은 약 20이다.
m = make('CaseCanopy'); blob(m, [0, 0, 0], [15.5, 15.5, 13], 24); for (let i = 0; i < 430; i++) { const u = 1 - 2 * (i + 0.5) / 430, a = i * 137.508, k = Math.sqrt(1 - u * u), [x, y] = polar(k, a), r = between(14, 17.5); leaf(m, [x * r, y * r, u * r * 0.84], a + between(-40, 40), between(4.5, 7), between(3, 4.2), (h => t => h * t)(u * 5 + between(-1.4, 1.4)), { n: 4, tip: 0, cup: 0.15 }); } m.scaled(S).save();
m = make('CaseBlossoms'); for (let i = 0; i < 15; i++) { const u = 0.95 - 1.5 * (i + 0.5) / 15, a = i * 137.508 + 20, k = Math.sqrt(1 - u * u), [x, y] = polar(k, a); for (let j = 0; j < 5; j++) { const f = m.v.length, [p, q] = polar(1.5, j * 72); blob(m, [0, 0, 0], [1.5, 1.5, 0.8], 8).map(f, v => { const t = [-Math.sin(a * Math.PI / 180), Math.cos(a * Math.PI / 180), 0], b = [-u * x / (k || 1), -u * y / (k || 1), k], n = [x, y, u]; return [0, 1, 2].map(c => n[c] * (20 + v[2]) * (c === 2 ? 0.86 : 1) + t[c] * (p + v[0]) + b[c] * (q + v[1])); }); } } m.scaled(S).save();
m = make('CaseApples'); for (let i = 0; i < 6; i++) { const [x, y] = polar(between(13, 18), i * 61 + 10); blob(m, [x, y, between(-15, -8)], [3, 3, 2.8], 18); } m.scaled(S).save();

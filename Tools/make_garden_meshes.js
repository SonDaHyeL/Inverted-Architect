// 정원 큐브의 모델을 만든다: node Tools/make_garden_meshes.js <출력 폴더>
// 단위와 방향은 make_clock_meshes.js와 같다. 외장(SM_Garden_Case*)은 실제의 다섯 배로 저장한다.
const { Mesh, polar, unit } = require('./mesh.js');
Mesh.out = process.argv[2];
require('fs').mkdirSync(Mesh.out, { recursive: true });
let seed = 9;
const random = () => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return seed / 0x7fffffff; };
const between = (a, b) => a + (b - a) * random();

// 점 사이를 부드럽게 채운다.
function curve(points, steps = 6) {
	const made = [];
	for (let k = 0; k + 1 < points.length; k++) {
		const [a, b, c, d] = [k - 1, k, k + 1, k + 2].map(i => points[Math.min(Math.max(i, 0), points.length - 1)]);
		for (let i = 0; i < steps; i++) { const t = i / steps; made.push(b.map((_, j) => 0.5 * (2 * b[j] + (c[j] - a[j]) * t + (2 * a[j] - 5 * b[j] + 4 * c[j] - d[j]) * t * t + (3 * b[j] - a[j] - 3 * c[j] + d[j]) * t * t * t))); }
	}
	return [...made, points.at(-1)];
}
// 휘어진 잎. from에서 deg 쪽으로 뻗고, 가운데 높이는 rise(0~1)이며 가장자리가 조금 내려가 둥글어 보인다. 앞뒤가 모두 보인다.
function leaf(m, from, deg, length, width, rise, { tip = 0.6, cup = 0.25, n = 8 } = {}) {
	const d = polar(1, deg), s = [-d[1], d[0]];
	const half = t => width / 2 * Math.pow(Math.max(Math.sin(Math.PI * Math.pow(t, 0.8)), 0), 0.5 + tip);
	const at = (t, w) => { const h = half(t) * w; return [from[0] + d[0] * length * t + s[0] * h, from[1] + d[1] * length * t + s[1] * h, from[2] + rise(t) - cup * Math.abs(h)]; };
	for (let i = 0; i < n; i++) for (const w of [-1, 1]) {
		const a = i / n, b = (i + 1) / n, q = [at(a, 0), at(b, 0), at(b, w), at(a, w)], N = w < 0 ? unit([s[0] * -0.4, s[1] * -0.4, 1]) : unit([s[0] * 0.4, s[1] * 0.4, 1]), U = [0, 0, 1];
		m.quad(q, [U, U, N, N]);
		m.quad(q.map(([x, y, z]) => [x, y, z - 0.05]), Array(4).fill([0, 0, -1]));
	}
	return m;
}
// 옆으로 누운 모양: z로 세워 만든 것을 +x로 눕히고 납작하게 누른다.
const lay = (m, from, flat = 0.4, up = 1) => m.map(from, ([x, y, z]) => [z, y, up - x * flat]);
const lobes = (count, r, depth) => a => r * (1 - depth + depth * Math.abs(Math.cos(a * count / 2)));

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

// 끼운 면을 덮는 풀. 구멍의 가운데가 원점이고, 부품이 지나가도록 2보다 낮다.
const HALF = 29.4, HOLE = 11.6;
m = new Mesh('SM_Garden_Grass');
for (let made = 0; made < 1150;) {
	const x = between(-HALF, HALF), y = between(-HALF, HALF), r = Math.hypot(x, y);
	if (r < HOLE + 0.4) continue;
	const deg = random() * 360, long = between(1.8, 3.6), [dx, dy] = polar(1, deg), h = between(0.7, 1.8);
	if (Math.max(Math.abs(x + dx * long), Math.abs(y + dy * long)) > 30.4 || Math.hypot(x + dx * long, y + dy * long) < HOLE) continue;
	leaf(m, [x, y, 0.06], deg, long, between(0.45, 0.8), t => h * Math.sin(t * 2.2), { n: 3, tip: 0.3 });
	made++;
}
m.save();
// 풀 사이의 작은 꽃. 장치가 없는 네 귀퉁이에 모여 핀다.
const DAISIES = [];
for (const [sx, sy] of [[1, 1], [1, -1], [-1, 1], [-1, -1]]) for (const [x, y, s] of [[26, 25.6, 1.25], [22.4, 27, 0.9], [27.2, 21, 1]]) DAISIES.push([sx * (x + between(-0.5, 0.5)), sy * (y + between(-0.5, 0.5)), s]);
m = new Mesh('SM_Garden_Daisies');
for (const [x, y, s] of DAISIES) for (let i = 0; i < 8; i++) leaf(m, [x, y, 1.3], i * 45 + x * 9, 2 * s, 1.05 * s, t => 0.3 * Math.sin(t * 2.6), { n: 4, tip: 0.05 });
m.save();
m = new Mesh('SM_Garden_DaisyHearts');
for (const [x, y, s] of DAISIES) m.lathe([[0, 0.8], [0.66 * s, 0.9], [0.66 * s, 1.4], [0.36 * s, 1.75], [0, 1.85]], 14, 50, [x, y]);
m.save();
// 구멍을 두르는 조약돌
m = new Mesh('SM_Garden_Pebbles');
for (let i = 0; i < 22; i++) { const from = m.v.length, [x, y] = polar(11.7, i * 360 / 22 + between(-2, 2)), w = between(1.3, 1.75), a = between(0.7, 1); m.ball([0, 0, 0], 1, 12).map(from, ([p, q, r]) => [x + p * w, y + q * w * a, 0.4 + r * 1.1]); }
m.save();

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
m = new Mesh('SM_Garden_TallHeart').lathe([[0, -1.6], [5, -1], [6.4, 0.6], [5.6, 2], [0, 2.8]], 48, 40);
for (let i = 1; i < 90; i++) { const r = 5.7 * Math.sqrt(i / 90); m.ball([...polar(r, i * 137.5), 2.8 - r * r * 0.026], 0.36, 6); }
face(m, 0).save();
m = new Mesh('SM_Garden_TallPetals');
for (const [n, z, long, off] of [[18, 0.5, 9.4, 0], [18, -0.1, 10.6, 10]]) for (let i = 0; i < n; i++) { const a = i * 20 + off; leaf(m, [...polar(5, a), z], a, long, 3.8, t => 1.6 * Math.sin(t * 2.2), { tip: 0.05, n: 8 }); }
face(m, 0).save();

// 외장. +x가 앞, z가 위이고 큐브 중심이 원점이다.
const SCALE = 5, box = (mesh, x0, x1, y0, y1, z0, z1) => mesh.prism([[x0, y0], [x1, y0], [x1, y1], [x0, y1]], z0, z1);
// 벽 한 면의 창살. 칸 수와 같은 간격이라 안쪽의 정원을 가리지 않는다.
m = new Mesh('SM_Garden_CaseFrame');
for (const s of [-1, 1]) { box(m, s > 0 ? 29.6 : -33, s > 0 ? 33 : -29.6, -33, 33, 0.4, 4); box(m, -33, 33, s > 0 ? 29.6 : -33, s > 0 ? 33 : -29.6, 0.4, 4); box(m, s * 10 - 0.45, s * 10 + 0.45, -31, 31, 2.8, 3.8); box(m, -31, 31, s * 10 - 0.45, s * 10 + 0.45, 2.8, 3.8); }
m.scaled(SCALE).save();
box(new Mesh('SM_Garden_CasePane'), -31, 31, -31, 31, 3.2, 3.4).scaled(SCALE).save();
// 꼭대기의 흙과 풀. 가운데에는 해바라기가 돋을 구멍이 있다.
m = new Mesh('SM_Garden_CaseSoil').panel(31.6, 12.2, 34.6, 36.4).scaled(SCALE).save();
m = new Mesh('SM_Garden_CaseMeadow');
for (let i = 0; i < 520;) {
	const x = between(-30.5, 30.5), y = between(-30.5, 30.5); if (Math.hypot(x, y) < 13) continue;
	leaf(m, [x, y, 36.2], random() * 360, between(1.6, 3), between(0.7, 1.1), (h => t => h * t * (1.6 - 0.6 * t))(between(3, 6.4)), { n: 4, tip: 0.2, cup: 0.1 }); i++;
}
m.scaled(SCALE).save();
// 꽃잎처럼 열리는 지붕 한 짝. 처마의 경첩이 원점이고, 닫히면 -x로 기울어 꼭대기에서 만난다. 세로 폭은 가운데까지의 거리와 같다.
const EAVE = 35.6, SIDE = curve([[0, 0], [1.4, 9], [6.4, 20], [16, 30], [27, 36], [EAVE, 40]], 5);
const across = (k, f, lift = 0) => { const [x, z] = SIDE[k]; return [-x + lift * 0.6, (EAVE - x) * f, z + lift * 0.8]; };
m = new Mesh('SM_Garden_CaseRoofFrame');
for (const f of [-0.985, -0.5, 0, 0.5, 0.985]) m.tube(SIDE.map((_, k) => [...across(k, f), Math.abs(f) > 0.9 ? 0.75 : 0.5]).slice(0, Math.abs(f) === 0.5 ? 23 : undefined), 10, [0, 1, 0]);
for (const k of [0, 8, 15]) m.tube([-0.985, -0.5, 0, 0.5, 0.985].map(f => [...across(k, f), k ? 0.45 : 0.9]), 10, [1, 0, 0]);
m.scaled(SCALE).save();
m = new Mesh('SM_Garden_CaseRoofPane');
for (let k = 0; k + 1 < SIDE.length; k++) {
	const q = [across(k, -0.985), across(k, 0.985), across(k + 1, 0.985), across(k + 1, -0.985)], n = unit([SIDE[k + 1][1] - SIDE[k][1], 0, SIDE[k + 1][0] - SIDE[k][0]]);
	m.quad(q, Array(4).fill(n)); m.quad(q.map(([x, y, z]) => [x - n[0] * 0.1, y, z - n[2] * 0.1]), Array(4).fill(n.map(v => -v)));
}
m.scaled(SCALE).save();
// 기둥을 타고 오르는 장미. 줄기와 잎, 꽃이 따로이다.
const POSTS = [[1, 1], [1, -1], [-1, 1], [-1, -1]].map(([x, y]) => [x * 34.5, y * 34.5]);
const vine = (c, side) => Array.from({ length: 49 }, (_, i) => { const t = i / 48, a = side + t * 1000; const [x, y] = polar(4.2 - t * 0.6, a); return [c[0] + x, c[1] + y, -41 + t * 80]; });
m = new Mesh('SM_Garden_CaseVine');
const roses = new Mesh('SM_Garden_CaseRoses');
POSTS.forEach((c, k) => {
	const line = vine(c, k * 77);
	m.tube(line.map(p => [...p, 0.5]), 8, [1, 0, 0]);
	line.forEach((p, i) => {
		const deg = Math.atan2(p[1] - c[1], p[0] - c[0]) * 180 / Math.PI;
		if (i % 2) leaf(m, p, deg + between(-50, 50), between(3, 4.4), 2.6, t => 1.2 * Math.sin(t * 2.4), { tip: 0.1, n: 5 });
		if (i % 6 === 3) { const [x, y] = polar(1.4, deg), r = between(1.5, 2.1); roses.ball([p[0] + x, p[1] + y, p[2]], r * 0.8, 14); for (let j = 0; j < 7; j++) { const [u, v] = polar(r * 0.55, j * 137.5); roses.ball([p[0] + x + u * 0.8, p[1] + y + v * 0.8, p[2] + (j % 3 - 1) * r * 0.5], r * 0.55, 10); } }
	});
});
m.scaled(SCALE).save();
roses.scaled(SCALE).save();

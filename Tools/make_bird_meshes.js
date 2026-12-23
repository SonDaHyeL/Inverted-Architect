// 태엽 새 큐브의 모델을 만든다: node Tools/make_bird_meshes.js <출력 폴더>
// 단위와 방향은 make_clock_meshes.js와 같다. 외장(SM_Bird_Case*, SM_Bird_Cage*)은 실제의 다섯 배로 저장한다.
const { Mesh, polar } = require('./mesh.js');
Mesh.out = process.argv[2];
require('fs').mkdirSync(Mesh.out, { recursive: true });
const rad = d => d * Math.PI / 180;

// 점 사이를 부드럽게 채운다.
function curve(points, steps = 6) {
	const made = [];
	for (let k = 0; k + 1 < points.length; k++) {
		const [a, b, c, d] = [k - 1, k, k + 1, k + 2].map(i => points[Math.min(Math.max(i, 0), points.length - 1)]);
		for (let i = 0; i < steps; i++) { const t = i / steps; made.push(b.map((_, j) => 0.5 * (2 * b[j] + (c[j] - a[j]) * t + (2 * a[j] - 5 * b[j] + 4 * c[j] - d[j]) * t * t + (3 * b[j] - a[j] - 3 * c[j] + d[j]) * t * t * t))); }
	}
	return [...made, points.at(-1)];
}
// from에서 deg 쪽으로 뻗는 납작한 깃털이나 잎. tip이 1에 가까울수록 끝이 뾰족하다.
function leaf(m, from, deg, length, width, z0, z1, tip = 0.5) {
	const d = polar(1, deg), s = [-d[1], d[0]], points = [], N = 12;
	const half = t => width / 2 * Math.pow(Math.sin(Math.PI * Math.pow(t, 0.75)), 0.5 + tip);
	for (let i = 0; i <= N; i++) points.push([i / N, -half(i / N)]);
	for (let i = N - 1; i > 0; i--) points.push([i / N, half(i / N)]);
	return m.prism(points.map(([t, w]) => [from[0] + d[0] * length * t + s[0] * w, from[1] + d[1] * length * t + s[1] * w]), z0, z1);
}

// 부품. 파란 부품은 끝이 뾰족하고 노란 부품은 둥글다.
new Mesh('SM_Bird_PartReed').lathe([[0, -50], [20, -50], [24, -46], [24, -36], [18, -32], [18, -14], [23, -12], [23, -4], [18, -2], [18, 14], [23, 16], [23, 22], [17, 26], [0, 50]], 48, 30).save();
new Mesh('SM_Bird_PartValve').lathe([[0, -40], [34, -40], [46, -32], [34, -22], [46, -12], [34, -2], [46, 8], [34, 18], [30, 26], [16, 28], [16, 40], [20, 42], [20, 48], [0, 48]], 64, 20).save();
new Mesh('SM_Bird_PartAcorn').lathe([[0, -50], [5, -50], [6, -40], [30, -38], [44, -28], [46, -16], [40, -12], [38, -10], [38, 4], [32, 22], [18, 38], [6, 44], [0, 50]], 48, 30).save();
let m = new Mesh('SM_Bird_PartBerry').ball([0, 0, 30], 20);
for (let i = 0; i < 5; i++) m.ball([...polar(25, i * 72), 6], 21).ball([...polar(18, i * 72 + 36), -24], 21);
m.save();
m = new Mesh('SM_Bird_PartBlossom').lathe([[0, -30], [a => 36 + 11 * Math.abs(Math.cos(a * 2.5)), -26], [a => 38 + 12 * Math.abs(Math.cos(a * 2.5)), -8], [a => 30 + 8 * Math.abs(Math.cos(a * 2.5)), 4], [16, 0], [0, 0]], 160, 50).ball([0, 0, 4], 17);
m.save();
new Mesh('SM_Bird_PartEgg').lathe(curve([[0, -44], [20, -40], [33, -26], [36, -8], [31, 14], [18, 36], [0, 50]], 5).map(([r, z]) => [Math.max(0, r), z]), 48, 60)
	.lathe([[34, -14], [39, -14], [39, -6], [34, -6], [34, -14]], 48, 30).save();

// 1 방사형으로 놓인 피리 하나. 구멍 쪽 끝이 원점이다.
new Mesh('SM_Bird_Pipe').tube([[0, 0, 0.9, 1.5], [1.6, 0, 0.9, 2.1], [3, 0, 0.9, 1.9], [14, 0, 0.9, 1.9], [14.6, 0, 0.9, 2.4], [15.4, 0, 0.9, 2.4]], 20, [0, 1, 0]).save();
new Mesh('SM_Bird_PipeRing').ring(10.8, 12.6, 0, 1.8, 72).save();
// 2 숨 쉬는 풀무의 주름 한 겹. 반지름 1 크기의 비율은 코드에서 맞춘다.
new Mesh('SM_Bird_Pleat').lathe([[17, 0.2], [20, 1.8], [23, 0.2], [17, 0.2]], 96, 20).save();
new Mesh('SM_Bird_BellowRing').ring(10.8, 12.4, 0, 2, 72).ring(27, 28.2, 0, 1.6, 96).save();
// 3 돌아가는 캠과 나무를 쪼는 딱따구리 망치. 망치는 받침이 원점이고 -x가 쪼는 쪽이다.
new Mesh('SM_Bird_Cam').ring(10.8, a => 17 + 2.2 * Math.cos(a * 6), 0, 1.2, 180).save();
m = new Mesh('SM_Bird_Hammer').disc(1.6, 0, 2, 24).bar([0, 0], [-3, 7], 1.4, 1.4, 0.5, 1.5).disc(2.4, 0.4, 1.8, 24, [-3.4, 7.6]);
m.prism([[-4.6, 9.2], [-9.4, 7.4], [-5, 6.2]], 0.6, 1.4).save();
// 4 나뭇가지와 납작한 뻐꾸기. 뻐꾸기는 발이 원점이고 +x를 본다. +y가 위이다.
m = new Mesh('SM_Bird_Branch').ring(10.8, 12.2, 0, 1.4, 72);
for (const s of [-1, 1]) { m.tube(curve([[s * 11, -10, 0.6, 0.9], [s * 16, -9.4, 0.6, 0.8], [s * 21, -8.2, 0.6, 0.7], [s * 25.5, -5, 0.6, 0.4]], 4), 12, [0, 0, 1]); leaf(m, [s * 14, -10], s > 0 ? -50 : 230, 7, 3.6, 0.2, 0.9); leaf(m, [s * 20, -8.6], s > 0 ? -70 : 250, 6, 3.2, 0.2, 0.9); }
m.save();
m = new Mesh('SM_Bird_Cuckoo').bar([0.6, 0], [0.6, 2.4], 0.6, 0.6, 0.5, 1.1);
leaf(m, [-6.6, 1], 40, 12, 7, 0.4, 1.8, 0.2); leaf(m, [-10, -3.6], 48, 9, 2.8, 0.3, 1.1, 0.1);
m.disc(2.6, 0.4, 2, 28, [2.8, 9.6]).prism([[4.8, 8.8], [8.2, 9.4], [4.9, 10.6]], 0.7, 1.5);
leaf(m, [-5.4, 3], 38, 7.5, 3.6, 1.8, 2.4, 0.4); m.save();
// 5 잎사귀 하나와 줄기
m = new Mesh('SM_Bird_Leaf'); leaf(m, [0, 0], 0, 13.5, 7, 0.4, 1, 0.5); m.bar([0, 0], [11.5, 0], 0.9, 0.3, 0.9, 1.4).save();
new Mesh('SM_Bird_LeafRing').ring(10.8, 12.4, 0, 1.6, 72).save();
// 6 둥지
m = new Mesh('SM_Bird_Nest').ring(10.8, 12, 0, 1.4, 72);
for (let i = 0; i < 24; i++) { const a = i * 15; m.bar(polar(11.8, a), polar(19 + (i % 3) * 1.6, a + 38), 1.3, 0.7, 0.2 + (i % 3) * 0.4, 0.9 + (i % 3) * 0.4); }
m.save();

// 새. 발끝이 원점이고 -y가 앞이다. 머리, 날개, 꽁지는 저마다 이어진 자리가 원점이다.
const round = (mesh, points, sides = 28) => mesh.tube(curve(points), sides, [1, 0, 0], true);
round(new Mesh('SM_Bird_BirdBody'), [[0, 9.5, 8, 1], [0, 6.5, 9, 3], [0, 2.4, 11, 5], [0, -1.2, 14, 5.9], [0, -3, 17.4, 5], [0, -3.8, 20.4, 3.9], [0, -4, 22.4, 3.2]]).save();
round(new Mesh('SM_Bird_BirdBreast'), [[0, 1.6, 7.6, 1.6], [0, -1.8, 9.6, 4.1], [0, -3.6, 13.2, 5], [0, -5, 17, 4.3], [0, -5.6, 20, 3], [0, -5.4, 22, 2]]).save();
m = new Mesh('SM_Bird_BirdHead').ball([0, -0.6, 3], 5, 36);
for (const [x, y, z, r] of [[0, 6.6, 10.6, 0.3], [0, 5.4, 11.8, 0.3], [0, 7, 9, 0.3]]) m.tube(curve([[0, 0.6, 7, 1.2], [x, y * 0.55, z * 0.86, 0.8], [x, y, z, r]], 4), 12, [1, 0, 0], true);
m.save();
new Mesh('SM_Bird_BirdBeak').tube([[0, -4.6, 3.4, 1.7], [0, -7, 3.3, 1.2], [0, -9.6, 2.9, 0.6], [0, -11, 2.5, 0.2]], 20, [1, 0, 0], true).save();
new Mesh('SM_Bird_BirdJaw').tube([[0, -4.4, 2.4, 1.3], [0, -6.8, 2.1, 0.8], [0, -9.2, 2, 0.25]], 16, [1, 0, 0], true).save();
new Mesh('SM_Bird_BirdEyes').ball([-4, -2.9, 4.2], 1).ball([4, -2.9, 4.2], 1).save();
m = new Mesh('SM_Bird_BirdLegs');
for (const s of [-1, 1]) { m.tube([[s * 2.2, 0.6, 9, 0.6], [s * 2.2, 0, 0.6, 0.45]], 12); for (const t of [-28, 0, 28]) { const p = polar(3, t - 90); m.tube([[s * 2.2, 0, 0.5, 0.4], [s * 2.2 + p[0], p[1], 0.3, 0.25]], 8, [0, 0, 1]); } }
m.save();
// 날개는 +x로 뻗고 깃털은 뒤(+y)로 펼쳐진다.
m = new Mesh('SM_Bird_BirdWing').tube(curve([[-0.5, 0, 0, 1.3], [5, -1, 0.2, 1.3], [10, -0.6, 0.2, 0.9], [15, 0.6, 0, 0.4]], 4), 16, [0, 0, 1], true);
for (let i = 0; i < 9; i++) leaf(m, [Math.max(0, 9 - i * 1.4), 0], 4 + i * 11, 15.5 - i * 0.75, 4.4, -0.5 + i * 0.05, 0.05 + i * 0.05, 0.1);
m.save();
m = new Mesh('SM_Bird_BirdCovert');
for (let i = 0; i < 7; i++) leaf(m, [Math.max(0, 7 - i * 1.3), 0], 8 + i * 13, 9 - i * 0.4, 3.8, 0.5 + i * 0.05, 1 + i * 0.05, 0.1);
m.save();
m = new Mesh('SM_Bird_BirdTail');
for (let i = -2; i <= 2; i++) leaf(m, [0, 0], 90 + i * 11, 17 - Math.abs(i) * 1.6, 4, Math.abs(i) * -0.35, 0.5 - Math.abs(i) * 0.35, 0.1);
m.save();

// 외장. +x가 앞, z가 위이고 큐브 중심이 원점이다. 새장 바닥은 z=36.8이다.
const SCALE = 5, FLOOR = 36.8, R = 27;
m = new Mesh('SM_Bird_CaseTrim').square([[39, 36.6], [40, 36.6], [40, 38.4], [39, 38.4], [39, 36.6]]).square([[42, -45.6], [43, -45.6], [43, -44], [42, -44], [42, -45.6]]);
for (const x of [-35.5, 35.5]) for (const y of [-35.5, 35.5]) m.lathe([[0, 40], [2.6, 40], [2.6, 41], [1.2, 42], [2.4, 44], [2.4, 45.4], [1.2, 47], [0, 47.6]], 32, 35, [x, y]);
m.scaled(SCALE).save();
const rib = a => { const d = polar(1, a), profile = curve([[R, FLOOR], [R, 48], [R, 60], [R * 0.93, 69], [R * 0.72, 77], [R * 0.4, 83], [2.4, 86]], 4); return profile.map(([r, z]) => [d[0] * r, d[1] * r, z, 0.55]); };
const hoop = (mesh, r, z, from, to, w) => { const N = Math.ceil(Math.abs(to - from) / 5), points = []; for (let i = 0; i <= N; i++) points.push([...polar(r, from + (to - from) * i / N), z, w]); return mesh.tube(points, 12, [0, 0, 1]); };
const HOOPS = [[R, FLOOR + 0.8, 1], [R, 50, 0.6], [R, 61, 0.8], [R * 0.72, 77, 0.6]];
const cage = (mesh, from, to, count) => {
	for (let i = 0; i < count; i++) { const a = from + (to - from) * i / (count - 1); mesh.tube(rib(a), 10, [-Math.sin(rad(a)), Math.cos(rad(a)), 0]); }
	for (const [r, z, w] of HOOPS) hoop(mesh, r, z, from, to, w);
	return mesh;
};
m = cage(new Mesh('SM_Bird_CageBack'), 91, 269, 9);
m.lathe([[0, 85], [3.6, 85], [4.2, 86], [3.6, 87], [1.6, 88], [2.8, 90], [2.8, 91.6], [1.2, 93.4], [0, 93.8]], 40, 35);
{ const points = []; for (let i = 0; i <= 24; i++) points.push([0, 3.2 * Math.sin(i / 12 * Math.PI), 96.4 - 3.2 * Math.cos(i / 12 * Math.PI), 0.6]); m.tube(points, 12, [1, 0, 0]); }
m.scaled(SCALE).save();
// 앞문 두 짝. 옆쪽 경첩이 원점이다. 가져오면 y가 뒤집혀 Right가 +y에 온다.
for (const [name, side] of [['Right', -1], ['Left', 1]]) {
	m = cage(new Mesh('SM_Bird_CageDoor' + name), side * 2, side * 88, 5);
	m.ball([R + 1, side * 2.2, 55], 1.3);
	m.v = m.v.map(([[x, y, z], n]) => [[x, y - side * R, z], n]);
	m.scaled(SCALE).save();
}

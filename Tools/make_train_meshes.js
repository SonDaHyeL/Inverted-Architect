// 증기 기관차 큐브의 모델을 만든다: node Tools/make_train_meshes.js <출력 폴더>
// 단위와 방향은 make_clock_meshes.js와 같다. 외장(SM_Train_Case*)은 실제의 다섯 배로 저장한다.
const { Mesh, polar } = require('./mesh.js');
Mesh.out = process.argv[2];
require('fs').mkdirSync(Mesh.out, { recursive: true });

// 차단기. 한 변이 100인 상자의 모서리와, 면마다 엇갈린 창살. 모든 큐브가 함께 쓴다.
let m = new Mesh('SM_Gate');
for (const a of [-1, 1]) for (const b of [-1, 1]) for (const to of [([p, q, r]) => [p, q, r], ([p, q, r]) => [r, p, q], ([p, q, r]) => [q, r, p]]) {
	m.tube([[...to([a * 44, b * 44, -44]), 6], [...to([a * 44, b * 44, 44]), 6]], 12, to([1, 0, 0]));
	m.tube([[...to([-42, b * 42, a * 46]), 4], [...to([42, -b * 42, a * 46]), 4]], 10, to([0, 0, 1]));
}
m.save();

// 잠긴 구멍의 철문. 오른쪽 한 짝이고, 이음매가 x = 0이다. 두 짝과 자물쇠를 모든 큐브가 함께 쓴다.
m = new Mesh('SM_HatchDoor').prism([[0.6, -40], [40, -40], [40, 40], [0.6, 40]], -2, 3);
for (let i = 0; i < 5; i++) m.prism([[4, -35 + i * 15], [36, -35 + i * 15], [36, -25 + i * 15], [4, -25 + i * 15]], 3, 5.5);
m.save();
// 자물쇠: 열쇠 구멍이 뚫린 몸통과 고리
const padlock = (mesh, z) => {
	const from = mesh.v.length;
	mesh.panel(13, 4.5, z, z + 5).tube([[-8, 12, z + 2.5, 2.6], [-8, 20, z + 2.5, 2.6], [-5.6, 25.6, z + 2.5, 2.6], [0, 28, z + 2.5, 2.6], [5.6, 25.6, z + 2.5, 2.6], [8, 20, z + 2.5, 2.6], [8, 12, z + 2.5, 2.6]], 12, [0, 0, 1]);
	return mesh.map(from, ([x, y, z]) => [x, y - 7, z]);
};
padlock(new Mesh('SM_Padlock'), 5.5).save();
// 구멍이 잠겨 있는 부품에 두르는 띠. 여섯 쪽 어디에서 봐도 자물쇠가 보인다.
m = new Mesh('SM_LockBand');
for (const to of [p => p, ([x, y, z]) => [z, x, y], ([x, y, z]) => [y, z, x]]) {
	let from = m.v.length;
	m.ring(48, 51, -5, 5, 64).map(from, to);
	for (const s of [1, -1]) {
		from = m.v.length;
		padlock(m, 50).map(from, ([x, y, z]) => to([x * s, y, z * s]));
	}
}
m.save();

// 부품. 파란 부품은 끝이 뾰족하고 노란 부품은 둥글다.
new Mesh('SM_Train_PartGauge').lathe([[0, -34], [40, -34], [46, -30], [46, 10], [42, 16], [36, 16], [34, 10], [0, 10]], 64, 30).lathe([[0, 8], [10, 8], [10, 18], [6, 22], [0, 22]], 32, 30).bar([0, 0], [22, 22], 7, 2, 10, 17).save();
m = new Mesh('SM_Train_PartWheel').ring(34, 48, -20, 20, 64).lathe([[0, -26], [16, -26], [16, 26], [12, 30], [0, 30]], 40, 30);
for (let i = 0; i < 6; i++) m.bar(polar(13, i * 60), polar(37, i * 60), 8, 7, -12, 12);
m.save();
new Mesh('SM_Train_PartPiston').lathe([[0, -50], [40, -50], [44, -46], [44, -38], [38, -36], [38, -30], [44, -28], [44, -16], [40, -12], [16, -12], [16, 14], [22, 18], [22, 24], [0, 50]], 48, 30).save();
new Mesh('SM_Train_PartWhistle').lathe([[0, -50], [14, -50], [14, -36], [30, -30], [34, -22], [34, -16], [20, -12], [20, -6], [32, -2], [32, 20], [26, 30], [0, 50]], 48, 30).save();
m = new Mesh('SM_Train_PartCoal');
for (const [x, y, z, r] of [[0, 0, -4, 32], [26, 8, -14, 21], [-24, 14, -10, 23], [4, -27, -12, 21], [-10, -8, 24, 22], [16, 14, 20, 21]]) m.lathe([[0, z - r], [r * 0.7, z - r * 0.72], [r, z], [r * 0.72, z + r * 0.7], [0, z + r]], 7, 1, [x, y]);
m.save();
new Mesh('SM_Train_PartLamp').lathe([[0, -46], [20, -46], [24, -42], [24, -30], [42, -14], [46, -4], [46, 4], [40, 8], [34, 10], [0, 50]], 48, 25).save();

// 1 압력계: 눈금판과 바늘
m = new Mesh('SM_Train_Gauge').ring(26, 28.4, 0, 1.4, 96).ring(10.8, 12, 0, 1.2, 72);
for (let i = 0; i <= 18; i++) m.bar(polar(i % 3 ? 23 : 21, i * 15 - 45), polar(25.2, i * 15 - 45), i % 3 ? 0.6 : 1.3, i % 3 ? 0.6 : 1.3, 0, 0.7);
m.save();
m = new Mesh('SM_Train_Needle').ring(12.4, 14.4, 0.9, 1.9, 72);
m.prism([[13.8, -1.7], [24.6, 0], [13.8, 1.7]], 0.9, 1.7).prism([[-13.8, -2.2], [-13.8, 2.2], [-18.5, 1.6], [-18.5, -1.6]], 0.9, 1.7).save();
// 2 동륜: 바큇살과 균형추
m = new Mesh('SM_Train_Wheel').ring(24.4, 28.2, 0, 1.8, 120).ring(10.8, 13.6, 0, 1.6);
for (let i = 0; i < 12; i++) m.bar(polar(13, i * 30), polar(25, i * 30), 2, 1.5, 0.2, 1.2);
for (let i = 0; i < 8; i++) { const a = 60 + i * 7.5, b = a + 7.6; m.prism([polar(19, a), polar(25, a), polar(25, b), polar(19, b)], 0.2, 1.6); }
m.disc(2.4, 0.4, 2.4, 28, polar(18, 270)).save();
// 3 실린더와 피스톤. 피스톤은 바깥으로 뻗고, 가운데의 캠이 민다.
new Mesh('SM_Train_Cylinder').tube([[19.4, 0, 0.8, 2.6], [20.4, 0, 0.8, 3.8], [21.2, 0, 0.8, 3.1], [26.4, 0, 0.8, 3.1], [27.2, 0, 0.8, 3.8], [28.2, 0, 0.8, 2.6]].map(([x, y, z, r]) => [x, y, z, r * 0.92]), 20, [0, 1, 0]).save();
new Mesh('SM_Train_PistonRod').bar([12.6, 0], [21, 0], 1.6, 1.6, 0.4, 1.8).disc(1.9, 0.3, 2.1, 24, [12.8, 0]).save();
new Mesh('SM_Train_Cam').ring(10.4, a => 11.8 + 1.3 * (1 + Math.cos(a)) / 2, 0, 1.5, 120).save();
// 4 증기 호루라기 하나. 구멍 쪽 끝이 원점이다.
new Mesh('SM_Train_Whistle').tube([[0, 0, 0.9, 0.9], [2, 0, 0.9, 0.9], [2.6, 0, 0.9, 2.1], [4, 0, 0.9, 2.3], [4.4, 0, 0.9, 1]], 20, [0, 1, 0]).tube([[5.2, 0, 0.9, 2], [6, 0, 0.9, 2.3], [11, 0, 0.9, 2.3], [12, 0, 0.9, 1.6], [12.8, 0, 0.9, 0.7]], 20, [0, 1, 0]).save();
new Mesh('SM_Train_WhistleRing').ring(10.8, 12.8, 0, 1.8, 72).save();
// 5 화덕의 쇠살대와 불꽃. 불꽃은 밑이 원점이고 +x로 타오른다.
m = new Mesh('SM_Train_Grate').ring(10.8, 12.8, 0, 1.6, 72);
for (let i = 0; i < 12; i++) m.bar(polar(12, i * 30 + 15), polar(17, i * 30 + 15), 1.4, 0.9, 0, 1.2);
m.save();
const flame = [[0, -2.2], [3, -3.1], [6.4, -2.2], [9.4, -1.3], [14.5, 0.8], [9.8, 1], [6.6, 2.4], [3, 3], [0, 2.2]];
new Mesh('SM_Train_Flame').prism(flame, 0.3, 1).save();
// 6 전조등의 반사경과 빛살, 완성하면 가운데를 막는 렌즈
new Mesh('SM_Train_Reflector').ring(10.8, 12.4, 0, 1.8, 72).ring(24, 26.2, 0, 1.8, 96).save();
new Mesh('SM_Train_Ray').bar([12.8, 0], [23.6, 0], 1.6, 4.4, 0.3, 1.2).save();
new Mesh('SM_Train_Lens').lathe([[0, 0], [12, 0], [12, 1.4], [11, 3.2], [8.6, 5], [5, 6.2], [0, 6.8]], 64, 60).save();

// 외장. +x가 앞, z가 위이고 큐브 중심이 원점이다. 바퀴는 y의 바깥쪽을 보고, 저마다 축이 원점이다.
const SCALE = 5, BACK = -52, FRONT = 98;
const box = (mesh, x0, x1, y0, y1, z0, z1) => mesh.prism([[x0, y0], [x1, y0], [x1, y1], [x0, y1]], z0, z1);
// (y, z) 단면을 x축을 따라 뽑는다.
const extrude = (mesh, points, x0, x1) => { const from = mesh.v.length; return mesh.prism(points, x0, x1).map(from, ([a, b, c]) => [c, a, b]); };
const along = (mesh, profile, sides, crease, y = 0, z = 0) => { const from = mesh.v.length; return mesh.lathe(profile, sides, crease, [y, z]).map(from, ([a, b, c]) => [c, a, b]); };

m = box(new Mesh('SM_Train_CasePlinth'), BACK - 8, FRONT + 8, -48, 48, -50, -47.4);
box(m, BACK - 8, BACK + 4, -48, 48, -47.4, -44.6); box(m, FRONT - 4, FRONT + 8, -48, 48, -47.4, -44.6);
m.scaled(SCALE).save();
m = new Mesh('SM_Train_CaseRails');
for (const y of [-37.4, 37.4]) { box(m, BACK - 4, FRONT + 4, y - 2.2, y + 2.2, -45.6, -44.9); box(m, BACK - 4, FRONT + 4, y - 1.1, y + 1.1, -44.9, -43.5); }
m.scaled(SCALE).save();
box(new Mesh('SM_Train_CaseTie'), -2.8, 2.8, -45, 45, -47.4, -45.6).scaled(SCALE).save();
m = box(new Mesh('SM_Train_CaseChassis'), -40, 78, -31, 31, -39, -33.6);
box(m, 46, 66, -14, 14, -34, -24);
box(m, 76, 80, -34, 34, -41, -28); box(m, -43, -39, -34, 34, -41, -28);
m.scaled(SCALE).save();
const turn = ([a, b, c]) => [a, c, -b];	// 축이 y를 향하게 눕힌다.
for (const [name, r, spokes] of [['Wheel', 10.4, 10], ['WheelSmall', 7, 8]]) {
	m = new Mesh('SM_Train_Case' + name);
	m.ring(r - 1.9, r, -1.4, 1.4, 72).ring(r - 1.2, r + 1.1, -2.2, -1.2, 72).disc(2.4, -1.4, 2.2, 32);
	for (let i = 0; i < spokes; i++) m.bar(polar(1.8, i * 360 / spokes), polar(r - 1.6, i * 360 / spokes), 1.4, 1, -0.8, 0.8);
	if (r > 8) { for (let i = 0; i < 6; i++) { const a = 60 + i * 10, b = a + 10.2; m.prism([polar(5.6, a), polar(r - 1.6, a), polar(r - 1.6, b), polar(5.6, b)], -0.9, 1); } m.disc(1.7, 0, 1.8, 24, polar(5.4, -90)); }
	m.map(0, turn).scaled(SCALE).save();
}
// 바퀴 셋을 잇는 연결봉. 가운데 바퀴의 핀이 원점이다.
m = new Mesh('SM_Train_CaseRod').bar([-24, 0], [24, 0], 2.2, 2.2, 1.8, 3);
for (const x of [-24, 0, 24]) m.disc(2.3, 1.6, 3.5, 28, [x, 0]);
m.map(0, turn).scaled(SCALE).save();
// 보일러. 앞이 열려 있고 그 안에 전조등이 나온다.
along(new Mesh('SM_Train_CaseBoiler'), [[27, 33], [28.6, 33], [28.6, 73], [27, 73], [27, 33]], 96, 30).scaled(SCALE).save();
m = new Mesh('SM_Train_CaseBands');
for (const x of [35, 52]) along(m, [[28.4, x], [29.4, x + 0.3], [29.4, x + 2.2], [28.4, x + 2.5]], 96, 30);
along(m, [[26.4, 71], [30.4, 71], [31, 72], [31, 74.4], [29.6, 76], [27.6, 76], [26.4, 74.6], [26.4, 71]], 128, 40);
for (let i = 0; i < 12; i++) { const [y, z] = polar(29.2, i * 30 + 15); along(m, [[0, 75], [1, 75], [1, 76.4], [0.5, 77], [0, 77]], 12, 40, y, z); }
m.lathe([[9.6, 26], [10.4, 27.4], [9, 29.4], [8.6, 33], [8.4, 37], [7, 41], [4.4, 43.6], [2.2, 44.6], [2.2, 46], [3, 47], [2, 48.6], [0, 49]], 48, 45, [47, 0]);
m.lathe([[10.6, 58.6], [12, 59.4], [12, 61.4], [10.8, 62.4], [8.6, 62.4], [8.6, 58.6]], 48, 35, [61, 0]).scaled(SCALE).save();
new Mesh('SM_Train_CaseStack').lathe([[10.4, 25], [9.4, 28], [6.6, 31], [5.8, 34], [6, 44], [7.4, 51], [10.4, 58.8], [8.4, 58.8], [5, 50], [4.6, 40], [0, 40]], 48, 40, [61, 0]).scaled(SCALE).save();
// 기관실 지붕
const roof = (half, rise, base) => Array.from({ length: 25 }, (_, i) => { const t = 1 - i / 12; return [half * t, base + rise * (1 - t * t)]; });
extrude(new Mesh('SM_Train_CaseRoof'), [[-40, 33.4], [40, 33.4], ...roof(41, 9, 35.4)], -44, 36).scaled(SCALE).save();
m = new Mesh('SM_Train_CaseRoofTrim');
for (const [x0, x1] of [[-45, -43.6], [35.6, 37]]) extrude(m, [[-40.8, 33], [40.8, 33], ...roof(41.8, 9.6, 35.2)], x0, x1);
// 지붕의 호루라기
m.lathe([[0, 43], [3, 43], [3, 44.4], [1.4, 45], [1.4, 49], [3.4, 50], [3.4, 51.6], [1.6, 52], [1.6, 53], [3.4, 53.4], [3.4, 59], [2.4, 61], [0, 62.4]], 32, 35, [16, 12]).scaled(SCALE).save();
// 장애물을 밀어내는 앞 살
m = new Mesh('SM_Train_CasePilot');
const foot = y => 94 - Math.abs(y) * 0.42;
for (let i = -7; i <= 7; i++) { const y = i * 4; m.tube([[79, y, -31, 1], [foot(y), y, -42, 1]], 10, [0, 1, 0]); }
m.tube([[foot(28), -28, -42.2, 1.4], [94, 0, -42.2, 1.4], [foot(28), 28, -42.2, 1.4]], 12, [0, 0, 1]);
m.tube([[79.6, -30, -31, 1.5], [79.6, 30, -31, 1.5]], 12, [0, 0, 1]);
m.scaled(SCALE).save();

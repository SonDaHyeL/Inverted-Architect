// 등대 큐브의 모델을 만든다: node Tools/make_lighthouse_meshes.js <출력 폴더>
// 단위와 방향은 make_clock_meshes.js와 같다. 외장(SM_Lighthouse_Case*)은 실제의 다섯 배로 저장한다.
const { Mesh, polar } = require('./mesh.js');
Mesh.out = process.argv[2];
require('fs').mkdirSync(Mesh.out, { recursive: true });

// 세 점을 반시계 방향으로 놓는다.
const ccw = ([a, b, c]) => (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]) > 0 ? [a, b, c] : [a, c, b];

// 디딤돌이 솟을 자리. 모서리마다 끊어진 선이다. 모든 큐브가 함께 쓴다.
let m = new Mesh('SM_StepOutline');
for (const a of [-1, 1]) for (const b of [-1, 1]) for (const to of [p => p, ([p, q, r]) => [r, p, q], ([p, q, r]) => [q, r, p]]) for (const [from, end] of [[-46, -24], [-9, 9], [24, 46]])
	m.tube([[...to([a * 46, b * 46, from]), 3], [...to([a * 46, b * 46, end]), 3]], 10, to([1, 0, 0]));
m.save();

// 부품. 파란 부품은 끝이 뾰족하고 노란 부품은 둥글다.
m = new Mesh('SM_Lighthouse_PartShell');	// 소라
const swirl = k => a => k * (1 + 0.1 * Math.cos(a * 5));
m.lathe([[0, -48], [swirl(20), -44], [swirl(40), -30], [swirl(44), -18], [swirl(34), -8], [swirl(36), 0], [swirl(26), 10], [swirl(27), 17], [swirl(16), 26], [swirl(16), 32], [0, 50]], 60, 40).save();
m = new Mesh('SM_Lighthouse_PartCompass').lathe([[0, -20], [42, -20], [48, -14], [48, 14], [44, 20], [38, 20], [36, 12], [0, 12]], 64, 30);
for (let i = 0; i < 4; i++) m.prism([polar(7, i * 90 - 45), polar(33, i * 90), polar(7, i * 90 + 45), [0, 0]], 12, i % 2 ? 15 : 19);
m.disc(6, 12, 24, 24).save();
new Mesh('SM_Lighthouse_PartBell').lathe([[0, -40], [42, -44], [46, -40], [44, -34], [34, -22], [28, 0], [24, 14], [14, 22], [8, 26], [8, 34], [0, 50]], 56, 40).save();
m = new Mesh('SM_Lighthouse_PartHelm').ring(26, 36, -12, 12, 64).lathe([[0, -18], [12, -18], [12, 18], [8, 22], [0, 22]], 32, 30);
for (let i = 0; i < 8; i++) { const at = r => [...polar(r, i * 45), 0]; m.tube([[...at(10), 3.4], [...at(37), 3.4], [...at(41), 5], [...at(46), 4]], 12, [0, 0, 1]); }
m.save();
m = new Mesh('SM_Lighthouse_PartFish');	// 꼬리가 아래, 입이 위
m.lathe([[0, -34], [10, -30], [30, -8], [36, 8], [28, 26], [12, 42], [0, 50]], 40, 50).map(0, ([x, y, z]) => [x, y * 0.62, z]);
for (const s of [1, -1]) { const from = m.v.length; m.prism(ccw([[0, -24], [s * 30, -50], [s * 6, -44]]), -6, 6).map(from, ([x, y, z]) => [x, -z, y]); }
m.save();
m = new Mesh('SM_Lighthouse_PartBeacon').lathe([[0, -44], [24, -44], [28, -38], [28, -30], [20, -26], [0, -26]], 48, 30);
m.lathe([[0, -28], [30, -26], [36, -18], [33, -14], [40, -8], [37, -3], [42, 4], [37, 11], [40, 16], [33, 22], [30, 30], [16, 40], [0, 44]], 48, 12).save();

// 1 소라: 둘레로 말려드는 파도 하나. 구멍의 가운데가 원점이다.
m = new Mesh('SM_Lighthouse_Wave');
m.tube([[15.2, -16, 0.5], [16.6, -11, 1.1], [19, -6, 1.6], [22, -1.5, 1.7], [24, 2.6, 1.5], [24.2, 6.4, 1.2], [22.6, 8.8, 0.9], [20.8, 8.4, 0.7], [20.4, 6.6, 0.4]].map(([r, a, w]) => [...polar(r, a), 1, w]), 14, [0, 0, 1], true).save();
new Mesh('SM_Lighthouse_WaveRing').ring(11, 12.6, 0, 1.6, 72).ring(27, 28.2, 0, 1.1, 96).save();
// 2 나침반: 눈금판과 장미꽃 모양 바늘판
m = new Mesh('SM_Lighthouse_Dial').ring(26.4, 28.4, 0, 1.6, 96);
for (let i = 0; i < 32; i++) m.bar(polar(i % 8 ? 24.6 : 23.2, i * 11.25), polar(26.6, i * 11.25), i % 8 ? 0.5 : 1.4, i % 8 ? 0.5 : 1.4, 0, 0.8);
m.save();
m = new Mesh('SM_Lighthouse_Rose').ring(10.9, 12.6, 0.4, 1.6, 72);
for (let i = 0; i < 16; i++) if (i % 4) { const long = i % 2 ? 16 : 19; m.prism([polar(12, i * 22.5 - 7), polar(long, i * 22.5), polar(12, i * 22.5 + 7)], 0.4, 1.1); }
m.save();
m = new Mesh('SM_Lighthouse_Needle');	// 네 방위. 하나씩 색을 따로 준다.
m.prism([polar(12, -13), [23, 0], polar(12, 13)], 0.6, 1.9).save();
// 3 종. 꼭지가 구멍 쪽이고 +x로 벌어진다.
m = new Mesh('SM_Lighthouse_Bell');
let from = m.v.length;
m.lathe([[0, 0], [1.1, 0.4], [1.2, 1.4], [2.6, 2.2], [3.3, 4], [3.6, 6.4], [4.4, 8.6], [5.2, 9.8], [5, 10.6], [0, 10.2]], 36, 40).map(from, ([x, y, z]) => [z, y, -x * 0.42]);
m.ball([11.6, 0, 0.6], 1.2, 16).save();
new Mesh('SM_Lighthouse_BellRing').ring(10.8, 13, 0, 1.8, 72).ring(27.6, 28.6, 0, 1, 96).save();
// 4 조타륜
m = new Mesh('SM_Lighthouse_Helm').ring(19.4, 23, 0, 2, 96).ring(10.8, 13.4, 0, 1.8, 72);
for (let i = 0; i < 8; i++) {
	m.bar(polar(13, i * 45), polar(20, i * 45), 1.7, 1.4, 0.3, 1.5);
	m.tube([[...polar(22.6, i * 45), 1, 0.8], [...polar(24.4, i * 45), 1, 1.4], [...polar(27, i * 45), 1, 1.5], [...polar(28.4, i * 45), 1, 0.9]], 12, [0, 0, 1], true);
	m.disc(0.8, 1.8, 2.5, 16, polar(21.2, i * 45 + 22.5));
}
m.save();
// 5 물고기 하나. +x가 바깥이고 +y로 헤엄친다. 제 가운데가 원점이다.
m = new Mesh('SM_Lighthouse_Fish');
m.tube([[0, 5.6, 1, 0.4], [0, 4.4, 1, 1.5], [0, 2, 1, 2.3], [0, -0.6, 1, 2.1], [0, -3, 1, 1.1], [0, -4.4, 1, 0.6]], 18, [0, 0, 1], true).map(0, ([x, y, z]) => [x, y, 1 + (z - 1) * 0.5]);
m.prism(ccw([[0, -3.8], [-2.6, -7.2], [-0.2, -6.2]]), 0.6, 1.4).prism(ccw([[0, -3.8], [0.2, -6.2], [2.6, -7.2]]), 0.6, 1.4).prism(ccw([[1.6, 2], [3.8, -0.8], [1.6, -1.2]]), 0.6, 1.3).save();
new Mesh('SM_Lighthouse_Reef').ring(10.8, 12.6, 0, 1.6, 72).ring(27.4, 28.4, 0, 1, 96).save();
// 6 등불: 겹겹이 도는 렌즈 고리와, 완성하면 등실로 올라가는 등명기
new Mesh('SM_Lighthouse_LensRing').ring(10.9, 12.2, 0, 1.8, 72).ring(27, 28.4, 0, 1.6, 96).save();
m = new Mesh('SM_Lighthouse_Prism');
for (const [r, half] of [[14.4, 17], [18, 18], [21.6, 19], [25, 19.5]]) for (let i = 0; i < 6; i++) { const a = -half + i * half / 3, b = a + half / 3 + 0.05; m.prism([polar(r, a), polar(r + 2.2, a), polar(r + 2.2, b), polar(r, b)], 0.2, 1.5); }
m.save();
m = new Mesh('SM_Lighthouse_Lens');	// 밑이 원점이고 위로 30이다.
m.lathe([[0, 0], [10, 0], [11, 1.5], [9.6, 3.4], [11.4, 4], [10, 6.6], [12, 7.2], [10.8, 10], [12.6, 10.8], [13, 15], [12.6, 19.2], [10.8, 20], [12, 22.8], [10, 23.4], [11.4, 26], [9.6, 26.6], [11, 28.5], [10, 30], [0, 30]], 64, 12);
for (const s of [1, -1]) { from = m.v.length; m.lathe([[0, 15.4], [1.6, 15.2], [3.2, 14.6], [3.2, 13.8], [5.2, 13.4], [5.2, 12.4], [7, 12], [7, 10], [0, 10]], 40, 15).map(from, ([x, y, z]) => [z * s, y, 15 + x * -s]); }
m.save();
// 빛줄기. +x로 100이고 끝이 넓다. 재질이 끝으로 갈수록 옅어지게 한다.
new Mesh('SM_Lighthouse_Beam').lathe([[20, 100], [6, 0]], 48, 60).map(0, ([x, y, z]) => [z, x, y]).save();

// 외장. +x가 앞, z가 위이고 큐브 중심이 원점이다. 몸통은 x, y가 ±30, z가 ±50이다.
const SCALE = 5, FOOT = -94;
const lump = (r, seed, depth) => a => r * (1 + depth * (Math.sin(a * 3 + seed) * 0.5 + Math.sin(a * 7 + seed * 2.3) * 0.32 + Math.sin(a * 13 + seed * 4.1) * 0.18));
new Mesh('SM_Lighthouse_CaseSea').lathe([[0, FOOT], [80, FOOT], [80, FOOT + 3.4], [79, FOOT + 4.4], [0, FOOT + 4.4]], 128, 30).scaled(SCALE).save();
new Mesh('SM_Lighthouse_CaseFoam').lathe([[lump(66, 1, 0.1), FOOT + 4], [lump(66, 1, 0.1), FOOT + 5], [lump(65, 1, 0.1), FOOT + 5.4], [lump(62, 1, 0.1), FOOT + 5.4]], 180, 40).scaled(SCALE).save();
new Mesh('SM_Lighthouse_CaseRock').lathe([[lump(63, 1, 0.1), FOOT + 3], [lump(61, 1.2, 0.1), FOOT + 9], [lump(55, 2, 0.09), FOOT + 11.5], [lump(53, 2.4, 0.08), FOOT + 16], [lump(46, 3, 0.05), FOOT + 18], [0, FOOT + 18]], 40, 1).scaled(SCALE).save();
// 위로 갈수록 좁아지는 돌 받침
new Mesh('SM_Lighthouse_CaseBase').square([[0, -77], [45, -77], [45, -73], [43, -72], [38, -55], [0, -55]]).scaled(SCALE).save();
new Mesh('SM_Lighthouse_CaseBelt').square([[37, -56], [40, -55.4], [40, -51], [38, -49.4], [33.4, -49.4], [33.4, -56], [37, -56]]).scaled(SCALE).save();
const box = (mesh, x0, x1, y0, y1, z0, z1) => mesh.prism([[x0, y0], [x1, y0], [x1, y1], [x0, y1]], z0, z1);
const stand = ([a, b, c]) => [c, a, b];	// (y, z) 단면을 x로 세운다.
const arch = (w, z0, z1) => [[-w, z0], [w, z0], ...Array.from({ length: 13 }, (_, i) => [w * Math.cos(Math.PI * i / 12), z1 + w * Math.sin(Math.PI * i / 12)])];
new Mesh('SM_Lighthouse_CaseDoor').prism(arch(5.4, -76, -65), 30, 44.4).map(0, stand).scaled(SCALE).save();
m = new Mesh('SM_Lighthouse_CaseDoorTrim').prism(arch(7, -76, -65), 30, 43.8).map(0, stand);
box(m, 44, 50, -9, 9, -77, -75); box(m, 44, 47, -8, 8, -75, -73.4);
m.scaled(SCALE).save();
// 벽. 둥근 창의 가운데가 원점이고, 남는 쪽(+y)에는 작은 둥근 창을 낸다.
m = new Mesh('SM_Lighthouse_CaseWall').panel(33, 25, 0.2, 3.6);
box(m, -33, 33, 33, 73.4, 0.2, 3.6);
m.scaled(SCALE).save();
new Mesh('SM_Lighthouse_CasePort').lathe([[6, 3.4], [8.6, 3.4], [8.8, 5], [8, 6], [6.8, 6], [6, 5]], 48, 40, [0, 52]).scaled(SCALE).save();
new Mesh('SM_Lighthouse_CasePane').disc(6.4, 3.4, 4.2, 40, [0, 52]).scaled(SCALE).save();
// 모서리 기둥과 붉은 띠
const CORNERS = [[1, 1], [1, -1], [-1, 1], [-1, -1]].map(([x, y]) => [x * 32.4, y * 32.4]);
m = new Mesh('SM_Lighthouse_CaseColumns');
for (const c of CORNERS) m.lathe([[0, -52], [5.6, -52], [5.6, 53], [0, 53]], 32, 30, c);
m.scaled(SCALE).save();
m = new Mesh('SM_Lighthouse_CaseStripes');
for (const c of CORNERS) for (const z of [-46, -26, -6, 14, 34]) m.lathe([[5.4, z], [6.1, z + 0.3], [6.1, z + 9.7], [5.4, z + 10]], 32, 30, c);
m.scaled(SCALE).save();
// 난간이 있는 전망대
m = new Mesh('SM_Lighthouse_CaseGallery').square([[0, 49], [37, 49], [39, 50.4], [39, 53], [35, 54], [0, 54]]);
m.lathe([[33, 53.4], [40, 57], [46, 58.4], [46, 61], [45, 62], [0, 62]], 96, 25);
m.lathe([[20.5, 61], [20.5, 70], [19.5, 71], [0, 71]], 64, 30).scaled(SCALE).save();
m = new Mesh('SM_Lighthouse_CaseRail');
for (let i = 0; i < 20; i++) m.tube([[...polar(43.4, i * 18), 61, 0.7], [...polar(43.4, i * 18), 73, 0.7]], 10, [1, 0, 0]);
for (const [z, w] of [[73, 1.1], [67.4, 0.6]]) m.ring(43.4 - w, 43.4 + w, z - w, z + w, 96);
// 등실의 창살
m.ring(18.4, 21.6, 70.4, 72.4, 72).ring(18.4, 21.6, 101.6, 104, 72);
for (let i = 0; i < 8; i++) m.tube([[...polar(20, i * 45 + 22.5), 71, 0.9], [...polar(20, i * 45 + 22.5), 103, 0.9]], 10, [1, 0, 0]);
m.scaled(SCALE).save();
new Mesh('SM_Lighthouse_CaseDome').lathe([[0, 103.4], [25, 103.4], [26, 104.6], [24.6, 106.4], [22, 110], [16.4, 116], [9, 120.4], [4, 122], [0, 122]], 72, 30).scaled(SCALE).save();
new Mesh('SM_Lighthouse_CaseFinial').lathe([[0, 121], [5, 121], [5, 123], [2.4, 124], [2.4, 125.6], [4.6, 127.6], [5, 130], [4, 132.4], [1.6, 134], [0.9, 135], [0.6, 139], [0, 140]], 32, 40).scaled(SCALE).save();

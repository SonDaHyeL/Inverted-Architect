// 오르골 큐브의 모델을 만든다: node Tools/make_box_meshes.js <출력 폴더>
// 단위와 방향은 make_clock_meshes.js와 같다. 외장(SM_Box_Case*)은 실제의 다섯 배로 저장한다.
const { Mesh, polar, saw } = require('./mesh.js');
Mesh.out = process.argv[2];
require('fs').mkdirSync(Mesh.out, { recursive: true });
let seed = 5;
const random = () => { seed = (seed * 1103515245 + 12345) & 0x7fffffff; return seed / 0x7fffffff; };

// 종 하나
new Mesh('SM_Box_Bell').lathe([[0, 0], [6.6, 0], [6.8, 0.5], [6, 1], [5, 1.3], [4.4, 2], [2.6, 2.5], [1.5, 2.6], [1.5, 3.1], [0, 3.2]], 48, 35).save();
new Mesh('SM_Box_BellRing').ring(11.5, 12.8, 0, 1).ring(26.2, 27.6, 0, 1, 96).save();
// 바닥의 태엽 손잡이와 되돌아가지 않게 잡는 톱니
new Mesh('SM_Box_Key').ring(9, 11.6, 0.4, 2.4).ring(3.8, 7.4, 0.4, 2.4, 48, [-18.4, 0]).ring(3.8, 7.4, 0.4, 2.4, 48, [18.4, 0]).save();
new Mesh('SM_Box_Ratchet').ring(23.5, saw(24, 28, 2), 0, 0.8, 288).save();
// 위아래에서 마주 보는 빗. 빗살은 뿌리가 원점이고, 가져오면 +y로 뻗는다.
new Mesh('SM_Box_Comb').bar([-17, 25], [17, 25], 4, 4, 0, 1.6).bar([-17, -25], [17, -25], 4, 4, 0, 1.6).save();
new Mesh('SM_Box_Tine').bar([0, 0], [0, -12], 3, 2, 0.7, 1.4).save();
// 바람개비
let m = new Mesh('SM_Box_Fan').ring(10.5, 12.4, 0, 1.4);
for (let i = 0; i < 5; i++) m.bar(polar(12, i * 72), polar(24.5, i * 72 + 14), 3, 9, 0.3, 1);
m.save();
new Mesh('SM_Box_FanRing').ring(26, 28, 0, 1.6, 96).save();
// 구멍 대신 돌기가 박힌 원판
new Mesh('SM_Box_Disc').ring(11.5, 27.6, 0, 0.6, 96).save();
m = new Mesh('SM_Box_Studs').ring(26.8, 28, 0, 1.2, 96).ring(11, 12.2, 0, 1.2);
for (const r of [14.5, 17.5, 20.5, 23.5]) for (let i = 0; i < 24; i++) if (random() < 0.42) m.disc(0.85, 0.5, 1.2, 12, polar(r, i * 15 + r * 7));
m.save();

// 춤추는 인형. 발끝이 원점이고 키는 36cm쯤이다.
new Mesh('SM_Box_Turntable').lathe([[0, 0], [11.8, 0], [11.8, 0.8], [11, 1.2], [9.6, 1.2], [9.2, 0.9], [0, 0.9]], 64, 30).save();
m = new Mesh('SM_Box_DancerSkin')
	.tube([[0, 0, 0.4, 0.35], [0, 0, 2.2, 0.75], [0, 0, 4.5, 0.75], [0, 0, 8, 1.05], [0, 0, 11, 1.05], [0, -0.4, 15.5, 1.5]])
	.tube([[0.2, 0.8, 15.5, 1.5], [0.8, 4, 13.8, 1.3], [1.2, 6.6, 12, 1.05], [1, 4.2, 10, 1], [0.7, 1.6, 8.2, 0.65], [0.5, 0.8, 7.2, 0.35]])
	.tube([[0, 0, 22.5, 1.1], [0, 0, 26.5, 0.85]]).ball([0.2, 0, 28.3], 2.3);
for (const s of [-1, 1]) m.tube([[0, s * 2.2, 22.6, 0.85], [0.4, s * 4.8, 25, 0.7], [0.8, s * 5.7, 28.4, 0.6], [0.9, s * 4.4, 32, 0.5], [0.9, s * 1.6, 34.6, 0.4], [0.9, s * 0.4, 35, 0.3]]);
m.save();
const frill = (r, k) => a => r + k * Math.cos(a * 14);
new Mesh('SM_Box_DancerDress').lathe([[0, 15.4], [2, 15.4], [1.75, 18], [2.4, 20.6], [2.5, 22], [1.6, 22.9], [0, 23]], 40, 40)
	.lathe([[0, 15.6], [frill(11, 0.5), 14.2], [frill(11.3, 0.5), 14.6], [0, 16.6]], 168, 30)
	.lathe([[0, 16.2], [frill(8.6, 0.4), 15.6], [frill(8.8, 0.4), 16], [0, 17.2]], 168, 30).save();
new Mesh('SM_Box_DancerHair').ball([-0.25, 0, 28.7], 2.35).ball([-1.1, 0, 31.2], 1.25).save();

// 외장. +x가 앞, z가 위이고 큐브 중심이 원점이다.
const SCALE = 5;
new Mesh('SM_Box_CaseBase').square([[0, -47], [42, -47], [42.5, -46.5], [42.5, -43], [41, -41.5], [39, -41], [37, -39], [36.5, -36], [38, -34.5], [38, -33], [0, -33]]).scaled(SCALE).save();
new Mesh('SM_Box_CaseRim').square([[31.5, 33], [37, 33], [39, 35], [39.5, 36], [39.5, 39.4], [39, 40], [31.5, 40], [31.5, 33]]).scaled(SCALE).save();
new Mesh('SM_Box_CaseStage').panel(31.6, 12.2, 35.6, 36.8).scaled(SCALE).save();
m = new Mesh('SM_Box_CasePosts');
for (const x of [-34, 34]) for (const y of [-34, 34]) {
	m.lathe([[0, -33], [3.8, -33], [3.8, -31], [2.6, -30], [2.6, -8], [3.6, -5], [4, 0], [3.6, 5], [2.6, 8], [2.6, 30], [3.8, 31], [3.8, 33], [0, 33]], 40, 40, [x, y]);
}
m.scaled(SCALE).save();
m = new Mesh('SM_Box_CaseTrim').square([[39, 36.6], [40, 36.6], [40, 38.4], [39, 38.4], [39, 36.6]]).square([[42, -45.6], [43, -45.6], [43, -44], [42, -44], [42, -45.6]]);
let from = m.v.length;
m.lathe([[0, 0], [4, 0], [4, 1], [3.4, 1.5], [0, 1.5]], 40, 30).map(from, ([x, y, z]) => [z, x, y]);
for (let k = from; k < m.v.length; k++) { m.v[k][0][0] += 39.4; m.v[k][0][2] += 37; }
m.scaled(SCALE).save();
// 뚜껑. 뒤쪽 경첩이 원점이고 +x로 덮는다.
const shift = mesh => { mesh.v = mesh.v.map(([[x, y, z], n]) => [[x + 38, y, z], n]); return mesh.scaled(SCALE); };
shift(new Mesh('SM_Box_CaseLid').square([[0, 12.6], [28, 11.4], [34, 7], [36.4, 0], [39.4, 0], [39.8, 0.6], [39.8, 4], [38.6, 5.4], [37.4, 6], [35, 10.4], [28.5, 14.4], [0, 15.8]])).save();
shift(new Mesh('SM_Box_CaseLidTrim').square([[39.4, 1.2], [40.3, 1.2], [40.3, 3.2], [39.4, 3.2], [39.4, 1.2]])
	.lathe([[0, 15], [9, 15], [9, 16], [7.6, 16.8], [4, 17], [3, 18.4], [1.6, 19.4], [2.8, 21], [2.8, 22.6], [1.4, 24], [0, 24.2]], 48, 35)
	.ring(20, 23, 9.2, 11.2, 96)).save();
shift(new Mesh('SM_Box_CaseLining').square([[0, 10.6], [30, 10.6], [30, 11.4], [0, 11.4]])).save();
shift(new Mesh('SM_Box_CaseMirror').lathe([[0, 9.8], [20.4, 9.8], [20.4, 10.8], [0, 10.8]], 96, 20)).save();

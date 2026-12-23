// 천구의 큐브의 모델을 만든다: node Tools/make_globe_meshes.js <출력 폴더>
// 단위와 방향은 make_clock_meshes.js와 같다. 외장(SM_Globe_Case*)은 실제의 다섯 배로 저장한다.
const { Mesh, polar, unit } = require('./mesh.js');
Mesh.out = process.argv[2];
require('fs').mkdirSync(Mesh.out, { recursive: true });

let seed = 11;
const random = () => { seed = (seed * 1103515245 + 12345) & 0x7fffffff; return seed / 0x7fffffff; };
const cross = (a, b) => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]];
// 뾰족한 끝이 count개인 별 모양의 반지름
const starry = (count, outer, inner) => a => { const t = Math.abs(((a * count / (2 * Math.PI)) % 1 + 1) % 1 - 0.5) * 2, h = Math.PI / count; return outer * inner * Math.sin(h) / (inner * Math.sin(h * t) + outer * Math.sin(h * (1 - t))); };
// 납작한 별. 가운데가 볼록하다.
const star = (mesh, count, outer, inner, z0, z1) => mesh.lathe([[0, z0], [starry(count, outer, inner), z0], [starry(count, outer, inner), z0 + (z1 - z0) * 0.3], [0, z1]], count * 2, 5);

// 부품. 파란 부품이 되는 것은 끝이 뾰족하고, 구멍에 들어가면 밑이 보인다.
let m = new Mesh('SM_Globe_PartStar');
m.lathe([[0, -34], [starry(5, 47, 21), -22], [starry(5, 47, 21), -10], [starry(5, 22, 13), 8], [0, 50]], 10, 5).save();
m = new Mesh('SM_Globe_PartSun').lathe([[0, -32], [18, -28], [30, -14], [33, 0], [30, 14], [18, 28], [0, 32]], 48, 50);
for (let i = 0; i < 12; i++) m.tube([[...polar(28, i * 30), 0, 7], [...polar(38, i * 30), 0, 5], [...polar(i % 2 ? 45 : 49, i * 30), 0, 0.8]], 14, [0, 0, 1]);
m.save();
m = new Mesh('SM_Globe_PartComet').lathe([[0, -8], [15, -4], [25, 8], [26, 20], [19, 33], [8, 43], [0, 50]], 40, 50);
for (let i = 0; i < 6; i++) { const at = (r, a, z, w) => [...polar(r, i * 60 + a), z, w]; m.tube([at(18, 0, 12, 8), at(25, 10, -8, 7), at(33, 24, -28, 4.5), at(41, 42, -45, 1)], 14, [0, 0, 1], true); }
m.save();
m = new Mesh('SM_Globe_PartSaturn').lathe([[0, -32], [18, -27], [28, -14], [30, 0], [26, 14], [15, 30], [6, 42], [0, 50]], 48, 50);
m.ring(34, 39, -3, 1, 64).ring(41, 48, -3, 1, 64);
for (let i = 0; i < 4; i++) m.bar(polar(26, i * 90 + 45), polar(43, i * 90 + 45), 4, 4, -2.4, 0.4);
m.save();
m = new Mesh('SM_Globe_PartArcher').lathe([[0, -44], [6, -44], [6, 12], [0, 12]], 24, 30);
m.lathe([[0, 8], [26, 4], [0, 50]], 4, 5);
for (let i = 0; i < 4; i++) { const from = m.v.length; m.prism([[4, -46], [24, -50], [24, -30], [4, -16]], -2.4, 2.4).map(from, ([x, y, z]) => { const [c, s] = polar(1, i * 90); return [x * c + z * s, x * s - z * c, y]; }); }
m.save();
// 달: 밑에 초승달을 돋을새김한 둥근 돌
m = new Mesh('SM_Globe_PartMoon').lathe([[0, -34], [26, -34], [38, -24], [42, -8], [38, 8], [27, 22], [12, 36], [0, 50]], 48, 40);
// 해가 비친 부분만 남긴 달. k는 어두운 쪽 경계로, 1이면 삭이고 -1이면 보름이다.
const lune = (mesh, r, k, z0, z1) => { const N = 20, at = i => { const a = Math.PI * (i / N - 0.5); return [r * Math.cos(a), r * Math.sin(a)]; }; for (let i = 0; i < N; i++) { const [x0, y0] = at(i), [x1, y1] = at(i + 1); mesh.prism([[x0 * k, y0], [x0, y0], [x1, y1], [x1 * k, y1]], z0, z1); } return mesh; };
lune(m, 22, 0.35, -40, -33).save();

// 1 별: 번갈아 반짝이는 작은 별. 제 가운데가 원점이다.
star(new Mesh('SM_Globe_Twinkle'), 4, 4.2, 1.3, 0, 1.6).save();
new Mesh('SM_Globe_StarRing').ring(11, 12.2, 0, 1.5, 72).ring(27.6, 28.6, 0, 1, 96).save();
// 2 해: 물결치는 햇살 하나. +x로 뻗는다.
m = new Mesh('SM_Globe_Ray');
{ const at = t => [13 + 13.5 * t, 1.1 * Math.sin(t * Math.PI * 2) * (1 - t * 0.4)], w = t => 1.75 * Math.pow(1 - t, 0.7) + 0.08; for (let i = 0; i < 16; i++) m.bar(at(i / 16), at((i + 1) / 16), w(i / 16) * 2, w((i + 1) / 16) * 2, 0.2, 1.7); }
m.save();
new Mesh('SM_Globe_SunRing').ring(10.9, 12.8, 0, 2, 72).save();
// 3 혜성: 반지름 24의 길을 +y로 달린다.
m = new Mesh('SM_Globe_Comet');
{ const on = (r, a, w) => [...polar(r, a), 1.2, w]; m.ball(on(24, 0).slice(0, 3), 1.9, 20); for (const [side, long] of [[0, 78], [1, 58], [-1, 58]]) m.tube(Array.from({ length: 13 }, (_, i) => { const t = i / 12; return on(24 + side * (0.5 + 1.7 * t), -2 - long * t, 0.95 * Math.pow(1 - t, 0.8) + 0.06); }), 8, [0, 0, 1], true); }
m.map(0, ([x, y, z]) => [x, y, 0.2 + z * 0.7]).save();
new Mesh('SM_Globe_CometRing').ring(10.9, 12.2, 0, 1.6, 72).ring(27.4, 28.4, 0, 1, 96).save();
// 4 토성: 기울어 도는 세 겹의 고리와 위성
new Mesh('SM_Globe_BandInner').ring(12.4, 16, 0, 0.7, 96).save();
new Mesh('SM_Globe_BandMiddle').ring(17, 21.6, 0, 0.7, 96).save();
new Mesh('SM_Globe_BandOuter').ring(22.6, 24.4, 0, 0.7, 96).save();
new Mesh('SM_Globe_Satellite').ball([0, 0, 1.6], 1.6, 20).save();
new Mesh('SM_Globe_SaturnRing').ring(10.7, 11.8, 0, 1.4, 72).ring(27, 27.8, 0, 0.7, 96).save();
// 5 화살: 별을 겨누는 화살 하나. +x로 날아간다.
m = new Mesh('SM_Globe_Arrow').bar([13, 0], [21, 0], 0.8, 0.8, 0.5, 1.3);
m.prism([[20.6, -1.9], [24.6, 0], [20.6, 1.9]], 0.3, 1.6);
for (const s of [1, -1]) for (let i = 0; i < 3; i++) m.bar([14.6 + i * 0.9, 0], [13.2 + i * 0.9, s * 1.7], 0.5, 0.5, 0.4, 1.2);
m.save();
m = new Mesh('SM_Globe_ZodiacRing').ring(10.9, 12.3, 0, 1.5, 72).ring(27.4, 28.6, 0, 1.2, 96);
for (let i = 0; i < 12; i++) m.bar(polar(25.8, i * 30 + 15), polar(27.6, i * 30 + 15), 0.7, 0.7, 0, 1);
m.save();
// 6 달: 차고 기우는 달. 제 가운데가 원점이다.
for (const [name, k] of [['Crescent', 0.55], ['HalfMoon', 0], ['Gibbous', -0.55], ['FullMoon', -1]]) lune(new Mesh('SM_Globe_' + name), 4.3, k, 0.3, 1.5).save();
new Mesh('SM_Globe_MoonDial').ring(4.3, 4.9, 0, 1.3, 40).save();
new Mesh('SM_Globe_MoonRing').ring(10.9, 12.4, 0, 1.6, 72).ring(27.4, 28.4, 0, 1, 96).save();

// 별자리. [적경(시), 적위(도), 밝기 1~3]과 잇는 순서
const SKY = {
	Orion: [[[5.92, 7.4, 3], [5.42, 6.3, 2], [5.53, -0.3, 2], [5.6, -1.2, 2], [5.68, -1.9, 2], [5.8, -9.7, 2], [5.24, -8.2, 3], [5.59, 9.9, 1]], [[0, 7], [7, 1], [1, 2], [2, 3], [3, 4], [4, 0], [4, 5], [5, 6], [6, 2]]],
	UrsaMajor: [[[11.06, 61.8, 3], [11.03, 56.4, 2], [11.9, 53.7, 2], [12.26, 57, 2], [12.9, 56, 2], [13.4, 54.9, 2], [13.79, 49.3, 2]], [[0, 1], [1, 2], [2, 3], [3, 0], [3, 4], [4, 5], [5, 6]]],
	UrsaMinor: [[[2.53, 89.3, 2], [17.54, 86.6, 1], [16.77, 82, 1], [15.73, 77.8, 1], [14.85, 74.2, 2], [15.35, 71.8, 2], [16.29, 75.8, 1]], [[0, 1], [1, 2], [2, 3], [3, 4], [4, 5], [5, 6], [6, 3]]],
	Cassiopeia: [[[0.15, 59.1, 2], [0.68, 56.5, 2], [0.95, 60.7, 2], [1.43, 60.2, 2], [1.91, 63.7, 1]], [[0, 1], [1, 2], [2, 3], [3, 4]]],
	Cygnus: [[[20.69, 45.3, 3], [20.37, 40.3, 2], [19.94, 35.1, 1], [19.51, 28, 2], [20.77, 34, 2], [19.75, 45.1, 2]], [[0, 1], [1, 2], [2, 3], [1, 4], [1, 5]]],
	Lyra: [[[18.62, 38.8, 3], [18.75, 37.6, 1], [18.91, 36.9, 1], [18.98, 32.7, 1], [18.83, 33.4, 1]], [[0, 1], [1, 2], [2, 3], [3, 4], [4, 1]]],
	Aquila: [[[19.85, 8.9, 3], [19.77, 10.6, 1], [19.92, 6.4, 1], [19.09, 13.9, 2], [19.42, 3.1, 1], [20.19, -0.8, 1]], [[1, 0], [0, 2], [1, 3], [3, 4], [4, 5], [5, 2]]],
	Leo: [[[10.14, 12, 3], [10.12, 16.8, 1], [10.33, 19.8, 2], [10.28, 23.4, 1], [9.88, 26, 1], [9.76, 23.8, 1], [11.24, 20.5, 2], [11.82, 14.6, 2], [11.24, 15.4, 1]], [[0, 1], [1, 2], [2, 3], [3, 4], [4, 5], [2, 6], [6, 7], [7, 8], [8, 0], [8, 6]]],
	Scorpius: [[[16.49, -26.4, 3], [16.01, -22.6, 2], [16.09, -19.8, 2], [15.98, -26.1, 2], [16.6, -28.2, 1], [16.84, -34.3, 2], [16.87, -38, 1], [16.91, -42.4, 1], [17.2, -43.2, 1], [17.62, -43, 2], [17.79, -40.1, 1], [17.71, -39, 1], [17.56, -37.1, 3]], [[2, 1], [1, 3], [1, 0], [0, 4], [4, 5], [5, 6], [6, 7], [7, 8], [8, 9], [9, 10], [10, 11], [11, 12]]],
	Sagittarius: [[[18.4, -34.4, 3], [18.35, -29.8, 2], [18.1, -30.4, 1], [18.47, -25.4, 2], [18.76, -27, 1], [18.92, -26.3, 2], [19.12, -27.7, 1], [19.04, -29.9, 2]], [[2, 1], [1, 0], [0, 2], [1, 3], [3, 4], [4, 1], [4, 5], [5, 6], [6, 7], [7, 4], [7, 0]]],
	Gemini: [[[7.58, 31.9, 2], [7.76, 28, 3], [7.34, 22, 1], [7.07, 20.6, 1], [6.63, 16.4, 2], [6.73, 25.1, 2], [6.38, 22.5, 2], [7.19, 30.2, 1]], [[0, 1], [1, 2], [2, 3], [3, 4], [0, 7], [7, 5], [5, 6]]],
	Taurus: [[[4.6, 16.5, 3], [5.44, 28.6, 2], [5.63, 21.1, 1], [4.33, 15.6, 1], [4.38, 17.5, 1], [4.48, 19.2, 1], [4.01, 12.5, 1], [3.79, 24.1, 2]], [[2, 0], [0, 3], [3, 4], [4, 5], [5, 1], [3, 6]]],
	Pegasus: [[[23.08, 15.2, 2], [23.06, 28.1, 2], [0.14, 29.1, 2], [0.22, 15.2, 2], [22.69, 10.8, 1], [21.74, 9.9, 2], [0.66, 30.9, 1], [1.16, 35.6, 2], [2.06, 42.3, 2]], [[0, 1], [1, 2], [2, 3], [3, 0], [0, 4], [4, 5], [2, 6], [6, 7], [7, 8]]],
	Bootes: [[[14.26, 19.2, 3], [14.75, 27.1, 2], [15.26, 33.3, 1], [15.03, 40.4, 1], [14.53, 38.3, 1], [14.53, 30.4, 1], [13.91, 18.4, 1]], [[0, 1], [1, 2], [2, 3], [3, 4], [4, 5], [5, 0], [0, 6]]],
	Virgo: [[[13.42, -11.2, 3], [13.17, -5.5, 1], [12.69, -1.4, 2], [12.93, 3.4, 1], [13.04, 11, 1], [12.33, -0.7, 1], [11.84, 1.8, 1], [13.58, -0.6, 1]], [[0, 1], [1, 2], [2, 3], [3, 4], [2, 5], [5, 6], [3, 7], [7, 0]]],
	CanisMajor: [[[6.75, -16.7, 3], [6.38, -18, 2], [7.14, -26.4, 2], [6.98, -29, 2], [7.4, -29.3, 1], [7.05, -23.8, 1]], [[1, 0], [0, 5], [5, 2], [2, 3], [2, 4]]],
	Crux: [[[12.44, -63.1, 3], [12.52, -57.1, 2], [12.8, -59.7, 2], [12.25, -58.7, 1]], [[0, 1], [2, 3]]],
	Centaurus: [[[14.66, -60.8, 3], [14.06, -60.4, 3], [13.66, -53.5, 2], [13.93, -47.3, 1], [14.11, -36.4, 2], [12.69, -49, 2]], [[0, 2], [1, 2], [2, 3], [3, 4], [2, 5]]],
	Carina: [[[6.4, -52.7, 3], [9.22, -69.7, 2], [10.72, -64.4, 1], [9.28, -59.3, 2], [8.38, -59.5, 2], [8.16, -47.3, 2]], [[0, 5], [5, 4], [4, 3], [3, 2], [2, 1]]],
	Eridanus: [[[1.63, -57.2, 3], [2.27, -51.5, 1], [2.97, -40.3, 1], [3.8, -36.2, 1], [4.3, -33.8, 1], [3.72, -23.2, 1], [3.55, -9.5, 1], [5.13, -5.1, 1]], [[0, 1], [1, 2], [2, 3], [3, 4], [4, 5], [5, 6], [6, 7]]],
	Grus: [[[22.14, -47, 2], [22.71, -46.9, 2], [22.49, -43.5, 1], [21.9, -37.4, 1], [22.81, -51.3, 1]], [[3, 2], [2, 1], [1, 4], [2, 0]]],
	Pavo: [[[20.43, -56.7, 2], [20.75, -66.2, 1], [19.13, -65, 1], [17.76, -64.7, 1], [18.72, -71.4, 1]], [[0, 1], [1, 4], [4, 3], [3, 2], [2, 0]]],
	Aquarius: [[[22.1, -0.3, 2], [21.53, -5.6, 2], [22.36, -1.4, 1], [22.48, 0, 1], [22.88, -7.6, 1], [22.91, -15.8, 1], [22.96, -29.6, 3]], [[1, 0], [0, 2], [2, 3], [3, 4], [4, 5], [5, 6]]]
};
const at = ([hour, dec]) => { const [c, s] = polar(Math.cos(dec * Math.PI / 180), hour * 15); return [c, s, Math.sin(dec * Math.PI / 180)]; };
const fixed = Object.values(SKY).flatMap(([stars]) => stars.map(s => ({ d: at(s), size: s[2] })));
// 별자리 사이를 채우는 잔별
const faint = [];
while (faint.length < 260) {
	const z = random() * 2 - 1, d = [...polar(Math.sqrt(1 - z * z), random() * 360), z];
	if (![...fixed, ...faint].some(s => s.d[0] * d[0] + s.d[1] * d[1] + s.d[2] * d[2] > Math.cos(0.075))) faint.push({ d, size: 0 });
}
const lines = Object.values(SKY).flatMap(([stars, pairs]) => pairs.map(([a, b]) => [at(stars[a]), at(stars[b])]));
// 두 별 사이를 구면을 따라 잇고, 별에 닿기 전에 멈춘다.
const link = (mesh, r, width, gap, sides, side) => {
	for (const [a, b] of lines) {
		const angle = Math.acos(Math.min(1, a[0] * b[0] + a[1] * b[1] + a[2] * b[2])), cut = Math.min(gap / angle, 0.35), N = Math.max(2, Math.ceil(angle / 0.06));
		mesh.tube(Array.from({ length: N + 1 }, (_, i) => { const t = cut + (1 - 2 * cut) * i / N; return [...unit(a.map((v, j) => v * (1 - t) + b[j] * t)).map(v => v * r), width]; }), sides, unit(a.map((v, j) => v + b[j])));
	}
	return mesh;
};

// 외장. +x가 앞, z가 위이고 큐브 중심이 원점이다. 천구는 북극이 z인 자세로 만들고 게임에서 기울인다.
const SCALE = 5, R = 56, FOOT = -100;
const dome = (from, to) => Array.from({ length: 41 }, (_, i) => { const a = (from + (to - from) * i / 40) * Math.PI / 180; return [R * Math.cos(a), R * Math.sin(a)]; });
new Mesh('SM_Globe_CaseNorth').lathe(dome(0, 90), 160, 60).scaled(SCALE).save();
new Mesh('SM_Globe_CaseSouth').lathe(dome(-90, 0), 160, 60).scaled(SCALE).save();
// 천구에 박힌 금빛 별
m = new Mesh('SM_Globe_CaseStars');
for (const { d, size } of [...fixed, ...faint]) {
	const from = m.v.length, u = unit(cross(Math.abs(d[2]) > 0.95 ? [1, 0, 0] : [0, 0, 1], d)), v = cross(d, u);
	if (size) star(m, size === 3 ? 8 : 5, [0, 1.15, 1.6, 2.5][size], [0, 0.5, 0.7, 0.95][size], R - 0.2, R + 0.65);
	else m.disc(0.34 + 0.25 * random(), R - 0.2, R + 0.3, 8);
	m.map(from, ([x, y, z]) => d.map((k, j) => u[j] * x + v[j] * y + k * z));
}
m.scaled(SCALE).save();
link(new Mesh('SM_Globe_CaseLines'), R + 0.05, 0.22, 0.05, 6).scaled(SCALE).save();
// 천구의 적도와 황도, 네 개의 시간권
const tilted = degrees => { const [c, s] = polar(1, degrees); return ([x, y, z]) => [x, y * c - z * s, y * s + z * c]; };
m = new Mesh('SM_Globe_CaseCircles');
const hoop = (inner, outer, half, turn) => { const from = m.v.length; m.ring(inner, outer, -half, half, 180).map(from, turn); };
hoop(R - 0.5, R + 0.3, 0.3, p => p);
hoop(R - 0.5, R + 0.3, 0.45, tilted(23.4));
m.scaled(SCALE).save();
// 받침대와 기둥
m = new Mesh('SM_Globe_CaseBase').lathe([[0, FOOT], [46, FOOT], [47, FOOT + 1], [47, FOOT + 4], [44, FOOT + 6.5], [38, FOOT + 8], [36, FOOT + 11], [0, FOOT + 11]], 96, 30).scaled(SCALE).save();
m = new Mesh('SM_Globe_CaseStem').ring(44.6, 48, FOOT + 1.6, FOOT + 3.2, 96);
m.lathe([[0, FOOT + 10], [20, FOOT + 10], [20, FOOT + 12], [11, FOOT + 14], [7, FOOT + 18], [9.5, FOOT + 22], [11, FOOT + 24], [9.5, FOOT + 26], [6, FOOT + 28], [6, FOOT + 30], [12, FOOT + 33], [12, FOOT + 36], [0, FOOT + 36]], 48, 40).scaled(SCALE).save();
// 지평선 고리를 떠받치는 네 팔
m = new Mesh('SM_Globe_CaseArms');
for (let i = 0; i < 4; i++) {
	const arc = (r, a, w) => { const [c, s] = polar(r, a); return [...polar(c, i * 90 + 45), s, w]; };
	m.tube([arc(66, -84, 2.6), ...Array.from({ length: 15 }, (_, k) => arc(70, -78 + 5.2 * k, 2.3 - 0.05 * k))], 14, [...polar(1, i * 90 + 135), 0], true);
	m.ball([...polar(70, i * 90 + 45), -2.6], 3.2, 20);
}
m.scaled(SCALE).save();
// 눈금이 새겨진 지평선 고리
m = new Mesh('SM_Globe_CaseHorizon').ring(64, 75, -1.6, 1.4, 180);
for (let i = 0; i < 72; i++) m.bar(polar(i % 6 ? 71.6 : 68.4, i * 5), polar(74, i * 5), 0.5, i % 6 ? 0.5 : 1.1, 1.2, 1.9);
m.scaled(SCALE).save();
// 천구를 세로로 두르는 자오선 고리와 축. 기운 북극 쪽 끝에 꼭지가 달린다.
m = new Mesh('SM_Globe_CaseMeridian');
hoop(58.4, 62.4, 1.5, ([x, y, z]) => [z, x, y]);
{
	const from = m.v.length;
	m.lathe([[0, 62], [4, 62], [4.4, 64], [2, 65.4], [2, 67], [4, 69], [4.4, 71.4], [3, 74], [1, 76], [0.5, 80], [0, 81]], 32, 40);
	m.lathe([[0, 55], [2, 55], [2, 63], [0, 63]], 24, 30).lathe([[0, -63], [2, -63], [2, -55], [0, -55]], 24, 30);
	m.map(from, tilted(-23.4));
}
m.scaled(SCALE).save();

// 완성하면 공방에 펼쳐지는 별하늘. 반지름이 100이다.
m = new Mesh('SM_Globe_SkyStars');
for (const { d, size } of [...fixed, ...faint]) m.ball(d.map(v => v * 100), [0.2 + 0.14 * random(), 0.38, 0.52, 0.76][size], 8);
for (let i = 0; i < 520; i++) { const z = random() * 2 - 1; m.ball([...polar(Math.sqrt(1 - z * z) * 100, random() * 360), z * 100], 0.09 + 0.12 * random(), 6); }
m.save();
link(new Mesh('SM_Globe_SkyLines'), 100, 0.11, 0.02, 5).save();

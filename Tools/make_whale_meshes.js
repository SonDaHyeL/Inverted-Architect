// 고래 큐브의 모델을 만든다: node Tools/make_whale_meshes.js <출력 폴더>
// 단위와 방향은 make_reef_meshes.js와 같다. 큰 장식(Big*)은 실제의 다섯 배로 저장하고, 마지막에 나오는 바다(Sea*, Mother*)는 실제 크기이다.
const { Mesh, polar, unit } = require('./mesh.js');
Mesh.out = process.argv[2];
require('fs').mkdirSync(Mesh.out, { recursive: true });
const { curve, blob } = require('./nature.js');
const { surface, put } = require('./sea.js');
const make = name => new Mesh('SM_Whale_' + name);
const S = 5;
let m;

// 부품. 파란 부품은 끝(+z)이 뾰족하고 노란 부품은 둥글다. 머리는 +z, 등은 +y이다.
const eyes = (m, x, y, z, r) => { for (const s of [1, -1]) m.ball([s * x, y, z], r, 16); };
m = make('PartTurtle'); { const from = m.v.length; blob(m, [0, 0, -2], [31, 36, 20], 40); for (const [x, y] of [[0, 0], [0, 19], [0, -19], [16, 10], [-16, 10], [16, -10], [-16, -10]]) blob(m, [x, y, 14 - (x * x + y * y) * 0.016], [8.4, 8.4, 5], 6); blob(m, [0, 40, 0], [11, 12, 10], 24); for (const s of [1, -1]) { m.tube(curve([[s * 20, 22, -4, 7], [s * 36, 26, -5, 7], [s * 46, 14, -7, 4]], 5), 16, [0, 0, 1], true); m.tube(curve([[s * 18, -26, -4, 6], [s * 30, -36, -6, 5.5], [s * 32, -44, -7, 3]], 5), 16, [0, 0, 1], true); m.ball([s * 8, 45, 5], 2.8, 14); } } m.save();
m = make('PartDolphin').tube(curve([[0, -8, -44, 4], [0, 0, -32, 8], [0, 5, -14, 16], [0, 6, 6, 19], [0, 3, 22, 15], [0, -1, 34, 8], [0, -3, 44, 4], [0, -3.4, 50, 0.5]], 6), 28, [1, 0, 0], true); m.tube(curve([[0, 18, 4, 7], [0, 32, -6, 5], [0, 40, -18, 2]], 5), 16, [1, 0, 0], true);
for (const s of [1, -1]) { m.tube(curve([[s * 12, -4, 10, 6], [s * 25, -14, 0, 5], [s * 33, -20, -12, 2.4]], 5), 16, [0, 1, 0.01], true); m.tube(curve([[0, -8, -42, 6], [s * 15, -9, -45, 5], [s * 28, -10, -47, 2.4]], 5), 16, [0, 1, 0], true); } eyes(m, 11.5, 6, 25, 2.8); m.save();
m = make('PartPuffer'); m.ball([0, 0, 0], 34, 48); for (let i = 0; i < 34; i++) { const z = 1 - 2 * (i + 0.5) / 34, a = i * 2.39996, s = Math.sqrt(1 - z * z); if (z < 0.86) put(m, m => m.lathe([[4.6, 31], [3, 36], [0, 41]], 14, 70), [0, 0, 0], [s * Math.cos(a), s * Math.sin(a), z]); }
eyes(m, 18, 14, 27, 7); m.tube(Array.from({ length: 25 }, (_, i) => [...polar(5, i * 15), 33.5, 2.4]), 12, [0, 0, 1], true); for (const s of [1, -1]) blob(m, [s * 38, -2, 2], [10, 8, 11], 18); blob(m, [0, 0, -40], [4, 11, 9], 18); m.save();
m = make('PartRay'); { const top = k => (u, v) => { const x = (u * 2 - 1), w = Math.abs(x), lead = 26 - 16 * w * w, trail = -30 + 34 * Math.pow(w, 1.3), t = 12 * Math.pow(Math.max(1 - Math.pow(w, 1.7), 0), 0.8) * Math.pow(Math.max(Math.sin(Math.PI * Math.min(v * 0.94 + 0.03, 1)), 0), 0.6) + 1.6; return [48 * x, trail + (lead - trail) * v, k * t + 7 * w * w - 2]; }; surface(m, top(1), 72, 30, [0, 0, 1]); surface(m, top(-1), 72, 30, [0, 0, -1]); m.tube(Array.from({ length: 73 }, (_, i) => { const p = top(1)(i / 72, 1), q = top(-1)(i / 72, 1); return [p[0], p[1], (p[2] + q[2]) / 2, (p[2] - q[2]) / 2 + 0.6]; }), 12, [0, 0, 1], true); m.tube(Array.from({ length: 73 }, (_, i) => { const p = top(1)(i / 72, 0), q = top(-1)(i / 72, 0); return [p[0], p[1], (p[2] + q[2]) / 2, (p[2] - q[2]) / 2 + 0.6]; }), 12, [0, 0, 1], true);
	m.tube(curve([[0, -26, 0, 4], [2, -36, 1, 2.6], [-3, -46, 2, 2]], 5), 12, [0, 0, 1], true); for (const s of [1, -1]) { m.tube(curve([[s * 9, 24, 0, 4], [s * 11, 34, 0, 3.4], [s * 8, 41, 0, 2.6]], 5), 12, [0, 0, 1], true); m.ball([s * 11, 17, 8], 3.6, 14); } } m.save();
// 새끼 고래: 통통한 몸을 위에서 본 모습
m = make('PartCalf'); m.tube(curve([[0, 44, 0, 6], [0, 36, 2, 18], [0, 18, 3, 26], [0, -2, 2, 25], [0, -20, 0, 15], [0, -34, 0, 7], [0, -42, 1, 4]], 6), 36, [1, 0, 0], true); for (const s of [1, -1]) { m.tube(curve([[s * 20, 14, -4, 7], [s * 34, 4, -9, 7], [s * 42, -10, -12, 3.4]], 5), 18, [0, 0, 1], true); m.tube(curve([[0, -38, 1, 6], [s * 14, -42, 2, 6.4], [s * 27, -38, 3, 3]], 5), 18, [0, 0, 1], true); m.ball([s * 19, 32, 8], 3, 16); } blob(m, [0, 20, 28], [5, 7, 4], 18); m.save();
m = make('PartNarwhal').tube(curve([[0, -6, -44, 4], [0, 0, -34, 9], [0, 4, -18, 18], [0, 4, -2, 20], [0, 1, 10, 15], [0, -1, 17, 9]], 6), 28, [1, 0, 0], true); { const N = 28, K = 70, f = (u, v) => { const a = u * 2 * Math.PI, t = v * 6 - u, w = t - Math.floor(t), r = 5 * (1 - v) * (0.82 + 0.25 * Math.sin(Math.PI * w)) + 0.15; return [r * Math.cos(a), r * Math.sin(a), 14 + 36 * v]; }; surface(m, f, N, K, p => [p[0], p[1], 0.2]); }
for (const s of [1, -1]) { m.tube(curve([[s * 14, -4, 0, 6], [s * 25, -12, -8, 5.6], [s * 31, -16, -18, 3]], 5), 16, [0, 1, 0.01], true); m.tube(curve([[0, -6, -42, 6], [s * 14, -7, -44, 5.4], [s * 26, -8, -41, 2.6]], 5), 16, [0, 1, 0], true); } eyes(m, 12, 5, 10, 2.8); m.save();

// 매끈한 따개비 셋
m = make('BigBarnacle'); const barnacle = (m, at, R) => put(m, m => m.lathe([[a => R * (1 + 0.05 * Math.cos(a * 8)), -0.2], [a => R * 0.82 * (1 + 0.05 * Math.cos(a * 8)), R * 0.55], [R * 0.52, R], [R * 0.4, R * 0.96], [R * 0.34, R * 0.7], [0, R * 0.6]], 48, 45), at, [0, 0, 1]); barnacle(m, [0, 0, 0], 3.2); barnacle(m, [4.6, 1.8, 0], 2.2); barnacle(m, [1.6, -4.6, 0], 1.8); m.scaled(S).save();

// 어미 고래. +x가 머리이고 몸의 가운데가 원점이다. 혹등고래의 비율을 따른다. 무늬와 헤엄은 재질(M_Whale)이 맡는다.
{
	// 자리마다 [x, 등의 높이, 배의 높이, 반너비, 가장 넓은 곳의 높이]
	const body = curve([[53, -0.2, -0.2, 0, -0.2], [51.6, 2, -3, 4.4, -0.4], [48, 3.4, -5.4, 6.6, -0.8], [42, 4.9, -8.8, 8.4, -1.6], [33, 7, -12.6, 10.4, -2.6], [22, 9.6, -15, 12.4, -2.6], [8, 11.8, -15.2, 13.2, -1.6], [-8, 11.8, -13, 12, -0.6], [-24, 9.6, -9.2, 8.9, 0.2], [-40, 6.4, -5.4, 5.2, 0.5], [-53, 4.1, -2.9, 2.6, 0.6], [-63, 2.6, -1.4, 1.7, 0.6], [-68, 1.6, -0.4, 1.2, 0.6]], 10), last = body.length - 1;
	const at = t => { const k = Math.min(Math.max(t, 0), 1) * last, i = Math.min(Math.floor(k), last - 1), f = k - i; return body[i].map((v, q) => v + (body[i + 1][q] - v) * f); };
	const step = (a, b, x) => { x = Math.min(Math.max((x - a) / (b - a), 0), 1); return x * x * (3 - 2 * x); }, bell = (x, w) => Math.exp(-x * x / (w * w));
	const find = x => { let a = 0, b = 1; for (let q = 0; q < 30; q++) { const c = (a + b) / 2; if (at(c)[0] > x) a = c; else b = c; } return a; };
	// 입선: 주둥이 끝에서 옆을 따라오다 눈 밑에서 아래로 꺾인다. 옆에서 잰 각도이다.
	const mouth = x => 0.1 - 0.3 * step(50, 34, x) - 0.55 * Math.pow(step(33, 23, x), 1.6);
	const skin = (x0, d, o = 0) => {
		const [x, top, bot, w, mid] = x0, c = Math.cos(d), s = Math.sin(d), side = Math.abs(c) < 1e-9 ? 0 : Math.sign(c), e = Math.atan2(s, Math.abs(c));
		let r = o;
		if (x > 22.4) { const q = e - mouth(x), far = step(22.4, 26, x) * step(53, 50, x); r += far * (0.55 * bell(q + 0.13, 0.11) - 0.35 * bell(q, 0.05)); }
		const lip = mouth(Math.max(x, 23)); r -= step(lip - 0.1, lip - 0.34, e) * step(-6, 6, x) * step(52, 47, x) * 0.62 * Math.pow(0.5 + 0.5 * Math.cos(e * 41), 5);	// 목의 주름
		r += 0.55 * bell(e - 1.5708, 0.13) * step(31, 36, x) * step(52, 46, x) + 1.15 * bell(e - 1.5708, 0.24) * bell(x - 31, 3.4) + 0.5 * bell(e - 1.5708, 0.2) * step(-20, -30, x) * (0.6 + 0.4 * Math.cos(x * 0.95));	// 주둥이의 등줄기, 숨구멍의 둔덕, 꼬리의 등줄기
		const h = s > 0 ? top - mid : mid - bot, flat = s > 0 ? 0.86 + 0.14 * step(44, 20, x) : 0.92;
		return [x, side * Math.pow(Math.abs(c), flat) * w + c * r, mid + s * h + s * r];
	};
	m = make('MotherBody'); surface(m, (u, v) => skin(at(v), u * 2 * Math.PI), 256, 190, p => [0, p[1], p[2] + 1]); m.save();
	const thick = q => Math.pow(Math.max(1 - Math.pow(Math.abs(q), 2.2), 0), 0.6);
	const pec = (s, k) => (u, v) => { const q = u * 2 - 1, chord = (4.7 + 1.1 * Math.sin(Math.PI * Math.min(v * 1.2, 1))) * Math.pow(Math.max(1 - Math.pow(v, 3.2), 0), 0.5) + 0.05, lead = q > 0 ? 0.32 * Math.sin(v * 34) * q * step(0.12, 0.3, v) * (1 - v) : 0; return [21 - 15 * Math.pow(v, 1.5) + q * chord + lead, s * (9.4 + 37 * v - 5 * v * v), -8.4 - 13 * v + 5.5 * v * v + k * 1.35 * (1 - 0.72 * v) * thick(q) * (1 + 0.18 * q)]; };
	const fluke = (s, k) => (u, v) => { const lead = -59 - 22 * Math.pow(v, 1.75), trail = -69.5 - 11.5 * Math.pow(v, 0.72) - 2.3 * Math.sin(Math.PI * Math.min(v * 1.25, 1)), q = u * 2 - 1; return [lead + (trail - lead) * u, s * 28 * v * (1 - 0.06 * v), 0.7 + 2.6 * v * v + k * 1.5 * (1 - 0.78 * v) * thick(q)]; };
	const eye = s => skin(at(find(26)), s > 0 ? -0.2 : Math.PI + 0.2, 0.1);
	m = make('MotherTop'); for (const s of [1, -1]) { surface(m, pec(s, 1), 28, 70); surface(m, fluke(s, 1), 24, 44); surface(m, (u, v) => { const lead = -17 - 9 * Math.pow(v, 0.8), trail = -27.5 + 1.6 * Math.sin(Math.PI * v) - 0.9 * v; return [lead + (trail - lead) * u, s * 0.75 * (1 - 0.8 * v) * thick(u * 2 - 1), 9.6 - 2 * u * (1 - v) + 5.6 * v]; }, 20, 20, [0, s, 0]); const p = eye(s); blob(m, [p[0], p[1] - s * 0.5, p[2]], [1.7, 0.8, 1], 24); } m.save();
	m = make('MotherUnder'); for (const s of [1, -1]) { surface(m, pec(s, -1), 28, 70, [0, 0, -1]); surface(m, fluke(s, -1), 24, 44, [0, 0, -1]); } m.save();
	m = make('MotherDark');
	for (const s of [1, -1]) {
		m.tube(Array.from({ length: 60 }, (_, i) => { const x = 53 - 29.6 * Math.pow(i / 59, 1.3), e = mouth(x); return [...skin(at(find(x)), s > 0 ? e : Math.PI - e, 0.22 + 0.3 * step(43, 49, x) * step(53, 52, x)), 0.17 * step(23, 27, x) + 0.05]; }), 8, [0, 0.2, 1], true);
		m.tube(Array.from({ length: 14 }, (_, i) => { const v = i / 13; return [...skin(at(find(32.4 - v * 2.6)), 1.5708 - s * (0.035 + 0.075 * v), -0.1), 0.07 + 0.17 * Math.sin(Math.PI * v)]; }), 8, [0, 0, 1], true);	// 숨구멍 두 줄
		const p = eye(s); blob(m, [p[0] + 0.1, p[1] - s * 0.02, p[2] - 0.1], [0.72, 0.42, 0.5], 20);
	} m.save();
}
// 방을 채우는 바다. 안쪽을 보는 반지름 100의 공과, 물결 자국이 난 모래 바닥이다.
m = make('SeaDome').ball([0, 0, 0], 100, 96); m.v = m.v.map(([p, n]) => [p, n.map(x => -x)]); for (let i = 0; i < m.v.length; i += 3) [m.v[i + 1], m.v[i + 2]] = [m.v[i + 2], m.v[i + 1]]; m.save();
m = make('SeaFloor'); { const f = (x, y) => { const d = Math.hypot(x, y); return 9 * Math.sin(x * 0.014 + 1) * Math.cos(y * 0.017) + 4 * Math.sin(x * 0.031 + y * 0.025) + 1.3 * Math.sin(x * 0.03 + y * 0.13 + 2 * Math.sin(x * 0.02)) + 60 * Math.pow(d / 620, 4); }; surface(m, (u, v) => { const x = (u - 0.5) * 1300, y = (v - 0.5) * 1300; return [x, y, f(x, y)]; }, 170, 170); } m.save();

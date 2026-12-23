// 시계 큐브의 모델을 만든다: node Tools/make_clock_meshes.js <출력 폴더>
// 큐브 면에 붙는 장치는 실제 크기(cm)이고 바닥이 z=0이다. 부품은 한 변이 100cm인 상자에 맞춘다.
// 겉면을 덮는 외장(SM_Case_*)은 나뭇결 크기를 큐브 몸통과 맞추려고 실제의 다섯 배로 저장한다.
const fs = require('fs'), out = process.argv[2];
fs.mkdirSync(out, { recursive: true });
const sub = (a, b) => a.map((v, i) => v - b[i]), dot = (a, b) => a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
const cross = (a, b) => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]];
const unit = a => { const l = Math.hypot(...a) || 1; return a.map(v => v / l); };

class Mesh {
	constructor(name) { this.name = name; this.v = []; }
	tri(p, n) {
		const g = cross(sub(p[1], p[0]), sub(p[2], p[0]));
		if (Math.hypot(...g) < 1e-7) return;
		const sum = [0, 1, 2].map(i => n[0][i] + n[1][i] + n[2][i]);
		for (const i of dot(g, sum) < 0 ? [0, 2, 1] : [0, 1, 2]) this.v.push([p[i], n[i]]);
	}
	quad(p, n) { this.tri([p[0], p[1], p[2]], [n[0], n[1], n[2]]); this.tri([p[0], p[2], p[3]], [n[0], n[2], n[3]]); }
	// 단면을 z축 둘레로 돌린다. 반지름에는 각도의 함수를 쓸 수 있고, 나아가는 방향의 오른쪽이 바깥이다.
	lathe(profile, sides, crease = 35, center = [0, 0]) {
		const P = (k, i) => { const [r, z] = profile[k], a = 2 * Math.PI * i / sides, R = typeof r === 'function' ? r(a) : r; return [center[0] + R * Math.cos(a), center[1] + R * Math.sin(a), z]; };
		const K = profile.length - 1, limit = Math.cos(crease * Math.PI / 180), F = [];
		for (let k = 0; k < K; k++) { F.push([]); for (let i = 0; i < sides; i++) F[k].push(unit(cross(sub(P(k + 1, i + 1), P(k, i)), sub(P(k + 1, i), P(k, i + 1))))); }
		for (let k = 0; k < K; k++) for (let i = 0; i < sides; i++) {
			const N = (di, dk) => { let s = [0, 0, 0]; for (const x of [i, (i + di + sides) % sides]) for (const y of [k, k + dk]) if (y >= 0 && y < K && dot(F[y][x], F[k][i]) > limit) s = s.map((v, j) => v + F[y][x][j]); return unit(s); };
			this.quad([P(k, i), P(k, i + 1), P(k + 1, i + 1), P(k + 1, i)], [N(-1, -1), N(1, -1), N(1, 1), N(-1, 1)]);
		}
		return this;
	}
	ring(inner, outer, z0, z1, sides = 72, center) { const b = 0.25; const o = d => typeof outer === 'function' ? a => outer(a) - d : outer - d; return this.lathe([[inner, z0], [o(0), z0], [o(0), z1 - b], [o(b), z1], [inner + b, z1], [inner, z1 - b], [inner, z0]], sides, 30, center); }
	disc(r, z0, z1, sides = 32, center) { return this.lathe([[0, z0], [r, z0], [r, z1 - 0.25], [r - 0.25, z1], [0, z1]], sides, 30, center); }
	// 위에서 본 볼록 다각형(반시계 방향)을 z0에서 z1까지 세운다.
	prism(points, z0, z1) {
		const up = [0, 0, 1], down = [0, 0, -1];
		for (let i = 1; i < points.length - 1; i++) {
			this.tri([points[0], points[i], points[i + 1]].map(p => [...p, z1]), [up, up, up]);
			this.tri([points[0], points[i], points[i + 1]].map(p => [...p, z0]), [down, down, down]);
		}
		points.forEach((p, i) => { const q = points[(i + 1) % points.length], n = unit([q[1] - p[1], p[0] - q[0], 0]); this.quad([[...p, z0], [...q, z0], [...q, z1], [...p, z1]], [n, n, n, n]); });
		return this;
	}
	bar(from, to, w0, w1, z0, z1) { const d = unit([to[0] - from[0], to[1] - from[1], 0]), s = [-d[1], d[0]]; const at = (p, w) => [p[0] + s[0] * w / 2, p[1] + s[1] * w / 2]; return this.prism([at(from, -w0), at(to, -w1), at(to, w1), at(from, w0)], z0, z1); }
	// 속이 빈 상자 기둥: 네모난 단면을 층층이 쌓는다. [반너비, 높이]
	square(profile) {
		const from = this.v.length, turn = Math.SQRT1_2;
		this.lathe(profile.map(([half, z]) => [half * Math.SQRT2, z]), 4, 20);
		for (let i = from; i < this.v.length; i++) this.v[i] = this.v[i].map(([x, y, z]) => [(x - y) * turn, (x + y) * turn, z]);
		return this;
	}
	// 둥근 창이 뚫린 네모 판
	panel(half, hole, z0, z1) {
		const N = 96, up = [0, 0, 1], down = [0, 0, -1];
		for (let i = 0; i < N; i++) {
			const at = k => { const a = 2 * Math.PI * k / N, c = [Math.cos(a), Math.sin(a)], s = half / Math.max(Math.abs(c[0]), Math.abs(c[1])); return { c, inner: [c[0] * hole, c[1] * hole], outer: [c[0] * s, c[1] * s] }; };
			const a = at(i), b = at(i + 1), m = (a.c[0] + b.c[0]) / 2, n = (a.c[1] + b.c[1]) / 2, side = Math.abs(m) > Math.abs(n) ? [Math.sign(m), 0, 0] : [0, Math.sign(n), 0];
			for (const [z, d] of [[z1, up], [z0, down]]) this.quad([[...a.inner, z], [...a.outer, z], [...b.outer, z], [...b.inner, z]], [d, d, d, d]);
			this.quad([[...a.inner, z0], [...b.inner, z0], [...b.inner, z1], [...a.inner, z1]], [[-a.c[0], -a.c[1], 0], [-b.c[0], -b.c[1], 0], [-b.c[0], -b.c[1], 0], [-a.c[0], -a.c[1], 0]]);
			this.quad([[...a.outer, z0], [...b.outer, z0], [...b.outer, z1], [...a.outer, z1]], [side, side, side, side]);
		}
		return this;
	}
	// x축을 따라 누운 반원 기둥. inner가 0보다 크면 아치 모양 띠이다.
	arch(inner, outer, x0, x1, base) {
		const N = 64;
		for (let i = 0; i < N; i++) {
			const at = k => { const a = Math.PI * k / N; return [Math.cos(a), Math.sin(a)]; }, a = at(i), b = at(i + 1);
			const P = (c, r, x) => [x, c[0] * r, base + c[1] * r], O = (c, s) => [0, c[0] * s, c[1] * s];
			this.quad([P(a, outer, x0), P(b, outer, x0), P(b, outer, x1), P(a, outer, x1)], [O(a, 1), O(b, 1), O(b, 1), O(a, 1)]);
			if (inner > 0) this.quad([P(a, inner, x0), P(b, inner, x0), P(b, inner, x1), P(a, inner, x1)], [O(a, -1), O(b, -1), O(b, -1), O(a, -1)]);
			for (const [x, d] of [[x0, -1], [x1, 1]]) this.quad([P(a, inner, x), P(a, outer, x), P(b, outer, x), P(b, inner, x)], Array(4).fill([d, 0, 0]));
		}
		return this;
	}
	// 만든 뒤 [x, y, z]를 옮긴다. 회전이나 축 바꾸기에 쓴다.
	map(from, f) { for (let i = from; i < this.v.length; i++) this.v[i] = [f(this.v[i][0]), f(this.v[i][1])]; return this; }
	scaled(k) { this.v = this.v.map(([p, n]) => [p.map(x => x * k), n]); return this; }
	save() {
		const f = a => a.map(x => x.toFixed(4)).join(' ');
		let s = 'o ' + this.name + '\n';
		for (const [p] of this.v) s += 'v ' + f(p) + '\n';
		for (const [p] of this.v) s += 'vt ' + f([(p[0] + 50) / 100, (p[1] + 50) / 100]) + '\n';
		for (const [, n] of this.v) s += 'vn ' + f(n) + '\n';
		for (let i = 1; i < this.v.length; i += 3) s += `f ${i}/${i}/${i} ${i + 1}/${i + 1}/${i + 1} ${i + 2}/${i + 2}/${i + 2}\n`;
		fs.writeFileSync(`${out}/${this.name}.obj`, s);
		console.log(this.name, this.v.length / 3, 'tris');
	}
}
const polar = (r, deg) => [r * Math.cos(deg * Math.PI / 180), r * Math.sin(deg * Math.PI / 180)];
const frac = x => x - Math.floor(x);
const teeth = (count, r, depth) => a => { const d = Math.abs(frac(a * count / (2 * Math.PI)) - 0.5) * 2; return r - depth * Math.min(1, Math.max(0, (d - 0.4) / 0.25)); };
const saw = (count, r, depth) => a => r - depth * Math.pow(frac(a * count / (2 * Math.PI)), 0.7);

// 째깍거리는 톱니와, 그 위에서 까딱이는 닻
let m = new Mesh('SM_Clock_Escape').ring(17.5, saw(15, 22.5, 3.2), 0, 1.1, 240).ring(11.5, 13.5, 0, 1.1);
for (let i = 0; i < 5; i++) m.bar(polar(13, i * 72), polar(18, i * 72), 1.8, 1.8, 0, 0.9);
m.save();
m = new Mesh('SM_Clock_Anchor').disc(2.4, 0, 1.8);	// 돌아가는 축이 원점이다.
for (const s of [-1, 1]) m.bar([0, 0], [s * 11, -3], 2.6, 2.2, 0.2, 1.5).bar([s * 10.5, -2], [s * 12.5, -7.5], 2.4, 0.9, 0.2, 1.5);
m.save();
// 오르골 핀이 꽂히는 판
new Mesh('SM_Clock_Comb').ring(12, 27.5, 0, 0.5, 96).ring(26.5, 28, 0, 1.1, 96).ring(11.5, 13, 0, 1.1, 96).save();
// 태엽 바퀴와 소용돌이 태엽
m = new Mesh('SM_Clock_Balance').ring(24.5, 28, 0, 1.4, 96).ring(11.5, 13, 0, 1.4);
for (let i = 0; i < 3; i++) m.bar(polar(12.5, i * 120), polar(25, i * 120), 1.6, 1.6, 0.2, 1.2);
for (let i = 0; i < 12; i++) m.disc(0.8, 1.2, 1.8, 10, polar(26.2, i * 30 + 15));
m.save();
m = new Mesh('SM_Clock_Spring');
for (let i = 0; i < 150; i++) { const p = k => polar(14 + 9 * k / 150, k * 7.2); m.bar(p(i), p(i + 1.05), 0.7, 0.7, 0, 0.8); }
m.save();
// 맞물려 도는 톱니들: 가운데 24개, 모서리 14개
new Mesh('SM_Clock_GearBig').ring(11.5, teeth(24, 18, 1.8), 0, 1.2, 384).save();
m = new Mesh('SM_Clock_GearSmall').ring(6.2, teeth(14, 10.6, 1.8), 0, 1.2, 224).disc(2, 0, 1.7);
for (let i = 0; i < 4; i++) m.bar(polar(1.5, i * 90), polar(6.6, i * 90), 1.5, 1.5, 0, 1);
m.save();
// 시계추. 매달린 곳이 원점이다.
new Mesh('SM_Clock_Pendulum').disc(2.2, 0, 1.9).bar([0, 0], [0, -40], 1.3, 1.3, 0.5, 1.3).lathe([[0, 0.2], [7, 0.2], [7, 1], [5.6, 1.6], [0, 1.9]], 48, 30, [0, -42]).save();
m = new Mesh('SM_Clock_Scale');
for (let i = -5; i <= 5; i++) m.bar(polar(49.5, i * 5 - 90), polar(i % 5 ? 51 : 52, i * 5 - 90), 0.6, 0.6, 0, 0.5);
m.save();
// 시계판과 바늘
m = new Mesh('SM_Clock_Dial').ring(27, 28.6, 0, 1.2, 96).ring(11.5, 12.5, 0, 0.8, 72);
for (let i = 0; i < 60; i++) m.bar(polar(i % 5 ? 25.6 : i % 15 ? 22.5 : 20.5, i * 6), polar(26.6, i * 6), i % 5 ? 0.4 : i % 15 ? 1.1 : 1.8, i % 5 ? 0.4 : i % 15 ? 1.1 : 1.8, 0, 0.7);
m.save();
new Mesh('SM_Clock_HandLong').disc(2.2, 0, 1.1).prism([[-0.9, -5], [0.9, -5], [1.3, 14], [0, 25], [-1.3, 14]], 0, 0.7).save();
new Mesh('SM_Clock_HandShort').disc(2.6, 0, 0.7).prism([[-1.1, -4], [1.1, -4], [2.2, 9], [0, 16.5], [-2.2, 9]], 0, 0.6).save();

// 끼우는 부품. 편향 부품은 +z 끝이 뾰족하다.
new Mesh('SM_Part_Barrel').lathe([[0, -40], [36, -40], [40, -36], [40, -30], [teeth(20, 49, 6), -30], [teeth(20, 50, 6), -28], [teeth(20, 50, 6), -14], [teeth(20, 49, 6), -12], [42, -12], [42, 22], [38, 26], [31, 26], [31, 21], [25, 21], [25, 26], [18, 26], [18, 21], [12, 21], [12, 46], [9, 50], [0, 50]], 160, 30).save();
m = new Mesh('SM_Part_Drum').lathe([[0, -50], [42, -50], [46, -46], [46, -38], [41, -36], [41, 36], [46, 38], [46, 46], [42, 50], [26, 50], [24, 44], [0, 44]], 64, 30);
[0, 5, 2, 7, 3, 6, 1, 4, 5, 0, 6, 2].forEach((k, i) => { const z = -30 + k * 8.5, a = i * 30, c = polar(40, a), e = polar(47, a), s = polar(2.4, a + 90); m.prism([[c[0] - s[0], c[1] - s[1]], [e[0] - s[0], e[1] - s[1]], [e[0] + s[0], e[1] + s[1]], [c[0] + s[0], c[1] + s[1]]], z - 2.4, z + 2.4); });
m.save();
new Mesh('SM_Part_Bob').lathe([[0, -50], [10, -50], [13, -46], [10, -40], [14, -36], [33, -30], [42, -20], [43, -8], [38, 6], [0, 50]], 48, 25).save();
new Mesh('SM_Part_Jewel').lathe([[0, -44], [26, -44], [46, -22], [47, -14], [40, 0], [0, 50]], 8, 1).lathe([[42, -21], [50, -21], [50, -13], [42, -13], [42, -21]], 64, 30).save();

// 완성하면 겉을 덮는 탁상시계 외장. +x가 앞, z가 위이고 큐브 중심이 원점이다. 받침 바닥은 z=-50이다.
const SCALE = 5;
new Mesh('SM_Case_Base').square([[0, -47], [44, -47], [45, -46], [45, -42], [43.5, -40.5], [41, -40], [39.5, -37.5], [38.5, -34.5], [38.5, -33], [0, -33]]).scaled(SCALE).save();
new Mesh('SM_Case_Cornice').square([[0, 33], [36, 33], [37, 34], [39.5, 36.5], [40.5, 37], [40.5, 39], [39.5, 40], [0, 40]]).scaled(SCALE).save();
new Mesh('SM_Case_Arch').arch(0, 34, -34, 34, 40).scaled(SCALE).save();
// 면에 붙는 판. 장치처럼 z=0이 몸통 겉면이다.
new Mesh('SM_Case_Front').panel(33, 27, 0.2, 3.6).scaled(SCALE).save();
new Mesh('SM_Case_Side').panel(33, 25, 0.2, 3.6).scaled(SCALE).save();
// 황동 장식: 발, 모서리 기둥, 아치 띠와 부챗살, 꼭대기 장식
m = new Mesh('SM_Case_Feet');
for (const x of [-39, 39]) for (const y of [-39, 39]) m.lathe([[0, -50], [3, -50], [5, -48.5], [5, -47], [3.5, -45.5], [0, -45.5]], 32, 40, [x, y]);
m.scaled(SCALE).save();
m = new Mesh('SM_Case_Columns');
for (const x of [-34.5, 34.5]) for (const y of [-34.5, 34.5]) m.lathe([[0, -33], [4, -33], [4, -30.5], [3, -29.5], [3.6, -28.5], [2.5, -27], [a => 2.4 - 0.25 * Math.cos(a * 10), -26], [a => 2.2 - 0.25 * Math.cos(a * 10), 26], [2.5, 27], [3.6, 28.5], [3, 29.5], [4, 30.5], [4, 33], [0, 33]], 80, 30, [x, y]);
m.scaled(SCALE).save();
m = new Mesh('SM_Case_Trim').arch(32, 35.2, 33, 36, 40).arch(32, 35.2, -36, -33, 40);
for (let i = 1; i < 12; i++) { const a = i * 15 * Math.PI / 180, w = 0.45, d = [Math.cos(a), Math.sin(a)], s = [-d[1] * w, d[0] * w], from = m.v.length, far = i % 2 ? 22 : 29; m.prism([[d[0] * 11 - s[0], d[1] * 11 - s[1]], [d[0] * far - s[0], d[1] * far - s[1]], [d[0] * far + s[0], d[1] * far + s[1]], [d[0] * 11 + s[0], d[1] * 11 + s[1]]], 34, 34.9).map(from, ([x, y, z]) => [z, x, y]); for (let k = from; k < m.v.length; k++) m.v[k][0][2] += 40; }
m.arch(0, 9, 34, 35.4, 40);
m.lathe([[0, 73], [6, 73], [6, 75], [3, 76.5], [2, 78], [4.5, 80], [5.6, 83], [4.5, 86], [2, 88], [1.2, 91], [0, 94]], 40, 40);
m.scaled(SCALE).save();
new Mesh('SM_Case_Window').lathe([[24.2, 3], [28, 3.6], [28, 4.4], [27, 5.2], [25.6, 5.2], [24.6, 4.4], [24.2, 3]], 96, 40).scaled(SCALE).save();
new Mesh('SM_Case_Bezel').lathe([[28.2, 3.2], [32.4, 3.6], [32.4, 5], [31.4, 6.6], [30, 7.2], [29, 6.4], [28.6, 5], [28.2, 3.2]], 128, 40).scaled(SCALE).save();
new Mesh('SM_Case_Face').lathe([[0, 3], [28.8, 3], [28.8, 4], [0, 4]], 128, 20).scaled(SCALE).save();
// 로마 숫자와 분 눈금. y가 위이다.
m = new Mesh('SM_Case_Numerals');
const ROMAN = ['XII', 'I', 'II', 'III', 'IIII', 'V', 'VI', 'VII', 'VIII', 'IX', 'X', 'XI'];
const WIDTH = { I: 1.5, V: 3.6, X: 3.6 }, H = 2.7;
ROMAN.forEach((text, hour) => {
	const from = m.v.length, total = [...text].reduce((s, c) => s + WIDTH[c], 0);
	let x = -total / 2;
	for (const c of text) {
		const w = WIDTH[c], mid = x + w / 2, e = w / 2 - 0.5;
		if (c === 'I') m.bar([mid, -H], [mid, H], 0.75, 0.75, 4, 4.25);
		if (c === 'V') m.bar([mid - e, H], [mid, -H], 0.9, 0.7, 4, 4.25).bar([mid, -H], [mid + e, H], 0.4, 0.4, 4, 4.25);
		if (c === 'X') m.bar([mid - e, H], [mid + e, -H], 0.9, 0.9, 4, 4.25).bar([mid - e, -H], [mid + e, H], 0.4, 0.4, 4, 4.25);
		x += w;
	}
	const a = -hour * Math.PI / 6;
	const spin = ([px, py, pz]) => [px * Math.cos(a) - py * Math.sin(a), px * Math.sin(a) + py * Math.cos(a), pz];
	m.map(from, spin);
	for (let k = from; k < m.v.length; k++) { m.v[k][0][0] += 21.6 * Math.sin(-a); m.v[k][0][1] += 21.6 * Math.cos(a); }
});
for (let i = 0; i < 60; i++) m.bar(polar(i % 5 ? 26.4 : 25.9, i * 6), polar(27.5, i * 6), i % 5 ? 0.3 : 0.9, i % 5 ? 0.3 : 0.9, 4, 4.25);
m.ring(25.6, 25.9, 4, 4.4, 128).ring(27.5, 27.8, 4, 4.4, 128).scaled(SCALE).save();

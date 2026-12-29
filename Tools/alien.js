// 외계 묶음의 make_*_meshes.js가 함께 쓰는 도구. 단위와 방향은 make_reef_meshes.js와 같고, 외장(Case*)은 실제의 다섯 배로 저장한다.
const { Mesh, polar, unit } = require('./mesh.js');
const { curve, blob } = require('./nature.js');
// 큰 공이 각져 보이지 않도록 위아래로도 촘촘하게 나눈다.
Mesh.prototype.ball = function ([x, y, z], r, sides = 24) { const n = Math.max(12, Math.round(sides / 2)); return this.lathe(Array.from({ length: n + 1 }, (_, i) => { const a = Math.PI * (i / n - 0.5); return [r * Math.cos(a), z + r * Math.sin(a)]; }), sides, 60, [x, y]); };

// 이 큐브의 모델을 만드는 함수. 저장 폴더는 명령줄에서 받는다.
function begin(prefix) {
	Mesh.out = process.argv[2];
	require('fs').mkdirSync(Mesh.out, { recursive: true });
	return name => new Mesh(`SM_${prefix}_${name}`);
}
const finish = m => m.scaled(5).save();
// 단면을 매끄럽게 이어 돌린다.
const smooth = (m, points, sides = 64, steps = 8, crease = 50, center) => m.lathe(curve(points, steps).map(([r, z]) => [Math.max(r, 0), z]), sides, crease, center);
// 가운데가 at인 도넛. z를 축으로 돈다.
const torus = (m, [x, y, z], R, r, sides = 72, n = 20) => m.lathe(Array.from({ length: n + 1 }, (_, i) => { const a = -Math.PI / 2 + 2 * Math.PI * i / n; return [R + r * Math.cos(a), z + r * Math.sin(a)]; }), sides, 70, [x, y]);
// 모서리가 아주 둥근 상자. p가 클수록 네모지다. keep이 false인 자리는 비우고, inside면 안쪽에서 보이는 면을 만든다.
function pillow(m, c, half, p = 4, N = 24, { keep = null, inside = false } = {}) {
	const at = d => { const k = Math.pow(d.reduce((s, x, i) => s + Math.pow(Math.abs(x) / half[i], p), 0), -1 / p), q = d.map(x => x * k), n = unit(q.map((x, i) => Math.sign(x) * Math.pow(Math.abs(x) / half[i], p - 1) / half[i])); return [q.map((x, i) => x + c[i]), inside ? n.map(x => -x) : n]; };
	for (let a = 0; a < 3; a++) for (const s of [1, -1]) for (let i = 0; i < N; i++) for (let j = 0; j < N; j++) {
		const q = [[i, j], [i + 1, j], [i + 1, j + 1], [i, j + 1]].map(([u, v]) => { const d = [0, 0, 0]; d[a] = s * half[a]; d[(a + 1) % 3] = (2 * u / N - 1) * half[(a + 1) % 3]; d[(a + 2) % 3] = (2 * v / N - 1) * half[(a + 2) % 3]; return at(d); });
		if (keep && !keep([0, 1, 2].map(k => (q[0][0][k] + q[2][0][k]) / 2))) continue;
		m.quad(q.map(x => x[0]), q.map(x => x[1]));
	}
	return m;
}
// 모서리가 둥근 네모 테두리의 점
const frame = (a, A, B, n = 5) => { const r = Math.pow(Math.pow(Math.abs(Math.cos(a)) / A, n) + Math.pow(Math.abs(Math.sin(a)) / B, n), -1 / n); return [r * Math.cos(a), r * Math.sin(a)]; };
const inFrame = (x, y, A, B, n = 5) => Math.pow(Math.abs(x) / A, n) + Math.pow(Math.abs(y) / B, n) < 1;
// 한 점을 축으로 기울인다.
const tilt = (m, from, [x0, y0, z0], [i, j], deg) => { const c = Math.cos(deg * Math.PI / 180), s = Math.sin(deg * Math.PI / 180), o = [x0, y0, z0]; return m.map(from, p => { const q = [...p], a = p[i] - o[i], b = p[j] - o[j]; q[i] = o[i] + a * c - b * s; q[j] = o[j] + a * s + b * c; return q; }); };
// 울퉁불퉁한 돌
function rock(m, at, size, seed, sides = 28, rough = 0.16) {
	const from = m.v.length; blob(m, [0, 0, 0], [1, 1, 1], sides);
	const f = ([x, y, z]) => 1 + rough * (Math.sin(x * 3.1 + seed) * Math.cos(y * 2.7 + seed * 1.7) + 0.6 * Math.sin(z * 4.3 + x * 2 + seed * 2.3));
	for (let i = from; i < m.v.length; i += 3) { const p = [0, 1, 2].map(k => m.v[i + k][0].map((v, a) => at[a] + v * size[a] * f(m.v[i + k][0]))); for (let k = 0; k < 3; k++) { const q = m.v[i + k][0], e = 0.02; const g = [0, 1, 2].map(a => { const d = [...q]; d[a] += e; return (f(d) - f(q)) / e; }); m.v[i + k] = [p[k], unit(q.map((v, a) => (v - g[a] * 0.9) / size[a]))]; } }
	return m;
}
// 뾰족한 수정. dir 쪽으로 자란다.
function gem(m, at, r, h, dir = [0, 0, 1], sides = 6, spin = 0.3) {
	const from = m.v.length, turn = i => 2 * Math.PI * i / sides + spin, P = (R, z, i) => [R * Math.cos(turn(i)), R * Math.sin(turn(i)), z];
	for (let i = 0; i < sides; i++) for (const [a, b, c, d] of [[r * 0.82, 0, r, h * 0.62], [r, h * 0.62, r * 0.12, h]]) { const q = [P(a, b, i), P(a, b, i + 1), P(c, d, i + 1), P(c, d, i)], n = unit([Math.cos((turn(i) + turn(i + 1)) / 2), Math.sin((turn(i) + turn(i + 1)) / 2), (a - c) / (d - b)]); m.quad(q, [n, n, n, n]); }
	m.ball([0, 0, h - r * 0.14], r * 0.13, 12);
	const Z = unit(dir), X = unit(Math.abs(Z[2]) > 0.99 ? [1, 0, 0] : [Z[1], -Z[0], 0]), Y = [Z[1] * X[2] - Z[2] * X[1], Z[2] * X[0] - Z[0] * X[2], Z[0] * X[1] - Z[1] * X[0]];
	return m.map(from, ([x, y, z]) => at.map((a, k) => a + X[k] * x + Y[k] * y + Z[k] * z));
}
// 끼운 구멍을 두르는 테와 등. 부품이 지나가도록 2보다 낮다.
const collar = m => m.lathe([[16.4, 0], [16.4, 0.7], [15.6, 1.3], [12.6, 1.3], [11.8, 0.8], [11.6, 0]], 96, 45);
const lamp = m => blob(m, [0, 0, 1.0], [1.9, 1.9, 0.9], 28);
// 부품의 바닥에 두는 둥근 받침
const foot = (m, r = 36) => m.lathe([[0, -47], [r - 3, -47], [r, -44], [r, -38], [r - 3, -35], [0, -35]], 64, 40);

module.exports = { Mesh, polar, unit, curve, blob, begin, finish, smooth, torus, pillow, frame, inFrame, tilt, rock, gem, collar, lamp, foot };

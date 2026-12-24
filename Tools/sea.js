// 조개와 산호를 만드는 도구. 바다 묶음의 make_*_meshes.js가 함께 쓴다.
const { polar, unit, teeth } = require('./mesh.js');
const { curve, blob } = require('./nature.js');

// f(u, v)가 정하는 매끈한 면. u와 v는 0~1이고 법선은 up 쪽을 본다.
function sheet(m, f, nu, nv, up = [0, 0, 1]) {
	const e = 1e-3, at = (i, j) => f(i / nu, j / nv);
	const normal = (i, j) => { const u = Math.min(Math.max(i / nu, e), 1 - e), v = Math.min(Math.max(j / nv, e), 1 - e), a = f(u + e, v).map((x, k) => x - f(u - e, v)[k]), b = f(u, v + e).map((x, k) => x - f(u, v - e)[k]); let n = [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]; const l = Math.hypot(...n) || 1, s = n[0] * up[0] + n[1] * up[1] + n[2] * up[2] < 0 ? -1 : 1; return n.map(x => x * s / l); };
	for (let i = 0; i < nu; i++) for (let j = 0; j < nv; j++) m.quad([at(i, j), at(i + 1, j), at(i + 1, j + 1), at(i, j + 1)], [normal(i, j), normal(i + 1, j), normal(i + 1, j + 1), normal(i, j + 1)]);
	return m;
}
// 부채꼴 조가비. 가운데가 원점이고 반지름은 R, 볼록한 높이는 H이다. back이면 아래쪽도 볼록하다.
function scallop(m, R, H, back = 0.05) {
	const shell = (k, side) => (u, v) => { const a = (u - 0.5) * 2.6, s = v, r = R * 1.55 * s * (1 + 0.035 * Math.cos(a * 14.5) * s); const dome = Math.pow(Math.max(Math.sin(Math.PI * Math.min(0.06 + s * 0.94, 1)), 0), 0.62) * Math.pow(Math.cos(a * 1.15), 0.5); return [r * Math.sin(a), r * Math.cos(a) - R * 0.78, side * (H * k * dome * (1 + 0.1 * Math.cos(a * 14.5) * s))]; };
	sheet(m, shell(1, 1), 72, 18); sheet(m, shell(back, -1), 72, 18, [0, 0, -1]);
	for (const s of [1, -1]) blob(m, [s * R * 0.2, -R * 0.74, H * 0.12], [R * 0.24, R * 0.13, H * 0.3], 14);
	return m;
}
// 납작하게 감긴 소라. 가운데가 원점이고 바깥 반지름은 R이다.
function snail(m, R, flat = 1) {
	const N = 90, P = []; for (let i = 0; i <= N; i++) { const a = i / N * Math.PI * 5.2, k = Math.exp((a - Math.PI * 5.2) * 0.165), r = R * 0.66 * k, w = R * 0.34 * k; P.push([r * Math.cos(a), r * Math.sin(a), 0, w]); }
	const from = m.v.length; m.tube(P, 16, [0, 0, 1], true); return m.map(from, ([x, y, z]) => [x, y, z * flat + R * 0.3 * flat]);
}
// 도톰한 불가사리
function starfish(m, R, H) {
	const from = m.v.length; for (let i = 0; i < 5; i++) { const at = (r, w) => [...polar(R * r, 90 + i * 72), 0, R * w]; m.tube(curve([at(0, 0.3), at(0.35, 0.25), at(0.68, 0.17), at(0.9, 0.1)], 5), 18, [0, 0, 1], true); }
	return m.map(from, ([x, y, z]) => [x, y, z * H / (R * 0.3)]);
}
// 여러 겹으로 휘어진 면. sheet와 같지만 점마다 뒤집지 않고 면 전체를 한쪽으로만 향하게 한다. up은 앞쪽을 어림하는 방향이거나, 자리에서 그 방향을 구하는 함수이다.
function surface(m, f, nu, nv, up = [0, 0, 1]) {
	const e = 2e-3, points = [], normals = [], at = (i, j) => i * (nv + 1) + j;
	let sum = 0;
	for (let i = 0; i <= nu; i++) for (let j = 0; j <= nv; j++) {
		const u = Math.min(Math.max(i / nu, e), 1 - e), v = Math.min(Math.max(j / nv, e), 1 - e);
		const a = f(u + e, v).map((x, k) => x - f(u - e, v)[k]), b = f(u, v + e).map((x, k) => x - f(u, v - e)[k]);
		const c = [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]];
		const p = f(i / nu, j / nv), ahead = typeof up === 'function' ? up(p) : up;
		sum += c[0] * ahead[0] + c[1] * ahead[1] + c[2] * ahead[2];
		points.push(p); normals.push(unit(c));
	}
	const side = sum < 0 ? -1 : 1;
	for (let i = 0; i < nu; i++) for (let j = 0; j < nv; j++) { const q = [at(i, j), at(i + 1, j), at(i + 1, j + 1), at(i, j + 1)]; m.quad(q.map(x => points[x]), q.map(x => normals[x].map(v => v * side))); }
	return m;
}
// from부터 만든 것의 z를 out으로, y를 up 쪽으로 세워 at에 놓는다.
function place(m, from, at, out = [0, 0, 1], up = [0, 1, 0]) {
	const Z = unit(out), d = up[0] * Z[0] + up[1] * Z[1] + up[2] * Z[2], Y = unit(up.map((x, i) => x - Z[i] * d)), X = [Y[1] * Z[2] - Y[2] * Z[1], Y[2] * Z[0] - Y[0] * Z[2], Y[0] * Z[1] - Y[1] * Z[0]];
	return m.map(from, ([x, y, z]) => at.map((a, i) => a + X[i] * x + Y[i] * y + Z[i] * z));
}
// f(t)를 따라 도는 닫힌 관
const loop = (m, f, r, n = 96, side = [0, 0, 1], sides = 12) => m.tube(Array.from({ length: n + 1 }, (_, i) => [...f(i / n), r]), sides, side);
// 모서리가 둥근 네모. 각도별 반지름이다. power가 클수록 네모지다.
const square = (half, power = 4) => a => half / Math.pow(Math.pow(Math.abs(Math.cos(a)), power) + Math.pow(Math.abs(Math.sin(a)), power), 1 / power);
// 모서리가 둥근 상자. half는 축마다의 절반 크기이다.
function box(m, center, half, r = 1.2, steps = 2) {
	const L = [];
	for (let i = 0; i <= steps; i++) L.push([-1, -Math.tan(Math.PI / 4 * (1 - i / steps))]);
	for (let i = 0; i <= steps; i++) L.push([1, Math.tan(Math.PI / 4 * i / steps)]);
	for (let a = 0; a < 3; a++) for (const s of [1, -1]) {
		const u = (a + 1) % 3, v = (a + 2) % 3;
		const at = (i, j) => { const d = [0, 0, 0], p = [0, 0, 0]; d[a] = s; d[u] = L[i][1]; d[v] = L[j][1]; const n = unit(d); p[a] = center[a] + s * (half[a] - r) + r * n[a]; p[u] = center[u] + L[i][0] * (half[u] - r) + r * n[u]; p[v] = center[v] + L[j][0] * (half[v] - r) + r * n[v]; return [p, n]; };
		for (let i = 0; i < L.length - 1; i++) for (let j = 0; j < L.length - 1; j++) { const q = [at(i, j), at(i + 1, j), at(i + 1, j + 1), at(i, j + 1)]; m.quad(q.map(x => x[0]), q.map(x => x[1])); }
	}
	return m;
}
// 점들을 부드럽게 잇는 관과, 두 점을 잇는 곧은 막대
const pipe = (m, points, r, sides = 14, steps = 6, side = [0.123, 0.31, 0.94]) => m.tube(curve(points.map(p => p.length > 3 ? p : [...p, r]), steps), sides, side, true);
const rod = (m, a, b, r, sides = 8) => m.tube([[...a, r], [...b, r]], sides, Math.abs(a[2] - b[2]) > Math.hypot(a[0] - b[0], a[1] - b[1]) ? [1, 0, 0] : [0, 0, 1]);
// fn이 원점에 만든 것을 at에 세워 놓는다.
const put = (m, fn, at, out, up = Math.abs(out[2]) > 0.9 ? [1, 0, 0] : [0, 0, 1]) => { const from = m.v.length; fn(m); return place(m, from, at, out, up); };
// 겉면에 박힌 못
const rivet = (m, at, out, r = 0.9) => put(m, m => blob(m, [0, 0, 0], [r, r, r * 0.7], 10), at, out);
// 바큇살이 있는 톱니바퀴
const gear = (m, R, n, h = 2) => { m.ring(R * 0.66, teeth(n, R * 1.08, R * 0.18), 0, h, n * 12); m.ring(R * 0.12, R * 0.3, 0, h * 1.25, 32); for (let i = 0; i < 5; i++) m.bar(polar(R * 0.25, i * 72), polar(R * 0.7, i * 72), R * 0.17, R * 0.17, 0.2, h * 0.85); return m; };
// 못 박힌 둥근 창의 테와 유리
const porthole = R => [m => { m.lathe([[R * 0.72, -0.4], [R * 1.12, -0.4], [R * 1.12, 1.2], [R * 1.02, 2], [R * 0.8, 2], [R * 0.72, 1.2]], 40, 35); for (let i = 0; i < 8; i++) rivet(m, [...polar(R * 0.95, i * 45 + 22), 2], [0, 0, 1], R * 0.09); }, m => m.lathe([[R * 0.76, 0.4], [R * 0.5, 1.2], [0, 1.6]], 32, 60)];

module.exports = { sheet, surface, scallop, snail, starfish, place, loop, square, box, pipe, rod, put, rivet, gear, porthole };

// 모델을 만드는 도구. make_*_meshes.js가 함께 쓴다.
const fs = require('fs');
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
	// 거울처럼 뒤집어 옮겨도 면이 안쪽을 보지 않게 법선에 맞춰 차례를 바꾼다.
	map(from, f) {
		const v = this.v, zero = f([0, 0, 0]);
		for (let i = from; i < v.length; i++) v[i] = [f(v[i][0]), sub(f(v[i][1]), zero)];
		for (let i = from; i + 2 < v.length; i += 3) {
			const g = cross(sub(v[i + 1][0], v[i][0]), sub(v[i + 2][0], v[i][0])), sum = [0, 1, 2].map(k => v[i][1][k] + v[i + 1][1][k] + v[i + 2][1][k]);
			if (dot(g, sum) < 0) [v[i + 1], v[i + 2]] = [v[i + 2], v[i + 1]];
		}
		return this;
	}
	// 점들을 잇는 둥근 관. points는 [x, y, z, 반지름]이고 양 끝은 둥글게 닫는다. side는 관과 나란하지 않은 방향이고, smooth면 굵기가 변하는 곳도 매끈하다.
	tube(points, sides = 16, side = [1, 0, 0], smooth = false) {
		const at = points.map(p => p.slice(0, 3)), K = points.length;
		const rings = points.map((p, k) => {
			const t = unit(sub(at[Math.min(k + 1, K - 1)], at[Math.max(k - 1, 0)])), u = unit(cross(t, side)), v = cross(t, u);
			const a = Math.max(k - 1, 0), b = Math.min(k + 1, K - 1), slope = (points[b][3] - points[a][3]) / Math.hypot(...sub(at[b], at[a]));
			return Array.from({ length: sides + 1 }, (_, i) => { const c = Math.cos(2 * Math.PI * i / sides), s = Math.sin(2 * Math.PI * i / sides), n = u.map((x, j) => x * c + v[j] * s); return [n.map((x, j) => at[k][j] + x * p[3]), smooth ? unit(n.map((x, j) => x - t[j] * slope)) : n]; });
		});
		for (let k = 0; k + 1 < K; k++) for (let i = 0; i < sides; i++) { const q = [rings[k][i], rings[k][i + 1], rings[k + 1][i + 1], rings[k + 1][i]]; this.quad(q.map(x => x[0]), q.map(x => x[1])); }
		for (const k of [0, K - 1]) this.ball(at[k], points[k][3], sides);
		return this;
	}
	ball([x, y, z], r, sides = 24) { return this.lathe(Array.from({ length: 13 }, (_, i) => { const a = Math.PI * (i / 12 - 0.5); return [r * Math.cos(a), z + r * Math.sin(a)]; }), sides, 60, [x, y]); }
	scaled(k) { this.v = this.v.map(([p, n]) => [p.map(x => x * k), n]); return this; }
	save() {
		const f = a => a.map(x => x.toFixed(4)).join(' ');
		let s = 'o ' + this.name + '\n';
		for (const [p] of this.v) s += 'v ' + f(p) + '\n';
		for (const [p] of this.v) s += 'vt ' + f((this.v.uv ?? (() => [0, 0]))(p)) + '\n';	// 물 말고는 무늬 좌표를 쓰지 않는다. 비워 두면 용량이 크게 준다.
		for (const [, n] of this.v) s += 'vn ' + f(n) + '\n';
		for (let i = 1; i < this.v.length; i += 3) s += `f ${i}/${i}/${i} ${i + 1}/${i + 1}/${i + 1} ${i + 2}/${i + 2}/${i + 2}\n`;
		fs.writeFileSync(`${Mesh.out}/${this.name}.obj`, s);
		console.log(this.name, this.v.length / 3, 'tris');
	}
}
const polar = (r, deg) => [r * Math.cos(deg * Math.PI / 180), r * Math.sin(deg * Math.PI / 180)];
const frac = x => x - Math.floor(x);
const teeth = (count, r, depth) => a => { const d = Math.abs(frac(a * count / (2 * Math.PI)) - 0.5) * 2; return r - depth * Math.min(1, Math.max(0, (d - 0.4) / 0.25)); };
const saw = (count, r, depth) => a => r - depth * Math.pow(frac(a * count / (2 * Math.PI)), 0.7);

module.exports = { Mesh, polar, frac, teeth, saw, unit };

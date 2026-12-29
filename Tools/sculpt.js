// 찰흙처럼 서로 녹아 붙는 모양을 만드는 도구. 나무줄기와 뿌리, 동물처럼 이음매가 보이면 어색한 것에 쓴다.
// 가지와 덩어리마다 겉까지의 거리를 재어 부드럽게 더하고, 겉면을 촘촘한 격자에서 뽑아낸다.
const { unit } = require('./mesh.js');
const { curve } = require('./nature.js');

const sub = (a, b) => [a[0] - b[0], a[1] - b[1], a[2] - b[2]], dot = (a, b) => a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
const cross = (a, b) => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]];

class Sculpt {
	// step은 격자 한 칸, blend는 맞닿은 덩어리가 녹아 붙는 폭이다.
	constructor(step, blend) { this.step = step; this.blend = blend; this.shapes = []; }
	add(low, high, segments) { this.shapes.push({ low, high, segments }); return this; }
	// 점 [x, y, z, 반지름]을 잇는 가지. bark를 주면 결을 따라 골이 진다: { ridges: 골의 수, depth: 깊이, twist: 한 단위마다 감기는 라디안 }
	limb(points, { bark, steps = 6 } = {}) {
		const P = curve(points, steps).map(p => [p[0], p[1], p[2], Math.max(p[3], 0.2)]), pad = this.blend * 5, segments = [];
		let u = null, along = 0;
		for (let i = 0; i + 1 < P.length; i++) {
			const a = P[i], b = P[i + 1], d = sub(b, a), l2 = dot(d, d), l = Math.sqrt(l2);
			if (l < 1e-6) continue;
			const t = d.map(x => x / l);
			u = unit(u ? sub(u, t.map(x => x * dot(u, t))) : cross(t, Math.abs(t[2]) < 0.9 ? [0, 0, 1] : [1, 0, 0]));	// 결이 갑자기 돌지 않게 앞 토막의 방향을 이어 간다.
			const v = cross(t, u), side = u, s0 = along, r = Math.max(a[3], b[3]) + pad;
			segments.push({ low: [0, 1, 2].map(k => Math.min(a[k], b[k]) - r), high: [0, 1, 2].map(k => Math.max(a[k], b[k]) + r), at: (x, y, z) => {
				const p = [x - a[0], y - a[1], z - a[2]], k = Math.min(1, Math.max(0, dot(p, d) / l2)), o = [p[0] - d[0] * k, p[1] - d[1] * k, p[2] - d[2] * k];
				let radius = a[3] + (b[3] - a[3]) * k;
				if (bark) {
					const s = s0 + l * k, w = Math.atan2(dot(o, v), dot(o, side)), sway = bark.twist * s + 0.5 * Math.sin(s * 0.11 + points.length);
					const ridge = Math.abs(Math.sin(bark.ridges * w / 2 + sway)) * 0.65 + Math.abs(Math.sin((bark.ridges + 3) * w / 2 - sway * 0.6 + 1)) * 0.35;
					radius *= 1 + bark.depth * (ridge - 0.6);
				}
				return Math.hypot(...o) - radius;
			} });
			along += l;
		}
		return this.add([0, 1, 2].map(k => Math.min(...segments.map(s => s.low[k]))), [0, 1, 2].map(k => Math.max(...segments.map(s => s.high[k]))), segments);
	}
	// 가운데가 at인 찌그러진 공. pitch만큼 앞(+x)을 들고 yaw만큼 돌린다.
	ball(at, size, { yaw = 0, pitch = 0 } = {}) {
		const [cy, sy, cp, sp] = [Math.cos(yaw * Math.PI / 180), Math.sin(yaw * Math.PI / 180), Math.cos(pitch * Math.PI / 180), Math.sin(pitch * Math.PI / 180)];
		const X = [cy * cp, sy * cp, sp], Y = [-sy, cy, 0], Z = [-cy * sp, -sy * sp, cp], r = Math.max(...size) + this.blend * 5;
		const low = at.map(x => x - r), high = at.map(x => x + r);
		return this.add(low, high, [{ low, high, at: (x, y, z) => {
			const p = [x - at[0], y - at[1], z - at[2]], q = [dot(p, X) / size[0], dot(p, Y) / size[1], dot(p, Z) / size[2]], k = Math.hypot(...q);
			return k < 1e-4 ? -Math.min(...size) : k * (k - 1) / Math.hypot(q[0] / size[0], q[1] / size[1], q[2] / size[2]);
		} }]);
	}
	// carve(x, y, z)이 0보다 큰 곳은 깎아 낸다.
	build(m, carve) {
		const h = this.step, low = [0, 1, 2].map(k => Math.min(...this.shapes.map(s => s.low[k]))), N = [0, 1, 2].map(k => Math.ceil((Math.max(...this.shapes.map(s => s.high[k])) - low[k]) / h) + 2);
		const at = (i, j, k) => (i * N[1] + j) * N[2] + k, sum = new Float32Array(N[0] * N[1] * N[2]), near = new Float32Array(sum.length).fill(1e9), touched = [];
		for (const shape of this.shapes) {
			touched.length = 0;
			for (const s of shape.segments) {
				const a = [0, 1, 2].map(k => Math.max(0, Math.ceil((s.low[k] - low[k]) / h))), b = [0, 1, 2].map(k => Math.min(N[k] - 1, Math.floor((s.high[k] - low[k]) / h)));
				for (let i = a[0]; i <= b[0]; i++) for (let j = a[1]; j <= b[1]; j++) for (let k = a[2]; k <= b[2]; k++) {
					const c = at(i, j, k), d = s.at(low[0] + i * h, low[1] + j * h, low[2] + k * h);
					if (near[c] === 1e9) touched.push(c);
					if (d < near[c]) near[c] = d;
				}
			}
			for (const c of touched) { sum[c] += Math.exp(Math.min(-near[c] / this.blend, 40)); near[c] = 1e9; }
		}
		const f = near;
		for (let c = 0; c < f.length; c++) f[c] = -this.blend * Math.log(sum[c] + 1e-3);
		if (carve) for (let i = 0; i < N[0]; i++) for (let j = 0; j < N[1]; j++) for (let k = 0; k < N[2]; k++) { const c = at(i, j, k); f[c] = Math.max(f[c], carve(low[0] + i * h, low[1] + j * h, low[2] + k * h)); }
		// 겉이 지나는 칸마다 점을 하나 두고 이웃한 네 칸을 잇는다.
		const value = (x, y, z) => { const i = Math.min(N[0] - 2, Math.max(0, Math.floor(x))), j = Math.min(N[1] - 2, Math.max(0, Math.floor(y))), k = Math.min(N[2] - 2, Math.max(0, Math.floor(z))), a = x - i, b = y - j, c = z - k; let s = 0; for (let q = 0; q < 8; q++) s += f[at(i + (q & 1), j + (q >> 1 & 1), k + (q >> 2))] * (q & 1 ? a : 1 - a) * (q & 2 ? b : 1 - b) * (q & 4 ? c : 1 - c); return s; };
		const made = new Map(), corner = [];
		for (let q = 0; q < 8; q++) corner.push([q & 1, q >> 1 & 1, q >> 2]);
		const point = (i, j, k) => {
			const c = at(i, j, k);
			if (made.has(c)) return made.get(c);
			let n = 0, p = [0, 0, 0];
			const v = corner.map(([a, b, d]) => f[at(i + a, j + b, k + d)]);
			for (let q = 0; q < 8; q++) for (const e of [1, 2, 4]) if (!(q & e) && (v[q] < 0) !== (v[q | e] < 0)) { const t = v[q] / (v[q] - v[q | e]); p = p.map((x, w) => x + corner[q][w] + (corner[q | e][w] - corner[q][w]) * t); n++; }
			const g = [i + p[0] / n, j + p[1] / n, k + p[2] / n], normal = unit([0, 1, 2].map(w => { const a = [...g], b = [...g]; a[w] += 0.9; b[w] -= 0.9; return value(...a) - value(...b); }));
			const r = [g.map((x, w) => low[w] + x * h), normal];
			made.set(c, r);
			return r;
		};
		for (let i = 1; i < N[0] - 1; i++) for (let j = 1; j < N[1] - 1; j++) for (let k = 1; k < N[2] - 1; k++) {
			const inside = f[at(i, j, k)] < 0;
			for (const [other, around] of [[at(i + 1, j, k), [[i, j - 1, k - 1], [i, j, k - 1], [i, j, k], [i, j - 1, k]]], [at(i, j + 1, k), [[i - 1, j, k - 1], [i, j, k - 1], [i, j, k], [i - 1, j, k]]], [at(i, j, k + 1), [[i - 1, j - 1, k], [i, j - 1, k], [i, j, k], [i - 1, j, k]]]]) {
				if (inside !== f[other] < 0) { const q = around.map(p => point(...p)); m.quad(q.map(x => x[0]), q.map(x => x[1])); }
			}
		}
		return m;
	}
}
module.exports = { Sculpt };

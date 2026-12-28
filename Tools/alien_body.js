// 외계 큐브마다 다른 몸통을 만든다. make_*_meshes.js가 저마다 제 것을 부른다.
// Core와 Block은 한 변이 100인 칸이다. Face*는 한 면(60 x 60)의 장식이고 +z가 바깥, z = 0이 겉면이며, Frame은 큐브 전체에 두른다. 둘 다 다섯 배로 저장한다.
// 면의 가운데는 구멍과 장치가 쓰므로 반지름 21.5 안을 비우고, 부품이 스치지 않도록 2보다 낮게 만든다.
const { polar, unit, curve, blob, finish, torus, gem } = require('./alien.js');
const HALF = 30, CORNERS = [[1, 1], [-1, 1], [-1, -1], [1, -1]];

// 모서리를 둥글린 상자. bend를 주면 겉면을 울퉁불퉁하게 밀고, 그때는 flat으로 면을 잘게 나눈다.
function box(m, c, half, r, { seg = 4, flat = 1, bend = null } = {}) {
	const steps = h => { const a = []; for (let k = seg; k > 0; k--) a.push(-(h - r + r * Math.tan(k / seg * Math.PI / 4))); for (let k = 0; k <= flat; k++) a.push((h - r) * (2 * k / flat - 1)); for (let k = 1; k <= seg; k++) a.push(h - r + r * Math.tan(k / seg * Math.PI / 4)); return a; };
	const at = p => { const q = p.map((x, i) => Math.max(-(half[i] - r), Math.min(half[i] - r, x))), n = unit(p.map((x, i) => x - q[i])), d = bend ? bend(q.map((x, i) => x + r * n[i]), n) : 0; return [q.map((x, i) => x + (r + d) * n[i]), n]; };
	for (let a = 0; a < 3; a++) for (const s of [1, -1]) {
		const b = (a + 1) % 3, e = (a + 2) % 3, U = steps(half[b]), V = steps(half[e]);
		const grid = U.map(u => V.map(v => { const p = [0, 0, 0]; p[a] = s * half[a]; p[b] = u; p[e] = v; return at(p); }));
		// 밀린 겉면의 기울기는 옆의 점에서 구한다.
		const normal = (i, j) => { const [p, n] = grid[i][j]; if (!bend || !i || !j || i === U.length - 1 || j === V.length - 1) return n; const x = grid[i + 1][j][0].map((v, k) => v - grid[i - 1][j][0][k]), y = grid[i][j + 1][0].map((v, k) => v - grid[i][j - 1][0][k]), g = unit([x[1] * y[2] - x[2] * y[1], x[2] * y[0] - x[0] * y[2], x[0] * y[1] - x[1] * y[0]]); return g.map(v => v * s); };
		for (let i = 0; i + 1 < U.length; i++) for (let j = 0; j + 1 < V.length; j++) { const q = [[i, j], [i + 1, j], [i + 1, j + 1], [i, j + 1]]; m.quad(q.map(([x, y]) => grid[x][y][0].map((v, k) => v + c[k])), q.map(([x, y]) => normal(x, y))); }
	}
	return m;
}
// 칸의 여섯 면에 같은 것을 붙인다. draw는 +z를 바깥으로 만든다.
function sides(m, draw) {
	const turns = [p => p, ([x, y, z]) => [x, -y, -z], ([x, y, z]) => [z, x, y], ([x, y, z]) => [-z, -x, y], ([x, y, z]) => [y, z, x], ([x, y, z]) => [-y, -z, x]];
	for (const turn of turns) { const f = m.v.length; draw(); m.map(f, turn); }
	return m;
}
const stud = (m, x, y, z, r, h) => m.lathe([[r, z - 0.4], [r, z + h * 0.55], [r * 0.72, z + h * 0.9], [0, z + h]], 20, 60, [x, y]);
const button = (m, x, y, r, h, n = 36) => m.lathe([[r, -0.3], [r, h - 0.35], [r - 0.35, h], [0, h]], n, 40, [x, y]);
const ringAt = (m, x, y, R, r, z = r * 0.4) => torus(m, [x, y, z], R, r, 48, 10);
const line = (m, points, r, z = 0.15) => m.tube(points.map(([x, y]) => [x, y, z, r]), 10, [0, 0, 1], true);
// 칸 사이를 메우는 줄눈. 가운데 칸의 구멍 둘레는 비운다.
const seams = (m, r) => { for (const s of [1, -1]) for (const t of [1, -1]) { line(m, [[s * 10, t * 12.6], [s * 10, t * 29.4]], r, -r * 0.2); line(m, [[t * 12.6, s * 10], [t * 29.4, s * 10]], r, -r * 0.2); } };
// 양 끝을 막지 않은 곧은 막대
function rod(m, p, q, r, n = 12) {
	const t = unit(q.map((v, k) => v - p[k])), h = Math.abs(t[0]) < 0.7 ? [1, 0, 0] : [0, 1, 0], x = unit([t[1] * h[2] - t[2] * h[1], t[2] * h[0] - t[0] * h[2], t[0] * h[1] - t[1] * h[0]]), y = [t[1] * x[2] - t[2] * x[1], t[2] * x[0] - t[0] * x[2], t[0] * x[1] - t[1] * x[0]];
	for (let i = 0; i < n; i++) { const N = [i, i + 1].map(k => { const a = 2 * Math.PI * k / n; return x.map((v, j) => v * Math.cos(a) + y[j] * Math.sin(a)); }), at = (o, d) => o.map((v, k) => v + d[k] * r); m.quad([at(p, N[0]), at(p, N[1]), at(q, N[1]), at(q, N[0])], [N[0], N[1], N[1], N[0]]); }
}
const slab = (m, x, y, w, d, h, r = 0.5) => box(m, [x, y, h / 2 - 0.4], [w / 2, d / 2, h / 2 + 0.4], r, { seg: 3 });
// 큐브의 열두 모서리마다 draw(m, 한 끝, 다른 끝, 바깥)를 부른다.
function edges(m, draw, h = HALF) {
	for (let a = 0; a < 3; a++) for (const s of [1, -1]) for (const t of [1, -1]) { const p = [0, 0, 0], q = [0, 0, 0]; p[a] = -h; q[a] = h; p[(a + 1) % 3] = q[(a + 1) % 3] = s * h; p[(a + 2) % 3] = q[(a + 2) % 3] = t * h; const out = [0, 0, 0]; out[(a + 1) % 3] = s; out[(a + 2) % 3] = t; draw(p, q, unit(out), a); }
	return m;
}
const wave = (p, seed) => Math.sin(p[0] * 0.09 + seed) * Math.cos(p[1] * 0.08 + seed * 1.7) + 0.6 * Math.sin(p[2] * 0.12 + p[0] * 0.05 + seed * 2.3) + 0.35 * Math.sin(p[1] * 0.21 + p[2] * 0.17 + seed);

module.exports = {
	// 못 박은 선체. 모서리마다 둥근 창과 환기구가 엇갈린다.
	Rocket(make) {
		let m = make('Core'); box(m, [0, 0, 0], [50, 50, 50], 8); sides(m, () => { for (const [x, y] of CORNERS) stud(m, x * 36, y * 36, 50, 3.4, 2.4); }); m.save();
		m = make('Block'); box(m, [0, 0, 0], [50, 50, 50], 14); sides(m, () => { for (const y of [-22, 0, 22]) box(m, [0, y, 50], [32, 5.5, 3], 2.8, { seg: 3 }); }); m.save();
		m = make('FaceSteel'); for (const s of [1, -1]) { ringAt(m, s * 20, s * 20, 5.6, 1.1, 0.5); for (let i = 0; i < 8; i++) { const [c, d] = polar(7.6, i * 45); blob(m, [s * 20 + c, s * 20 + d, 0.2], [0.55, 0.55, 0.5], 10); } for (let k = -1; k <= 1; k++) slab(m, s * 20, -s * 20 + k * 3.4, 11, 1.9, 1.1, 0.45); } finish(m);
		m = make('FaceGlow'); for (const s of [1, -1]) blob(m, [s * 20, s * 20, 0], [5.2, 5.2, 0.9], 36); finish(m);
		m = make('Frame'); edges(m, (p, q) => m.tube([[...p, 1.15], [...q, 1.15]], 16, [0.3, 0.5, 0.8])); finish(m);
	},
	// 물방울처럼 둥근 금속. 면마다 미스터리 서클이 새겨져 있다.
	Saucer(make) {
		let m = make('Core'); box(m, [0, 0, 0], [50, 50, 50], 21, { seg: 7 }); m.save();
		m = make('Block'); box(m, [0, 0, 0], [50, 50, 50], 34, { seg: 9 }); m.save();
		m = make('FaceChrome'); for (const [x, y] of [[1, -1], [-1, 1]]) { m.lathe([[4.6, -0.4], [4.4, 0.5], [3.4, 1.2], [1.8, 1.6], [0, 1.7]], 40, 60, [x * 20, y * 20]); } finish(m);
		m = make('FaceGlow'); for (const [x, y] of [[1, -1], [-1, 1]]) { ringAt(m, x * 20, y * 20, 6.6, 0.55); for (let i = 0; i < 6; i++) { const [c, s] = polar(6.6, i * 60 + 15); blob(m, [x * 20 + c, y * 20 + s, 0.1], [1.1, 1.1, 0.7], 14); } }
		for (const s of [1, -1]) { ringAt(m, s * 21, s * 21, 4.8, 0.7); blob(m, [s * 21, s * 21, 0], [2.4, 2.4, 0.9], 24); for (const [d, r] of [[24, 1.5], [36, 1.1], [47, 0.8]]) for (const e of [1, -1]) { const [c, t] = polar(1, 45 + e * d), k = 25.2; blob(m, [s * c * k, s * t * k, 0.1], [r, r, 0.7], 16); } }
		finish(m);
	},
	// 탐사차의 짐칸. 주황 줄눈에 예비 바퀴, 사다리, 수정을 담은 창, 등이 달려 있고, 돌기는 바위이다.
	Rover(make) {
		let m = make('Core'); box(m, [0, 0, 0], [47.5, 47.5, 47.5], 9, { seg: 5 }); m.save();
		m = make('Block'); box(m, [0, 0, 0], [47, 47, 47], 22, { seg: 6, flat: 12, bend: p => 2.8 * wave(p.map(x => x * 0.8), 4.1) }); m.save();
		m = make('FaceOrange'); seams(m, 0.85); ringAt(m, 20.4, 20.4, 5.9, 0.75, 0.5); for (const x of [-1, 1]) for (const y of [-1, 1]) stud(m, -20.4 + x * 6.2, 20.4 + y * 6.2, 0, 1, 0.9); finish(m);
		m = make('FaceDark'); torus(m, [-20.4, -20.4, 0.1], 5, 1.7, 48, 14); for (let i = 0; i < 14; i++) { const [c, d] = polar(6.7, i * 360 / 14); blob(m, [-20.4 + c, -20.4 + d, 0.1], [0.75, 0.75, 1.3], 10); } for (const x of [-3.6, 3.6]) line(m, [[20.4 + x, -27.4], [20.4 + x, -13.4]], 0.62, 0.7); for (let k = 0; k < 4; k++) line(m, [[16.8, -25.4 + k * 3.35], [24, -25.4 + k * 3.35]], 0.5, 0.7); finish(m);
		m = make('FaceSteel'); m.lathe([[3.3, -0.3], [3.3, 1], [2.7, 1.5], [0, 1.6]], 36, 40, [-20.4, -20.4]); slab(m, -20.4, 20.4, 14.6, 14.6, 0.9, 0.8); finish(m);
		m = make('FaceGlow'); gem(m, [20.4, 20, -0.3], 1.9, 2.2, [0, 0.1, 1], 6, 0); for (const [x, y, r, h] of [[3.1, 1.2, 1.3, 1.7], [-2.9, 1.5, 1.4, 1.8], [-1.6, -2.4, 1.1, 1.5], [2, -2.2, 1.2, 1.6]]) gem(m, [20.4 + x, 20.4 + y, -0.3], r, h, unit([x * 0.12, y * 0.12, 1]), 6, x); for (const y of [-3, 3]) for (const x of [-3, 3]) blob(m, [-20.4 + x, 20.4 + y, 0.7], [2, 2, 0.95], 24); finish(m);
	},
	// 장난감 로봇의 배. 계기, 단추, 톱니바퀴, 표시등이 귀퉁이마다 있다.
	Robot(make) {
		let m = make('Core'); box(m, [0, 0, 0], [50, 50, 50], 13, { seg: 5 }); m.save();
		m = make('Block'); box(m, [0, 0, 0], [44, 44, 44], 9); sides(m, () => { for (const [x, y] of CORNERS) m.lathe([[12, 43], [12, 48.5], [10.5, 50], [0, 50]], 32, 40, [x * 20, y * 20]); }); m.save();
		m = make('FacePlate'); slab(m, 20.5, 20.5, 14.5, 14.5, 0.9, 0.8); m.lathe([[7.2, -0.3], [7.2, 1], [6.6, 1.5], [5.9, 1.5], [5.7, 0.7], [0, 0.7]], 48, 40, [-20.5, 20.5]); slab(m, 20.5, -20.5, 14.5, 9.5, 0.9, 0.8); finish(m);
		m = make('FaceCoral'); seams(m, 0.7); for (const [x, y] of [[-3, 3], [3, 3], [3, -3]]) button(m, 20.5 + x, 20.5 + y, 2, 1.8); { const t = Array.from({ length: 2 }, (_, i) => [...[-20.5, 20.5].map((v, k) => v + polar(4.6 * i, 125)[k])]); line(m, t, 0.5, 1.1); button(m, -20.5, 20.5, 1.1, 1.6, 20); } { const f = m.v.length, N = 9; m.lathe([[a => 6 + 1.5 * Math.max(-1, Math.min(1, 2.4 * Math.cos(N * a))), -0.3], [a => 6 + 1.5 * Math.max(-1, Math.min(1, 2.4 * Math.cos(N * a))), 1.2], [3, 1.2], [3, -0.3]], 144, 30, [-20.5, -20.5]); } finish(m);
		m = make('FaceGlow'); button(m, 17.5, 17.5, 2, 1.7); for (let i = 0; i < 4; i++) blob(m, [15.4 + i * 3.4, -20.5, 0.7], [1.25, 1.25, 0.9], 20); button(m, -20.5, -20.5, 1.7, 1.4); for (let i = 0; i < 5; i++) { const [c, s] = polar(4.6, 20 + i * 35); blob(m, [-20.5 + c, 20.5 + s, 0.7], [0.55, 0.55, 0.4], 12); } finish(m);
		m = make('Frame'); edges(m, (p, q) => rod(m, p, q, 0.95)); for (const x of [-1, 1]) for (const y of [-1, 1]) for (const z of [-1, 1]) m.ball([x * 29.6, y * 29.6, z * 29.6], 2.3, 28); finish(m);
	},
	// 정거장의 모듈. 귀퉁이에 태양 전지판과 창이 엇갈리고, 모서리에는 철골을 댄다.
	Station(make) {
		let m = make('Core'); box(m, [0, 0, 0], [47, 47, 47], 5); sides(m, () => { for (const s of [1, -1]) { box(m, [s * 41, 0, 47], [6, 47, 2.6], 2.4, { seg: 3 }); box(m, [0, s * 41, 47], [35, 6, 2.6], 2.4, { seg: 3 }); } }); m.save();
		m = make('Block'); box(m, [0, 0, 0], [45, 45, 45], 5); sides(m, () => { for (let k = -2; k <= 2; k++) box(m, [k * 16, 0, 45], [4.5, 44, 4], 2.5, { seg: 3 }); }); m.save();
		m = make('FaceSolar'); for (const s of [1, -1]) for (const x of [-1, 1]) for (const y of [-1, 0, 1]) slab(m, s * 20.5 + x * 3.7, s * 20.5 + y * 4.7, 6.7, 4.2, 1.2, 0.3); finish(m);
		m = make('FaceSteel'); for (const s of [1, -1]) { slab(m, s * 20.5, s * 20.5, 15.6, 15.6, 0.6, 0.4); for (const k of [-1, 0, 1]) ringAt(m, s * 20 + k * 4.6, -s * 20 + k * s * 0, 2, 0.45, 0.4); slab(m, s * 20, -s * 25.8, 13, 1.2, 0.9, 0.3); } finish(m);
		m = make('FaceGlow'); for (const s of [1, -1]) { for (const k of [-1, 0, 1]) blob(m, [s * 20 + k * 4.6, -s * 20, 0], [1.75, 1.75, 0.8], 24); } finish(m);
		m = make('Frame'); edges(m, (p, q, out, a) => { const L = 6, off = [0, 1, 2].map(k => k === a ? 0 : 1), one = out.map((v, k) => k === (a + 1) % 3 ? Math.sign(v) : 0), two = out.map((v, k) => k === (a + 2) % 3 ? Math.sign(v) : 0), rail = d => rod(m, p.map((v, k) => v - d[k] * 3.6 + (one[k] + two[k]) * 0.55), q.map((v, k) => v - d[k] * 3.6 + (one[k] + two[k]) * 0.55), 0.6); rail(one); rail(two); rail([0, 0, 0]); for (let i = 0; i < L; i++) for (const d of [one, two]) { const at = (t, w) => p.map((v, k) => v + (q[k] - v) * t - d[k] * 3.6 * w + (one[k] + two[k]) * 0.55); rod(m, at(i / L, i % 2), at((i + 1) / L, 1 - i % 2), 0.42, 8); } }); finish(m);
	},
	// 별하늘이 든 검은 돌. 금줄로 새긴 성도가 귀퉁이를 잇는다.
	Wormhole(make) {
		let m = make('Core'); box(m, [0, 0, 0], [48.6, 48.6, 48.6], 10); m.save();
		m = make('Block'); box(m, [0, 0, 0], [47, 47, 47], 20, { seg: 5, flat: 10, bend: p => 2 * wave(p, 2.2) }); m.save();
		m = make('FaceGold'); for (const [x, y] of CORNERS) { ringAt(m, x * 21, y * 21, 5.4, 0.42); } for (let k = 0; k < 4; k++) { const turn = k * Math.PI / 2, P = Array.from({ length: 33 }, (_, i) => { const t = i / 16 - 1, x = 23.3 + 2.4 * Math.cos(t * Math.PI / 2), y = t * 16.2; return [x * Math.cos(turn) - y * Math.sin(turn), x * Math.sin(turn) + y * Math.cos(turn)]; }); line(m, P, 0.42); } finish(m);
		const signs = [[[-3, -1.5], [-0.5, 2.8], [1.2, -0.6], [3.2, 1.6]], [[-2.8, 2], [0, 0], [2.6, 2.4], [0.4, -3.2]], [[-3, 0.6], [-0.8, -2.4], [1.6, -0.4], [2.6, 2.8]], [[-2.4, -2.6], [-1.8, 1.4], [1.4, 2.8], [2.8, -1.4]]];
		m = make('FaceGlow'); CORNERS.forEach(([x, y], i) => { const P = signs[i].map(([a, b]) => [x * 21 + a, y * 21 + b]); line(m, P, 0.26, 0.1); P.forEach(([a, b], k) => blob(m, [a, b, 0.1], k === 1 ? [1.05, 1.05, 0.7] : [0.75, 0.75, 0.55], 14)); }); for (let k = 0; k < 4; k++) { const [c, s] = polar(25.7, k * 90); blob(m, [c, s, 0.15], [1.3, 1.3, 0.8], 18); } finish(m);
		m = make('Frame'); edges(m, (p, q) => m.tube([[...p, 0.75], [...q, 0.75]], 14, [0.3, 0.5, 0.8])); finish(m);
	}
};

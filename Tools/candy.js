// 과자 묶음의 make_*_meshes.js가 함께 쓰는 도구. 단위와 방향은 alien.js와 같다.
const { polar, unit, curve, blob, finish, smooth, torus } = require('./alien.js');
const { box, surface, put } = require('./sea.js');

// 꽃잎이 count장인 꽃. +z를 보고 놓인다.
const petals = (m, r, size, { count = 5, z = 0, spin = 90 } = {}) => { for (let i = 0; i < count; i++) { const f = m.v.length, [c, s] = polar(1, spin + i * 360 / count); blob(m, [r, 0, z], size, 28); m.map(f, ([x, y, h]) => [x * c - y * s, x * s + y * c, h]); } return m; };
// 위가 뾰족하게 말린 크림. 별 깍지로 짠 골이 감겨 올라간다. profile은 [반지름, 높이]이다.
function swirl(m, profile, { ridges = 7, depth = 0.13, twist = 1.1, nu = 220, nv = 80 } = {}) {
	const P = curve(profile, 12), at = v => { const k = Math.min(Math.max(v, 0), 1) * (P.length - 1), i = Math.min(Math.floor(k), P.length - 2), t = k - i; return [0, 1].map(j => P[i][j] + (P[i + 1][j] - P[i][j]) * t); };
	const mid = (profile[0][1] + profile.at(-1)[1]) / 2;
	return surface(m, (u, v) => { const a = 2 * Math.PI * u, [r, z] = at(v), w = r * (1 - depth + 2 * depth * Math.pow(Math.abs(Math.cos(ridges * a / 2 + twist * 2 * Math.PI * v * 1.5)), 0.8)); return [w * Math.cos(a), w * Math.sin(a), z]; }, nu, nv, ([x, y, z]) => [x, y, (z - mid) * 0.3]);
}
// 큐브의 윗면을 덮고 옆으로 흘러내리는 크림. 면의 가운데(반지름 21.5)는 비운다. drops는 옆면마다 [자리, 길이, 너비]이다.
function icing(m, drops, { half = 30, inner = 24.2, thick = 1.25, base = 3 } = {}) {
	const corner = 3.4, side = 2 * (half - corner), arc = Math.PI / 2 * corner, total = 4 * (side + arc);
	const at = u => { let s = ((u % 1) + 1) % 1 * total, k = Math.floor(s / (side + arc)); s -= k * (side + arc); let p; if (s < side) p = [half, s - side / 2]; else { const a = (s - side) / corner; p = [half - corner + corner * Math.cos(a), half - corner + corner * Math.sin(a)]; } const c = [1, 0, -1, 0][k], q = [0, 1, 0, -1][k]; return { k, t: s - side / 2, p: [p[0] * c - p[1] * q, p[0] * q + p[1] * c] }; };
	const length = ({ k, t }) => base + drops[k % drops.length].reduce((x, [c, l, w]) => Math.max(x, (l - base) * Math.exp(-Math.pow(Math.abs(t - c) / w, 3))), 0);
	return surface(m, (u, v) => {
		const place = at(u), L = length(place), fat = 0.35 * Math.min(1, (L - base) / 4), i = inner + 0.7 * Math.sin(u * 2 * Math.PI * 13) + 0.4 * Math.sin(u * 2 * Math.PI * 7 + 1), h = half;
		const line = curve([[i, h - 0.6], [i + 0.35, h + thick * 0.75], [i + 1.6, h + thick], [h - 1.6, h + thick], [h + 0.5, h + thick * 0.55], [h + thick, h - 1], [h + thick, h - L * 0.55], [h + thick + fat, h - L + 1.3], [h + thick * 0.7, h - L + 0.15], [h - 0.5, h - L]], 5);
		const k = Math.min(Math.max(v, 0), 1) * (line.length - 1), n = Math.min(Math.floor(k), line.length - 2), [r, z] = [0, 1].map(j => line[n][j] + (line[n + 1][j] - line[n][j]) * (k - n));
		return [place.p[0] * r / half, place.p[1] * r / half, z];
	}, 560, 45, ([x, y, z]) => { const r = Math.max(Math.abs(x), Math.abs(y)); return [x / r * (r - half + 2), y / r * (r - half + 2), z > half ? 3 : z < half - 2 ? 0 : 1]; });
}
// 주름 잡힌 종이컵. top(각도)이 그 자리의 높이이다. 안팎이 모두 보인다.
function cup(m, { low, r0, slope, top, pleats = 40, depth = 0.9 }) {
	for (const [d, s] of [[0, 1], [-0.5, -1]]) surface(m, (u, v) => { const a = 2 * Math.PI * u, z = low + (top(a) - low) * v, r = r0 + slope * (z - low) + d + depth * Math.sin(pleats * a) * Math.min(1, 0.45 + v); return [r * Math.cos(a), r * Math.sin(a), z]; }, pleats * 12, 14, ([x, y]) => [x * s, y * s, 0]);
	const N = pleats * 12, ring = (i, d) => { const a = 2 * Math.PI * i / N, z = top(a), r = r0 + slope * (z - low) + d + depth * Math.sin(pleats * a); return [r * Math.cos(a), r * Math.sin(a), z]; };
	for (let i = 0; i < N; i++) m.quad([ring(i, 0), ring(i + 1, 0), ring(i + 1, -0.5), ring(i, -0.5)], Array(4).fill([0, 0, 1]));
	return m;
}
// 딸기의 겉. 꼭지가 +z를 보고 끝이 -z이다.
const berryLine = [[0, -1], [0.3, -0.93], [0.62, -0.55], [0.86, 0], [0.92, 0.42], [0.72, 0.76], [0.3, 0.9], [0, 0.86]];
const berry = (m, r, h) => smooth(m, berryLine.map(([x, z]) => [x * r, z * h]), 64, 8, 80);
const seeds = (m, r, h, size) => { const P = curve(berryLine, 12); for (let k = 0; k < 6; k++) { const z = -0.72 + k * 0.25, n = [6, 9, 11, 12, 12, 10][k]; const i = P.findIndex(p => p[1] >= z && p[0] > 0.1), x = P[i][0]; for (let j = 0; j < n; j++) { const [c, s] = polar(x * r, (j + (k % 2) / 2) * 360 / n); m.tube([[c * 0.985, s * 0.985, z * h - size, size * 0.55], [c * 1.0, s * 1.0, z * h + size, size * 0.55]], 8); } } return m; };
const leaves = (m, r, z, count = 6) => { for (let i = 0; i < count; i++) { const [c, s] = polar(1, i * 360 / count); m.tube(curve([[c * r * 0.05, s * r * 0.05, z, r * 0.16], [c * r * 0.4, s * r * 0.4, z + r * 0.12, r * 0.17], [c * r * 0.8, s * r * 0.8, z - r * 0.06, r * 0.03]], 6), 14, [0, 0, 1], true); } m.tube([[0, 0, z, r * 0.1], [r * 0.05, 0, z + r * 0.42, r * 0.08]], 12); return m; };
// 촛불의 물방울 모양. 바닥이 원점이다.
const flame = (m, r, h) => smooth(m, [[0, 0], [r * 0.7, h * 0.08], [r, h * 0.28], [r * 0.72, h * 0.56], [r * 0.28, h * 0.82], [0, h]], 40, 8, 80);

// 위에서 본 테두리 line(각도)을 따라 도톰하게 부푼 것. back을 주면 뒤도 부푼다.
const puff = (m, line, H, { back = 0, z = 0, flat = 0.6, nu = 96, nv = 12 } = {}) => { for (const [h, s] of [[H, 1], [back, -1]]) if (h) surface(m, (u, v) => { const [x, y] = line(2 * Math.PI * u), a = Math.min(Math.max(v, 0), 1) * Math.PI / 2, k = Math.sin(a); return [x * k, y * k, z + s * h * Math.pow(Math.max(Math.cos(a), 0), flat)]; }, nu, nv, [0, 0, s]); return m; };
const heart = r => a => [r * Math.pow(Math.sin(a), 3), r * ((13 * Math.cos(a) - 5 * Math.cos(2 * a) - 2 * Math.cos(3 * a) - Math.cos(4 * a)) / 16 + 0.1)];
const star = (r, k = 0.23) => a => { const q = r * (1 - k + k * Math.cos(5 * a)); return [q * Math.sin(a), q * Math.cos(a)]; };
const round = r => a => [r * Math.cos(a), r * Math.sin(a)];
// 끝이 +x인 잎
const leafy = (l, w) => a => [l * Math.cos(a), w * Math.sin(a) * (1 - 0.35 * Math.cos(a))];
// 모서리가 둥근 네모
const tile = (A, B = A, n = 6) => a => { const r = Math.pow(Math.pow(Math.abs(Math.cos(a)) / A, n) + Math.pow(Math.abs(Math.sin(a)) / B, n), -1 / n); return [r * Math.cos(a), r * Math.sin(a)]; };
// 가장자리가 물결치는 과자. 구멍이 콕콕 나 보이게 점(dots)은 따로 만든다.
const biscuit = (m, r, h, { waves = 16, sides = 160, at = [0, 0], z = 0 } = {}) => { const w = d => a => r * d * (1 + 0.035 * Math.cos(a * waves)); return m.lathe([[0, z], [w(0.95), z], [w(1), z + h * 0.3], [w(1), z + h * 0.65], [w(0.93), z + h], [0, z + h * 1.04]], sides, 50, at); };
const dots = (m, r, z, size = 0.05, at = [0, 0]) => { for (const [n, k] of [[1, 0], [6, 0.38], [10, 0.7]]) for (let i = 0; i < n; i++) { const [x, y] = polar(r * k, i * 360 / n + n * 7); blob(m, [at[0] + x, at[1] + y, z], [r * size, r * size, r * size * 0.35], 12); } return m; };
// 설탕을 묻힌 젤리. 바닥이 원점이다.
const gumdrop = (m, r, h, at = [0, 0, 0]) => { const f = m.v.length; smooth(m, [[0, 0], [r * 0.9, 0], [r, h * 0.12], [r * 0.92, h * 0.5], [r * 0.68, h * 0.86], [r * 0.3, h], [0, h]], 48, 7, 80); return m.map(f, ([x, y, z]) => [x + at[0], y + at[1], z + at[2]]); };
// 비닐로 싼 사탕. x축으로 눕고 가운데가 원점이다. 알맹이와 비닐을 따로 부른다.
const sweet = (m, r) => blob(m, [0, 0, 0], [r * 1.25, r, r], 56);
const wrapper = (m, r) => { for (const s of [1, -1]) put(m, m => m.lathe([[r * 0.2, r * 1.05], [r * 0.24, r * 1.25], [a => r * (0.86 + 0.1 * Math.cos(a * 9)), r * 2], [a => r * (0.8 + 0.1 * Math.cos(a * 9)), r * 2], [r * 0.12, r * 1.3], [0, r * 1.3]], 108, 70), [0, 0, 0], [s, 0, 0]); return m; };
// 소용돌이 막대사탕의 판. z를 보고 가운데가 원점이다. half는 두 색 가운데 하나이다.
const whirl = (m, r, h, half, { arms = 5, turn = 2.1 } = {}) => { for (const s of [1, -1]) for (let k = 0; k < arms; k++) surface(m, (u, v) => { const t = Math.min(Math.max(v, 0), 1), a = 2 * Math.PI * (k + (half + Math.min(Math.max(u, 0), 1)) / 2) / arms + turn * t * s, q = r * Math.sin(t * Math.PI / 2); return [q * Math.cos(a), q * Math.sin(a), s * h * Math.pow(Math.max(Math.cos(t * Math.PI / 2), 0), 0.55)]; }, 8, 26, [0, 0, s]); return m; };
// 지팡이 사탕의 길. 바닥이 원점이고 +y로 굽는다.
const canePath = (h, bend) => curve([[0, 0, 0], [0, 0, h * 0.4], [0, 0, h - bend], [0, bend * 0.3, h - bend * 0.2], [0, bend, h + bend * 0.1], [0, bend * 1.7, h - bend * 0.25], [0, bend * 1.95, h - bend * 0.95]], 10);
const cane = (m, h, r, bend) => m.tube(canePath(h, bend).map(p => [...p, r]), 24, [1, 0, 0], true);
// 길을 감는 띠
const wind = (m, path, r, turns, width, offset = 0, count = 1) => { const L = path.length - 1; for (let k = 0; k < count; k++) m.tube(Array.from({ length: turns * 22 + 1 }, (_, i) => { const t = i / (turns * 22) * L, n = Math.min(Math.floor(t), L - 1), q = t - n, p = [0, 1, 2].map(j => path[n][j] + (path[n + 1][j] - path[n][j]) * q), d = unit([0, 1, 2].map(j => path[Math.min(n + 1, L)][j] - path[Math.max(n - 1, 0)][j])), side = Math.abs(d[0]) > 0.9 ? [0, 1, 0] : [1, 0, 0]; const X = unit([d[1] * side[2] - d[2] * side[1], d[2] * side[0] - d[0] * side[2], d[0] * side[1] - d[1] * side[0]]), Y = [d[1] * X[2] - d[2] * X[1], d[2] * X[0] - d[0] * X[2], d[0] * X[1] - d[1] * X[0]], a = 2 * Math.PI * (i / 22 + (offset + k) / count); return [...p.map((x, j) => x + (r - width * 0.55) * (X[j] * Math.cos(a) + Y[j] * Math.sin(a))), width]; }), 10, [0.3, 0.5, 0.8], true); return m; };
// 큐브의 열두 모서리마다 fn(시작, 끝)을 부른다.
const edges = (fn, h = 30) => { for (let a = 0; a < 3; a++) for (const s of [-1, 1]) for (const t of [-1, 1]) { const p = [0, 0, 0], q = [0, 0, 0]; p[a] = -h; q[a] = h; p[(a + 1) % 3] = q[(a + 1) % 3] = s * h; p[(a + 2) % 3] = q[(a + 2) % 3] = t * h; fn(p, q); } };
// 면의 가장자리에 놓는다. draw는 원점에 만들고 +x가 바깥이다. angles는 놓을 쪽이다.
const sit = (m, draw, angles = [0, 90, 180, 270], r = 25.8, side = 0) => { for (const a of angles) { const f = m.v.length, [c, s] = polar(1, a); draw(a); m.map(f, ([x, y, z]) => [(x + r) * c - (y + side) * s, (x + r) * s + (y + side) * c, z]); } return m; };
// 물건들이 놓인 구멍 둘레에서 음악에 맞춰 움직이는 작은 것들. 뿌리가 원점이고 +x로 자라며, 부품이 지나가도록 2보다 낮다.
const pieces = {
	Collar: m => { const w = d => a => d + 0.45 * Math.abs(Math.sin(a * 12)); m.lathe([[w(16), 0], [w(15.9), 0.7], [15, 1.35], [12.8, 1.35], [11.8, 0.8], [11.6, 0]], 192, 50); },
	Band: m => { m.lathe([[16.2, 0], [16.2, 0.8], [15.6, 1.35], [12.4, 1.35], [11.8, 0.8], [11.6, 0]], 96, 45); },
	Bead: m => blob(m, [0, 0, 0.9], [1.35, 1.35, 1.05], 32),
	Kiss: m => swirl(m, [[2, 0], [2.1, 0.5], [1.5, 1.2], [0.7, 1.7], [0, 2.1]], { ridges: 6, depth: 0.12, twist: 0.35, nu: 72, nv: 20 }),
	Heart: m => { puff(m, heart(1.9), 1.7, { nu: 64, nv: 10 }); m.map(0, ([x, y, z]) => [y + 0.4, x, z]); },
	Star: m => puff(m, star(2.1), 1.6, { nu: 80, nv: 10 }),
	Leaf: m => { puff(m, leafy(2.5, 1.25), 1.3, { nu: 48, nv: 10 }); m.map(0, ([x, y, z]) => [x + 2.4, y, z]); },
	Cookie: m => biscuit(m, 2.1, 1.2, { waves: 10, sides: 80 }),
	Stick: m => { m.tube([[0.4, 0, 0.9, 0.8], [4.4, 0, 0.9, 0.8]], 18); },
	Drop: m => { smooth(m, [[0, 0], [0.9, 0.2], [1.25, 1.1], [0.8, 2.4], [0.25, 3.6], [0, 4.2]], 32, 6, 80); m.map(0, ([x, y, z]) => [z, y, 0.9 + x * 0.75]); },
	Slice: m => m.lathe([[0, 0], [2, 0], [2.15, 0.5], [2, 1], [0, 1.1]], 40, 50),
	Pillow: m => { puff(m, tile(1.9, 1.6, 4), 1.7, { flat: 0.4, nu: 48, nv: 10 }); },
	Sweet: m => { sweet(m, 1); wrapper(m, 1); m.map(0, ([x, y, z]) => [x, y, z * 0.8 + 0.9]); }
};
const makePieces = (make, names) => { for (const n of names) { const m = make(n); pieces[n](m); m.save(); } };

module.exports = { box, surface, put, petals, swirl, icing, cup, berry, seeds, leaves, flame, puff, heart, star, round, leafy, tile, biscuit, dots, gumdrop, sweet, wrapper, whirl, canePath, cane, wind, edges, sit, makePieces };

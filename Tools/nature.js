// 잎과 꽃을 만드는 도구. 자연을 담은 큐브의 make_*_meshes.js가 함께 쓴다.
const { Mesh, polar, unit } = require('./mesh.js');

// 언제 만들어도 같은 난수. between(a, b)는 a와 b 사이의 수이다.
function makeRandom(seed) {
	const random = () => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return seed / 0x7fffffff; };
	return { random, between: (a, b) => a + (b - a) * random() };
}
// 점 사이를 부드럽게 채운다.
function curve(points, steps = 6) {
	const made = [];
	for (let k = 0; k + 1 < points.length; k++) {
		const [a, b, c, d] = [k - 1, k, k + 1, k + 2].map(i => points[Math.min(Math.max(i, 0), points.length - 1)]);
		for (let i = 0; i < steps; i++) { const t = i / steps; made.push(b.map((_, j) => 0.5 * (2 * b[j] + (c[j] - a[j]) * t + (2 * a[j] - 5 * b[j] + 4 * c[j] - d[j]) * t * t + (3 * b[j] - a[j] - 3 * c[j] + d[j]) * t * t * t))); }
	}
	return [...made, points.at(-1)];
}
// 휘어진 잎. from에서 deg 쪽으로 뻗고, 가운데 높이는 rise(0~1)이며 가장자리가 조금 내려가 둥글어 보인다. 앞뒤가 모두 보인다.
function leaf(m, from, deg, length, width, rise, { tip = 0.6, cup = 0.25, n = 8 } = {}) {
	const d = polar(1, deg), s = [-d[1], d[0]];
	const half = t => width / 2 * Math.pow(Math.max(Math.sin(Math.PI * Math.pow(t, 0.8)), 0), 0.5 + tip);
	const at = (t, w) => { const h = half(t) * w; return [from[0] + d[0] * length * t + s[0] * h, from[1] + d[1] * length * t + s[1] * h, from[2] + rise(t) - cup * Math.abs(h)]; };
	for (let i = 0; i < n; i++) for (const w of [-1, 1]) {
		const a = i / n, b = (i + 1) / n, q = [at(a, 0), at(b, 0), at(b, w), at(a, w)], N = w < 0 ? unit([s[0] * -0.4, s[1] * -0.4, 1]) : unit([s[0] * 0.4, s[1] * 0.4, 1]), U = [0, 0, 1];
		m.quad(q, [U, U, N, N]);
		m.quad(q.map(([x, y, z]) => [x, y, z - 0.05]), Array(4).fill([0, 0, -1]));
	}
	return m;
}
// 옆으로 누운 모양: z로 세워 만든 것을 +x로 눕히고 납작하게 누른다.
const lay = (m, from, flat = 0.4, up = 1) => m.map(from, ([x, y, z]) => [z, y, up - x * flat]);
const lobes = (count, r, depth) => a => r * (1 - depth + depth * Math.abs(Math.cos(a * count / 2)));
// 가운데가 at인 찌그러진 공
const blob = (m, at, size, sides = 14) => {
	const from = m.v.length;
	m.ball([0, 0, 0], 1, sides);
	for (let i = from; i < m.v.length; i++) { const [p, n] = m.v[i]; m.v[i] = [p.map((v, k) => at[k] + v * size[k]), unit(n.map((v, k) => v / size[k]))]; }	// 눌린 만큼 법선은 반대로 늘어난다.
	return m;
};
// 끼운 면의 네 귀퉁이에 앉는 폭신한 이끼. 구멍의 가운데가 원점이고, 부품이 지나가도록 2보다 낮다.
function moss(m, { between }) {
	[[1, 1, 1], [-1, 1, 0.62], [-1, -1, 0.88], [1, -1, 0.7]].forEach(([sx, sy, s]) => {
		for (const [x, y, r] of [[25, 25, 5.2], [20.4, 26.6, 3.6], [26.6, 20.2, 3.8], [16.8, 27.8, 2.2], [27.8, 16, 2.4]]) {
			const k = r * s * between(0.92, 1.05), at = v => Math.min(30.2 - (30 - v) * s, 30.2 - k);
			blob(m, [sx * at(x), sy * at(y), 0.1], [k, k, Math.min(1.7, 0.7 + k * 0.22)], 20);
		}
	});
	return m;
}
// 구멍을 두르는 매끈한 돌 테
const collar = m => m.lathe([[10.9, 0], [12.7, 0], [12.7, 0.5], [12.2, 1.1], [11.4, 1.1], [10.9, 0.6], [10.9, 0]], 72, 60);
// 다섯 배로 저장하는 외장에 쓰는 상자
const box = (m, x0, x1, y0, y1, z0, z1) => m.prism([[x0, y0], [x1, y0], [x1, y1], [x0, y1]], z0, z1);

module.exports = { makeRandom, curve, leaf, lay, lobes, blob, moss, collar, box };

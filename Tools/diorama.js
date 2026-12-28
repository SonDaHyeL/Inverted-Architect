// 자연 큐브의 완성품을 꾸미는 도구. 크고 둥근 덩어리 몇 개로 이루어진 모양을 만든다. 자연 묶음의 make_*_meshes.js가 함께 쓴다.
const { polar, unit } = require('./mesh.js');
const { curve, blob, leaf } = require('./nature.js');
const { box, pipe, put, square, surface } = require('./sea.js');

// 모서리가 둥근 네모 받침. 가운데가 원점이다.
const plate = (m, half, z0, z1, { round = 1.6, power = 9, center } = {}) => m.lathe([[0, z0], [square(half - round, power), z0], [square(half, power), z0 + round], [square(half, power), z1 - round], [square(half - round, power), z1], [0, z1]], 128, 50, center);
// 다듬은 돌 하나. yaw만큼 돌려 놓는다.
function stone(m, at, half, yaw = 0, round = 0.38) {
	const from = m.v.length, c = Math.cos(yaw * Math.PI / 180), s = Math.sin(yaw * Math.PI / 180);
	return box(m, [0, 0, 0], half, Math.min(...half) * round * 2, 3).map(from, ([x, y, z]) => [at[0] + x * c - y * s, at[1] + x * s + y * c, at[2] + z]);
}
// 폭신한 이끼나 풀 방석
function cushion(m, [x, y, z], r, h, { between }, puffs = 6) {
	blob(m, [x, y, z], [r, r, h], 24);
	for (let i = 0; i < puffs; i++) { const [p, q] = polar(r * between(0.6, 0.9), i * 360 / puffs + between(-15, 15)), k = r * between(0.36, 0.52); blob(m, [x + p, y + q, z], [k, k, h * between(0.55, 0.8)], 18); }
	return m;
}
// 둥근 덤불이나 잎 뭉치. 겉에 큼직한 잎이 비늘처럼 겹친다.
function clump(m, at, size, rows = [[0.05, 13], [0.42, 11], [0.74, 7]], leafSize = 0.27) {
	blob(m, at, size, 40);
	rows.forEach(([u, n], row) => { for (let i = 0; i < n; i++) {
		const [x, y] = polar(Math.sqrt(1 - u * u), (i + row * 0.5) * 360 / n), out = unit([x / size[0], y / size[1], u / size[2]]), k = Math.min(size[0], size[1]) * leafSize;
		put(m, m => blob(m, [0, k * 0.2, 0], [k * 0.78, k * 1.15, k * 0.3], 14), [at[0] + x * size[0] * 0.98, at[1] + y * size[1] * 0.98, at[2] + u * size[2] * 0.98], out, [x, y, -1.2]);
	} });
	return m;
}
// 도톰한 꽃잎 한 겹. 가운데가 원점이고 z를 본다.
function petals(m, n, far, size, { z = 0, lift = 0, off = 0 } = {}) {
	for (let i = 0; i < n; i++) { const from = m.v.length, a = (i * 360 / n + off) * Math.PI / 180, c = Math.cos(a), s = Math.sin(a), l = Math.sin(lift * Math.PI / 180), k = Math.cos(lift * Math.PI / 180);
		blob(m, [0, 0, 0], size, 18).map(from, ([x, y, w]) => { const r = far + x * k - w * l, h = z + x * l + w * k; return [r * c - y * s, r * s + y * c, h]; }); }
	return m;
}
// 겹겹이 감싼 장미. 가운데가 원점이고 z를 본다.
function rose(m, r) {
	blob(m, [0, 0, r * 0.42], [r * 0.36, r * 0.36, r * 0.42], 18);
	petals(m, 3, r * 0.3, [r * 0.42, r * 0.36, r * 0.13], { z: r * 0.5, lift: 66 });
	petals(m, 4, r * 0.52, [r * 0.42, r * 0.44, r * 0.13], { z: r * 0.36, lift: 48, off: 40 });
	return petals(m, 5, r * 0.74, [r * 0.42, r * 0.5, r * 0.13], { z: r * 0.16, lift: 24, off: 10 });
}
// 두 점을 지나는 도톰한 잎. at에서 out 쪽으로 뻗고 위로 살짝 휜다.
const bigLeaf = (m, at, deg, length, width, rise = 2) => leaf(m, at, deg, length, width, t => rise * Math.sin(t * 2.4), { tip: 0.05, cup: 0.12, n: 12 });
// 각진 바위 면. f(u, v)의 칸마다 법선이 하나라 깎은 듯 보인다. out은 자리에서 바깥쪽을 구한다.
function facets(m, f, nu, nv, out) {
	for (let i = 0; i < nu; i++) for (let j = 0; j < nv; j++) {
		const q = [f(i / nu, j / nv), f((i + 1) / nu, j / nv), f((i + 1) / nu, (j + 1) / nv), f(i / nu, (j + 1) / nv)];
		for (const t of (i + j) % 2 ? [[0, 1, 2], [0, 2, 3]] : [[0, 1, 3], [1, 2, 3]]) {
			const [a, b, c] = t.map(k => q[k]), e = b.map((x, k) => x - a[k]), g = c.map((x, k) => x - a[k]);
			let n = unit([e[1] * g[2] - e[2] * g[1], e[2] * g[0] - e[0] * g[2], e[0] * g[1] - e[1] * g[0]]); const o = out(a);
			if (n[0] * o[0] + n[1] * o[1] + n[2] * o[2] < 0) n = n.map(x => -x);
			m.tri([a, b, c], [n, n, n]);
		}
	}
	return m;
}
// 마디가 있는 대나무. 두 점을 잇는다.
function bamboo(m, a, b, r, joint = 15) {
	const d = b.map((x, i) => x - a[i]), l = Math.hypot(...d), n = Math.max(2, Math.round(l / joint)), P = [[0, 0]];
	for (let i = 0; i < n; i++) { const z = i * l / n, e = l / n; P.push([r * 1.02, z + 0.01], [r * 0.93, z + e * 0.3], [r * 0.93, z + e * 0.7], [r, z + e - 1.4], [r * 1.16, z + e - 0.8], [r * 1.16, z + e - 0.2]); }
	P.push([r, l], [r * 0.72, l], [r * 0.66, l - 1.6], [0, l - 1.6]);
	return put(m, m => m.lathe(P, 28, 40), a, d);
}

module.exports = { plate, stone, cushion, clump, petals, rose, bigLeaf, facets, bamboo, box, pipe, put, square, surface };

// 초콜릿 상자 큐브의 모델을 만든다: node Tools/make_chocolate_meshes.js <출력 폴더>
const { polar, curve, blob, begin, finish, smooth, torus, foot } = require('./alien.js');
const { box, surface, put, swirl, icing, cup, puff, heart, tile, edges, sit, makePieces } = require('./candy.js');
const { scallop } = require('./sea.js');
const make = begin('Chocolate');
let m;
// 통아몬드 한 알. 가운데가 원점이고 끝(+z)이 뾰족하며, 납작한 겉에 세로로 결이 있다.
const almond = (m, r, h) => surface(m, (u, v) => { const a = 2 * Math.PI * u, t = Math.min(Math.max(v, 0), 1), R = r * Math.pow(Math.sin(Math.PI * Math.pow(t, 0.82)), 0.72) * (1 - 0.18 * t) * (1 + 0.022 * Math.cos(a * 15) * Math.sin(Math.PI * t)); return [R * Math.cos(a), R * 0.62 * Math.sin(a), h * (2 * t - 1)]; }, 150, 40, ([x, y, z]) => [x, y, z * 0.3]);

// 부품. 파란 부품은 끝(+z)이 뾰족하고 노란 부품은 둥글다.
m = make('PartHazelnut'); foot(m, 28); smooth(m, [[0, -42], [26, -37], [38, -16], [37, 6], [24, 26], [8, 36], [0, 41]], 80, 8, 80); m.lathe([[a => 30 + 2.5 * Math.cos(a * 14), -36], [a => 38 + 1.5 * Math.cos(a * 14), -22], [a => 39.4 + 1.2 * Math.cos(a * 14), -14], [36, -13]], 168, 60); m.save();
m = make('PartAlmond'); foot(m, 24); almond(m, 34, 46); m.save();
m = make('PartCone'); foot(m, 36); smooth(m, [[0, -36], [32, -36], [35, -31], [31, -22], [4, 42], [0, 48]], 80, 8, 60); m.tube(Array.from({ length: 81 }, (_, i) => { const t = i / 80, a = t * Math.PI * 6, r = 32 * (1 - t) + 2; return [r * Math.cos(a), r * Math.sin(a), -24 + 62 * t, 2.8 - 1.4 * t]; }), 10, [0, 0, 1], true); m.save();
m = make('PartHeart'); puff(m, heart(41), 20, { back: 20, nu: 128, nv: 20 }); puff(m, heart(25), 7, { z: 16 }); m.save();
m = make('PartTruffle'); foot(m, 34); surface(m, (u, v) => { const a = 2 * Math.PI * u, b = Math.PI * (v - 0.5), k = 1 + 0.035 * Math.sin(a * 9 + 3 * Math.sin(b * 4)) * Math.cos(b) + 0.02 * Math.sin(a * 17 + b * 9) * Math.cos(b); return [40 * k * Math.cos(b) * Math.cos(a), 40 * k * Math.cos(b) * Math.sin(a), 38 * k * Math.sin(b)]; }, 160, 60, p => p); m.save();
m = make('PartRibbon'); for (const s of [1, -1]) { m.tube(curve([[0, 0, -8, 7], [s * 16, 0, 2, 8], [s * 34, 0, -8, 9], [s * 32, 0, -28, 9], [s * 14, 0, -26, 8], [0, 0, -10, 7]], 8), 18, [0, 1, 0], true); } m.ball([0, 0, -10], 12, 32); m.tube(curve([[0, 0, -6, 7], [0, 0, 18, 9], [0, 0, 34, 6], [0, 0, 50, 1]], 6), 20, [1, 0, 0], true); m.save();

makePieces(make, ['Collar', 'Bead', 'Heart', 'Kiss', 'Drop', 'Pillow']);
m = make('Almond'); almond(m, 1.35, 2.3); m.map(0, ([x, y, z]) => [z + 2, x, y * 0.9 + 0.7]); m.save();

// 큐브의 몸통. Core와 Block은 한 변이 100인 칸이다. 초콜릿 한 알처럼 모서리가 비스듬하다.
const bar = half => { box(m, [0, 0, 0], [half, half, half], 13, 3); for (const [o, up] of [[[1, 0, 0], [0, 0, 1]], [[-1, 0, 0], [0, 0, 1]], [[0, 1, 0], [0, 0, 1]], [[0, -1, 0], [0, 0, 1]], [[0, 0, 1], [1, 0, 0]], [[0, 0, -1], [1, 0, 0]]]) put(m, m => { const R = h => a => Math.hypot(...tile(h, h, 8)(a)); m.lathe([[R(33), -1], [R(33), 0.4], [R(31), 2.4], [R(29), 2.4], [R(27), 0.4], [R(27), -1]], 72, 40); }, o.map(x => x * half), o, up); };
m = make('Core'); bar(50); m.save();
m = make('Block'); box(m, [0, 0, 0], [49, 49, 49], 16, 7); m.save();
// 귀퉁이 칸에 뿌린 다진 견과
m = make('Nuts'); [[-4.6, -2.2, 20], [-0.8, -4.8, 70], [5.2, 5, 130]].forEach(([x, y, a], i) => { const f = m.v.length, [c, s] = polar(1, a), k = 1.2 + 0.25 * (i % 3); box(m, [0, 0, 0], [k * 1.25, k * 0.85, k * 0.6], 0.45, 3); m.map(f, ([p, q, z]) => [x + p * c - q * s, y + p * s + q * c, 0.7 + z + p * 0.12]); }); finish(m);
m = make('Almonds'); sit(m, () => { const f = m.v.length; almond(m, 3, 4.6); m.map(f, ([x, y, z]) => [x, z, y * 0.8 + 1]); }, [0, 180], 26.2); finish(m);
m = make('Hearts'); sit(m, () => { const f = m.v.length; puff(m, heart(3), 1.7); m.map(f, ([x, y, z]) => [y, -x, z]); }, [90, 270], 25.6); finish(m);
// 하얀 초콜릿 한 줄. 손으로 뿌린 듯 대칭 없이 윗면을 크게 물결치며 세 번 가로지르고, 꺾일 때마다 모서리 너머로 넘친다. 가운데 구멍은 돌아간다.
m = make('Drizzle'); {
	const E = 30.5, near = (x, y, c) => Math.max(0, 1 - Math.hypot(x - c[0], y - c[1]) / 7);
	// 윗면을 옆면까지 펼친 좌표를 큐브의 겉으로 옮긴다. 모서리의 끈과 가장자리의 장식 위에서는 조금 뜬다.
	const at = ([x, y]) => {
		const over = Math.max(Math.abs(x), Math.abs(y)) - E, t = Math.min(Math.max((over + 2) / 4, 0), 1) * Math.PI / 2;
		const lift = 0.3 + 1.1 * Math.max(0, 1 - Math.abs(over) / 4) + 1.2 * Math.max(...[[27, 0], [-27, 0], [0, 27], [0, -27]].map(c => near(x, y, c)));
		const out = Math.min(Math.max(over, -9), 0) + E + lift * Math.sin(t), z = E - Math.max(over, 0) + lift * Math.cos(t), along = Math.abs(x) > Math.abs(y);
		return over < -9 ? [x, y, z] : along ? [Math.sign(x) * out, y, z] : [x, Math.sign(y) * out, z];
	};
	const P = [[-29, 25], [-33.5, 20], [-36, 13.5], [-33, 8], [-30, 2], [-27.5, -6], [-25.5, -14], [-20, -23], [-13.5, -30], [-10.5, -35.5], [-5.5, -37.5], [0, -35], [3, -30], [1, -25.8], [-6, -23], [-14, -18.5], [-19.5, -12], [-22.6, -4], [-22.6, 5], [-20, 13], [-17.5, 21], [-17, 29], [-17.4, 37], [-14.5, 41], [-10.5, 39.5], [-8, 34], [-2, 29], [7, 25], [16, 20.5], [21.5, 13], [24, 4], [26.5, -6], [28.5, -12], [32, -17], [38, -19.5], [41.5, -16.5], [40, -11], [38, -8.5]];
	m.tube(curve(P.map(p => [...p, 0]), 10).map((p, i) => [...at(p), 0.85 + 0.12 * Math.sin(i * 0.21)]), 14, [0.31, 0.52, 0.8], true);
} finish(m);
// 큐브의 꼭짓점을 감싸는 금박. 한 귀퉁이 칸의 몫이다.
m = make('Foil'); { const edge = a => 8.2 + 1.1 * Math.sin(a * 9) + 0.7 * Math.sin(a * 15 + 1); surface(m, (u, v) => { const a = Math.PI + Math.PI / 2 * u, r = edge(a) * v, x = 10.5 + r * Math.cos(a) * 1.25, y = 10.5 + r * Math.sin(a) * 1.25; return [x, y, 0.75 + 0.18 * Math.sin(x * 2.1 + y) * Math.sin(y * 1.7) - 0.6 * Math.pow(v, 8)]; }, 48, 24); } finish(m);
// 모서리마다 두른 비단 끈
m = make('Edging'); edges((p, q) => { m.tube(Array.from({ length: 41 }, (_, i) => { const t = i / 40; return [...p.map((x, k) => (x + (q[k] - x) * t) * 1.004), 1.15 + 0.35 * Math.sin(t * Math.PI * 14)]; }), 14, [0.31, 0.52, 0.8], true); }); finish(m);

// 외장. 큐브의 가운데가 원점이고 +z가 위, +x가 앞이다. 상자는 큐브보다 앞으로 넓고, 탁자는 -50이다.
const CX = 23, HX = 63, HY = 65, wall = (d, hx = HX, hy = HY) => a => Math.hypot(...tile(hx - d, hy - d, 9)(a));
m = make('CaseBox'); m.lathe([[0, -50], [wall(1.5), -50], [wall(0), -48.5], [wall(0), -19], [wall(0.6), -18], [wall(3), -18], [wall(3), -40], [0, -40]], 240, 35, [CX, 0]); finish(m);
m = make('CaseLiner'); m.lathe([[wall(3), -38], [wall(3), -13.4], [wall(3.6), -12.6], [wall(5.4), -12.6], [wall(6), -13.4], [wall(6), -38]], 240, 35, [CX, 0]); finish(m);
m = make('CaseFloor'); m.lathe([[wall(5.5), -24.5], [0, -24.5]], 240, 35, [CX, 0]); finish(m);
// 뚜껑은 경첩이 원점이고, 덮인 채로 만든다. 안쪽이 아래(-z)를 본다.
m = make('CaseLid'); m.lathe([[wall(3), 0], [wall(0), 0], [wall(0), 17], [wall(1.5), 19], [0, 19]], 240, 35, [HX, 0]); finish(m);
m = make('CaseLidInside'); m.lathe([[0, 16], [wall(3), 16], [wall(3), 0.2]], 240, 35, [HX, 0]); finish(m);
const strip = (at, half) => box(m, at, half, 0.5, 2);
m = make('CaseLidRibbon'); strip([HX, 0, 19.3], [HX, 7, 0.6]); strip([2 * HX + 0.3, 0, 9.5], [0.7, 7, 9.8]); strip([HX, 0, 19.4], [7, HY, 0.6]); for (const s of [1, -1]) strip([HX, s * (HY + 0.3), 9.5], [7, 0.7, 9.8]); finish(m);
m = make('CaseRibbon'); strip([CX + HX + 0.3, 0, -34], [0.7, 7, 15.6]); for (const s of [1, -1]) strip([CX, s * (HY + 0.3), -34], [7, 0.7, 15.6]); finish(m);
// 앞에 묶은 나비 리본. 매듭이 원점이고 +x가 앞이다.
m = make('CaseBow'); for (const s of [1, -1]) {
	const band = (P, w) => { const L = curve(P, 10), at = v => { const k = Math.min(Math.max(v, 0), 1) * (L.length - 1), n = Math.min(Math.floor(k), L.length - 2), t = k - n; return L[n].map((x, j) => x + (L[n + 1][j] - x) * t); }; for (const [d, f] of [[0.35, 1], [-0.35, -1]]) surface(m, (u, v) => { const [x, y, z, k] = at(v); return [x + d + 0.6 * Math.cos((u - 0.5) * 5), y, z + (u - 0.5) * w * k]; }, 14, 60, [f, 0, 0]); };
	band([[1, 0, 0, 0.35], [6, s * 9, 3, 0.8], [8, s * 20, 6, 1.1], [5, s * 25, 6, 1.15], [1, s * 20, 5, 1.1], [0, s * 9, 2, 0.8], [0, 0, 0, 0.35]], 15);
	band([[1, 0, -1, 0.35], [3, s * 5, -8, 0.7], [2, s * 11, -17, 0.95], [4, s * 16, -25, 1.05]], 11);
}
blob(m, [4, 0, 0], [4.6, 4.4, 5], 36); finish(m);
m = make('CaseCup'); cup(m, { low: 0, r0: 10.6, slope: 0.42, top: a => 8 + 0.6 * Math.cos(a * 28), pleats: 28, depth: 0.7 }); m.lathe([[10.5, 0.4], [0, 0.4]], 48); finish(m);
// 상자에 담긴 초콜릿. 바닥이 원점이다.
m = make('CaseChocHeart'); puff(m, heart(11.5), 13, { z: 1, nu: 128, nv: 20 }); m.map(0, ([x, y, z]) => [y, x, z]); finish(m);
m = make('CaseChocBall'); smooth(m, [[0, 0.6], [8, 0.8], [11, 6], [10, 12], [5.5, 16.4], [2, 17.6], [1.4, 19.4], [0, 20]], 72, 8, 80); finish(m);
m = make('CaseChocShell'); { const f = m.v.length; scallop(m, 11, 9, 0.2); m.map(f, ([x, y, z]) => [-y, x, z + 5]); } finish(m);
m = make('CaseChocSquare'); box(m, [0, 0, 7.5], [9.6, 9.6, 7], 2.6, 5); for (const s of [-1, 0, 1]) m.tube([[-8, s * 5 - 2, 14.6, 0.9], [8, s * 5 + 2, 14.6, 0.9]], 12); finish(m);
m = make('CaseChocSwirl'); swirl(m, [[10, 0.6], [11.4, 4], [10.4, 8.5], [7.4, 12.6], [3.4, 16], [0, 18.4]], { ridges: 6, depth: 0.08, twist: 0.7, nu: 160, nv: 60 }); finish(m);
m = make('CaseChocEgg'); smooth(m, [[0, 0.6], [6.6, 1.6], [10.6, 7.6], [9.6, 14.4], [5, 20], [0, 21.8]], 72, 8, 80); finish(m);
m = make('CaseNut'); smooth(m, [[0, 0], [5, 0.8], [8.6, 6.4], [8, 11.4], [4, 15.6], [0, 17.6]], 64, 8, 80); finish(m);
m = make('CaseNutCap'); m.lathe([[0, -0.2], [a => 5.8 + 0.35 * Math.cos(a * 14), -0.1], [a => 7.9 + 0.35 * Math.cos(a * 14), 3.4], [7.4, 3.6]], 112, 60); finish(m);

// 사탕 뽑기 기계 큐브의 모델을 만든다: node Tools/make_gumball_meshes.js <출력 폴더>
const { polar, curve, blob, begin, finish, smooth, torus, foot } = require('./alien.js');
const { box, put, puff, round, star, tile, sweet, wrapper, edges, sit, makePieces } = require('./candy.js');
const make = begin('Gumball');
let m;

// 부품. 파란 부품은 끝(+z)이 뾰족하고 노란 부품은 둥글다.
m = make('PartCandy'); smooth(m, [[0, -26], [18, -22], [27, -6], [26, 6], [16, 20], [6, 25]], 72, 8, 80); m.lathe([[6, -24], [a => 27 + 3 * Math.cos(a * 9), -47], [a => 24 + 3 * Math.cos(a * 9), -47], [4, -28]], 108, 60); m.lathe([[5, 24], [a => 15 + 2 * Math.cos(a * 9), 33], [a => 6 + Math.cos(a * 9), 44], [0, 51]], 108, 60); for (let k = 0; k < 3; k++) m.tube(Array.from({ length: 25 }, (_, i) => { const t = i / 24, z = -20 + 40 * t, r = 26.6 * Math.sqrt(1 - Math.pow(z / 29, 2)), a = k * 2.094 + t * 2.2; return [r * Math.cos(a), r * Math.sin(a), z, 2.6]; }), 10, [0, 0, 1], true); m.save();
m = make('PartBall'); m.ball([0, 0, 0], 42, 80); torus(m, [0, 0, 0], 41.4, 2.4, 96, 12); m.save();
m = make('PartCoin'); m.lathe([[0, -14], [38, -14], [42, -10], [42, 10], [38, 14], [33, 14], [31, 10], [0, 10]], 96, 35); puff(m, star(23), 7, { z: 9 }); puff(m, round(1), 1); m.save();
m = make('PartKey'); for (const s of [1, -1]) put(m, m => torus(m, [0, 0, 0], 15, 7, 56, 18), [s * 19, 0, -24], [0, 1, 0]); m.tube([[0, 0, -30, 8], [0, 0, 24, 7.5], [0, 0, 36, 6], [0, 0, 49, 1]], 24, [1, 0, 0], true); torus(m, [0, 0, -6], 8, 4, 40); for (const z of [14, 26]) box(m, [11, 0, z], [9, 4.5, 4], 2, 3); m.save();
m = make('PartDial'); foot(m, 38); smooth(m, [[0, -40], [36, -36], [42, -18], [40, 4], [28, 14], [0, 17]], 80, 8, 60); box(m, [0, 0, 20], [36, 8.5, 12], 6, 4); for (let i = 0; i < 12; i++) { const [x, y] = polar(41, i * 30); m.ball([x, y, -14], 4.6, 16); } m.save();
m = make('PartLolly'); m.ball([0, 0, -14], 32, 72); torus(m, [0, 0, -14], 31.6, 3.4, 80, 12); m.tube([[0, 0, 10, 5.5], [0, 0, 44, 5.5], [0, 0, 51, 1.5]], 20, [1, 0, 0], true); m.save();

makePieces(make, ['Band', 'Bead', 'Star', 'Sweet', 'Stick']);

// 큐브의 몸통. Core와 Block은 한 변이 100인 칸이다. 크림색 자기에 빨간 타일을 붙인다.
m = make('Core'); box(m, [0, 0, 0], [50, 50, 50], 11, 6); m.save();
m = make('Block'); box(m, [0, 0, 0], [49, 49, 49], 14, 7); m.save();
const slab = (x, y, half = 7.9) => { const f = m.v.length; m.lathe([[0, 0], [a => Math.hypot(...tile(half, half, 7)(a)), 0], [a => Math.hypot(...tile(half, half, 7)(a)), 0.35], [a => Math.hypot(...tile(half * 0.93, half * 0.93, 7)(a)), 0.75], [0, 0.8]], 72, 50); m.map(f, ([p, q, z]) => [p + x, q + y, z]); };
m = make('CornerTile'); slab(0, 0); finish(m);
m = make('EdgeTiles'); for (const [x, y] of [[20, 0], [-20, 0], [0, 20], [0, -20]]) slab(x, y); finish(m);
// 마주 보는 두 귀퉁이에는 껌볼이 비치는 창, 다른 두 귀퉁이에는 동전을 놓는다.
const pair = (name, s, draw) => { m = make(name); for (const k of [1, -1]) { const f = m.v.length; draw(); m.map(f, ([x, y, z]) => [x + 20 * k, y + 20 * k * s, z]); } finish(m); };
pair('Windows', 1, () => torus(m, [0, 0, 0.8], 5.5, 0.95, 56, 14));
pair('WindowBack', 1, () => m.lathe([[5.6, 0.7], [5, 0.95], [0, 0.95]], 48, 40));
[[[-1.9, -1.8]], [[2.1, -1.5]], [[-0.2, 2.1]]].forEach((list, i) => pair('WindowBalls' + 'ABC'[i], 1, () => { for (const [x, y] of list) blob(m, [x, y, 0.9], [2.15, 2.15, 1.05], 32); }));
pair('Coins', -1, () => { m.lathe([[6, 0.7], [6, 1.3], [5.5, 1.65], [4.9, 1.65], [4.6, 1.3], [0, 1.3]], 64, 35); box(m, [0, 0, 1.35], [0.8, 3, 0.45], 0.35, 3); });
// 사탕 줄무늬: 가장자리 타일의 바깥쪽에 비스듬히 두른다.
m = make('Stripes'); sit(m, () => { for (const y of [-5.2, -1.7, 1.8, 5.3]) m.tube([[-1.4, y - 1.2, 0.75, 0.75], [2.7, y + 1.2, 0.75, 0.75]], 14); }, undefined, 25.2); m.map(0, ([x, y, z]) => [x, y, 0.7 + (z - 0.7) * 0.6]); finish(m);
// 칸 사이의 홈을 두르는 금테
m = make('Piping'); for (const s of [1, -1]) for (const [a, b] of [[[s * 10, -29], [s * 10, 29]], [[-29, s * 10], [29, s * 10]]]) { m.tube([[...a, 0, 0.8], [...b, 0, 0.8]], 14, [0, 0, 1]); } finish(m);
m = make('Bulb'); blob(m, [7.2, 7.2, 1.1], [1.15, 1.15, 0.9], 24); finish(m);

// 외장. 큐브의 가운데가 원점이고 +z가 위, +x가 앞이다. 탁자는 -82이다.
m = make('CaseBase'); smooth(m, [[0, -82], [58, -82], [61, -79], [59, -74], [54, -70], [52, -60], [50.5, -44], [48, -36], [44, -31.4], [42, -30.6], [0, -30.6]], 128, 6, 60); finish(m);
m = make('CaseTray'); smooth(m, [[0, -81.5], [16, -81.5], [20, -76], [21, -69], [19.4, -68], [17.5, -73], [13, -77], [0, -77.5]], 96, 6, 60, [55, 0]); finish(m);
m = make('CaseMouth'); put(m, m => puff(m, a => { const [x, y] = tile(11, 10, 3)(a); return [x, y]; }, 1.2, { flat: 0.3 }), [52.6, 0, -62], [1, 0, 0.08]); finish(m);
m = make('CaseLip'); put(m, m => m.tube(Array.from({ length: 65 }, (_, i) => { const [x, y] = tile(12, 11, 3)(2 * Math.PI * i / 64); return [x, y, 0, 1.5]; }), 14, [0, 0, 1]), [52.8, 0, -62], [1, 0, 0.08]); torus(m, [0, 0, -31.6], 45, 1.6, 128, 14); finish(m);
// 손잡이는 가운데가 원점이고 x축으로 돈다.
m = make('CaseHandle'); put(m, m => { m.lathe([[0, -2], [9, -2], [9, 1], [7.5, 3], [5, 3.4], [5, 6], [3.6, 7.6], [0, 8]], 56, 40); }, [0, 0, 0], [1, 0, 0]); m.tube([[4, -17, 0, 3.6], [4.6, -9, 0, 2.4], [5, 0, 0, 3], [4.6, 9, 0, 2.4], [4, 17, 0, 3.6]], 20, [1, 0, 0], true); finish(m);
m = make('CaseNeck'); smooth(m, [[0, 30.4], [41, 30.4], [43.4, 32], [42.6, 35], [37, 37.5], [35, 41], [35.5, 46], [37, 49], [35, 51.5], [0, 51.5]], 128, 6, 60); finish(m);
const GLOBE = 85, R = 48;
m = make('CaseGlobe'); m.lathe(Array.from({ length: 49 }, (_, i) => { const a = -0.79 + (0.99 + 0.79) * i / 48; return [R * Math.cos(a), GLOBE + R * Math.sin(a)]; }), 128, 60); finish(m);
m = make('CaseCap'); smooth(m, [[24, 122], [30, 121.4], [32.4, 123.4], [31, 127], [26, 129], [23, 135], [14, 140.5], [7, 141.5], [6.4, 143.5], [8, 146.5], [5.4, 150], [0, 150.6]], 112, 6, 60); finish(m);
// 껌볼 더미: 서로 밀어내며 둥근 유리 속에 가라앉힌다.
{
	let seed = 7; const rnd = () => (seed = (seed * 16807) % 2147483647) / 2147483647, r = 8.3, P = Array.from({ length: 44 }, () => [(rnd() - 0.5) * 50, (rnd() - 0.5) * 50, 70 + rnd() * 50]);
	for (let step = 0; step < 1500; step++) {
		for (const p of P) p[2] -= 0.12;
		for (let q = 0; q < 4; q++) {
			for (let i = 0; i < P.length; i++) for (let j = i + 1; j < P.length; j++) { const d = P[i].map((x, k) => x - P[j][k]), l = Math.hypot(...d) || 1; if (l < 2 * r) for (let k = 0; k < 3; k++) { const s = d[k] / l * (2 * r - l) / 2; P[i][k] += s; P[j][k] -= s; } }
			for (const p of P) { const l = Math.hypot(p[0], p[1], p[2] - GLOBE), L = R - 1 - r; if (l > L) { p[0] *= L / l; p[1] *= L / l; p[2] = GLOBE + (p[2] - GLOBE) * L / l; } if (p[2] < 52 + r) p[2] = 52 + r; }
		}
	}
	for (let c = 0; c < 4; c++) { m = make('CaseBalls' + 'ABCD'[c]); P.forEach((p, i) => { if (i % 4 === c) m.ball(p, r, 32); }); finish(m); }
	console.log('껌볼의 꼭대기', Math.max(...P.map(p => p[2] + r)).toFixed(1));
}
m = make('CaseBall'); m.ball([0, 0, 0], 8.3, 40); finish(m);
m = make('CaseSweet'); sweet(m, 7); finish(m);
m = make('CaseWrapper'); wrapper(m, 7); finish(m);
m = make('CaseLolly'); m.ball([0, 0, 0], 10, 56); finish(m);
m = make('CaseStick'); m.tube([[9, 0, 0, 1.3], [36, 0, 0, 1.3]], 16); finish(m);

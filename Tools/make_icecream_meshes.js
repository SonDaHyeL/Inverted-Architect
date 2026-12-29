// 아이스크림 트럭 큐브의 모델을 만든다: node Tools/make_icecream_meshes.js <출력 폴더>
const { polar, curve, blob, begin, finish, smooth, torus, pillow, foot } = require('./alien.js');
const { box, surface, put, icing, puff, tile, round, biscuit, dots, edges, sit, makePieces } = require('./candy.js');
const make = begin('Icecream');
let m;

// 격자무늬 콘. 끝이 +z이고 바닥이 z0이다.
const cone = (m, r, z0, z1, w = 2) => { m.lathe([[0, z0], [r, z0], [r * 0.04, z1], [0, z1]], 72, 50); for (const s of [1, -1]) for (let k = 0; k < 8; k++) m.tube(Array.from({ length: 21 }, (_, i) => { const t = i / 20 * 0.92, a = k * Math.PI / 4 + s * t * 1.5, q = r * (1 - t * 0.96); return [q * Math.cos(a), q * Math.sin(a), z0 + (z1 - z0) * t, w * (1 - 0.6 * t)]; }), 8, [0, 0, 1], true); return m; };
// 녹아내리는 아이스크림 한 덩이. 가운데가 원점이다.
const scoop = (m, r, waves = 9) => { surface(m, (u, v) => { const a = 2 * Math.PI * u, b = Math.PI * (v - 0.5), k = 1 + 0.018 * Math.sin(a * 5 + b * 4) * Math.cos(b) + 0.012 * Math.sin(a * 11 - b * 7) * Math.cos(b); return [r * k * Math.cos(b) * Math.cos(a), r * k * Math.cos(b) * Math.sin(a), r * k * Math.sin(b)]; }, 96, 48, p => p); m.lathe([[r * 0.7, -r * 0.62], [a => r * (0.99 + 0.07 * Math.cos(a * waves)), -r * 0.66], [a => r * (1.08 + 0.09 * Math.cos(a * waves)), -r * 0.45], [a => r * (1.0 + 0.05 * Math.cos(a * waves)), -r * 0.25], [r * 0.9, -r * 0.2]], 144, 70); return m; };

// 부품. 파란 부품은 끝(+z)이 뾰족하고 노란 부품은 둥글다.
m = make('PartWheel'); biscuit(m, 42, 22, { z: -11 }); dots(m, 38, 12, 0.09); dots(m, 38, -12, 0.09); m.save();
m = make('PartCone'); scoop(m, 27); m.map(0, ([x, y, z]) => [x, y, -z - 20]); cone(m, 25, -14, 50, 2.6); m.save();
m = make('PartPopsicle'); { const f = m.v.length; puff(m, tile(23, 31, 4), 13, { back: 13, flat: 0.35, nu: 120, nv: 16 }); for (const x of [-9, 9]) m.tube([[x, -16, 13, 3], [x, 16, 13, 3]], 12); m.map(f, ([x, y, z]) => [x, z, y - 15]); } m.tube([[0, 0, 12, 5.5], [0, 0, 40, 5.5], [0, 0, 50, 2]], 18, [1, 0, 0], true); m.save();
m = make('PartScoop'); scoop(m, 37); m.save();
m = make('PartParasol'); { const n = 8; m.lathe([[0, -30], [a => 40 - 4 * Math.pow(Math.abs(Math.sin(a * n / 2)), 0.7), -34], [a => 39 - 4 * Math.pow(Math.abs(Math.sin(a * n / 2)), 0.7), -31], [a => 27 - 2 * Math.abs(Math.sin(a * n / 2)), -6], [a => 13 - Math.abs(Math.sin(a * n / 2)), 16], [3, 30], [0, 31]], 160, 50); for (let i = 0; i < n; i++) { const [c, s] = polar(1, i * 360 / n); m.tube([[40 * c, 40 * s, -33, 2], [27.5 * c, 27.5 * s, -6, 1.8], [13.5 * c, 13.5 * s, 16, 1.6], [3 * c, 3 * s, 30, 1.6]], 10, [0, 0, 1], true); } } m.tube([[0, 0, -48, 4], [0, 0, 32, 4], [0, 0, 50, 1]], 16, [1, 0, 0], true); m.save();
m = make('PartBell'); smooth(m, [[0, -26], [30, -26], [38, -30], [41, -28], [38, -20], [29, -6], [25, 10], [18, 23], [6, 28], [0, 28]], 88, 8, 60); m.ball([0, 0, -32], 10, 32); put(m, m => torus(m, [0, 0, 0], 8, 3, 40), [0, 0, 34], [0, 1, 0]); m.save();

makePieces(make, ['Band', 'Cookie', 'Bead', 'Stick', 'Drop', 'Star']);

// 큐브의 몸통. 한 변이 100인 칸이고, 면마다 우묵한 칸이 넷씩 있는 와플이다.
m = make('Core'); {
	const N = 40, h = 50, dent = t => { const d = Math.abs(Math.abs(t) - 21) - 14; return Math.min(Math.max(-d / 4 + 0.5, 0), 1); }, soft = x => x * x * (3 - 2 * x);
	const line = Array.from({ length: N + 1 }, (_, i) => -1 + 2 * i / N);
	for (let a = 0; a < 3; a++) for (const s of [1, -1]) {
		const at = (u, v) => { const x = u * h, y = v * h, r = 9, q = [0, 0, 0], cx = Math.max(Math.abs(x) - (h - r), 0), cy = Math.max(Math.abs(y) - (h - r), 0), fall = r - Math.sqrt(Math.max(r * r - Math.min(cx * cx + cy * cy, r * r), 0)); q[a] = s * (h - fall * 0.92 - 7 * soft(dent(x)) * soft(dent(y))); q[(a + 1) % 3] = x; q[(a + 2) % 3] = y; return q; }, ahead = [0, 0, 0]; ahead[a] = s;
		surface(m, (u, v) => at(2 * u - 1, 2 * v - 1), 56, 56, ahead);
	}
} m.save();
// 아이스크림 샌드위치. 가운데의 크림은 재질이 칠한다.
m = make('Block'); for (const s of [1, -1]) { box(m, [0, 0, s * 34], [48, 48, 14], 9, 5); } box(m, [0, 0, 0], [44, 44, 24], 9, 5); for (const s of [1, -1]) for (const x of [-26, 0, 26]) for (const y of [-26, 0, 26]) blob(m, [x, y, s * 48], [4, 4, 1.8], 14); m.save();
// 귀퉁이 칸의 작은 과자. 초코칩은 색이 달라 따로 만든다.
m = make('Cookies'); biscuit(m, 5.6, 1.35, { waves: 14, sides: 112, at: [1, 1] }); finish(m);
m = make('Chips'); for (const [x, y] of [[-1.6, 1.8], [2.8, 3.4], [3.4, -0.8], [0.2, -2.4], [0.8, 0.8]]) blob(m, [x, y, 1.4], [0.8, 0.8, 0.45], 16); finish(m);
m = make('Pink'); icing(m, [[[-22, 10, 4], [-9, 6, 4], [7, 8, 4], [21, 13, 3.6]], [[-23, 8, 4], [-8, 6, 3.4], [6, 5, 4], [22, 11, 3.8]]], { base: 3.4 }); finish(m);
// 위쪽 네 꼭짓점에 얹혀 녹는 한 덩이와 흘러내린 자국
m = make('Mint'); for (const [x, y] of [[1, 1], [1, -1], [-1, 1], [-1, -1]]) { surface(m, (u, v) => { const a = 2 * Math.PI * u, r = 8.4 + 1.2 * Math.cos(a * 5 + x + y), k = Math.sin(v * Math.PI / 2); return [x * (24.2 + r * 0.85 * k * Math.cos(a)), y * (24.2 + r * 0.85 * k * Math.sin(a)), 31 + 2.3 * Math.pow(Math.max(Math.cos(v * Math.PI / 2), 0), 0.6)]; }, 72, 14); for (const [t, l] of [[-7, 6], [-2, 11], [3.4, 7.6]]) for (const o of [0, 1]) { const p = [31.4, 24.4 + t], [X, Y] = o ? [p[1], p[0]] : p; m.tube([[x * X, y * Y, 31.4, 2], [x * X, y * Y, 31 - l * 0.6, 1.5], [x * X, y * Y, 31 - l, 1.9]], 16, [0.3, 0.5, 0], true); } } finish(m);
// 색색의 막대 사탕 가루. 색마다 하나씩 만든다.
'ABC'.split('').forEach((n, k) => { m = make('Sprinkles' + n); sit(m, a => { for (let i = 0; i < 4; i++) { const t = i * 3 + k, x = -1.8 + ((t * 7 + a / 90 * 3) % 11) * 0.42, y = -9 + t * 1.65, d = (t * 67 + a) % 180 * Math.PI / 180, c = Math.cos(d), s = Math.sin(d); m.tube([[x - c, y - s, 0.6, 0.55], [x + c, y + s, 0.6, 0.55]], 12); } }); finish(m); });
// 아래쪽을 두르는 물결 차양. 두 색이 번갈아 온다.
['Awning', 'AwningWhite'].forEach((n, k) => { m = make(n); for (let side = 0; side < 4; side++) for (let i = k; i < 10; i += 2) { const f = m.v.length, y = -27 + i * 6; surface(m, (u, v) => { const t = (u - 0.5) * 2, len = 6.4 + 1.8 * Math.sqrt(Math.max(1 - t * t, 0)); return [30.4 + 1.3 * Math.sin(v * 1.9), y + t * 3, -22.6 - len * v]; }, 14, 12, [1, 0, 0]); surface(m, (u, v) => { const t = (u - 0.5) * 2; return [30.4 - 0.5 * v, y + t * 3, -22.6]; }, 4, 2, [0, 0, 1]); const [c, s] = polar(1, side * 90); m.map(f, ([p, q, z]) => [p * c - q * s, p * s + q * c, z]); } finish(m); });
m = make('Bulb'); blob(m, [7.4, 7.4, 1.1], [1.15, 1.15, 0.9], 24); finish(m);

// 외장. 큐브의 가운데가 원점이고 +z가 위, +x가 앞(주문 받는 창)이다. 운전석은 -y 쪽이고, 탁자는 -68이다.
const MID = -22, W = 44, L = 78;
m = make('CaseBody'); pillow(m, [0, MID, 5], [W, L, 47], 9, 72, { keep: ([x, y, z]) => !(x > 34 && Math.abs(y) < 35.5 && z > -33.5 && z < 35.5) }); pillow(m, [0, -92, -20], [W - 1, 24, 22], 6, 30); finish(m);
m = make('CaseInside'); pillow(m, [0, 0, 1], [39, 38, 38], 14, 40, { inside: true, keep: ([x]) => x < 37 }); finish(m);
// 창의 둘레와 앞뒤 범퍼, 문의 줄
const rim = (m, x, y0, y1, z0, z1, r, power = 8) => m.tube(Array.from({ length: 97 }, (_, i) => { const [p, q] = tile((y1 - y0) / 2, (z1 - z0) / 2, power)(2 * Math.PI * i / 96); return [x, (y0 + y1) / 2 + p, (z0 + z1) / 2 + q, r]; }), 12, [1, 0, 0]);
m = make('CaseTrim'); rim(m, 43.6, -36.5, 36.5, -34.5, 36.5, 1.9); box(m, [51, 0, -35], [9, 40, 1.8], 1.4, 4); rim(m, 43.4, -90, -51, 0, 38, 1.4, 6); { const f = m.v.length; rim(m, 0, -33, 33, 2, 40, 1.6, 6); m.map(f, ([x, y, z]) => [y, -99.4 - x, z]); } box(m, [0, -115, -38], [44, 4, 4], 3.4, 4); box(m, [0, 56, -38], [44, 3, 4], 2.6, 4); for (const y of [-78, 30]) for (const s of [1, -1]) { const f = m.v.length; m.tube(Array.from({ length: 33 }, (_, i) => { const a = Math.PI * i / 32; return [s * 44, y + 20 * Math.cos(a), -43 + 20 * Math.sin(a), 2.6]; }), 12, [1, 0, 0]); } finish(m);
m = make('CaseWindows'); put(m, m => puff(m, tile(18, 17.6, 6), 1, { flat: 0.2 }), [43.2, -70.5, 19], [1, 0, 0]); put(m, m => puff(m, tile(18, 17.6, 6), 1, { flat: 0.2 }), [-43.2, -70.5, 19], [-1, 0, 0]); put(m, m => puff(m, tile(32, 18, 6), 1.4, { flat: 0.2 }), [0, -98.8, 21], [0, -1, 0]); finish(m);
m = make('CaseGrille'); for (const z of [-27, -22, -17]) m.tube([[-12, -115.6, z, 1.5], [12, -115.6, z, 1.5]], 12, [0, 0, 1]); finish(m);
m = make('CaseHeadlights'); for (const s of [1, -1]) put(m, m => blob(m, [0, 0, 0], [6.4, 6.4, 3], 36), [s * 28, -114.4, -20], [0, -1, 0]); finish(m);
// 바퀴는 가운데가 원점이고 x축으로 구른다.
m = make('CaseWheel'); put(m, m => { biscuit(m, 17, 7, { z: -3.5 }); dots(m, 15, 3.8, 0.09); dots(m, 15, -3.8, 0.09); }, [0, 0, 0], [1, 0, 0]); finish(m);
// 창 위의 차양. 두 색의 줄이 번갈아 온다.
['CaseAwning', 'CaseAwningWhite'].forEach((n, k) => { m = make(n); for (let i = k; i < 9; i += 2) { const y = -40.5 + i * 9 + 4.5 - 4.5; for (const d of [0, -1]) surface(m, (u, v) => { const t = (u - 0.5) * 2, tip = 5 * Math.sqrt(Math.max(1 - t * t, 0)), w = Math.min(v / 0.75, 1), q = Math.max(v - 0.75, 0) * 4; return [44 + 25 * w + 0.6 * q, y + 4.5 + t * 4.5, 47 - 13 * w - 2.5 * w * w - (2 + tip) * q + d]; }, 14, 24, [0.4, 0, d ? -1 : 1]); } finish(m); });
m = make('CaseCone'); cone(m, 14, 0, 44, 1.1); finish(m);
m = make('CaseScoop'); scoop(m, 17.5, 8); finish(m);
m = make('CaseBell'); smooth(m, [[0, -5], [6, -5], [8.6, -6.6], [9.2, -5.8], [7.6, -3], [6, 1], [5, 5], [3, 7], [0, 7.6]], 64, 8, 60); m.ball([0, 0, -7], 2.2, 20); put(m, m => torus(m, [0, 0, 0], 1.8, 0.7, 28), [0, 0, 8.6], [0, 1, 0]); finish(m);
// 파라솔과 탁자. 땅이 원점이고, 지붕은 따로 돈다.
m = make('CaseTable'); m.lathe([[0, 0], [10, 0], [10, 1], [2, 2.4], [1.7, 3], [1.7, 62], [0, 62]], 48, 35); m.lathe([[0, 22], [16, 22], [17, 23], [16, 24.4], [0, 24.4]], 72, 35); finish(m);
['CaseParasol', 'CaseParasolWhite'].forEach((n, k) => { m = make(n); for (let i = k; i < 10; i += 2) for (const d of [0, -0.8]) surface(m, (u, v) => { const a = 2 * Math.PI * (i + u) / 10, r = 27 * v, w = 0.95 + 0.05 * Math.abs(Math.cos((u - 0.5) * Math.PI)); return [r * w * Math.cos(a), r * w * Math.sin(a), 14 * Math.cos(v * 1.35) - 2.2 * Math.max(v - 0.9, 0) * 10 * Math.sin(u * Math.PI) + d]; }, 10, 20, [0, 0, d ? -1 : 1]); if (!k) m.ball([0, 0, 15], 2, 20); finish(m); });
// 박하색 풀밭과 길. 길의 하얀 줄은 달리는 동안 흘러간다.
m = make('CaseLawn'); m.lathe([[0, -68], [a => Math.hypot(...tile(100, 124, 8)(a)), -68], [a => Math.hypot(...tile(101, 125, 8)(a)), -66], [a => Math.hypot(...tile(99, 123, 8)(a)), -63.4], [0, -63.4]], 240, 40, [14, -18]); finish(m);
m = make('CaseRoad'); box(m, [0, -18, -63.4], [58, 121, 1.2], 0.8, 3); finish(m);
m = make('CaseDash'); box(m, [0, 0, 0], [1.8, 9, 0.5], 0.4, 2); finish(m);

// 과자 집 큐브의 모델을 만든다: node Tools/make_house_meshes.js <출력 폴더>
// 외장(SM_House_Case*)은 실제의 다섯 배로 저장하고, 방을 채우는 과자 나라(SM_House_Land*)는 실제 크기로 저장한다.
const { polar, curve, blob, begin, finish, smooth, torus, foot } = require('./alien.js');
const { box, surface, put, swirl, icing, puff, heart, star, round, tile, biscuit, dots, gumdrop, whirl, canePath, cane, wind, edges, sit, makePieces } = require('./candy.js');
const make = begin('House');
let m;
const along = (line, r, n = 96) => Array.from({ length: n + 1 }, (_, i) => [...line(2 * Math.PI * i / n), 0, r]);

// 부품. 파란 부품은 끝(+z)이 뾰족하고 노란 부품은 둥글다.
m = make('PartGumdrop'); gumdrop(m, 38, 74, [0, 0, -37]); m.save();
m = make('PartCane'); { const P = curve([[0, 0, 50], [0, 0, 24], [0, 0, -14], [0, 7, -34], [0, 20, -41], [0, 32, -33], [0, 34, -18]], 8), path = P.map(p => [p[0], p[1] - 12, p[2]]); m.tube(path.map((p, i) => [...p, i < 3 ? 2 + i * 2.6 : 9.4]), 24, [1, 0, 0], true); wind(m, path.slice(4), 9.4, 5, 2.6); } m.save();
m = make('PartWindow'); m.lathe([[0, -9], [37, -9], [42, -5], [42, 8], [38, 13], [33, 13], [30, 9], [30, 3], [0, 3]], 88, 40); box(m, [0, 0, 6], [31, 3.6, 5], 2.4, 3); box(m, [0, 0, 6], [3.6, 31, 5], 2.4, 3); m.save();
m = make('PartIcicle'); m.lathe([[0, -40], [a => 30 + 4 * Math.cos(a * 6), -40], [a => 35 + 4 * Math.cos(a * 6), -30], [a => 31 + 3 * Math.cos(a * 6), -20], [24, -14], [16, 8], [8, 32], [0, 50]], 144, 60); m.save();
m = make('PartHeartCookie'); puff(m, heart(42), 11, { back: 11, flat: 0.3, nu: 128, nv: 16 }); m.tube(along(heart(30), 2.8, 128).map(p => [p[0], p[1], 11.5, p[3]]), 12, [0, 0, 1]);
m.map(0, ([x, y, z]) => [-y, x, z]); m.save();	// 완성한 집에서 똑바로 서게 눕혀 둔다.
m = make('PartStar'); { const f = m.v.length; puff(m, star(47, 0.27), 13, { back: 13, flat: 0.45, nu: 160, nv: 18 }); m.map(f, ([x, y, z]) => [x, z, y]); } m.save();

makePieces(make, ['Collar', 'Bead', 'Heart', 'Star', 'Stick', 'Cookie', 'Sweet', 'Kiss']);

// 큐브의 몸통. Core와 Block은 한 변이 100인 칸이다.
m = make('Core'); box(m, [0, 0, 0], [50, 50, 50], 7, 5); m.save();
m = make('Block'); box(m, [0, 0, 0], [49, 49, 49], 15, 7); m.save();
m = make('Gumdrop'); { const f = m.v.length; gumdrop(m, 2.7, 2, [5.6, 5.6, 0]); } finish(m);
// 열두 모서리를 두르는 지팡이 사탕
m = make('Canes'); edges((p, q) => m.tube([[...p, 1.5], [...q, 1.5]], 18, [0.31, 0.52, 0.8])); finish(m);
m = make('CaneStripes'); edges((p, q) => wind(m, Array.from({ length: 13 }, (_, i) => p.map((x, k) => x + (q[k] - x) * i / 12)), 1.62, 10, 0.62)); finish(m);
// 가장자리 칸마다 불 켜진 작은 창. 하얀 아이싱의 테와 설탕 유리로 나눈다.
m = make('Frames'); sit(m, () => { m.tube(along(tile(2.9, 5.4, 6), 0.62), 12, [0, 0, 1]); m.tube([[-2.7, 0, 0.35, 0.45], [2.7, 0, 0.35, 0.45]], 10, [0, 0, 1]); m.tube([[0, -5, 0.35, 0.45], [0, 5, 0.35, 0.45]], 10); }, undefined, 25.4); finish(m);
m = make('Panes'); sit(m, () => puff(m, tile(2.8, 5.3, 6), 0.4, { flat: 0.2 }), undefined, 25.4); finish(m);
m = make('Icing'); icing(m, [[[-25, 9, 1.8], [-19, 13, 1.7], [-13, 7, 1.7], [-6, 5, 1.6], [7, 6, 1.6], [14, 12, 1.8], [20, 8, 1.6], [26, 11, 1.6]], [[-24, 12, 1.8], [-17, 7, 1.7], [-11, 10, 1.6], [-3, 5, 1.6], [5, 7, 1.7], [12, 8, 1.6], [18, 13, 1.8], [25, 8, 1.6]]], { base: 3.2, thick: 1.35 }); finish(m);
// 귀퉁이 칸에 아이싱으로 그린 하트. 젤리와 겹치지 않게 안쪽에 그린다.
m = make('Hearts'); m.tube(along(heart(3.6), 0.55, 72).map(([x, y, z, r]) => { const c = Math.SQRT1_2; return [(x + y) * c - 1.4, (y - x) * c - 1.4, 0.3, r]; }), 12, [0, 0, 1]); finish(m);
m = make('Stars'); { const f = m.v.length; puff(m, star(1.9), 1.1, { nu: 60, nv: 8 }); m.map(f, ([x, y, z]) => [x - 1.4, y - 1.4, z]); } finish(m);

// 외장. 큐브의 가운데가 원점이고 +z가 위, +x가 앞이다. 땅은 -33이고 탁자는 -42이다.
const G = -33, EAVE = 38, RIDGE = 92, HALF = 52, FRONT = 46, BACK = -46;
m = make('CaseSnow'); surface(m, (u, v) => { const a = 2 * Math.PI * u, R = 104 + 7 * Math.sin(a * 3 + 1) + 4 * Math.sin(a * 5), r = R * v, h = G + 0.6 - 9.5 * Math.pow(v, 9) + (v > 0.55 ? 1.6 * Math.sin(a * 7 + v * 9) * Math.sin((v - 0.55) / 0.45 * Math.PI) : 0); return [r * Math.cos(a) + 12, r * Math.sin(a), h]; }, 200, 60); m.lathe([[0, -42], [a => 104 + 7 * Math.sin(a * 3 + 1) + 4 * Math.sin(a * 5), -42]], 200, 40, [12, 0]); finish(m);
// 벽: 뒤와 양옆. 앞은 열려 있고 위에 박공이 있다. 박공은 가운데가 높은 다섯모꼴이다.
m = make('CaseWalls'); for (const s of [1, -1]) box(m, [0, s * 45, (G + EAVE) / 2], [45, 3, (EAVE - G) / 2], 2, 3); box(m, [-44, 0, (G + EAVE) / 2], [3, 45, (EAVE - G) / 2], 2, 3);
const gable = (x0, x1) => { const P = [[-47, 0], [47, 0], [0, RIDGE - EAVE - 3]], f = m.v.length; m.prism(P, x0, x1); m.map(f, ([y, z, x]) => [x, y, z + EAVE - 2]); }; gable(-47, -41); gable(37, 43); finish(m);
// 지붕판과 그 위의 둥근 과자 기와
const slope = Math.atan2(RIDGE - EAVE, HALF), S = Math.hypot(RIDGE - EAVE, HALF);
const onRoof = (side, x, t, draw) => { const f = m.v.length; draw(); const c = Math.cos(slope), s = Math.sin(slope); m.map(f, ([p, q, h]) => { const y = t + q; return [x + p, side * (y * c + h * s), RIDGE - y * s + h * c]; }); };
m = make('CaseRoof'); for (const s of [1, -1]) onRoof(s, 0, 0, () => box(m, [0, S / 2 + 2, 0], [53, S / 2 + 3, 2.4], 1.8, 3)); finish(m);
m = make('CaseTiles'); for (const s of [1, -1]) for (let row = 0; row < 5; row++) for (let i = 0; i < 6 - row % 2; i++) onRoof(s, -42 + i * 16.8 + (row % 2) * 8.4, 73 - row * 14.6, () => { const f = m.v.length; biscuit(m, 9.6, 2.6, { waves: 14, sides: 84 }); dots(m, 7.6, 2.7, 0.07); m.map(f, ([x, y, z]) => [x, y, z + 2.6 + (y + 9.6) * -0.09 + 1.6]); }); finish(m);
// 처마를 따라 흘러내린 아이싱
m = make('CaseIcing'); {
	const drip = (at, nu, down) => surface(m, (u, v) => { const [x, y, z, ox, oy] = at(u), L = 5 + 2.6 * Math.sin(u * down * 6.283) + 1.8 * Math.sin(u * down * 14.7 + 1), a = -Math.PI * 0.5 + Math.PI * 2 * v, k = Math.max(-Math.sin(a), 0); return [x + ox * 3 * Math.cos(a), y + oy * 3 * Math.cos(a), z + 2.6 * Math.sin(a) - L * k]; }, nu, 24, p => { const [x, y, z] = at(0.5); return [p[0] - x * 0.5, p[1] - y * 0.5, p[2] - z]; });
	for (const s of [1, -1]) drip(u => [-54 + 108 * u, s * 55, EAVE - 1.5, 0, 1], 160, 5);
	for (const x of [54, -54]) for (const s of [1, -1]) drip(u => [x, s * 55 * (1 - u), EAVE - 1 + (RIDGE - EAVE + 4) * u, 1, 0], 120, 3);
	m.tube([[-54, 0, RIDGE + 3, 4.4], [-20, 0, RIDGE + 4, 5], [20, 0, RIDGE + 3.4, 4.6], [54, 0, RIDGE + 3, 4.4]], 20, [0, 1, 0], true);
	// 박공 아래의 물결과 덩굴무늬
	m.tube(Array.from({ length: 81 }, (_, i) => { const t = i / 80; return [44, -44 + 88 * t, EAVE + 1 - 2.4 * Math.abs(Math.sin(t * Math.PI * 7)), 1.5]; }), 12, [1, 0, 0], true);
	for (const s of [1, -1]) m.tube(Array.from({ length: 40 }, (_, i) => { const t = i / 39, a = t * 8; return [44, s * (22 + (5.4 - 4.6 * t) * Math.cos(a)), EAVE + 11 + (5.4 - 4.6 * t) * Math.sin(a), 0.9]; }), 10, [1, 0, 0], true);
	put(m, m => torus(m, [0, 0, 0], 10, 1.9, 64, 16), [44, 0, EAVE + 24], [1, 0, 0]); box(m, [44.4, 0, EAVE + 24], [1, 9.4, 1], 0.8, 2); box(m, [44.4, 0, EAVE + 24], [1, 1, 9.4], 0.8, 2);
	for (const s of [1, -1]) { put(m, m => m.tube(along(tile(10, 14, 3), 1.7), 14, [0, 0, 1]), [4, s * 48.6, 3], [0, s, 0]); box(m, [4, s * 49, 3], [9.4, 0.9, 0.9], 0.7, 2); box(m, [4, s * 49, 3], [0.9, 0.9, 13.4], 0.7, 2); }
} finish(m);
m = make('CasePanes'); put(m, m => puff(m, round(10), 1, { flat: 0.2 }), [43.2, 0, EAVE + 24], [1, 0, 0]); for (const s of [1, -1]) put(m, m => puff(m, tile(10, 14, 3), 1, { flat: 0.2 }), [4, s * 48, 3], [0, s, 0]); finish(m);
// 앞의 두 기둥과 뒤의 모서리에 선 지팡이 사탕
const posts = [[46, 45], [46, -45], [-46, 46], [-46, -46]];
m = make('CasePosts'); for (const [x, y] of posts) m.tube([[x, y, G - 1, 4.6], [x, y, EAVE + 1, 4.6]], 28); finish(m);
m = make('CasePostStripes'); for (const [x, y] of posts) wind(m, Array.from({ length: 20 }, (_, i) => [x, y, G + 1 + (EAVE - G - 2) * i / 19]), 4.7, 6, 1.9); finish(m);
// 문은 경첩이 원점이고, 닫히면 -y로 뻗는다.
m = make('CaseDoor'); { const f = m.v.length; puff(m, a => { const x = 13 * Math.sign(Math.cos(a)) * Math.pow(Math.abs(Math.cos(a)), 0.25), y = Math.sin(a) > 0 ? 24 * Math.pow(Math.sin(a), 0.6) : -22 * Math.pow(-Math.sin(a), 0.22); return [x, y]; }, 2, { back: 2, flat: 0.25, nu: 160 }); for (const x of [-5.4, 5.4]) for (const z of [-10, 7]) box(m, [x, z, 0], [3.8, 6, 2.7], 1, 3); m.map(f, ([x, y, z]) => [z, -13.5 + x, y + 22]); } finish(m);
m = make('CaseKnob'); for (const s of [1, -1]) m.ball([s * 3.2, -23, 20], 1.7, 20); finish(m);
// 굴뚝과 그 위의 아이싱
m = make('CaseChimney'); for (let k = 0; k < 6; k++) for (let i = 0; i < 2; i++) for (const [x, y, a, b] of [[(i - 0.5) * 9 + (k % 2 ? 1.2 : -1.2), -5.6, 4.2, 3], [(i - 0.5) * 9 - (k % 2 ? 1.2 : -1.2), 5.6, 4.2, 3], [-6, (i - 0.5) * 7, 3, 3.4], [6, (i - 0.5) * 7, 3, 3.4]]) box(m, [-22 + x, -30 + y, 60 + k * 6.6], [a, b, 3], 0.9, 2); finish(m);
m = make('CaseChimneySnow'); surface(m, (u, v) => { const a = 2 * Math.PI * u, [x, y] = tile(11.6, 11.2, 6)(a), L = 4 + 2.4 * Math.sin(a * 4) + 1.5 * Math.sin(a * 7), P = curve([[0.55, 97], [0.6, 100.4], [0.86, 101.4], [1.03, 99.4], [1.05, 96], [1.03, 96 - L], [0.9, 95 - L]], 5), k = Math.min(Math.max(v, 0), 1) * (P.length - 1), n = Math.min(Math.floor(k), P.length - 2), q = [0, 1].map(j => P[n][j] + (P[n + 1][j] - P[n][j]) * (k - n)); return [-22 + x * q[0], -30 + y * q[0], q[1]]; }, 128, 30, ([x, y, z]) => [(x + 22) * 0.12, (y + 30) * 0.12, z > 98 ? 1 : 0]); finish(m);
m = make('CaseSmoke'); for (const [x, y, z, r] of [[0, 0, 0, 7], [4, 2, 3, 5.4], [-4.4, 1, 2, 5.6], [0, -4, 3, 5], [1, 2, 6, 5.4]]) blob(m, [x, y, z], [r, r, r], 28); finish(m);
// 땅에 놓이는 것. 바닥이 원점이다.
m = make('CaseGumdrop'); gumdrop(m, 8, 12); finish(m);
m = make('CasePath'); for (const [x, y, r] of [[62, 6, 8.5], [77, -5, 9.5], [94, 6, 9], [70, 17, 4], [86, -17, 4.4]]) { biscuit(m, r, 2, { waves: 15, sides: 120, at: [x, y], z: G + 0.4 }); if (r > 5) dots(m, r * 0.86, G + 2.45, 0.06, [x, y]); } finish(m);
m = make('CaseStick'); m.tube([[0, 0, -2, 1.5], [0, 0, 30, 1.5]], 16); finish(m);
for (const [k, n] of [[0, 'CaseWhirl'], [1, 'CaseWhirlWhite']]) { m = make(n); { const f = m.v.length; whirl(m, 15, 5, k); m.map(f, ([x, y, z]) => [z, x, y]); } finish(m); }

// 방을 채우는 과자 나라. 큐브의 가운데가 원점이고, 화면의 가운데는 뒤쪽(-x)이다. 높이는 land(x, y)이다.
const clamp = x => Math.min(Math.max(x, 0), 1), ease = (a, b, x) => { const t = clamp((x - a) / (b - a)); return t * t * (3 - 2 * t); };
const riverY = x => 150 + 45 * Math.sin(x * 0.012) - x * 0.05;
const HILLS = [[-470, -330, 150, 150], [-540, 430, 170, 150], [-560, -90, 160, 88], [-330, 90, 85, 40], [-300, -230, 95, 50], [-590, 170, 120, 104]];
const CASTLE = [-430, 262];
function land(x, y) {
	const r = Math.hypot(x, y); let h = -74 + 8 * Math.sin(x * 0.021 + 1) * Math.cos(y * 0.018) * ease(110, 220, r);
	for (const [a, b, w, k] of HILLS) h += k * Math.exp(-((x - a) ** 2 + (y - b) ** 2) / (w * w));
	h += (-42.5 - h) * (1 - ease(104, 142, r));
	const c = Math.hypot(x - CASTLE[0], y - CASTLE[1]); h += (-18 - h) * (1 - ease(38, 120, c));
	h = Math.max(h, -75);
	if (x < 90) { const d = Math.abs(y - riverY(x)), w = 20 + Math.max(-x, 0) * 0.02; h += (-88 - h) * (1 - ease(w * 0.8, w * 1.25, d)) * ease(-370, -290, x) * (1 - ease(50, 90, x)); }
	return h - 260 * ease(560, 700, r);
}
m = make('LandGround'); surface(m, (u, v) => { const x = (u - 0.5) * 1300, y = (v - 0.5) * 1300; return [x, y, land(x, y)]; }, 200, 200); m.save();
m = make('LandRiver'); surface(m, (u, v) => { const x = 60 - 400 * u, w = (v - 0.5) * (52 + Math.max(-x, 0) * 0.05); return [x, riverY(x) + w, -79.5 + 0.7 * Math.sin(x * 0.12 + w * 0.2) + 0.4 * Math.sin(w * 0.35 - x * 0.05)]; }, 260, 30); m.save();
// 강을 건너는 웨이퍼 다리. 원점이 가운데이고 y로 뻗는다.
m = make('LandBridge'); for (const [z, t] of [[0, 1.6], [6.4, 1.6]]) for (const [d, s] of [[t, 1], [-t, -1]]) surface(m, (u, v) => { const a = (v - 0.5) * 2; return [(u - 0.5) * 34, a * 50, z + d + 17 * (1 - a * a)]; }, 4, 48, [0, 0, s]); for (const x of [-17, 17]) for (const z of [0, 6.4]) surface(m, (u, v) => { const a = (v - 0.5) * 2; return [x, a * 50, z + (u - 0.5) * 3.2 + 17 * (1 - a * a)]; }, 2, 48, [Math.sign(x), 0, 0]); for (let k = -4; k <= 4; k++) for (const s of [1, -1]) m.tube(Array.from({ length: 13 }, (_, i) => { const t = i / 12 - 0.5, y = k * 11 + s * t * 22, a = y / 50; return [t * 33, y, 8.2 + 17 * (1 - a * a), 0.75]; }), 8, [0, 0, 1]); m.save();
m = make('LandBridgeCream'); surface(m, (u, v) => { const a = (v - 0.5) * 2, b = 2 * Math.PI * u; return [16.6 * Math.sign(Math.cos(b)) * Math.pow(Math.abs(Math.cos(b)), 0.3), a * 49.6, 3.2 + 2 * Math.sin(b) + 17 * (1 - a * a)]; }, 32, 48, ([x, y, z]) => [x * 0.1, 0, z - 3.2 - 17 * (1 - y * y / 2460)]); m.save();
m = make('LandStick'); m.tube([[0, 0, -6, 2.2], [0, 0, 46, 2.2]], 16); m.save();
for (const [k, n] of [[0, 'LandWhirl'], [1, 'LandWhirlWhite']]) { m = make(n); whirl(m, 23, 7, k); m.map(0, ([x, y, z]) => [z, x, y + 62]); m.save(); }
m = make('LandCane'); cane(m, 52, 4, 11); m.save();
m = make('LandCaneStripes'); wind(m, canePath(52, 11), 4.1, 9, 1.6); m.save();
m = make('LandGumdrop'); gumdrop(m, 11, 16, [0, 0, -2]); m.save();
m = make('LandCloud'); for (const [x, y, z, a, b, c] of [[0, 0, 0, 52, 30, 26], [-44, 4, -6, 34, 24, 19], [46, -4, -5, 38, 25, 20], [-20, -6, 18, 30, 24, 23], [22, 4, 21, 33, 25, 25], [74, 0, -11, 22, 17, 13], [-74, 0, -12, 20, 16, 12], [2, 8, 36, 21, 18, 16]]) blob(m, [y, x, z], [b, a, c], 36); m.save();
// 언덕 위의 케이크 성. 바닥이 원점이고 +x가 앞이다.
const towers = [[34, 38, 9, 44], [34, -38, 9, 44], [-20, 40, 9, 58], [-20, -40, 9, 58], [2, 24, 8, 84], [2, -24, 8, 84], [-6, 0, 13, 108]];
m = make('LandCastle'); m.lathe([[0, -6], [44, -6], [44, 26], [0, 26]], 96, 40); m.lathe([[33, 26], [33, 52], [0, 52]], 96, 40); m.lathe([[21, 52], [21, 78], [0, 78]], 80, 40); for (const [x, y, r, h] of towers) m.lathe([[0, -6], [r, -6], [r * 0.94, h - 5], [r * 1.16, h - 1], [r * 1.16, h + 1], [0, h + 1]], 40, 40, [x, y]); box(m, [42, 0, 14], [8, 14, 20], 2, 3); m.save();
m = make('LandCastleCream'); { const ringOf = (R, z, n) => { for (let i = 0; i < n; i++) { const [x, y] = polar(R, i * 360 / n); blob(m, [x, y, z], [3.4, 3.4, 2.8], 14); } m.lathe([[R - 6, z + 0.4], [a => R + 1.4, z + 0.8], [a => R + 1.8 , z - 2], [a => R + 1.2, z - 5 - 2.6 * Math.max(0, 1)], [R - 0.6, z - 7.5]], 96, 60); }; ringOf(44, 27, 36); ringOf(33, 53, 28); ringOf(21, 79, 18); for (const [x, y, r, h] of towers) torus(m, [x, y, h], r * 1.12, 1.7, 36, 12); } m.save();
m = make('LandCastleRoofs'); for (const [x, y, r, h] of towers) { const f = m.v.length; swirl(m, [[r * 1.3, 0], [r * 1.35, r * 0.25], [r * 0.95, r * 1.1], [r * 0.5, r * 2.1], [r * 0.16, r * 2.8], [0, r * 3.1]], { ridges: 5, depth: 0.1, twist: 0.9, nu: 60, nv: 30 }); m.map(f, ([p, q, z]) => [p + x, q + y, z + h]); } m.save();
m = make('LandCastleGlow'); for (const [R, z, n, o] of [[43.6, 12, 14, 0.5], [32.6, 39, 11, 0], [20.6, 66, 8, 0]]) for (let i = 0; i < n; i++) { const [c, s] = polar(1, (i + o) * 360 / n); put(m, m => puff(m, tile(2.8, 4.6, 3), 0.8, { flat: 0.2, nu: 24, nv: 5 }), [R * c, R * s, z], [c, s, 0]); } put(m, m => puff(m, tile(5.4, 9, 3), 0.8, { flat: 0.2, nu: 32, nv: 5 }), [50, 0, 8], [1, 0, 0]); for (const [x, y, r, h] of towers) put(m, m => puff(m, tile(1.7, 3.2, 3), 0.6, { flat: 0.2, nu: 24, nv: 5 }), [x + r * 0.95, y, h - 14], [1, 0, 0]); m.save();
m = make('LandFlag'); for (const s of [1, -1]) surface(m, (u, v) => [0.5 * Math.sin(u * 5) + s * 0.05, u * 13, 9 - 3 * u + (v - 0.5) * 7 * (1 - u)], 14, 4, [s, 0, 0]); m.tube([[0, 0, -4, 0.6], [0, 0, 13.5, 0.6]], 8); m.save();
// 자리를 C++에 옮겨 적을 때 쓴다. 가져올 때 y가 뒤집힌다: node Tools/make_house_meshes.js <폴더> "x,y x,y"
if (process.argv[3]) for (const p of process.argv[3].split(' ')) { const [x, y] = p.split(',').map(Number); console.log('land', x, y, land(x, -y).toFixed(1)); }

// 초콜릿 분수 큐브의 모델을 만든다: node Tools/make_fountain_meshes.js <출력 폴더>
const { polar, curve, blob, begin, finish, smooth, torus, foot } = require('./alien.js');
const { box, leafy, surface, put, swirl, icing, puff, tile, berry, seeds, leaves, sit, makePieces } = require('./candy.js');
const make = begin('Fountain');
let m;

// 부품. 파란 부품은 끝(+z)이 뾰족하고 노란 부품은 둥글다.
m = make('PartSkewer'); m.tube([[0, 0, -48, 4.4], [0, 0, 38, 4.4], [0, 0, 51, 0.8]], 18, [1, 0, 0], true); m.ball([0, 0, -26], 20, 48); m.ball([0, 0, 10], 20, 48); m.save();
m = make('PartMarshmallow'); smooth(m, [[0, -38], [30, -38], [38, -31], [36, -12], [36, 12], [38, 31], [30, 38], [0, 38]], 80, 8, 70); m.save();
m = make('PartBanana'); { surface(m, (u, v) => { const a = 2 * Math.PI * u, t = (Math.min(Math.max(v, 0), 1) - 0.5) * 2, b = t * 1.15, r = 15 * Math.pow(Math.max(1 - Math.pow(Math.abs(t), 5), 0), 0.5) + 2, k = 1 + 0.05 * Math.cos(5 * a), R = 34 + r * k * Math.cos(a); return [R * Math.sin(b), r * k * Math.sin(a), R * Math.cos(b) - 26]; }, 80, 60, ([x, y, z]) => { const l = Math.hypot(x, z + 26), q = l - 34; return [x / l * q, y, (z + 26) / l * q]; }); for (const s of [1, -1]) m.ball([s * 34 * Math.sin(1.17), 0, 34 * Math.cos(1.17) - 26], 4.4, 20); m.map(0, ([x, y, z]) => [x * 1.12, y * 1.12, z * 1.12]); } m.save();
m = make('PartWhisk'); m.tube([[0, 0, 4, 6], [0, 0, 20, 7], [0, 0, 40, 6], [0, 0, 50, 1.5]], 24, [1, 0, 0], true); torus(m, [0, 0, 6], 7, 2.4, 40); for (let k = 0; k < 6; k++) { const [c, s] = polar(1, k * 30); m.tube(curve([[5 * c, 5 * s, 6], [22 * c, 22 * s, -12], [27 * c, 27 * s, -30], [14 * c, 14 * s, -45], [0, 0, -48], [-14 * c, -14 * s, -45], [-27 * c, -27 * s, -30], [-22 * c, -22 * s, -12], [-5 * c, -5 * s, 6]], 6).map(p => [...p, 2]), 10, [s, -c, 0.01], true); } m.save();
m = make('PartDrop'); smooth(m, [[0, -40], [18, -37], [32, -22], [31, -4], [20, 14], [9, 30], [3, 42], [0, 50]], 80, 8, 80); m.save();
m = make('PartPearl'); foot(m, 30); m.ball([0, 0, 0], 39, 80); m.save();

makePieces(make, ['Collar', 'Bead', 'Kiss', 'Drop', 'Pillow', 'Slice', 'Stick']);

// 큐브의 몸통. 한 변이 100인 칸이고, 층은 재질이 칠한다. 브라우니는 위의 캐러멜이 흘러내린 모양이다.
m = make('Core'); box(m, [0, 0, 0], [50, 50, 50], 8, 5); m.save();
m = make('Block'); box(m, [0, 0, 0], [49, 49, 49], 12, 6); m.save();
// 귀퉁이 칸의 산딸기 한 알과 박하 잎. 산딸기는 작은 알갱이를 둥글게 쌓는다.
m = make('Berries'); for (const [n, R, h, r] of [[9, 2.5, 0.35, 0.95], [8, 2.05, 1.15, 0.9], [5, 1.15, 1.75, 0.85], [1, 0, 1.95, 0.85]]) for (let i = 0; i < n; i++) { const [x, y] = polar(R, (i + (n === 8 ? 0.5 : 0)) * 360 / n); blob(m, [4 + x, 4 + y, h], [r, r, r * 0.9], 18); } finish(m);
m = make('BerryLeaves'); for (const [x, y, t] of [[-0.6, 6.4, 125], [6.4, -0.6, -35]]) { const f = m.v.length, [c, d] = polar(1, t); puff(m, leafy(2.9, 1.5), 1); m.map(f, ([p, q, z]) => [x + p * c - q * d, y + p * d + q * c, z + 0.25]); } finish(m);
// 위아래 모서리를 두르는 조가비 모양의 생크림
const rim = (z, up) => { for (let k = 0; k < 4; k++) for (let i = 0; i < 11; i++) { const f = m.v.length; blob(m, [0, 0, 0], [2.3, 2.9, 2.1], 28); for (const s of [-1, 0, 1]) m.tube([[-1.7, s * 1.3, 1.1, 0.5], [0.4, s * 1.6, 1.85, 0.62], [2.1, s * 1.2, 0.7, 0.5]], 10, [0, 1, 0], true); const [c, s] = polar(1, k * 90); m.map(f, ([x, y, h]) => { const X = 29.3 + x, Y = -29.5 + i * 5.9 + y; return [X * c - Y * s, X * s + Y * c, z + up * h]; }); } };
m = make('Border'); rim(30, 1); finish(m);
m = make('Skirt'); rim(-29.6, 1); finish(m);
m = make('Slices'); sit(m, () => m.lathe([[3.3, 0], [3.45, 0.6], [3.2, 1.2], [0, 1.3]], 48, 50), [0, 180], 26); finish(m);
m = make('SliceSeeds'); sit(m, () => { for (let i = 0; i < 6; i++) { const [x, y] = polar(1.1, i * 60); blob(m, [x, y, 1.25], [0.42, 0.24, 0.16], 10); } }, [0, 180], 26); finish(m);
m = make('Rosettes'); sit(m, () => swirl(m, [[0, 0], [3.1, 0.1], [3.2, 0.8], [2.2, 1.4], [1.1, 1.8], [0, 2]], { ridges: 7, depth: 0.13, twist: 0.5, nu: 90, nv: 24 }), [90, 270], 26); finish(m);
m = make('Flow'); icing(m, [[[-24, 8, 3], [-13, 21, 2.8], [-3, 7, 3], [8, 13, 3], [19, 25, 2.8]], [[-22, 24, 2.8], [-10, 9, 3], [2, 17, 2.8], [13, 7, 3], [23, 20, 2.8]]], { thick: 1.35, base: 3.6 }); finish(m);
m = make('Pearls'); for (const [x, y, r] of [[-3.6, -3.6, 1.7], [-5.8, 1.4, 1.1], [1.4, -5.8, 1.1]]) blob(m, [x, y, 0.6], [r, r, r * 0.8], 28); finish(m);

// 외장. 큐브의 가운데가 원점이고 +z가 위, +x가 앞이다. 초콜릿이 고인 높이는 -31이고 탁자는 -92이다.
const POOL = -31;
m = make('CaseBowl'); smooth(m, [[0, -62], [18, -62], [30, -60], [56, -50], [76, -36], [84, -24], [86.5, -21.5], [86, -19], [83, -19.4], [79, -26], [74, -34], [0, -36]], 144, 6, 60); finish(m);
m = make('CaseStand'); { const w = (r, d) => a => r + d * Math.pow(Math.abs(Math.cos(a * 8)), 0.7); m.lathe([[0, -92], [w(47, 4), -92], [w(48, 4), -88], [w(44, 4), -84], [w(33, 2.4), -78], [w(23, 1), -71], [w(19, 0.6), -66], [w(22, 0.6), -61.5], [0, -61]], 256, 50); } finish(m);
m = make('CasePool'); surface(m, (u, v) => { const a = 2 * Math.PI * u, r = 78.5 * v; return [r * Math.cos(a), r * Math.sin(a), POOL + 0.7 * Math.sin(r * 0.33 + 2 * a) * Math.sin(Math.min(r / 20, 1) * 1.5)]; }, 144, 60); finish(m);
m = make('CaseTower'); smooth(m, [[0, 30.2], [15, 30.4], [12, 34], [8.5, 42], [9.5, 50], [18, 56], [36, 60], [46, 64], [48.4, 67], [46, 69.4], [40, 69], [16, 68.4], [10, 70], [7.4, 78], [8.6, 85], [16, 89.4], [24, 93], [26, 96], [24, 98], [19, 97.4], [0, 97.2]], 144, 6, 60); finish(m);
// 쏟아지는 초콜릿 줄기. 단의 가운데에서 +x로 나와 아래로 떨어진다. CupcakeCase와 달리 물방울이 이 길을 따라 내려간다.
const stream = (m, P, wide) => { const L = curve(P, 10), at = v => { const k = Math.min(Math.max(v, 0), 1) * (L.length - 1), n = Math.min(Math.floor(k), L.length - 2), t = k - n; return L[n].map((x, j) => x + (L[n + 1][j] - x) * t); }; return surface(m, (u, v) => { const a = 2 * Math.PI * u, [r, z, w] = at(v), [r2, z2] = at(Math.min(v + 0.01, 1)), [r1, z1] = at(Math.max(v - 0.01, 0)), l = Math.hypot(r2 - r1, z2 - z1) || 1, n = [-(z2 - z1) / l, (r2 - r1) / l], q = wide * w * (1 + 0.07 * Math.sin(v * 19)); return [r + n[0] * q * 0.42 * Math.cos(a), q * Math.sin(a), z + n[1] * q * 0.42 * Math.cos(a)]; }, 40, 72, ([x, y, z]) => [x > 45 ? 1 : 0, 0, x > 45 ? 0 : 1]); };
m = make('CaseFall'); stream(m, [[38, 68.2, 0.7], [46, 69.8, 1.05], [51.5, 65, 1.05], [53.4, 52, 0.95], [54, 30, 0.85], [54, 0, 0.85], [54.4, -22, 0.95], [55, -32, 1.5]], 6.6); torus(m, [55, 0, POOL + 0.2], 10.5, 0.9, 48, 12); torus(m, [55, 0, POOL], 15, 0.6, 48, 12); finish(m);
m = make('CaseTrickle'); stream(m, [[18, 96.6, 0.7], [24, 98.4, 1], [28.4, 94, 1], [29.4, 84, 0.9], [29.8, 74, 0.95], [30, 68, 1.5]], 5); finish(m);
m = make('CaseDrip'); blob(m, [0, 0, 0], [2.7, 4.6, 6.4], 32); finish(m);
// 초콜릿에 떠 있는 것. 가운데가 원점이다.
m = make('CaseBerry'); berry(m, 11, 13); finish(m);
m = make('CaseSeeds'); seeds(m, 11, 13, 0.7); finish(m);
m = make('CaseLeaves'); leaves(m, 10.5, 11, 7); finish(m);
m = make('CaseMarshmallow'); smooth(m, [[0, -7.5], [6.6, -7.5], [8.6, -5.6], [8.2, 0], [8.6, 5.6], [6.6, 7.5], [0, 7.5]], 56, 6, 70); finish(m);
m = make('CaseSlice'); m.lathe([[0, -2.2], [9.4, -2.2], [10, -1], [10, 1], [9.4, 2.2], [0, 2.4]], 64, 40); finish(m);
m = make('CaseSliceSeeds'); for (let i = 0; i < 6; i++) { const [x, y] = polar(3, i * 60), f = m.v.length; blob(m, [0, 0, 0], [1.2, 0.6, 0.35], 12); const [c, s] = polar(1, i * 60); m.map(f, ([p, q, z]) => [x + p * c - q * s, y + p * s + q * c, z + 2.3]); } finish(m);
m = make('CaseSkewers'); for (const [a, l] of [[-9, 0], [1, 1], [11, 2]]) { const [c, s] = polar(1, 52 + a), r = 70; m.tube([[r * c, r * s, POOL - 3, 1.5], [(r + 20) * c, (r + 20) * s, 22 + l * 7, 1.5]], 14, [0.3, -0.6, 0]); } finish(m);

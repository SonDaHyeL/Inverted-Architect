// 컵케이크 큐브의 모델을 만든다: node Tools/make_cupcake_meshes.js <출력 폴더>
const { polar, unit, curve, blob, begin, finish, smooth, torus, tilt, foot } = require('./alien.js');
const { box, surface, petals, swirl, icing, cup, berry, seeds, leaves, flame } = require('./candy.js');
const make = begin('Cupcake');
let m;

// 부품. 파란 부품은 끝(+z)이 뾰족하고 노란 부품은 둥글다.
m = make('PartFlower'); foot(m, 34); petals(m, 25, [18, 15, 13], { z: -14 }); blob(m, [0, 0, -8], [15, 15, 17], 40); m.save();
m = make('PartNozzle'); foot(m, 35); smooth(m, [[31, -36], [30, -20], [22, 6], [15, 22]], 72, 8, 60); torus(m, [0, 0, -26], 31, 3.6, 72); for (let i = 0; i < 8; i++) { const f = m.v.length; m.tube([[14.4, 0, 14, 5], [9, 0, 36, 3.4], [3, 0, 49, 1]], 14, [0, 1, 0], true); const [c, s] = polar(1, i * 45); m.map(f, ([x, y, z]) => [x * c - y * s, x * s + y * c, z]); } m.save();
m = make('PartSprinkle'); foot(m, 32); m.ball([0, 0, 2], 39, 72); for (const d of [0, 60, 120]) { const f = m.v.length; torus(m, [0, 0, 0], 38.6, 2.4, 96, 12); const [c, s] = polar(1, d); m.map(f, ([x, y, z]) => [x * c - z * s * 0 - y * s, x * s + y * c, z]).map(f, ([x, y, z]) => { const a = 0.6 + d * Math.PI / 180; return [x, y * Math.cos(a) - z * Math.sin(a), 2 + y * Math.sin(a) + z * Math.cos(a)]; }); } m.save();
m = make('PartStrawberry'); { const f = m.v.length; berry(m, 37, 42); seeds(m, 37, 42, 3); leaves(m, 30, 36); m.map(f, ([x, y, z]) => [x, -y, -z + 6]); } m.save();
m = make('PartCherry'); foot(m, 28); smooth(m, [[0, -40], [22, -35], [37, -14], [36, 6], [22, 19], [8, 18], [0, 12]], 80, 8, 80); m.tube(curve([[0, 0, 10, 3], [3, 0, 30, 2.6], [12, 0, 46, 3.4]], 8), 16, [0, 1, 0], true); m.save();
m = make('PartCandle'); foot(m, 34); m.lathe([[17, -36], [17, 14], [15, 17], [0, 17]], 56, 40); for (let k = 0; k < 2; k++) m.tube(Array.from({ length: 61 }, (_, i) => { const t = i / 60, a = t * Math.PI * 3.4 + k * Math.PI; return [17 * Math.cos(a), 17 * Math.sin(a), -33 + 46 * t, 3.2]; }), 12, [0, 0, 1], true); { const f = m.v.length; flame(m, 11, 32); m.map(f, ([x, y, z]) => [x, y, z + 18]); } m.save();

// 구멍을 두르는 장식. cm 단위이고 부품이 지나가도록 2보다 낮다. 뿌리가 원점이고 +x로 자란다.
m = make('Collar'); { const wavy = d => a => d + 0.45 * Math.abs(Math.sin(a * 12)); m.lathe([[wavy(16), 0], [wavy(15.9), 0.7], [15, 1.35], [12.8, 1.35], [11.8, 0.8], [11.6, 0]], 192, 50); } m.save();
m = make('Daisy'); petals(m, 1.45, [1.25, 1.0, 0.6], { z: 0.75 }); m.save();
m = make('DaisyEye'); blob(m, [0, 0, 1.05], [0.9, 0.9, 0.6], 24); m.save();
m = make('Kiss'); swirl(m, [[2, 0], [2.1, 0.5], [1.5, 1.2], [0.7, 1.7], [0, 2.1]], { ridges: 6, depth: 0.12, twist: 0.35, nu: 72, nv: 20 }); m.save();
m = make('Bead'); blob(m, [0, 0, 0.9], [1.35, 1.35, 1.05], 32); m.save();
const lie = (m, f, k = 0.5) => m.map(f, ([x, y, z]) => [-z, y, 0.9 + x * k]);
m = make('Berry'); berry(m, 1.9, 2.4); lie(m, 0); m.map(0, ([x, y, z]) => [x + 2.4, y, z]); m.save();
m = make('BerryLeaf'); leaves(m, 1.7, 2.1, 5); lie(m, 0); m.map(0, ([x, y, z]) => [x + 2.4, y, z]); m.save();
m = make('Stick'); m.tube([[0.4, 0, 0.9, 0.8], [4.4, 0, 0.9, 0.8]], 18); for (let i = 0; i < 4; i++) { const f = m.v.length; torus(m, [0, 0, 0], 0.8, 0.17, 24, 8); m.map(f, ([x, y, z]) => [0.9 + i * 0.95 + z + y * 0.35, y, 0.9 + x]); } m.save();
m = make('Flame'); flame(m, 0.85, 2.3); m.map(0, ([x, y, z]) => [z - 0.4, y, 0.95 + x * 0.8]); m.save();

// 큐브의 몸통. Core와 Block은 한 변이 100인 칸이다.
m = make('Core'); box(m, [0, 0, 0], [50, 50, 50], 9, 5); m.save();
m = make('Block'); box(m, [0, 0, 0], [49, 49, 49], 19, 7); m.save();
// 귀퉁이 칸마다 놓는 것. (1, 1) 쪽이 큐브의 귀퉁이이고, 반대쪽은 구멍의 장식이 쓴다.
m = make('Petals'); petals(m, 3.1, [2.5, 2.05, 1.05], { z: 0.55, spin: 45 }); m.map(0, ([x, y, z]) => [x + 0.7, y + 0.7, z]); finish(m);
m = make('Pollen'); blob(m, [0.7, 0.7, 1.1], [1.75, 1.75, 0.95], 32); finish(m);
m = make('Pearl'); for (const [x, y, r] of [[7.6, -3.6, 1.25], [-3.6, 7.6, 1.25], [7.3, 7.3, 1.45]]) blob(m, [x, y, 0.5], [r, r, r], 28); finish(m);
m = make('Lights'); for (const [x, y] of [[7.4, 2.2], [2.2, 7.4], [-6.8, 5], [5, -6.8]]) blob(m, [x, y, 0.5], [0.8, 0.8, 0.9], 20); finish(m);
// 면의 양옆에 놓이는 작은 딸기와 그 밑의 크림. 잼처럼 칸 사이로 배어 나오는 붉은 것은 무서워 보여서 쓰지 않는다.
const sit = (name, draw) => { m = make(name); for (const s of [1, -1]) { const f = m.v.length; draw(); m.map(f, ([x, y, z]) => [s * (x + 25.8), s * y, z]); } finish(m); };
sit('Puff', () => petals(m, 2.2, [1.7, 1.6, 0.75], { count: 6, z: 0.1 }));
const flat = draw => () => { const f = m.v.length; draw(); m.map(f, ([x, y, z]) => [-z * 0.94, y, 0.95 + x * 0.62]); };
sit('Berries', flat(() => berry(m, 1.9, 2.4)));
sit('Tops', flat(() => leaves(m, 1.8, 2.05, 5)));
m = make('Icing'); icing(m, [[[-24, 9.5, 3], [-14.5, 11.5, 2.8], [-5, 5.4, 3], [6, 7.6, 3], [15.5, 10, 2.8], [24.5, 7, 2.6]], [[-24.5, 7, 2.6], [-15, 9.5, 3], [-4, 7.4, 3], [5.5, 5, 2.8], [14.5, 11.8, 3], [24, 9, 2.8]], [[-23.5, 8.6, 3], [-14, 10.6, 2.6], [-5.5, 7.6, 2.8], [4.5, 5, 3], [14.5, 9.4, 3], [24, 11, 2.8]]]); finish(m);
// 아래 모서리를 두르는 생크림 방울
m = make('Piping'); for (let k = 0; k < 4; k++) for (let i = 0; i < 10; i++) { const f = m.v.length; swirl(m, [[0, -1.2], [2.6, -0.6], [2.9, 0.6], [2.1, 2], [0.9, 3], [0, 3.7]], { ridges: 6, depth: 0.1, twist: 0.3, nu: 60, nv: 20 }); const [c, s] = polar(1, k * 90); m.map(f, ([x, y, z]) => { const X = 29.6 + x * 0.75, Y = -29.6 + i * 5.92 + y; return [X * c - Y * s, X * s + Y * c, -29.5 + z]; }); } finish(m);

// 외장. 큐브의 가운데가 원점이고 +z가 위이다. 접시의 윗면은 -33이다.
const FLOOR = -33;
m = make('CasePlate'); smooth(m, [[0, -38.4], [40, -38.4], [44, -37.4], [66, -35], [79, -31.6], [80.4, -30.4], [79.4, -29.8], [68, -32.2], [60, FLOOR], [0, FLOOR]], 128, 5, 60); finish(m);
// 딸기와 냅킨은 종이컵과 접시의 테 사이(반지름 50에서 78)에 놓는다. 냅킨은 접시의 겉을 따라 휜다.
const plateAt = r => FLOOR + (r < 60 ? 0 : r < 68 ? (r - 60) * 0.1 : 0.8 + (r - 68) * 0.215);
const SIDE = 37 * Math.PI / 180, aside = (r, t) => [r * Math.cos(SIDE) - t * Math.sin(SIDE), r * Math.sin(SIDE) + t * Math.cos(SIDE)];
m = make('CaseNapkin'); for (const [lift, up] of [[0.75, 1], [0.45, -1]]) surface(m, (u, v) => { const [x, y] = aside(53 + 21 * u, (v - 0.5) * 42); return [x, y, plateAt(Math.hypot(x, y)) + lift + 0.12 * Math.sin(v * 25)]; }, 24, 40, [0, 0, up]); finish(m);
const dip = a => { const d = Math.abs(Math.atan2(Math.sin(a), Math.cos(a))); return 0.5 + 0.5 * Math.cos(Math.min(d / 1.35, 1) * Math.PI); };
m = make('CaseCup'); cup(m, { low: FLOOR + 0.3, r0: 44.2, slope: 0.2, top: a => 4 - 25 * Math.pow(dip(a), 0.8) }); m.lathe([[44, FLOOR + 0.8], [0, FLOOR + 0.8]], 64); finish(m);
// 큐브의 윗면이 원점인 크림
m = make('CaseCream'); swirl(m, [[24, -1], [29.5, 0.8], [30, 6], [27.5, 10.5], [25, 12.5], [25.5, 17], [22.5, 22], [18.5, 24.5], [18.5, 28.5], [14, 34], [8.5, 38], [3.5, 43], [0, 46]], { ridges: 7, depth: 0.1, twist: 0.85, nu: 280, nv: 120 }); finish(m);
m = make('CaseCherry'); smooth(m, [[0, -11], [6, -10], [11.4, -3.5], [11.6, 3], [8, 8.4], [3, 8.4], [0, 6.2]], 80, 8, 80); finish(m);
m = make('CaseStem'); m.tube(curve([[0, 0, 5, 0.8], [-1.5, 0, 14, 0.65], [-7, 0, 23, 0.7], [-10, 0, 26, 1.3]], 10), 16, [0, 1, 0], true); finish(m);
const berries = draw => { for (const [t, a, b] of [[-10.6, 1.75, SIDE + 0.25], [10.2, 1.45, SIDE - 0.9]]) { const f = m.v.length, [x, y] = aside(62.5, t); draw(8.6, 9.6); m.map(f, ([p, q, r]) => { const X = p * Math.cos(a) + r * Math.sin(a), Z = -p * Math.sin(a) + r * Math.cos(a); return [x + X * Math.cos(b) - q * Math.sin(b), y + X * Math.sin(b) + q * Math.cos(b), FLOOR + 9.6 + Z]; }); } finish(m); };
m = make('CaseBerries'); berries((r, h) => berry(m, r, h));
m = make('CaseSeeds'); berries((r, h) => seeds(m, r, h, 0.6));
m = make('CaseLeaves'); berries((r, h) => leaves(m, r, h * 0.84, 7));
// 초는 크림에 비스듬히 꽂는다. 불꽃은 심지 끝이 원점이다.
const A = [-9, -15, 36], B = [-15, -21, 93], D = unit(B.map((x, k) => x - A[k]));
m = make('CaseCandle'); m.tube([[...A, 4], [...B, 4]], 32); m.tube([[...B, 0.6], [B[0] - 0.2, B[1] - 0.2, 98.6, 0.6]], 12); finish(m);
m = make('CaseStripe'); { const X = unit([D[2], 0, -D[0]]), Y = [D[1] * X[2] - D[2] * X[1], D[2] * X[0] - D[0] * X[2], D[0] * X[1] - D[1] * X[0]]; const L = Math.hypot(...B.map((x, k) => x - A[k])); for (let k = 0; k < 2; k++) m.tube(Array.from({ length: 141 }, (_, i) => { const t = i / 140, a = t * Math.PI * 7 + k * Math.PI; return [...A.map((x, j) => x + D[j] * L * t + 3.5 * (X[j] * Math.cos(a) + Y[j] * Math.sin(a))), 1.15]; }), 12, [0, 0, 1], true); } finish(m);
m = make('CaseFlame'); flame(m, 3.6, 13.5); finish(m);
m = make('CaseGumball'); m.ball([0, 0, 6.2], 6.2, 56); finish(m);
m = make('CaseDrop'); blob(m, [0, 0, 2.6], [6, 6, 2.8], 48); finish(m);

// 로봇 큐브의 모델을 만든다: node Tools/make_robot_meshes.js <출력 폴더>
const { polar, unit, curve, blob, begin, finish, smooth, torus, pillow, frame, tilt, gem, collar, lamp, foot } = require('./alien.js');
const { surface, loop, place, box } = require('./sea.js');
const make = begin('Robot');
let m;
// 도톰한 하트. xy 평면에 눕고 +y가 위이다.
const heart = (m, k, depth) => surface(m, (u, v) => { const t = 2 * Math.PI * u, a = Math.PI * v, s = Math.pow(Math.sin(a), 0.8); const x = 16 * Math.pow(Math.sin(t), 3), y = 13 * Math.cos(t) - 5 * Math.cos(2 * t) - 2 * Math.cos(3 * t) - Math.cos(4 * t); return [x * k * s, (y + 2.5) * k * s - 2.5 * k * 0, depth * Math.cos(a)]; }, 72, 28, p => p);

// 부품. 파란 부품은 끝(+z)이 뾰족하고 노란 부품은 둥글다.
m = make('PartAntenna'); foot(m, 36); smooth(m, [[26, -35], [22, -27], [12, -22], [0, -21]], 56); m.tube(curve([[0, 0, -26, 7], [2, 0, -8, 6.4], [12, 0, 4, 6], [12, 0, 14, 6]], 8), 24, [0, 1, 0], true); smooth(m, [[0, 8], [10, 11], [14, 20], [9, 34], [3, 45], [0, 50]], 48, 8, 60, [12, 0]); m.save();
m = make('PartKey'); m.lathe([[0, -47], [15, -47], [17, -45], [17, -36], [15, -34], [9, -34]], 48, 40); m.tube([[0, 0, -36, 8], [0, 0, 14, 8]], 32); { const f = m.v.length; for (const x of [-22, 22]) torus(m, [x, 0, 0], 15, 7, 56, 16); m.map(f, ([x, y, z]) => [x, z, y + 6]); } smooth(m, [[0, 4], [11, 8], [13, 20], [7, 36], [0, 50]], 48); m.save();
m = make('PartWrench'); { const f = m.v.length; torus(m, [0, 0, 0], 15, 8, 56, 16); m.map(f, ([x, y, z]) => [x, z, y - 24]); } pillow(m, [0, 0, 1], [8.5, 7, 18], 5, 14); surface(m, (u, v) => { const a = -0.35 + (Math.PI + 0.7) * u, b = 2 * Math.PI * v, end = Math.pow(Math.max(Math.sin(Math.PI * u), 0), 0.35); return [Math.cos(a) * -(22 + 9 * end * Math.cos(b)) * 1, 8.5 * end * Math.sin(b), 30 - Math.sin(a) * (15 + 9 * end * Math.cos(b))]; }, 56, 24, ([x, y, z]) => { const l = Math.hypot(x / 22, (z - 30) / 15) || 1; return [x / 22 * (l - 1), y / 8, (z - 30) / 15 * (l - 1)]; }); for (const s of [1, -1]) m.lathe([[0, 22], [7.5, 24], [8.5, 30], [0, 50]], 32, 50, [s * 22, 0]); m.save();
m = make('PartHeart'); heart(m, 2.55, 34); m.map(0, ([x, y, z]) => [y, -x, z]); m.save();
m = make('PartEye'); m.lathe([[0, -44], [30, -44], [36, -40], [38, -32], [38, 4], [34, 9], [30, 9]], 80, 45); m.map(0, ([x, y, z]) => [x * 0.86, y * 1.14, z]); { const f = m.v.length; m.lathe(Array.from({ length: 21 }, (_, i) => { const a = i / 20 * Math.PI / 2; return [31 * Math.cos(a), 6 + 28 * Math.sin(a)]; }), 72, 60); m.map(f, ([x, y, z]) => [x * 0.84, y * 1.14, z]); } m.save();
m = make('PartHand'); blob(m, [0, -9, 0], [27, 25, 19], 48); m.lathe([[0, -44], [22, -44], [25, -41], [25, -32], [22, -29], [16, -26], [16, -8]], 56, 45, [0, -9]); for (const [x, y, X, Y] of [[-17, 8, -24, 30], [0, 12, 0, 38], [17, 8, 24, 30]]) m.tube(curve([[x, y, 2, 9], [(x + X) / 2, (y + Y) / 2, 6, 9], [X, Y, 10, 8.6]], 6), 28, [0, 0, 1], true); m.tube(curve([[20, -14, 2, 9], [33, -12, 8, 8.6], [38, -4, 13, 8]], 6), 28, [0, 0, 1], true); m.save();
m = collar(make('Collar')); m.save();
m = lamp(make('Lamp')); m.save();

// 외장. +x가 앞이고 큐브의 가운데가 원점이다. 큐브가 몸통이다.
// 머리는 목이 원점이고, 목은 큐브의 윗면(z = 30)에서 5 위이다.
const HC = [2, 0, 30], HH = [31, 40, 27], HP = 2.7;
const face = (y, z) => HC[0] + HH[0] * Math.pow(Math.max(1 - Math.pow(Math.abs(y) / HH[1], HP) - Math.pow(Math.abs(z - HC[2]) / HH[2], HP), 0), 1 / HP);
m = make('CaseHead'); pillow(m, HC, HH, HP, 44); m.tube(curve([[0, 0, 57, 2.6], [0, 0, 64, 2.4], [0, 5, 71, 2.2], [0, 9, 74, 2.2]], 7), 24, [1, 0, 0], true); m.ball([0, 11, 76], 6, 44); finish(m);
m = make('CaseFace'); surface(m, (u, v) => { const [y, z] = frame(2 * Math.PI * (u + 0.003), 30 * v, 17.5 * v, 3.4); return [face(y, z + HC[2] - 1) + 0.35, y, z + HC[2] - 1]; }, 96, 14, [1, 0, 0]); finish(m);
m = make('CaseTrim'); loop(m, t => { const [y, z] = frame(2 * Math.PI * t, 30, 17.5, 3.4); return [face(y, z + HC[2] - 1), y, z + HC[2] - 1]; }, 1.5, 160, [1, 0, 0], 14); for (const s of [1, -1]) { const f = m.v.length; m.lathe([[0, 0], [9, 0], [12, 1], [13, 4], [12, 6.4], [8, 7]], 64, 45); torus(m, [0, 0, 6.6], 8.4, 1.8, 56, 14); m.map(f, ([a, b, c]) => [a + 1, s * (c + 36.5), b + HC[2]]); } m.lathe([[12, 54], [12, 56], [9, 59], [5, 60], [0, 60]], 56, 45); finish(m);
// 눈은 저마다 가운데가 원점이라 깜빡일 수 있다. 앞을 본다.
m = make('CaseEye'); { const f = m.v.length; blob(m, [0, 0, 0], [5.6, 8.2, 1.7], 44); m.map(f, ([a, b, c]) => [c, a, b]); } finish(m);
m = make('CaseSmile'); m.tube(curve([-6, -3, 0, 3, 6].map(y => [face(y, 21 - Math.abs(y) * -0.0) + 0.6, y, 19.6 + y * y * 0.075, 0.9]), 6), 14, [1, 0, 0], true); for (const s of [1, -1]) { const f = m.v.length; blob(m, [0, 0, 0], [3.6, 2.2, 0.8], 24); m.map(f, ([a, b, c]) => [face(s * 22, 21) + c * 1, s * 22 + a, 21 + b]); } finish(m);
m = make('CaseCoral'); torus(m, [0, 0, 31.6], 15, 3, 88, 18); m.lathe([[14, 31], [14, 38]], 64, 30); for (const s of [1, -1]) m.ball([-8, s * 36, 21], 7.6, 40); finish(m);
// 팔. 흔드는 팔(+y)은 어깨가 원점이다.
const hand = (m, at, out, up, s) => { const f = m.v.length; blob(m, [0, 0, 0], [6.6, 6.4, 4.6], 32); for (const [x, y] of [[-5.4, 8.6], [-0.4, 10.4], [4.6, 9]]) { m.tube(curve([[x * 0.8, 3, 0.4, 2.3], [x, y * 0.75, 1, 2.3], [x * 1.1, y, 2, 2.1]], 4), 16, [0, 0, 1], true); } m.tube(curve([[s * 5, -2, 0.6, 2.4], [s * 8.6, 0, 2.4, 2.3], [s * 9.4, 3.4, 3.4, 2.1]], 4), 16, [0, 0, 1], true); return place(m, f, at, out, up); };
m = make('CaseArmUp'); m.tube(curve([[0, 3, -2, 5.4], [1, 12, -8, 6], [2, 19, -9, 6]], 7), 28, [1, 0, 0], true); m.tube(curve([[3, 21, -6, 6.4], [4, 25, 4, 8], [5, 28, 12, 7.2], [5, 29, 16, 5]], 7), 32, [1, 0, 0], true); hand(m, [6, 30.5, 24], [1, 0, 0.1], [0, 0.12, 1], -1); finish(m);
m = make('CaseArmDown'); m.tube(curve([[-7, -40, 19, 6], [-2, -47, 9, 6.6], [2, -49, 3, 6]], 7), 28, [1, 0, 0], true); m.tube(curve([[6, -50, -1, 6.4], [17, -51, -6, 7.8], [29, -48, -8, 7], [33, -46, -8, 5]], 7), 32, [0, 0, 1], true); hand(m, [39, -44, -8], [0, 0.9, 0.35], [0.9, 0.3, -0.1], 1);
for (const s of [1, -1]) { m.tube(curve([[24, s * 19, -29, 7], [38, s * 22, -29, 8], [50, s * 25, -28.6, 7.4]], 7), 32, [0, 0, 1], true); const f = m.v.length; pillow(m, [57, s * 27, -23], [6.6, 10.5, 14], 3.2, 22); tilt(m, f, [57, s * 27, -28], [0, 1], s * 14); } finish(m);
m = make('CaseJoints'); for (const s of [1, -1]) { m.ball([23, s * 19, -28], 7.6, 36); } m.ball([3, -50, 0.6], 6.6, 36); finish(m);
m = make('CaseElbow'); m.ball([2, 20.5, -8], 6.6, 36); finish(m);
m = make('CaseLamps'); for (const s of [1, -1]) { blob(m, [27, s * 24.6, -23.6], [2.8, 2.8, 2.8], 24); } blob(m, [6, -54.6, 2.6], [3, 2.8, 3], 24); blob(m, [-3.4, 41.4, 24], [3, 3, 3], 24); blob(m, [-3.4, -41.4, 24], [3, 3, 3], 24); finish(m);
// 화분과 새싹. 새싹은 뿌리가 원점이다.
m = make('CasePot'); smooth(m, [[0, -20], [7, -20], [8.6, -14], [10, -6]], 56, 6); m.lathe([[10, -7], [11.8, -7], [12.2, -6], [12.2, -2.4], [11.4, -1.6], [10.4, -1.8], [10, -3.4]], 64, 45); m.map(0, ([x, y, z]) => [x + 45, y - 35, z + 4]); finish(m);
m = make('CaseSoil').lathe([[10.4, 0.2], [6, 1.2], [0, 1.6]], 48, 60, [45, -35]); finish(m);
m = make('CaseSprout'); m.tube(curve([[0, 0, -1, 1.3], [0.4, 0.4, 5, 1.2], [0, 0, 9, 1]], 6), 16, [1, 0, 0], true); for (const s of [1, -1]) { const f = m.v.length; blob(m, [7, 0, 0], [7.4, 4.4, 1.2], 28); m.map(f, ([x, y, z]) => [y, s * x, 8.6 + z + 0.045 * x * x]); } finish(m);
// 등의 태엽. 축은 x이고 원점은 등의 가운데이다.
m = make('CaseKey'); { const f = m.v.length; m.lathe([[0, -3], [8, -3], [9, -1.6], [9, 2.4], [7.6, 4], [4, 4.4], [3.6, 6], [3.6, 16]], 48, 45); m.map(f, ([x, y, z]) => [-z, y, x]); } for (const s of [1, -1]) torus(m, [-24, s * 9.6, 0], 8, 3.6, 56, 16); blob(m, [-20, 0, 0], [6, 7, 3.4], 32); finish(m);
m = make('CaseBase').lathe([[0, -52], [79, -52], [82, -49], [82, -42], [80, -38.4], [76, -37], [0, -37]], 160, 40); finish(m);
const cushion = (m, at, deg, k = 1) => { const f = m.v.length; surface(m, (u, v) => { const x = 2 * u - 1, y = 2 * v - 1, e = Math.pow((1 - x * x) * (1 - y * y), 0.42), pinch = 1 - 0.1 * (1 - x * x) * Math.abs(y) - 0; return [21 * k * x * (1 - 0.1 * (1 - y * y)), 19 * k * y * (1 - 0.1 * (1 - x * x)), 7.4 * k * e]; }, 36, 36, [0, 0, 1]); surface(m, (u, v) => { const x = 2 * u - 1, y = 2 * v - 1, e = Math.pow((1 - x * x) * (1 - y * y), 0.42); return [21 * k * x * (1 - 0.1 * (1 - y * y)), 19 * k * y * (1 - 0.1 * (1 - x * x)), -5 * k * e]; }, 36, 36, [0, 0, -1]); const [c, s] = polar(1, deg); return m.map(f, ([x, y, z]) => [at[0] + x * c - y * s, at[1] + x * s + y * c, at[2] + z]); };
m = make('CaseCushion'); cushion(m, [4, 58, -31.6], 24); finish(m);
m = make('CaseCushion2'); cushion(m, [-16, -56, -31.6], -18, 1.02); finish(m);

// 큐브의 몸통
require('./alien_body.js').Robot(make);

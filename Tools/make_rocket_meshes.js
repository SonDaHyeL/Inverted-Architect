// 로켓 큐브의 모델을 만든다: node Tools/make_rocket_meshes.js <출력 폴더>
// 단위와 방향은 make_reef_meshes.js와 같다. 외장(Case*)은 실제의 다섯 배로 저장한다.
const { Mesh, polar, unit } = require('./mesh.js');
Mesh.out = process.argv[2];
require('fs').mkdirSync(Mesh.out, { recursive: true });
const { curve, blob } = require('./nature.js');
const { surface, box, rod } = require('./sea.js');
const make = name => new Mesh('SM_Rocket_' + name);
const S = 5;
let m;
// 단면을 매끄럽게 이어 돌린다.
const smooth = (m, points, sides = 64, steps = 8, crease = 50, center) => m.lathe(curve(points, steps).map(([r, z]) => [Math.max(r, 0), z]), sides, crease, center);
// 도톰한 날개. path(t)는 뿌리에서 끝까지의 [거리, 높이, 앞뒤 절반 길이, 두께]이고 deg 쪽으로 뻗는다.
const fin = (m, deg, path) => {
	const [c, s] = polar(1, deg), from = m.v.length;
	const f = (u, v) => { const [x, z, h, t] = path(v), end = Math.sqrt(Math.max(1 - Math.pow(Math.max(v - 0.82, 0) / 0.18, 2), 0)), half = h * (0.25 + 0.75 * end) * (v === 1 ? 0 : 1), thick = t * end, a = 2 * Math.PI * u, p = (w, k) => Math.sign(w) * Math.pow(Math.abs(w), k); return [x, thick * p(Math.sin(a), 0.8), z + half * p(Math.cos(a), 0.8)]; };
	surface(m, f, 40, 24, p => { return [0, p[1], 0]; });
	return m.map(from, ([x, y, z]) => [x * c - y * s, x * s + y * c, z]);
};

// 부품. 파란 부품은 끝(+z)이 뾰족하고 노란 부품은 둥글다.
m = make('PartAntenna'); smooth(m, [[0, -30], [20, -28], [34, -18], [44, -2], [46, 2]], 64); m.lathe([[46, 2], [43, 4], [31, -11], [17, -20], [0, -22]], 64, 60); m.tube([[0, 0, -24, 4], [0, 0, 26, 4]], 20); m.lathe([[0, 22], [10, 24], [11, 30], [0, 50]], 40, 50); m.lathe([[0, -47], [36, -47], [40, -44], [40, -40], [36, -37], [12, -34], [12, -27], [0, -27]], 64, 40); m.save();
m = make('PartWindow').lathe([[0, -40], [30, -40], [35, -36], [36, -30], [36, 12], [42, 16], [46, 22], [47, 31], [44, 40], [38, 44], [31, 42], [28, 36]], 80, 55); m.lathe([[29, 30], [29, 32], [20, 40], [10, 43.5], [0, 44.5]], 64, 60); m.save();
m = make('PartBooster'); smooth(m, [[0, -30], [14, -29], [22, -20], [25, -4], [23, 12], [16, 28], [7, 42], [0, 50]], 64); m.lathe([[24, -8], [27, -6.5], [27, 1.5], [24, 3]], 64, 35); m.lathe([[9, -26], [13, -31], [27, -44], [28, -47], [24, -47], [0, -34]], 48, 40); for (const d of [0, 120, 240]) fin(m, d, t => [17 + 27 * t, -14 - 18 * t * t, 16 - 9 * t, 5.4 - 1.6 * t]); m.save();
m = make('PartAstronaut');
blob(m, [0, 3, -2], [42, 40, 38], 56); { const f = m.v.length; blob(m, [0, 4, 23], [30, 24, 18], 48); m.map(f, p => p); } for (const x of [-42, 42]) { const f = m.v.length; m.lathe([[0, -6], [11, -6], [13, -3], [13, 3], [11, 6], [0, 7]], 40, 40); m.map(f, ([a, b, c]) => [x + Math.sign(x) * (c - 2), Math.sign(x) * a + 3, b - 2]); } m.tube([[30, 33, -4, 2.6], [33, 44, -4, 2.6]], 14, [0, 0, 1]); m.ball([33.6, 46, -4], 5, 20); m.lathe([[0, -40], [30, -40], [34, -36], [34, -29], [0, -29]], 56, 40); m.save();
m = make('PartNose'); smooth(m, [[36, -30], [36, -14], [32, 6], [21, 28], [9, 42], [0, 50]], 72); m.lathe([[0, -38], [40, -38], [42, -35], [42, -29], [40, -26], [35, -25]], 72, 40); m.save();
m = make('PartEngine'); smooth(m, [[18, -6], [21, 4], [30, 16], [42, 28], [46, 34]], 72, 8, 60); m.lathe([[46, 34], [43, 37], [38, 34], [26, 20], [14, 10], [0, 8]], 72, 60); m.lathe([[0, -40], [26, -40], [31, -36], [32, -16], [28, -9], [17, -5]], 64, 50); m.lathe([[30, -31], [35, -29.5], [35, -23.5], [30, -22]], 64, 35); m.ball([0, 0, 10], 11, 28); m.save();

// 끼운 구멍을 두르는 테와 등. 부품이 지나가도록 2보다 낮다.
m = make('Collar').lathe([[16.2, 0], [16.2, 0.7], [15.4, 1.3], [12.4, 1.3], [11.6, 0.7], [11.6, 0]], 96, 40); m.save();
m = make('Lamp'); blob(m, [0, 0, 1.3], [1.5, 1.5, 0.65], 24); m.save();

// 외장. +x가 앞이고 큐브의 가운데가 원점이다. 큐브의 모서리(반지름 42.5)까지 감싸는 통통한 몸통이다.
const finish = m => m.scaled(S).save();
const HULL = [[35, -48], [41.5, -40], [45.6, -28], [48, -8], [48, 8], [45.6, 28], [39.5, 48], [32.5, 61]];
const profile = curve(HULL, 10), radius = z => { for (let i = 0; i + 1 < profile.length; i++) if (z <= profile[i + 1][1]) { const [a, b] = [profile[i], profile[i + 1]]; return a[0] + (b[0] - a[0]) * (z - a[1]) / (b[1] - a[1]); } return profile.at(-1)[0]; };
const WZ = 12, WR = 21;	// 창의 높이와 반지름
const forward = (m, from) => m.map(from, ([x, y, z]) => [z, x, y + WZ]);	// z를 앞으로 눕힌다.
m = make('CaseHull').lathe(profile, 160, 60);
m.lathe(profile.map(([r, z]) => [r - 1.5, z]).reverse(), 160, 60);	// 조종실이 들어오기 전에 구멍으로 보이는 안쪽 면
// 창이 놓일 자리를 뚫는다. 들쭉날쭉한 가장자리는 창틀이 덮는다.
m.v = m.v.filter((_, i) => { const t = m.v.slice(i - i % 3, i - i % 3 + 3).map(p => p[0]), mean = k => (t[0][k] + t[1][k] + t[2][k]) / 3; return mean(0) < 0 || Math.hypot(mean(1), mean(2) - WZ) > WR + 1; });
m.lathe([[0, -48], [35, -48]], 96, 30); finish(m);
m = make('CaseRed'); { const top = curve([[radius(56) + 1.2, 56], [29.5, 67], [21, 80], [11, 91], [4, 97], [0, 98.5]], 10); m.lathe([[radius(54) - 1, 54], [radius(54) + 1.2, 54.4], ...top], 128, 45); m.ball([0, 0, 100.5], 5, 32); }
{ const z0 = -30, z1 = -22; m.lathe([[radius(z0) - 1, z0], [radius(z0) + 0.9, z0 + 0.6], [radius((z0 + z1) / 2) + 1.3, (z0 + z1) / 2], [radius(z1) + 0.9, z1 - 0.6], [radius(z1) - 1, z1]], 144, 50); } finish(m);
m = make('CaseSteel').lathe([[0, -46], [31, -46], [33, -49], [32, -52], [18, -54]], 96, 40); smooth(m, [[15, -50], [16, -54], [21, -60], [25, -64]], 72, 6, 60); m.lathe([[25, -64], [23, -65], [18, -58], [0, -55]], 72, 60);
{ const f = m.v.length; m.lathe([[WR - 1, 38], [WR + 4.4, 38], [WR + 4.8, 48], [WR + 3.6, 51.8], [WR + 1, 53], [WR - 1.2, 51.8], [WR - 1.6, 48], [WR - 1.6, 36]], 96, 55); forward(m, f); } finish(m);
m = make('CaseFins'); for (const d of [45, 135, 225, 315]) fin(m, d, t => [41 + 25 * Math.sin(t * Math.PI / 2 * 0.96), -28 - 38 * Math.pow(t, 1.5), 20 - 6 * t, 4.6 - 0.8 * t]); finish(m);
// 창 안의 조종실. 우묵하게 들어간 방에 의자와 둥근 화면이 있고, 우주인은 헬멧과 얼굴 가리개, 어깨만 보인다.
m = make('CaseCabin'); { const f = m.v.length; m.lathe(curve([[WR - 0.5, 41], [25.5, 36], [27, 28], [25, 17], [17, 9.5], [0, 8]], 8), 96, 70); forward(m, f); } finish(m);
m = make('CaseSeat'); box(m, [27, 0, WZ - 3], [4, 13.5, 16], 4, 6); finish(m);
m = make('CaseScreens'); for (const y of [-18, 18]) { const f = m.v.length; blob(m, [0, 0, 0], [5, 5, 1.4], 36); m.map(f, ([a, b, c]) => [18.5 + c, y + a, b + WZ + 7]); } finish(m);
m = make('CaseSuit'); blob(m, [41, 0, WZ + 2], [10, 12, 11.4], 48); blob(m, [40, 0, WZ - 14], [7.5, 13, 8], 40); for (const y of [-12, 12]) blob(m, [41.6, y, WZ + 2], [4, 2.6, 4], 28); finish(m);
m = make('CaseVisor'); blob(m, [45.2, 0, WZ + 2.4], [6.6, 9.8, 8.4], 48); finish(m);
m = make('CaseGlass'); { const f = m.v.length; m.lathe(Array.from({ length: 15 }, (_, i) => { const a = i / 14 * Math.PI / 2; return [(WR - 0.6) * Math.cos(a), 51 + 11.4 * Math.sin(a)]; }), 72, 60); forward(m, f); } finish(m);
// 발사대
m = make('CasePad').lathe([[0, -88], [70, -88], [73, -86], [73, -83], [70, -80.6], [62, -80], [30, -80], [28, -81.6], [0, -81.6]], 128, 40); finish(m);
m = make('CasePadLamps'); m.lathe([[67.4, -80.8], [67, -79.4], [65, -78.8], [63, -79.4], [62.6, -80.6]], 128, 60); finish(m);
// 불꽃은 뿌리가 원점이고 아래로 뻗는다. 뿌리 쪽의 밝은 불이 바깥 불꽃을 감싼다.
m = make('CaseFlame'); smooth(m, [[0, -46], [5, -38], [13, -25], [18.5, -12], [18, -2], [14, 3], [0, 4]], 64, 8, 80); finish(m);
m = make('CaseFlameCore'); smooth(m, [[0, -24], [9, -20.5], [16.5, -14], [20.4, -6], [18.6, 1], [14, 4], [0, 5]], 64, 8, 80); finish(m);
m = make('CasePuff'); for (const [x, y, z, r] of [[0, 0, 0, 12], [9, 3, -2, 8], [-8, 5, -1, 8.6], [1, -9, -2, 8], [-1, 2, 8, 8]]) m.ball([x, y, z], r, 44); finish(m);

// 큐브의 몸통
require('./alien_body.js').Rocket(make);

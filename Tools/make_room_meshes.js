// 공방의 네 벽에 붙는 가구와 공구. 실제 크기(cm)이다. 쓰는 법: node Tools/make_room_meshes.js <내보낼 폴더>
// 벽을 마주 보고 [벽을 따라, 위로, 방 안쪽으로] 만든다. 벽의 가운데가 0이고, 높이 0은 큐브의 가운데이다. WorkshopSet.cpp의 BuildWall이 벽에 붙인다.
const { Mesh, polar, teeth } = require('./mesh.js');
const { box } = require('./sea.js');
Mesh.out = process.argv[2];

// 가져올 때 y가 뒤집힌다.
const make = (name, build) => { const m = new Mesh('SM_Room_' + name); build(m); m.map(0, ([a, u, o]) => [-o, -a, u]); m.save(); };
// 두 끝으로 적는 상자
const slab = (m, [a0, a1], [u0, u1], [o0, o1], round = 1) => { const half = [(a1 - a0) / 2, (u1 - u0) / 2, (o1 - o0) / 2]; return box(m, [(a0 + a1) / 2, (u0 + u1) / 2, (o0 + o1) / 2], half, Math.min(round, ...half.map(h => h * 0.9)), 1); };
const rod = (m, points, r, sides = 12) => m.tube(points.map(p => p.length > 3 ? p : [...p, r]), sides, [0.13, 0.31, 0.94]);
const line = (m, a, b, w, o0, o1) => m.bar(a, b, w, w, o0, o1);
const knob = (m, a, u, o, r = 2.6) => { m.disc(r * 0.5, o - 1, o + 2, 16, [a, u]); m.ball([a, u, o + 2.6], r, 16); };
const range = (n, f) => Array.from({ length: n }, (_, i) => f(i));

// ---- 네 벽이 함께 쓰는 기둥과 들보, 놋쇠 관
make('Beams', m => {
	for (const s of [-1, 1]) slab(m, s > 0 ? [578, 612] : [-612, -578], [-300, 400], [4, 38], 3);
	slab(m, [-600, 600], [196, 224], [4, 34], 3);
	slab(m, [-600, 600], [-300, -276], [4, 12], 2);
});
make('Pipes', m => {
	rod(m, [[-575, 184, 16], [575, 184, 16]], 4.2, 16);
	for (const a of [-480, -240, 0, 240, 480]) { rod(m, [[a - 5, 184, 16], [a + 5, 184, 16]], 6.4, 16); slab(m, [a - 2, a + 2], [184, 198], [6, 16], 0.6); }
});
// 선반 받침. 한 짝을 여러 번 놓는다.
make('Bracket', m => { slab(m, [-2, 2], [-28, 0], [4, 7], 0.8); slab(m, [-2, 2], [-3.4, 0], [4, 56], 0.8); rod(m, [[0, -25, 7], [0, -17, 17], [0, -9, 32], [0, -3, 50]], 1.5); });

// ---- 작업대와 공구판
make('BenchWood', m => {
	slab(m, [-330, 330], [-160, -150], [8, 108], 2);
	for (const a of [-308, 0, 308]) for (const o of [22, 92]) slab(m, [a - 8, a + 8], [-300, -160], [o - 8, o + 8], 1.5);
	slab(m, [-320, 320], [-262, -255], [14, 98], 1.5);
	slab(m, [-318, 318], [-196, -160], [16, 96], 1);
});
make('BenchFronts', m => { for (let i = 0; i < 6; i++) slab(m, [-306 + i * 103, -209 + i * 103], [-193, -163], [94, 100], 1.4); });
make('BenchBrass', m => { for (let i = 0; i < 6; i++) knob(m, -257.5 + i * 103, -178, 101, 3); });
make('BenchIron', m => {
	// 바이스
	slab(m, [-262, -222], [-150, -143], [50, 92], 2); slab(m, [-254, -230], [-143, -126], [56, 78], 2);
	slab(m, [-266, -218], [-130, -112], [62, 70], 1.6); slab(m, [-266, -218], [-130, -112], [86, 94], 1.6);
	rod(m, [[-242, -124, 66], [-242, -124, 112]], 3.2); rod(m, [[-242, -138, 109], [-242, -110, 109]], 1.4); 
	// 모루
	slab(m, [196, 240], [-150, -143], [40, 74], 2); slab(m, [206, 230], [-143, -128], [46, 68], 2); slab(m, [190, 246], [-129, -114], [42, 72], 2.4);
	rod(m, [[244, -120, 57, 7.4], [258, -118.6, 57, 5], [272, -117, 57, 1.4]], 5, 16);
});
make('Board', m => {
	slab(m, [-300, 300], [-92, 104], [4, 9], 1);
	for (const u of [-94, 106]) slab(m, [-306, 306], [u - 4, u + 4], [4, 14], 1.4);
	for (const a of [-304, 304]) slab(m, [a - 4, a + 4], [-98, 110], [4, 14], 1.4);
});
const O = 16;	// 공구가 걸린 깊이
make('ToolWood', m => {
	rod(m, [[-262, -70, O, 3.6], [-262, -40, O, 3], [-262, 30, O, 2.4]], 3); 	// 망치
	rod(m, [[-206, -72, O, 3.4], [-206, 24, O, 2.6]], 3); slab(m, [-228, -184], [24, 54], [O - 9, O + 9], 4);	// 나무망치
	rod(m, [[-158, 52, O], [-158, 78, O], [-138, 84, O], [-126, 68, O], [-132, 50, O], [-158, 52, O]], 4.4);	// 톱자루
	[0, 1, 2, 3].forEach(i => { const a = -88 + i * 24, l = 22 + i * 4; rod(m, [[a, 60, O, 3], [a, 56, O, 5], [a, 56 - l + 5, O, 4.6], [a, 56 - l, O, 2.6]], 4); });	// 드라이버와 끌
	slab(m, [138, 148], [-60, 50], [O - 4, O + 4], 1.5);	// 곱자의 손잡이
	rod(m, [[266, 76, O, 5], [266, 58, O, 3.4]], 4); rod(m, [[236, -10, O + 12, 3.4], [236, -10, O + 28, 4]], 3.6);	// 손드릴
});
make('ToolSteel', m => {
	slab(m, [-276, -246], [28, 42], [O - 6, O + 6], 2); m.prism([[-276, 41], [-290, 26], [-286, 24], [-272, 30]], O - 4, O + 4); m.disc(7.6, O - 7, O + 7, 24, [-244, 35]);
	m.prism([[-162, 54], [-150, -74], [-138, -74], [-128, 54]], O - 0.8, O + 0.8);
	for (let i = 0; i < 15; i++) m.prism([[-161.6 + i * 0.75, 48 - i * 8], [-165 + i * 0.75, 44 - i * 8], [-160.9 + i * 0.75, 40 - i * 8]], O - 0.7, O + 0.7);
	[0, 1, 2, 3].forEach(i => { const a = -88 + i * 24, l = 22 + i * 4; rod(m, [[a, 56 - l, O], [a, 6 - i * 9, O]], 1.7); slab(m, [a - (i > 1 ? 4 : 2.4), a + (i > 1 ? 4 : 2.4)], [-8 - i * 9, 7 - i * 9], [O - 0.9, O + 0.9], 0.5); });
	// 스패너 둘
	[[24, 1], [54, 0.76]].forEach(([a, k]) => {
		line(m, [a, -60 * k], [a, 56 * k], 8 * k, O - 2, O + 2); m.ring(5 * k, 10.5 * k, O - 2.6, O + 2.6, 32, [a, -66 * k]);
		for (const s of [-1, 1]) m.prism(s > 0 ? [[a, 52 * k], [a + 12 * k, 58 * k], [a + 12 * k, 78 * k], [a + 5 * k, 80 * k], [a + 4 * k, 64 * k]] : [[a, 52 * k], [a - 4 * k, 64 * k], [a - 5 * k, 80 * k], [a - 12 * k, 78 * k], [a - 12 * k, 58 * k]], O - 2.6, O + 2.6);
	});
	// 집게의 입
	for (const s of [-1, 1]) rod(m, [[94 + s * 2, 26, O, 3.6], [94 + s * 6, 42, O, 3.8], [94 + s * 1.6, 64, O, 1.8]], 3); m.disc(5, O - 4, O + 5, 20, [94, 24]);
	line(m, [140, 44], [204, 44], 9, O - 1, O + 1);	// 곱자
	rod(m, [[266, 58, O], [266, -40, O]], 2.4); rod(m, [[266, -40, O, 5], [266, -54, O, 3], [266, -80, O, 1.6]], 3);
	rod(m, [[266, 10, O + 6], [236, -10, O + 12]], 2);
});
make('ToolRed', m => { for (const s of [-1, 1]) rod(m, [[94 - s * 3, 22, O, 3.4], [94 - s * 12, 0, O, 4], [94 - s * 13, -34, O, 4.2], [94 - s * 8, -58, O, 3.4]], 4); });
make('ToolBrass', m => {
	m.lathe([[3, O + 1], [teeth(28, 23, 3), O + 1], [teeth(28, 23, 3), O + 5], [3, O + 5], [3, O + 1]], 224, 30, [266, 10]);
	// 벽에 건 컴퍼스
	m.disc(5, O - 3, O + 4, 24, [182, 24]); for (const s of [-1, 1]) rod(m, [[182, 24, O, 2.8], [182 + s * 11, -20, O, 2.6], [182 + s * 20, -66, O, 1]], 2.4); rod(m, [[173, -12, O], [191, -12, O]], 1.2); m.ball([182, 32, O], 4, 16);
	for (const a of [-262, -206, -144, -88, -64, -40, -16, 24, 54, 94, 144, 182, 266]) m.disc(2, 8, O + 3, 12, [a, 88]);
	for (const [a, u] of [[-262, 48], [-206, 60]]) m.disc(1.8, 8, O + 8, 12, [a, u]);
});
make('Toolbox', m => { slab(m, [96, 160], [-150, -124], [36, 74], 2); m.prism([[94, -125], [162, -125], [154, -115], [102, -115]], 35, 75); rod(m, [[110, -116, 55], [112, -104, 55], [144, -104, 55], [146, -116, 55]], 1.8); });

// ---- 창문. 창밖은 달이 뜬 지붕들이다.
const W = 124, LOW = -104, TOP = 166;
make('WindowFrame', m => {
	for (const s of [-1, 1]) slab(m, s > 0 ? [W, W + 14] : [-W - 14, -W], [LOW - 14, TOP + 14], [-8, 22], 2);
	slab(m, [-W - 14, W + 14], [TOP, TOP + 14], [-8, 22], 2); slab(m, [-W - 24, W + 24], [LOW - 14, LOW], [-8, 40], 2.4);
	slab(m, [-5, 5], [LOW, TOP], [8, 19], 1.4);
	for (const a of [-62, 62]) slab(m, [a - 2.4, a + 2.4], [LOW, TOP], [9, 15], 0.8);
	for (const u of [-37, 31, 99]) slab(m, [-W, W], [u - 2.4, u + 2.4], [9, 15], 0.8);
});
// 창밖의 마을. 벽 너머에 실제로 떨어뜨려 놓아서 시점을 돌리면 앞뒤가 어긋나 보인다. 방 안쪽이 +이므로 깊이는 모두 음수이다.
// 시점이 창보다 높아 아래를 보게 되므로, 하늘이 넉넉히 보이도록 뒤로 300까지만 물린다. [벽을 따라, 깊이, 반너비, 반깊이, 처마, 용마루, 돌린 각도]
const HOUSES = [
	[-128, -66, 34, 26, -62, -22, 14], [-30, -78, 27, 30, -76, -34, -20], [58, -62, 36, 24, -70, -32, 8], [142, -84, 30, 30, -58, -14, -16],
	[-196, -150, 36, 28, -36, 6, -10], [-84, -160, 30, 30, -30, 18, 24], [6, -170, 34, 26, -38, 2, -6], [96, -156, 28, 32, -28, 22, -28], [196, -168, 38, 28, -40, 4, 12], [-290, -120, 38, 30, -50, -4, 18], [280, -110, 38, 30, -52, -8, -14]
];
const turned = (m, [a, o, , , , , turn], build) => { const from = m.v.length, c = Math.cos(turn * Math.PI / 180), n = Math.sin(turn * Math.PI / 180); build(); m.map(from, ([x, u, z]) => [a + x * c + z * n, u, o - x * n + z * c]); };
const ccw = p => p.reduce((sum, [x, y], i) => { const [q, r] = p[(i + 1) % p.length]; return sum + x * r - q * y; }, 0) > 0 ? p : [...p].reverse();
make('WindowTown', m => { for (const h of HOUSES) { const [, , w, d, eave, ridge] = h; turned(m, h, () => {
	m.prism([[-w, -320], [w, -320], [w, eave], [0, ridge - 2], [-w, eave]], -d, d);
	const x = w * 0.46; slab(m, [x - 5, x + 5], [eave, ridge + 9], [-d * 0.4 - 5, -d * 0.4 + 5], 0.8); slab(m, [x - 6.4, x + 6.4], [ridge + 7, ridge + 11], [-d * 0.4 - 6.4, -d * 0.4 + 6.4], 0.8);	// 굴뚝
}); } });
// 기와는 아래 줄이 위 줄 밑으로 들어가게 겹친다.
make('WindowRoofs', m => { for (const h of HOUSES) { const [, , w, d, eave, ridge] = h; turned(m, h, () => {
	const rows = 6, at = (k, lift) => { const x = (w + 5) * (1 - k / rows), l = Math.hypot(w, ridge - eave); return [x + lift * (ridge - eave) / l, eave + (ridge - eave) * (1 - x / w) + lift * w / l]; };
	for (const q of [-1, 1]) for (let k = 0; k < rows; k++) m.prism(ccw([at(k, 0), at(k, 3.4), at(k + 1, 1.4), at(k + 1, 0)].map(([x, u]) => [q * x, u])), -d - 4, d + 4);
	rod(m, [[0, ridge + 1.6, -d - 4.4], [0, ridge + 1.6, d + 4.4]], 2.2, 10);
}); } });
// 불 켜진 창과 그 창틀. 앞면과 양옆에 낸다.
const panes = (m, h, i, build) => { const [, , w, d, eave, ridge] = h; turned(m, h, () => {
	for (const [k, x] of [[0, -w * 0.45], [1, w * 0.45]]) for (const row of [0, 1]) if ((i * 3 + k * 2 + row) % 4) build(q => q, x, eave - 16 - row * 30, d);
	build(q => q, 0, eave + (ridge - eave) * 0.34, d);
	for (const q of [-1, 1]) if ((i + q) % 3) build(([x, u, z]) => [q * z, u, -q * x], 0, eave - 18, w);
}); };
const onFace = (m, face, build) => { const from = m.v.length; build(); m.map(from, face); };
make('WindowLights', m => HOUSES.forEach((h, i) => panes(m, h, i, (face, x, u, z) => onFace(m, face, () => slab(m, [x - 4, x + 4], [u - 5.6, u + 5.6], [z, z + 0.5], 0.1)))));
make('WindowFrames', m => HOUSES.forEach((h, i) => panes(m, h, i, (face, x, u, z) => onFace(m, face, () => { for (const [p, q, r, k] of [[-5.4, -3.8, -7, 7], [3.8, 5.4, -7, 7], [-5.4, 5.4, 5.4, 7], [-6.4, 6.4, -7.6, -5.4], [-0.5, 0.5, -6, 6], [-4, 4, -0.5, 0.5]]) slab(m, [x + p, x + q], [u + r, u + k], [z, z + 1.8], 0.3); }))));
make('WindowTrees', m => { for (const [a, o, foot, k] of [[-82, -46, -132, 1], [14, -44, -140, 0.9], [102, -44, -128, 1.05], [-140, -118, -84, 1], [-26, -122, -80, 0.9], [148, -126, -80, 1.1], [52, -120, -84, 0.8], [-236, -96, -96, 1.2], [226, -92, -94, 1.2]]) { const from = m.v.length; [[0, 21, 34], [20, 17, 30], [38, 12, 28]].forEach(([z, r, l]) => m.lathe([[0, z], [q => r * (1 + 0.1 * Math.cos(q * 9)), z - 2], [q => r * 0.5, z + l * 0.45], [0, z + l]], 54, 60)); m.map(from, ([x, y, z]) => [a + x * k, foot + z * k, o + y * k]); } });
// 겹겹의 언덕
const hill = (o, base, waves) => m => { const at = a => base + waves.reduce((sum, [h, l, p]) => sum + h * Math.sin(a / l + p), 0); for (let a = -900; a < 900; a += 12) m.prism([[a, -400], [a + 12, -400], [a + 12, at(a + 12)], [a, at(a)]], o - 6, o); };
make('WindowHills', hill(-212, 6, [[13, 70, 0.4], [6, 31, 1.2]]));
make('WindowFarHills', hill(-262, 32, [[17, 104, 2.2], [7, 43, 0.3]]));
make('WindowSky', m => slab(m, [-1100, 1100], [-420, 700], [-312, -310], 0.1));
const MOON = [70, 128, -290];
make('WindowMoon', m => m.ball(MOON, 22, 48));
make('WindowCraters', m => { for (const [x, y, r] of [[-8, 6, 5.4], [6, 11, 3.6], [9, -4, 4.8], [-3, -10, 3.8], [-13, -5, 2.6], [1, 1, 2.4]]) { const z = Math.sqrt(22 * 22 - x * x - y * y); m.ball([MOON[0] + x * 0.97, MOON[1] + y * 0.97, MOON[2] + z * 0.97 - r * 0.72], r, 20); } });
make('WindowStars', m => { let seed = 7; const next = () => (seed = seed * 16807 % 2147483647) / 2147483647; for (let i = 0; i < 150; i++) m.ball([-700 + next() * 1400, 40 + next() * 380, -306], 0.6 + next() * 0.9, 6); });
// 작은 서랍이 빼곡한 장
const DRAWERS = range(12, i => -540 + i * 90).flatMap(a => [0, 1, 2, 3].map(k => [a, -168 - k * 34]));
make('Cabinet', m => { slab(m, [-548, 548], [-136, -126], [6, 62], 2); slab(m, [-542, 542], [-300, -136], [6, 52], 1); });
make('CabinetFronts', m => { for (const [a, u] of DRAWERS) slab(m, [a + 3, a + 87], [u, u + 29], [50, 55], 1.4); });
make('CabinetBrass', m => { for (const [a, u] of DRAWERS) { knob(m, a + 45, u + 8, 55.6, 2.4); for (const [p, q, r, s] of [[31, 59, 23.4, 25], [31, 59, 13.4, 15], [31, 33, 13.4, 25], [57, 59, 13.4, 25]]) slab(m, [a + p, a + q], [u + r, u + s], [54, 56.4], 0.3); } });
make('CabinetLabels', m => { for (const [a, u] of DRAWERS) slab(m, [a + 32, a + 58], [u + 14, u + 24.4], [54, 55.6], 0.2); });

// ---- 설계도 게시판
make('Cork', m => slab(m, [-500, -70], [-84, 146], [4, 8], 0.6));
make('CorkFrame', m => { for (const u of [-88, 150]) slab(m, [-510, -60], [u - 5, u + 5], [4, 14], 1.6); for (const a of [-505, -65]) slab(m, [a - 5, a + 5], [-93, 155], [4, 14], 1.6); });
// 종이마다 조금씩 기울어 있다. [가운데, 반너비, 반높이, 기울기]
const SHEETS = [[-385, 48, 98, 74, -2], [-190, 74, 82, 56, 3], [-206, -44, 62, 32, -3]], NOTES = [[-464, -52, 26, 20, 5], [-388, -56, 34, 22, -4], [-316, -54, 22, 24, 7], [-112, -46, 26, 30, -5], [-92, 14, 16, 20, 4]];
const onSheet = ([a, u, , , turn]) => { const c = Math.cos(turn * Math.PI / 180), s = Math.sin(turn * Math.PI / 180); return ([x, y]) => [a + x * c - y * s, u + x * s + y * c]; };
const paper = (m, sheet, o) => { const at = onSheet(sheet), [, , w, h] = sheet; m.prism([[-w, -h], [w, -h], [w, h], [-w, h]].map(at), o, o + 0.5); };
make('Blueprints', m => SHEETS.forEach((s, i) => paper(m, s, 8.4 + i * 0.6)));
make('Notes', m => NOTES.forEach((s, i) => paper(m, s, 8.8 + i * 0.3)));
make('BlueprintLines', m => {
	SHEETS.forEach((sheet, i) => {
		const at = onSheet(sheet), [, , w, h] = sheet, o = 8.9 + i * 0.6, L = (a, b, t = 0.9) => line(m, at(a), at(b), t, o, o + 0.35);
		const loop = (p, t) => p.forEach((q, k) => L(q, p[(k + 1) % p.length], t)), ring = (x, y, r, t = 0.9) => loop(range(40, k => { const [c, s] = polar(r, k * 9); return [x + c, y + s]; }), t);
		loop([[-w + 4, -h + 4], [w - 4, -h + 4], [w - 4, h - 4], [-w + 4, h - 4]], 0.6);
		if (i === 0) {
			// 비스듬히 본 3x3x3 큐브와 치수선
			const p = (x, y, z) => [-22 + (x - y) * 13.4, -36 + (x + y) * 7.4 + z * 15.4 - 8];
			for (let k = 0; k <= 3; k++) { const t = k % 3 ? 0.6 : 1.3; L(p(k, 0, 0), p(k, 0, 3), t); L(p(0, k, 0), p(0, k, 3), t); L(p(0, 0, k), p(3, 0, k), t); L(p(0, 0, k), p(0, 3, k), t); L(p(k, 0, 3), p(k, 3, 3), t); L(p(0, k, 3), p(3, k, 3), t); }
			L([-72, -44], [-72, 26], 0.6); for (const y of [-44, 26]) L([-76, y], [-68, y], 0.6);
			ring(58, 34, 20, 1); ring(58, 34, 7, 1); for (let k = 0; k < 6; k++) { const [c, s] = polar(1, k * 60); L([58 + c * 7, 34 + s * 7], [58 + c * 20, 34 + s * 20], 0.7); }
			for (let k = 0; k < 5; k++) L([38, -16 - k * 9], [k % 2 ? 72 : 84, -16 - k * 9], 0.8);
		} else if (i === 1) {
			// 맞물린 톱니바퀴
			for (const [x, y, r, n] of [[-24, 4, 30, 20], [27, -8, 18, 12]]) { const g = teeth(n, r, 4); loop(range(n * 6, k => { const a = k * 2 * Math.PI / (n * 6), q = g(a); return [x + q * Math.cos(a), y + q * Math.sin(a)]; }), 0.9); ring(x, y, r * 0.28); ring(x, y, r * 0.7, 0.5); L([x - r - 6, y], [x + r + 6, y], 0.4); L([x, y - r - 6], [x, y + r + 6], 0.4); }
			for (let k = 0; k < 3; k++) L([48, 40 - k * 8], [70, 40 - k * 8], 0.8);
		} else {
			// 펼친 전개도
			for (const [x, y] of [[-36, -7], [-20, -7], [-4, -7], [12, -7], [-20, 9], [-20, -23]]) loop([[x, y], [x + 16, y], [x + 16, y + 16], [x, y + 16]], 0.9);
			ring(44, 6, 9); L([34, -14], [54, -14], 0.7);
		}
	});
});
make('NoteLines', m => NOTES.forEach((s, i) => { const at = onSheet(s), [, , w, h] = s, o = 9.3 + i * 0.3; for (let k = 0; k * 7 < h * 2 - 14; k++) line(m, at([-w + 5, h - 9 - k * 7]), at([k % 3 === 2 ? w * 0.3 : w - 5, h - 9 - k * 7]), 1, o, o + 0.3); }));
make('Pins', m => { for (const s of [...SHEETS, ...NOTES]) { const [x, y] = onSheet(s)([0, s[3] - 4]); m.ball([x, y, 13], 2.4, 14); m.disc(0.7, 8, 12, 8, [x, y]); } });
// 게시판 아래의 긴 탁자와 도면 통
make('Console', m => { slab(m, [-520, -50], [-134, -126], [6, 74], 2); for (const a of [-508, -285, -62]) slab(m, [a - 6, a + 6], [-300, -134], [56, 68], 1.4); slab(m, [-512, -58], [-150, -134], [12, 66], 1); });
make('Rolls', m => { [[-470, 30], [-450, 44], [-458, 56]].forEach(([a, o], i) => { rod(m, [[a - 38, -126 + 6 + (i === 2 ? 0 : 0), o], [a + 40, -120, o + 4]], 5.6, 20); }); for (const [a, o, l, t] of [[-24, 30, 60, -6], [-14, 42, 74, 3], [-30, 46, 50, 8], [-6, 32, 66, 7]]) rod(m, [[a, -250, o], [a + t, -210 + l, o]], 4.4, 18); });
make('Bin', m => { m.lathe([[0, 0], [22, 0], [25, 26], [25, 52], [23, 80], [20.6, 80], [21, 6], [0, 6]], 40, 30); m.map(0, ([x, y, z]) => [-18 + x, -300 + z, 40 + y]); });
make('BinHoops', m => { for (const [z, r] of [[14, 24.2], [66, 24.6]]) m.lathe([[r - 1, z - 3], [r + 1, z - 3], [r + 1, z + 3], [r - 1, z + 3], [r - 1, z - 3]], 40, 30); m.map(0, ([x, y, z]) => [-18 + x, -300 + z, 40 + y]); });

// ---- 난로와 벽시계
const S = -400;
make('Bricks', m => { for (let r = 0; r < 26; r++) for (let k = 0; k < 7; k++) { const a = S - 126 + k * 36 + (r % 2 ? 18 : 0), u = -298 + r * 15.4; slab(m, [Math.max(a, S - 122), Math.min(a + 34, S + 126)], [u, u + 13.6], [4, 9 + ((r * 7 + k * 5) % 3) * 0.8], 1.2); } });
make('StoveIron', m => {
	slab(m, [S - 56, S + 56], [-262, -142], [16, 92], 7); slab(m, [S - 64, S + 64], [-144, -134], [10, 98], 3); slab(m, [S - 62, S + 62], [-268, -258], [12, 96], 3);
	for (const a of [-46, 46]) for (const o of [24, 84]) rod(m, [[S + a, -264, o, 5], [S + a * 1.12, -298, o, 3.4]], 4);
	// 불이 비치는 문
	for (const s of [-1, 1]) slab(m, s > 0 ? [S + 30, S + 38] : [S - 38, S - 30], [-240, -164], [90, 97], 1.6); for (const u of [-240, -172]) slab(m, [S - 38, S + 38], [u, u + 8], [90, 97], 1.6);
	for (const a of [-18, -6, 6, 18]) slab(m, [S + a - 1.8, S + a + 1.8], [-236, -168], [92, 96], 0.8);
	// 연통
	rod(m, [[S, -138, 50], [S, 210, 50]], 13, 28); for (const u of [-128, 20, 150]) rod(m, [[S, u - 3, 50], [S, u + 3, 50]], 15.4, 28);
});
make('StoveFire', m => slab(m, [S - 32, S + 32], [-236, -166], [89, 93], 1));
make('StoveBrass', m => { knob(m, S + 46, -204, 95, 3.6); m.ring(10, 12.6, 62, 66, 32, [S, -60]); m.disc(10.4, 58, 63, 32, [S, -60]); });
// 난로 위의 구리 주전자
make('Kettle', m => {
	m.lathe([[0, 0], [15, 0], [18, 5], [17, 13], [11, 20], [5, 22], [0, 22.4]], 40, 50); m.ball([0, 0, 24.6], 2.6, 14);
	m.map(0, ([x, y, z]) => [S + 34 + x, -134 + z, 74 + y]);
	rod(m, [[S + 48, -128, 74, 4], [S + 58, -120, 74, 2.8], [S + 63, -112, 74, 2]], 3); rod(m, [[S + 20, -118, 74], [S + 22, -100, 74], [S + 46, -100, 74], [S + 48, -118, 74]], 1.5);
});
const C = [-90, 52];
make('ClockRim', m => { m.lathe([[70, 4], [82, 4], [84, 10], [80, 20], [73, 21], [70, 14]], 96, 40, C); m.disc(5, 14, 19, 24, C); });
make('ClockFace', m => m.disc(71, 5, 10, 96, C));
make('ClockMarks', m => {
	for (let i = 0; i < 60; i++) { const [c, s] = polar(1, i * 6), big = i % 5 === 0; line(m, [C[0] + c * (big ? 52 : 62), C[1] + s * (big ? 52 : 62)], [C[0] + c * 66, C[1] + s * 66], big ? 4 : 1.2, 10, 11); }
	for (const [deg, l, w] of [[148, 34, 6], [30, 52, 4]]) { const [c, s] = polar(1, deg); m.bar([C[0] - c * 10, C[1] - s * 10], [C[0] + c * l, C[1] + s * l], w, w * 0.4, 12, 14); }
});
// 벽에서 천천히 도는 톱니바퀴. 가운데가 원점이고, 폭은 100이다.
make('Gear', m => {
	const g = teeth(24, 50, 7);
	m.lathe([[34, -5], [g, -5], [g, 5], [34, 5], [34, -5]], 240, 30); m.lathe([[5, -7], [13, -7], [13, 7], [5, 7], [5, -7]], 40, 30);
	for (let i = 0; i < 5; i++) { const [c, s] = polar(1, i * 72); m.bar([c * 11, s * 11], [c * 36, s * 36], 9, 7, -3.4, 3.4); }
});

// ---- 선반에 놓는 잡동사니. 바닥의 가운데가 원점이다.
make('Books', m => { [[-15, 27, 7], [-7, 32, 8], [2, 25, 7], [10, 30, 8]].forEach(([a, h, w]) => slab(m, [a - w / 2, a + w / 2], [0, h], [-10, 10], 1)); });
make('BookPages', m => { [[-15, 27, 7], [-7, 32, 8], [2, 25, 7], [10, 30, 8]].forEach(([a, h, w]) => slab(m, [a - w / 2 + 1, a + w / 2 - 1], [1, h + 0.5], [-9.4, 8.4], 0.3)); });
make('Crate', m => { slab(m, [-20, 20], [0, 3], [-15, 15], 0.6); for (const s of [-1, 1]) { for (const u of [5, 14]) { slab(m, [-20, 20], [u, u + 7], s > 0 ? [13, 15] : [-15, -13], 0.6); slab(m, s > 0 ? [18, 20] : [-20, -18], [u, u + 7], [-15, 15], 0.6); } for (const o of [-1, 1]) slab(m, s > 0 ? [15, 18] : [-18, -15], [0, 21], o > 0 ? [10, 13] : [-13, -10], 0.6); } });

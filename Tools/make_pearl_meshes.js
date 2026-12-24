// 진주조개 큐브의 모델을 만든다: node Tools/make_pearl_meshes.js <출력 폴더>
// 단위와 방향은 make_reef_meshes.js와 같다. 큰 장식(Big*)과 외장(Case*, Clam*)은 실제의 다섯 배로 저장한다.
const { Mesh, polar, unit } = require('./mesh.js');
Mesh.out = process.argv[2];
require('fs').mkdirSync(Mesh.out, { recursive: true });
const { curve, blob } = require('./nature.js');
const { sheet, surface, scallop, snail, place, loop, square } = require('./sea.js');
const make = name => new Mesh('SM_Pearl_' + name);
const tube = (m, points, r, sides = 14, steps = 6, side = [0.123, 0.31, 0.94]) => m.tube(curve(points.map(p => p.length > 3 ? p : [...p, r]), steps), sides, side, true);
let m;

// 부품. 파란 부품은 끝(+z)이 뾰족하고 노란 부품은 둥글다.
// 연잎성게: 납작하고 둥근 껍데기에 꽃잎 다섯 장이 도드라진다.
m = make('PartSandDollar').lathe([[0, -14], [34, -14], [a => 44 + 1.2 * Math.cos(a * 5), -8], [a => 47 + 1.2 * Math.cos(a * 5), 0], [a => 43 + 1.2 * Math.cos(a * 5), 9], [30, 16], [14, 20], [0, 21]], 80, 60);
for (let i = 0; i < 5; i++) { const a = 90 + i * 72, [c, s] = polar(1, a), from = m.v.length; blob(m, [0, 0, 0], [13.5, 6.6, 4.4], 20).map(from, ([x, y, z]) => [c * (x + 22) - s * y, s * (x + 22) + c * y, 17.5 + z - x * 0.24]); }
m.ball([0, 0, 20], 6, 18).save();
// 앵무조개: 둥글게 말린 껍데기
m = make('PartNautilus'); snail(m, 46, 0.86).map(0, ([x, y, z]) => [x, y, z - 13]).save();
// 진주: 조가비 받침에 담긴 구슬
m = make('PartPearl'); { const cup = o => (u, v) => { const a = u * 2 * Math.PI, r = (47 - o * 0.4) * Math.sin(v * 1.45) * (1 + 0.045 * Math.cos(a * 12) * v); return [r * Math.cos(a), r * Math.sin(a), -30 + 34 * (1 - Math.cos(v * 1.45)) + o]; }; surface(m, cup(0), 144, 14, [0, 0, -1]); surface(m, cup(5), 144, 14); loop(m, t => cup(2.5)(t, 1), 3.4, 144, [0, 0, 1], 12); m.ball([0, 0, 6], 28, 48); } m.save();
// 소라: 매끈하게 뾰족한 고둥. 나선 골이 얕게 감아 오르고, 아래에 도톰한 입이 벌어진다.
m = make('PartConch'); {
	const body = (u, v) => { const a = u * 2 * Math.PI, wide = v < 0.2 ? Math.sin(Math.PI / 2 * Math.pow(v / 0.2, 0.6)) : Math.pow(1 - (v - 0.2) / 0.8, 0.86), turn = 5.2 * Math.pow(v, 0.8) - u, w = turn - Math.floor(turn), r = 33 * wide * (0.86 + 0.16 * Math.pow(Math.sin(Math.PI * w), 0.7)); return [r * Math.cos(a), r * Math.sin(a), -40 + 90 * v]; };
	const N = 96, K = 150, normal = (u, v) => { const e = 2e-3, A = [body(u + e, v), body(u - e, v), body(u, Math.min(v + e, 1)), body(u, Math.max(v - e, 0))], p = A[0].map((x, i) => x - A[1][i]), q = A[2].map((x, i) => x - A[3][i]); return unit([p[1] * q[2] - p[2] * q[1], p[2] * q[0] - p[0] * q[2], p[0] * q[1] - p[1] * q[0]]); };
	for (let i = 0; i < N; i++) for (let k = 0; k < K; k++) { const q = [[i, k], [i + 1, k], [i + 1, k + 1], [i, k + 1]].map(([x, y]) => [x / N, y / K]); m.quad(q.map(([u, v]) => body(u, v)), q.map(([u, v]) => normal(u, v))); }
	loop(m, t => { const a = t * 2 * Math.PI; return [25 + 9 * Math.cos(a), -4 + 5 * Math.cos(a), -20 + 17 * Math.sin(a)]; }, 5, 48, [0, 1, 0.1], 14); blob(m, [22, -3, -20], [9, 9, 15], 20);
} m.save();
// 수정: 위로 뾰족한 여섯모 기둥과 작은 곁가지
m = make('PartCrystal'); { const gem = (r, h, at, lean) => { const from = m.v.length; m.lathe([[0, -r * 0.6], [r * 0.7, -r * 0.5], [r, 0], [r * 0.94, h * 0.6], [0, h]], 6, 15); place(m, from, at, lean, [0.2, 1, 0]); }; gem(21, 86, [0, 0, -36], [0, 0, 1]); for (const [d, r, h] of [[20, 12, 52], [95, 10, 40], [165, 13, 56], [235, 10, 44], [305, 12, 48]]) { const [x, y] = polar(1, d); gem(r, h, [x * 17, y * 17, -34], [x * 0.52, y * 0.52, 1]); } } m.save();
// 엔젤피시: 납작한 마름모 몸에 큰 지느러미. 주둥이가 +z이다.
m = make('PartAngelfish').lathe(curve([[0, -30], [9, -25], [25, -6], [27, 10], [16, 30], [6, 43], [0, 50]], 5).map(([r, z]) => [Math.max(r, 0), z]), 40, 50).map(0, ([x, y, z]) => [x * 0.62, y * 1.15, z]);
for (const s of [1, -1]) { m.tube(curve([[0, s * 20, 12, 5], [0, s * 34, -4, 5.4], [0, s * 44, -26, 3], [0, s * 45, -40, 1.6]], 5), 14, [1, 0, 0], true); blob(m, [0, s * 24, -10], [4, 13, 16], 18); blob(m, [0, s * 9, -38], [4, 7, 12], 16); blob(m, [s * 15.5, 9, 22], [4, 5, 5], 14); blob(m, [s * 19, -6, -2], [6, 4, 10], 14); }
m.save();

const S = 5;
// 모서리에 붙는 도톰한 조가비와, 작은 진주
m = make('BigShell'); scallop(m, 9.5, 6, 0.2).scaled(S).save();
m = make('BigPearl').ball([0, 0, 1.7], 2, 28); m.ball([3.1, 1.3, 1.1], 1.35, 22); m.scaled(S).save();
m = make('OnePearl').lathe(Array.from({ length: 49 }, (_, i) => { const a = Math.PI * (i / 48 - 0.5); return [Math.cos(a), Math.sin(a)]; }), 72, 60); m.scaled(S).save();
// 돌에 도드라진 조가비 무늬. 블록의 겉면이 z = 0이다.
m = make('CarveShell').lathe([[5.4, -0.2], [5.4, 0.35], [5.7, 0.6], [6.4, 0.6], [6.7, 0.35], [6.7, -0.2]].reverse(), 64, 40); m.ball([0, 0, 0.2], 2, 24); for (let i = 0; i < 8; i++) { const [x, y] = polar(3.9, i * 45); m.ball([x, y, 0], 0.85, 14); } m.scaled(S).save();

// 외장. 앞이 -y, z가 위인 채로 만들고 마지막에 앞을 +x로 돌린다.
const finish = m => m.map(0, ([x, y, z]) => [-y, x, z]).scaled(S).save();
const at = (m, fn, spot, out, up) => { const from = m.v.length; fn(m); return place(m, from, spot, out, up); };
const J = z => 42 + 7 * Math.sin(Math.PI * (z + 36) / 72);	// 배가 부른 보석함의 반너비
const ringOf = (R, z) => t => { const a = t * 2 * Math.PI, r = R(a); return [r * Math.cos(a), r * Math.sin(a), z]; };
m = make('CaseGlass').lathe([-34, -28, -22, -16, -10, -4, 2, 8, 14, 20, 26, 34].map(z => [square(J(z)), z]), 96, 80); finish(m);
m = make('CaseGold'); {
	for (const [z, r] of [[-36, 2.4], [34.5, 2.2]]) loop(m, ringOf(square(J(z) + 0.6), z), r);
	loop(m, ringOf(square(J(38) + 0.6), 38.6), 1.3);
	for (let i = 0; i < 8; i++) { const a = i * Math.PI / 4, P = []; for (let j = 0; j <= 12; j++) { const z = -36 + j * 5.9, r = square(J(z) + 0.7)(a); P.push([r * Math.cos(a), r * Math.sin(a), z, i % 2 ? 2 : 1.1]); } m.tube(P, 14, [-Math.sin(a), Math.cos(a), 0.05], true); }
	for (let i = 0; i < 4; i++) {
		const d = 45 + i * 90, [c, s] = polar(1, d), r = square(J(-36))(d * Math.PI / 180), p = (o, z, w) => [c * (r + o), s * (r + o), z, w];
		tube(m, [p(-1, -35, 3.6), p(3.4, -39, 4), p(3, -44, 3), p(5, -48, 2.2), p(9, -48.6, 1.8), p(10, -45.6, 1.5), p(7.6, -44.6, 1.1)], 2, 16, 7, [-s, c, 0.01]);
		at(m, m => scallop(m, 5.4, 3, 0.2), [c * (r + 2.6), s * (r + 2.6), -34], [c, s, 0.1], [0, 0, 1]);
	}
	at(m, m => m.lathe([[0, -2], [square(5.4, 6), -2], [square(5.6, 6), 1], [square(5, 6), 2], [0, 2.1]], 48, 40), [0, -(J(34) + 2.6), 33], [0, -1, 0], [0, 0, 1]);
} finish(m);
m = make('CaseKeyhole'); at(m, m => { blob(m, [0, 0.8, 0], [1.4, 1.4, 0.6], 16); m.prism([[-0.55, -2.8], [0.55, -2.8], [0.8, 0.4], [-0.8, 0.4]], -0.3, 0.5); }, [0, -(J(34) + 4.7), 33], [0, -1, 0], [0, 0, 1]); finish(m);
m = make('CaseSand').lathe([[0, -37.5], [square(42), -36.5], [square(46.5), -36], [square(47.5), -31.4], [square(36), -30.4], [0, -30]], 96, 50); m.lathe([[0, 35.5], [square(43), 36], [square(42.6), 39.4], [square(34), 41.6], [square(16), 43.4], [0, 44]], 96, 60); finish(m);

// 뚜껑 위의 조개. 경첩이 원점이고 앞으로 뻗으며, 다문 모습으로 만든다. 여는 것은 게임이 맡는다.
const SR = 34, shellAt = (a, v, side, off) => {
	const ribs = Math.cos(a * 20), L = 2 * SR * Math.pow(Math.cos(a * 0.93), 0.75) * (1 + 0.035 * ribs * v) * v + 2, x = Math.sin(a) * L * 1.16, y = -Math.cos(a) * L;
	const q = Math.min(Math.hypot(x / (SR * 1.2), (y + SR) / SR), 1), h = SR * 0.52 * Math.pow(1 - Math.pow(q, 2.4), 0.62) + (0.55 + 0.95 * v) * ribs * v * 0.9;
	return [x, y, side * (h - off)];
};
for (const [name, side] of [['Upper', 1], ['Lower', -1]]) {
	const shell = off => (u, v) => shellAt((u - 0.5) * 2.9, 0.04 + 0.96 * v, side, off);
	m = make('Clam' + name); sheet(m, shell(0), 200, 30, [0, 0, side]); finish(m);
	m = make('Clam' + name + 'Inner'); sheet(m, shell(1.5), 200, 30, [0, 0, -side]); finish(m);
	m = make('Clam' + name + 'Lip'); loop(m, t => shellAt((t - 0.5) * 2.9, 1, side, 0.6), 1.1, 200, [0, 0, 1], 10); finish(m);
}
m = make('ClamHinge'); blob(m, [0, 2, -2], [17, 5, 5], 32); blob(m, [0, 1, 2.5], [11, 4.4, 5.5], 32); finish(m);
m = make('ClamBed').lathe(curve([[0, -9], [20, -7], [26, -2], [24.5, 1.4], [17, 1.2], [9, -1.4], [0, -2]], 6).map(([r, z]) => [Math.max(r, 0), z]), 120, 80); m.map(0, ([x, y, z]) => [x * 1.14, y * 0.95 - 34, z - 3]); finish(m);

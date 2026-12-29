// 모든 큐브가 함께 쓰는 모델을 만든다: node Tools/make_common_meshes.js <출력 폴더>
// 한 칸이 100이고 가운데가 원점이다.
const { Mesh, polar, unit } = require('./mesh.js');
Mesh.out = process.argv[2];
require('fs').mkdirSync(Mesh.out, { recursive: true });

// 여섯 면으로 돌린다. 모두 회전이라 앞뒤가 바뀌지 않는다.
const FACES = [([x, y, z]) => [x, y, z], ([x, y, z]) => [x, -y, -z], ([x, y, z]) => [z, x, y], ([x, y, z]) => [-z, x, -y], ([x, y, z]) => [y, z, x], ([x, y, z]) => [y, -z, -x]];

// 몸통 한 칸. 모서리만 아주 조금 깎아서, 붙여 놓으면 매끈한 면에 가는 선만 남는다.
let m = new Mesh('SM_CoreBlock');
const HALF = 50, CUT = 1, IN = HALF - CUT;
const SIDES = [[0, 1], [-1, 0], [0, -1], [1, 0]], CORNERS = [[1, 1], [-1, 1], [-1, -1], [1, -1]];
for (const face of FACES) {
	const from = m.v.length, up = [0, 0, 1], corner = k => [CORNERS[k % 4][0] * IN, CORNERS[k % 4][1] * IN, HALF];
	m.quad([0, 1, 2, 3].map(corner), [up, up, up, up]);
	// 깎은 모서리의 절반씩. 옆 면과 만나는 자리까지 잇는다.
	SIDES.forEach((side, k) => {
		const n = unit([...side, 1]), mid = HALF - CUT / 2, out = c => c.map((v, a) => a === 2 ? mid : side[a] ? side[a] * mid : v);
		m.quad([out(corner(k)), out(corner(k + 1)), corner(k + 1), corner(k)], [n, n, n, n]);
	});
	m.map(from, face);
}
for (const x of [1, -1]) for (const y of [1, -1]) for (const z of [1, -1]) { const n = unit([x, y, z]); m.tri([[x * HALF, y * IN, z * IN], [x * IN, y * HALF, z * IN], [x * IN, y * IN, z * HALF]], [n, n, n]); }
m.save();

// 디딤돌이 솟을 자리. 모서리마다 끊어진 선이다.
m = new Mesh('SM_StepOutline');
for (const a of [-1, 1]) for (const b of [-1, 1]) for (const to of [p => p, ([p, q, r]) => [r, p, q], ([p, q, r]) => [q, r, p]]) for (const [from, end] of [[-46, -24], [-9, 9], [24, 46]])
	m.tube([[...to([a * 46, b * 46, from]), 3], [...to([a * 46, b * 46, end]), 3]], 10, to([1, 0, 0]));
m.save();

// 물줄기 한 토막. x를 따라 흐르는 판이고 y가 두께, z가 폭이다. 코드에서 두께를 줄이고 물길을 따라 구부린다. 양 끝은 이어지므로 뚫려 있다.
m = new Mesh('SM_Water');
{
	const outline = [];	// 앞뒤는 평평하고 양옆은 둥글다. [두께, 폭, 바깥 방향]
	for (const side of [1, -1]) for (let k = 0; k <= 8; k++) { const a = Math.PI * k / 8; outline.push([side * 50 * Math.cos(a), side * (46 + 4 * Math.sin(a)), [0, side * Math.cos(a), side * Math.sin(a)]]); }
	for (let i = 0; i < 16; i++) outline.forEach((p, k) => {
		const q = outline[(k + 1) % outline.length], x = -50 + i * 6.25;
		m.quad([[x, p[0], p[1]], [x + 6.25, p[0], p[1]], [x + 6.25, q[0], q[1]], [x, q[0], q[1]]], [p[2], p[2], q[2], q[2]]);
	});
}
m.v.uv = p => [(p[0] + 50) / 100, (p[2] + 50) / 100];	// 무늬가 폭을 따라 펼쳐진다.
m.save();

// 겉면에 붙는 샘. 실제 크기(cm)이고 z가 바깥, +x가 물이 꺾이는 쪽이다.
m = new Mesh('SM_Spring').lathe([[4.6, 0], [7.4, 0], [7.6, 1], [7, 1.9], [5.6, 2], [4.8, 1.2], [4.6, 0]], 9, 30);
for (const s of [-1, 1]) m.prism(s > 0 ? [[5.6, 2.6], [9.6, 2.2], [9.6, 3.4], [5.4, 4]] : [[5.6, -2.6], [5.4, -4], [9.6, -3.4], [9.6, -2.2]], 0, 1.5);
m.save();
m = new Mesh('SM_SpringArrow').disc(4.8, 0, 1.9, 40);	// 풀에 덮이지 않는 높이이다. 물이 솟는 자리와 흐를 쪽을 가리키는 화살표
for (const x of [6.4, 8.4]) for (const s of [-1, 1]) m.bar([x, 0], [x - 1.5, s * 1.9], 0.8, 0.8, 0, 1);
m.save();

// 샘을 막는 수문. 샘과 같은 자리에 놓는다.
m = new Mesh('SM_SpringGate');
for (const y of [-3.4, 0, 3.4]) m.prism([[-5, y - 1.45], [5, y - 1.45], [5, y + 1.45], [-5, y + 1.45]], 1.9, 2.7);
for (const x of [-3, 3]) m.prism([[x - 0.8, -5.2], [x + 0.8, -5.2], [x + 0.8, 5.2], [x - 0.8, 5.2]], 2.7, 3.4);
m.save();

// 씨앗. 새싹은 실제 크기(cm)이고 자란 덤불은 한 칸을 채우는 100 단위이다.
const { makeRandom, leaf } = require('./nature.js');
const { random, between } = makeRandom(31);
m = new Mesh('SM_Seedling').lathe([[0, 0], [4.4, 0], [3.8, 0.9], [2, 1.7], [0, 2]], 28, 50).tube([[0, 0, 1.6, 0.5], [0.3, 0, 3.4, 0.42], [0, 0, 5, 0.36]], 10);
for (const deg of [20, 200]) leaf(m, [0, 0, 4.8], deg, 5, 3, t => 2.2 * Math.sin(t * 1.9), { tip: 0.1 });
m.save();
m = new Mesh('SM_Hedge');
{
	const S = 40;
	m.prism([[-S, -S], [S, -S], [S, S], [-S, S]], -S, S);
	for (const face of [p => p, ([x, y, z]) => [x, -y, -z], ([x, y, z]) => [z, x, y], ([x, y, z]) => [-z, -x, y], ([x, y, z]) => [y, z, x], ([x, y, z]) => [y, -z, -x]]) {
		const from = m.v.length;
		for (let i = 0; i < 90; i++) leaf(m, [between(-38, 38), between(-38, 38), S - 1], random() * 360, between(13, 20), between(8, 12), (h => t => h * Math.sin(t * 2))(between(6, 12)), { n: 4, tip: 0.1, cup: 0.15 });
		m.map(from, face);
	}
}
m.save();

// 공기방울 구멍. 샘처럼 면에 붙고 실제 크기(cm)이다. 매끈하게 깎은 돌 고리이다.
m = new Mesh('SM_BubbleVent').lathe([[4.3, 0], [7.6, 0], [7.4, 0.9], [6.7, 1.6], [5.8, 1.8], [4.9, 1.5], [4.4, 0.7], [4.3, 0]], 64, 50);
m.save();
m = new Mesh('SM_BubbleCore').disc(4.4, 0, 0.7, 40);
for (const [x, y, r] of [[0, 0, 1.5], [2.3, 1, 0.8], [-1.6, 2, 0.9], [-1.4, -2, 0.7], [1.5, -2.2, 0.95]]) m.ball([x, y, 0.8], r, 14);
m.save();

// 바다 큐브의 성게와 해치. 한 칸을 채우는 100 단위이고 z가 바깥이다.
const { put, rod } = require('./sea.js');
m = new Mesh('SM_Urchin').ball([0, 0, 0], 28, 40);
for (let i = 0; i < 60; i++) { const z = 1 - 2 * (i + 0.5) / 60, a = i * 2.39996, s = Math.sqrt(1 - z * z); put(m, m => m.lathe([[4.4, 22], [3, 34], [0, 44 + 4 * Math.sin(i * 5)]], 9, 60), [0, 0, 0], [s * Math.cos(a), s * Math.sin(a), z]); }
m.save();
// 해치의 테두리는 겉면(z = -50)에 붙고, 솟는 덮개는 그 안에서 오르내린다. 등 넷이 다음 수에 할 일을 알려 준다.
m = new Mesh('SM_SeaHatchBase').ring(39.5, 49, -50, -43, 72);
for (let i = 0; i < 8; i++) { const [x, y] = [44.3 * Math.cos((i + 0.5) * Math.PI / 4), 44.3 * Math.sin((i + 0.5) * Math.PI / 4)]; m.ball([x, y, -43], 2.6, 12); }
m.save();
m = new Mesh('SM_SeaHatchLamps'); for (let i = 0; i < 4; i++) m.ball([44.3 * Math.cos(i * Math.PI / 2), 44.3 * Math.sin(i * Math.PI / 2), -42.5], 5.2, 18); m.save();
m = new Mesh('SM_SeaHatchDome').lathe([[36, -50], [36, -6], [38.6, -4], [38.6, 6], [36.4, 9], [30, 16], [18, 22], [0, 24.5]], 72, 35);
for (const z of [-40, -22]) m.lathe([[36, z - 3], [37.6, z - 2], [37.6, z + 2], [36, z + 3]], 72, 35);
m.ring(17, 23, 32, 38, 48).lathe([[5, 20], [5, 36], [0, 39]], 20, 40); for (let i = 0; i < 4; i++) { const c = Math.cos(i * Math.PI / 2 + 0.78), s = Math.sin(i * Math.PI / 2 + 0.78); rod(m, [0, 0, 35], [20 * c, 20 * s, 35], 2.6); rod(m, [20 * c, 20 * s, 34], [22 * c, 22 * s, 20], 2); }
m.save();

// 외계 큐브를 꿰뚫는 통로. 한 칸을 채우는 100 단위이고 z가 통로의 축이다. 입구(Mouth, Rim)는 겉면이 z = 0이다.
m = new Mesh('SM_TunnelTube').lathe([[46, 50], [46, 30], [47.5, 27], [47.5, -27], [46, -30], [46, -50]], 96, 25); m.save();
m = new Mesh('SM_TunnelMouth').panel(49.6, 45, -6, 0.6); m.save();
m = new Mesh('SM_TunnelRim').lathe([[53, 0], [52, 2.4], [49.5, 4.2], [47, 4.4], [44.6, 3], [43.6, 0.5], [43.6, -9]], 96, 60); m.save();
m = new Mesh('SM_TunnelBand').lathe([[47, 5], [44.6, 3.6], [43.8, 0], [44.6, -3.6], [47, -5]], 96, 60); m.save();
// 겉면에 떠 있는 웜홀. 한 칸을 채우는 100 단위이고 +z가 바깥이다. 겉면은 z = -50이다.
m = new Mesh('SM_WarpPad').lathe([[46, -59], [45, -45], [41, -42.5], [36, -43], [34, -46], [33, -49], [0, -49]], 80, 45); m.save();
m = new Mesh('SM_WarpSwirl'); for (let k = 0; k < 3; k++) { const f = m.v.length; m.tube(Array.from({ length: 33 }, (_, i) => { const t = i / 32, a = k * 120 + 230 * t; return [...polar(3 + 28 * t, a), 0, 0.6 + 4.6 * Math.sin(Math.PI * Math.pow(t, 0.75))]; }), 12, [0, 0, 1], true); m.map(f, ([x, y, z]) => [x, y, -47 + z * 0.5]); } m.save();
m = new Mesh('SM_WarpHoop').lathe(Array.from({ length: 15 }, (_, i) => { const a = -Math.PI / 2 + 2 * Math.PI * i / 14; return [47.5 + 2.3 * Math.cos(a), 2.3 * Math.sin(a)]; }), 88, 70); m.save();
m = new Mesh('SM_TunnelShutter').lathe([[0, -3], [47, -3], [47, 0], [30, 1], [28, 4], [0, 6]], 72, 30); m.save();

// 겉면에 고인 캐러멜. 칸의 바닥이 원점이다. Pool은 고인 것이고, Grip은 달라붙은 부품을 붙잡으려고 말려 올라온 것이다.
const { surface } = require('./sea.js'), { curve } = require('./nature.js');
const shore = a => 44.5 + 1.2 * Math.sin(a * 3 + 0.6) + 1.7 * Math.sin(a * 7 + 2);
const drops = (inner, outer) => (u, v) => { const a = 2 * Math.PI * u, line = curve(inner(a).concat(outer(a)), 6), k = Math.min(Math.max(v, 0), 1) * (line.length - 1), n = Math.min(Math.floor(k), line.length - 2), [r, z] = [0, 1].map(j => line[n][j] + (line[n + 1][j] - line[n][j]) * (k - n)); return [r * Math.cos(a), r * Math.sin(a), z]; };
// 겉면에 붙은 젤리. 칸의 바닥이 원점이고 +x로 튕긴다. 뒤가 높고 앞이 낮아 튕기는 쪽이 보인다.
{
	const top = x => 11 - 0.09 * x, ripple = a => 41 + 1.2 * Math.cos(a * 8), edge = a => ripple(a) * Math.pow(Math.pow(Math.abs(Math.cos(a)), 5) + Math.pow(Math.abs(Math.sin(a)), 5), -1 / 5);
	m = new Mesh('SM_JellyPad'); surface(m, (u, v) => { const a = 2 * Math.PI * u, R = edge(a), line = curve([[0, 1], [R * 0.6, 1], [R * 0.86, 0.96], [R * 0.97, 0.72], [R, 0.35], [R * 0.98, 0], [R * 0.95, -0.2]], 8), k = Math.min(Math.max(v, 0), 1) * (line.length - 1), n = Math.min(Math.floor(k), line.length - 2), [r, z] = [0, 1].map(j => line[n][j] + (line[n + 1][j] - line[n][j]) * (k - n)); const x = r * Math.cos(a); return [x, r * Math.sin(a), z * top(x)]; }, 160, 40, ([x, y]) => [x * 0.05, y * 0.05, 1]); m.save();
	m = new Mesh('SM_JellyArrow'); for (const x of [-21, 1]) m.tube([[x, -21, top(x) + 0.6, 4.2], [x + 17, 0, top(x + 17) + 0.6, 4.6], [x, 21, top(x) + 0.6, 4.2]], 14, [0, 0, 1], true); m.save();
}
m = new Mesh('SM_CaramelPool'); surface(m, drops(() => [[0, 9.5], [18, 9.5], [31, 10.5]], a => [[shore(a) - 4, 11.5], [shore(a), 6], [shore(a) + 1.5, 0], [shore(a), -4]]), 144, 40, ([x, y]) => [x * 0.05, y * 0.05, 1]); m.save();
const wave = a => 0.5 + 0.5 * Math.cos(a * 6 + 0.5 * Math.sin(a * 2));
m = new Mesh('SM_CaramelGrip'); surface(m, drops(a => [[35, 4], [37.5, 10 + 10 * wave(a)], [38.5, 16 + 26 * wave(a)]], a => [[41, 18 + 28 * wave(a)], [43.5, 14 + 18 * wave(a)], [45, 4]]), 192, 40, ([x, y, z]) => { const r = Math.hypot(x, y) - 40; return [x * r / 40, y * r / 40, z * 0.05]; }); m.save();

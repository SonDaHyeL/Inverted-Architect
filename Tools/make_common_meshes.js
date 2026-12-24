// 모든 큐브가 함께 쓰는 모델을 만든다: node Tools/make_common_meshes.js <출력 폴더>
// 한 칸이 100이고 가운데가 원점이다.
const { Mesh, unit } = require('./mesh.js');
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
	for (const face of [p => p, ([x, y, z]) => [x, -y, -z], ([x, y, z]) => [z, x, y], ([x, y, z]) => [-z, -x, y], ([x, y, z]) => [y, z, x], ([x, y, z]) => [-y, z, -x]]) {
		const from = m.v.length;
		for (let i = 0; i < 90; i++) leaf(m, [between(-38, 38), between(-38, 38), S - 1], random() * 360, between(13, 20), between(8, 12), (h => t => h * Math.sin(t * 2))(between(6, 12)), { n: 4, tip: 0.1, cup: 0.15 });
		m.map(from, face);
	}
}
m.save();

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

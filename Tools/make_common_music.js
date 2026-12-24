// 여러 큐브가 함께 쓰는 소리를 합성한다: node Tools/make_common_music.js <출력 폴더>
const seconds = 8;
const { R, room, save } = require('./sound.js')(process.argv[2], 1, seconds);
let seed = 17;
const random = () => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return seed / 0x7fffffff; };

// 쏴아아 흐르는 물. 낮은 소리와 높은 소리를 덜어 낸 바람 같은 소리이고, 세기가 느리게 일렁인다. 끝이 처음으로 이어진다.
const a = new Float64Array(R * seconds), N = a.length;
const FADE = R;	// 끝을 처음에 겹쳐 이음매를 감춘다.
let low = 0, soft = 0, deep = 0;
const hiss = new Float64Array(N + FADE);
for (let i = -R; i < N + FADE; i++) {
	low += 0.32 * (random() * 2 - 1 - low);
	soft += 0.45 * (low - soft);
	deep += 0.035 * (soft - deep);
	if (i >= 0) hiss[i] = soft - deep;
}
for (let i = 0; i < N; i++) {
	const w = Math.min(i / FADE, 1), turn = 2 * Math.PI * i / N;
	a[i] = (hiss[i] * Math.sqrt(w) + (i < FADE ? hiss[N + i] * Math.sqrt(1 - w) : 0)) * (1 + 0.1 * Math.sin(turn * 3) + 0.07 * Math.sin(turn * 5 + 1));
}
save('S_Water', a, 0.24);

// 공기방울이 부품을 감싸는 소리. 물속에서 둥글게 한 번만 울린다.
const b = new Float64Array(Math.round(R * 0.5));
let phase = 0;
for (let i = 0; i < b.length; i++) {
	const t = i / R;
	phase += 2 * Math.PI * (210 + 330 * (1 - Math.exp(-t * 16))) / R;
	b[i] = (Math.sin(phase) + 0.18 * Math.sin(2 * phase)) * Math.min(1, t / 0.012) * Math.exp(-t * 11);
}
save('S_Bubble', b, 0.4);

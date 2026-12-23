// 시계 큐브의 소리를 합성한다: node Tools/make_clock_music.js <출력 폴더>
// 여섯 겹은 길이와 박자가 같아서 함께 틀면 한 곡이 된다. 박자를 바꾸면 ClockworkComponent.cpp의 BeatSeconds도 바꾼다.
const fs = require('fs'), out = process.argv[2], R = 44100;
const BPM = 96, BARS = 8, beat = 60 / BPM, N = Math.round(BARS * 4 * beat * R);
fs.mkdirSync(out, { recursive: true });
let seed = 7;
const noise = () => { seed = (seed * 1103515245 + 12345) & 0x7fffffff; return seed / 0x3fffffff - 1; };
const hz = m => 440 * Math.pow(2, (m - 69) / 12);

// partials: [주파수 배수, 크기, 감쇠]. 끝을 넘는 울림은 처음으로 이어져서 반복해도 끊기지 않는다.
function tone(a, at, f, gain, partials, len, attack = 0.002) {
	const start = Math.round(at * beat * R), n = Math.round(len * R);
	for (let i = 0; i < n; i++) {
		const t = i / R, env = Math.min(1, t / attack) * Math.min(1, (n - i) / (0.02 * R));
		let s = 0;
		for (const [k, g, d] of partials) s += g * Math.sin(2 * Math.PI * f * k * t) * Math.exp(-t * d);
		a[(start + i) % a.length] += gain * env * s;
	}
}
function click(a, at, gain, decay, bright, body, bodyGain) {
	const start = Math.round(at * beat * R);
	let low = 0;
	for (let i = 0; i < 0.12 * R; i++) {
		const t = i / R;
		low += bright * (noise() - low);
		a[(start + i) % a.length] += gain * (low * Math.exp(-t * decay) + bodyGain * Math.sin(2 * Math.PI * body * t) * Math.exp(-t * decay * 0.6)) * Math.min(1, t * 4000);
	}
}
// 두 바퀴 돌려서 울림도 이어지게 한다.
function room(a, wet) {
	const y = new Float64Array(a.length), lines = [1557, 1867, 2269, 2801].map(n => ({ b: new Float64Array(n), i: 0, lp: 0 }));
	for (let i = 0; i < a.length * 2; i++) {
		let s = 0;
		for (const l of lines) {
			const v = l.b[l.i];
			l.lp += 0.35 * (v - l.lp);
			l.b[l.i] = a[i % a.length] + l.lp * 0.8;
			l.i = (l.i + 1) % l.b.length;
			s += v;
		}
		y[i % a.length] = a[i % a.length] + wet * s * 0.25;
	}
	return y;
}
function save(name, a, peak) {
	const m = a.reduce((x, v) => Math.max(x, Math.abs(v)), 0), b = Buffer.alloc(44 + a.length * 2);
	b.write('RIFF', 0); b.writeUInt32LE(36 + a.length * 2, 4); b.write('WAVEfmt ', 8); b.writeUInt32LE(16, 16); b.writeUInt16LE(1, 20); b.writeUInt16LE(1, 22);
	b.writeUInt32LE(R, 24); b.writeUInt32LE(R * 2, 28); b.writeUInt16LE(2, 32); b.writeUInt16LE(16, 34); b.write('data', 36); b.writeUInt32LE(a.length * 2, 40);
	a.forEach((v, i) => b.writeInt16LE(Math.round(v / m * peak * 32767), 44 + i * 2));
	fs.writeFileSync(`${out}/${name}.wav`, b);
	console.log(name, (a.length / R).toFixed(2) + 's');
}
const track = () => new Float64Array(N);

// 마디마다 [베이스, 화음 네 음]: Cmaj7 Am7 Fmaj7 G Em7 Am7 Dm7 G
const chords = [
	[36, [60, 64, 67, 71]], [33, [57, 60, 64, 67]], [41, [57, 60, 65, 69]], [43, [59, 62, 67, 71]],
	[40, [59, 62, 64, 67]], [33, [57, 60, 64, 69]], [38, [57, 60, 62, 65]], [43, [55, 59, 62, 67]]
];

// 1 째깍: 박마다 높고 낮게 번갈아
let a = track();
for (let i = 0; i < BARS * 4; i++) click(a, i, i % 2 ? 0.75 : 1, i % 2 ? 130 : 160, 0.8, i % 2 ? 1500 : 2300, 0.5);
save('S_Clock_Tick', room(a, 0.25), 0.3);

// 2 오르골: 여덟 핀이 차례로 튕기는 반주
a = track();
const box = [[1, 1, 3.2], [2, 0.25, 5], [4.1, 0.18, 11], [6.8, 0.06, 20]];
chords.forEach(([, c], bar) => [0, 2, 1, 3, 2, 3, 1, 2].forEach((k, i) => tone(a, bar * 4 + i / 2, hz(c[k] + 12), i % 4 ? 0.7 : 1, box, 1.6)));
save('S_Clock_MusicBox', room(a, 0.5), 0.26);

// 3 태엽 바퀴: 한 박마다 부풀었다 가라앉는 화음
a = track();
chords.forEach(([, c], bar) => {
	const start = Math.round(bar * 4 * beat * R), n = Math.round(4 * beat * R), tail = Math.round(0.5 * R);
	for (let i = 0; i < n + tail; i++) {
		const t = i / R, env = Math.min(1, t / 0.5) * Math.min(1, (n + tail - i) / tail);
		const breath = 0.62 + 0.38 * Math.sin(2 * Math.PI * ((start + i) / R / beat / 2 - 0.25));
		let s = 0;
		for (const m of c) for (const cents of [-0.05, 0.05]) { const f = hz(m + cents); s += Math.sin(2 * Math.PI * f * t) + 0.3 * Math.sin(4 * Math.PI * f * t) + 0.1 * Math.sin(6 * Math.PI * f * t); }
		a[(start + i) % N] += env * breath * s;
	}
});
save('S_Clock_Balance', room(a, 0.4), 0.17);

// 4 톱니: 잘게 구르는 리듬
a = track();
for (let i = 0; i < BARS * 16; i++) click(a, i / 4, [1, 0.3, 0.5, 0.35, 0.8, 0.3, 0.55, 0.65][i % 8], 260, 0.55, 760 + 90 * (i % 3), 0.35);
save('S_Clock_Gears', room(a, 0.2), 0.17);

// 5 시계추: 끝에서 끝까지 두 박
a = track();
chords.forEach(([b, c], bar) => {
	tone(a, bar * 4, hz(b + 12), 1, [[1, 1, 1.6], [2, 0.45, 2.6], [3, 0.15, 5]], 1.9, 0.008);
	tone(a, bar * 4 + 2, hz(c[2] - 12), 0.7, [[1, 1, 1.8], [2, 0.4, 3], [3, 0.12, 6]], 1.6, 0.008);
});
save('S_Clock_Pendulum', room(a, 0.2), 0.34);

// 6 시계판: 멜로디. [음, 박 수]
a = track();
let at = 0;
for (const [m, len] of [
	[76, 1.5], [74, 0.5], [76, 1], [79, 1], [79, 1], [76, 1], [72, 2],
	[81, 1.5], [79, 0.5], [77, 1], [76, 1], [74, 3], [71, 1],
	[83, 1.5], [81, 0.5], [79, 1], [74, 1], [76, 1], [81, 1], [84, 2],
	[81, 1], [77, 1], [74, 1], [72, 1], [71, 1.5], [74, 0.5], [79, 2]]) {
	tone(a, at, hz(m), 1, [[1, 1, 1.7], [2, 0.35, 2.6], [3, 0.12, 4], [5.4, 0.06, 9]], Math.min(2.4, len * beat + 0.9), 0.004);
	at += len;
}
if (at !== BARS * 4) throw new Error('멜로디 길이가 맞지 않습니다: ' + at);
save('S_Clock_Melody', room(a, 0.6), 0.34);

// 다 맞췄을 때 한 번 울리는 종
a = new Float64Array(R * 5);
tone(a, 0, hz(60), 1, [[0.5, 0.5, 0.8], [1, 1, 0.9], [1.19, 0.3, 1.4], [1.5, 0.3, 1.8], [2, 0.5, 1.7], [2.51, 0.15, 3], [3.01, 0.12, 4], [5.4, 0.08, 9]], 4.98);
save('S_Clock_Chime', a, 0.55);

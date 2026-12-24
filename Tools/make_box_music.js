// 오르골 큐브의 소리를 합성한다: node Tools/make_box_music.js <출력 폴더>
// 세 박자 왈츠이다. 여섯 겹은 길이와 박자가 같다. 박자를 바꾸면 MusicBoxComponent.cpp의 BeatSeconds도 바꾼다.
const BPM = 100, BARS = 16, beat = 60 / BPM;
const { R, hz, tone, click, room, save, track, metronome } = require('./sound.js')(process.argv[2], beat, BARS * 3), N = track().length;

// 마디마다 [베이스, 화음]: G Em C D / G Bm C D / Em Bm C G / Am D7 G D
const chords = [
	[43, [62, 67, 71]], [40, [64, 67, 71]], [36, [64, 67, 72]], [38, [62, 66, 69]],
	[43, [62, 67, 71]], [47, [62, 66, 71]], [36, [64, 67, 72]], [38, [62, 66, 69]],
	[40, [64, 67, 71]], [47, [62, 66, 71]], [36, [64, 67, 72]], [43, [62, 67, 71]],
	[45, [64, 69, 72]], [38, [60, 66, 69]], [43, [62, 67, 71]], [38, [62, 66, 69]]
];
const pluck = [[1, 1, 2.8], [2, 0.22, 4.5], [4.08, 0.2, 10], [6.7, 0.07, 18]];

// 1 종: 마디 첫 박에 한 번, 두 마디마다 대답 한 번
let a = track();
const bell = [[1, 1, 1.5], [2.0, 0.35, 2.2], [2.76, 0.3, 3.5], [5.4, 0.12, 7]];
chords.forEach(([, c], bar) => {
	tone(a, bar * 3, hz(c[2] + 12), 1, bell, 2.6);
	if (bar % 2) tone(a, bar * 3 + 2, hz(c[1] + 12), 0.6, bell, 2.2);
});
save('S_Box_Bells', room(a, 0.5), 0.23);

// 2 태엽: 한 박에 한 칸씩 걸리는 소리. 첫 박이 가장 무겁다.
a = track();
for (let i = 0; i < BARS * 3; i++) {
	click(a, i, i % 3 ? 0.55 : 1, i % 3 ? 190 : 120, 0.6, i % 3 ? 1250 : 820, 0.6);
	click(a, i + 0.5, 0.22, 260, 0.7, 1900, 0.3);
}
save('S_Box_Key', room(a, 0.22), 0.22);

// 3 빗: 여덟째 음표로 오르내리는 분산화음
a = track();
chords.forEach(([, c], bar) => [0, 1, 2, 1, 2, 1].forEach((k, i) => tone(a, bar * 3 + i / 2, hz(c[k] + 12), i ? 0.65 : 1, pluck, 1.6)));
save('S_Box_Comb', room(a, 0.5), 0.19);

// 4 바람개비: 마디마다 부풀었다 가라앉는 숨결 같은 화음
a = track();
chords.forEach(([, c], bar) => {
	const start = Math.round(bar * 3 * beat * R), n = Math.round(3 * beat * R), tail = Math.round(0.6 * R);
	for (let i = 0; i < n + tail; i++) {
		const t = i / R, env = Math.min(1, t / 0.6) * Math.min(1, (n + tail - i) / tail) * (0.75 + 0.25 * Math.sin(Math.PI * Math.min(1, i / n)));
		let s = 0;
		for (const m of c) for (const cents of [-0.06, 0.06]) { const f = hz(m + cents); s += Math.sin(2 * Math.PI * f * t) + 0.2 * Math.sin(4 * Math.PI * f * t); }
		a[(start + i) % N] += env * s;
	}
});
save('S_Box_Pad', room(a, 0.45), 0.13);

// 5 원판: 쿵 짝 짝
a = track();
chords.forEach(([b, c], bar) => {
	tone(a, bar * 3, hz(b + 12), 1, [[1, 1, 1.8], [2, 0.45, 3], [3, 0.12, 6]], 1.7, 0.006);
	for (const at of [1, 2]) for (const m of c) tone(a, bar * 3 + at, hz(m), 0.2, [[1, 1, 5], [2, 0.3, 8]], 0.6, 0.004);
});
save('S_Box_Bass', room(a, 0.25), 0.28);

// 6 인형: 멜로디. [음, 박 수]
a = track();
let at = 0;
for (const [m, len] of [
	[79, 1], [83, 1], [86, 1], [88, 2], [86, 1], [84, 1], [88, 1], [91, 1], [90, 2], [86, 1],
	[91, 1.5], [90, 0.5], [86, 1], [83, 2], [86, 1], [84, 1], [83, 1], [79, 1], [81, 3],
	[83, 1], [88, 1], [91, 1], [90, 2], [86, 1], [88, 1], [84, 1], [79, 1], [83, 2], [79, 1],
	[84, 1], [83, 0.5], [81, 0.5], [76, 1], [78, 1], [81, 1], [84, 1], [83, 1.5], [81, 0.5], [79, 1], [81, 2], [74, 1]]) {
	tone(a, at, hz(m), 1, pluck, Math.min(2.6, len * beat + 1.2), 0.002);
	at += len;
}
if (at !== BARS * 3) throw new Error('멜로디 길이가 맞지 않습니다: ' + at);
save('S_Box_Melody', room(a, 0.6), 0.29);

// 뚜껑이 열릴 때 한 번 훑어 올리는 소리
a = new Float64Array(R * 5);
[67, 71, 74, 79, 83, 86, 91, 95, 98].forEach((m, i) => tone(a, i * 0.13, hz(m), 0.55 + i * 0.05, pluck, 3.2));
save('S_Box_Chime', a, 0.42);

metronome('S_Box_Metronome', 3);

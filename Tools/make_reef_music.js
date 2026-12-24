// 산호초 큐브의 소리를 합성한다: node Tools/make_reef_music.js <출력 폴더>
// 햇빛이 비쳐 드는 얕은 바닷속이다. 모든 소리를 물에 잠긴 듯 둥글게 깎는다. 박자를 바꾸면 CoralReefComponent.cpp의 BeatSeconds도 바꾼다.
const BPM = 84, BARS = 12, beat = 60 / BPM;
const { R, hz, tone, room, save, track, metronome, breath, brush, song } = require('./nature_sound.js')(process.argv[2], beat, BARS * 4, 57);

// 높은 소리를 덜어 낸다. 두 바퀴 돌려서 처음과 끝을 잇는다. cut이 작을수록 깊다.
function sink(a, cut) {
	const k = 1 - Math.exp(-2 * Math.PI * cut / R), y = new Float64Array(a.length);
	let p = 0, q = 0;
	for (let i = 0; i < a.length * 2; i++) { p += k * (a[i % a.length] - p); q += k * (p - q); y[i % a.length] = q; }
	return y;
}
// 마디마다 [베이스, 네 음]. 내림마장조에 일곱째 음을 얹어 떠 있는 느낌을 낸다.
const Eb = [39, [63, 67, 70, 74]], Cm = [36, [63, 67, 70, 72]], Ab = [44, [63, 67, 68, 72]], Bb = [46, [62, 65, 70, 72]], Fm = [41, [63, 65, 68, 72]], Gm = [43, [62, 65, 67, 70]];
const chords = [Eb, Cm, Ab, Bb, Eb, Gm, Ab, Bb, Fm, Gm, Ab, Bb];
const mallet = [[1, 1, 3.2], [4, 0.22, 9], [9.2, 0.05, 20]], glass = [[1, 1, 1.6], [2.76, 0.12, 4], [5.4, 0.04, 8]], bass = [[1, 1, 1.5], [2, 0.3, 3], [3, 0.08, 6]], keys = [[1, 1, 1.9], [2, 0.3, 3], [3, 0.12, 5], [7, 0.05, 14]];
let a;

// 1 조개: 숨 쉬듯 이어지는 부드러운 건반
a = track();
chords.forEach(([, c], bar) => { for (const [t, i, g] of [[0, 0, 1], [0.5, 1, 0.7], [1, 2, 0.8], [1.5, 3, 0.95], [2.5, 2, 0.7], [3, 1, 0.75], [3.5, 2, 0.55]]) tone(a, bar * 4 + t, hz(c[bar % 2 ? 3 - i : i]), g, keys, 2.2, 0.008); });
save('S_Reef_Sway', room(sink(a, 1500), 0.5), 0.26);
// 2 해마: 박마다 까닥이는 낮은 줄. 불가사리와 둘만 새로 켜지므로 둘 다 정박을 짚는다.
a = track();
chords.forEach(([b], bar) => { const low = b < 39 ? b + 12 : b; for (const [t, m, g] of [[0, low, 1], [1, low + 12, 0.4], [2, low + 7, 0.75], [3, low + 12, 0.45]]) tone(a, bar * 4 + t, hz(m), g, bass, 1.7, 0.012); });
save('S_Reef_Drift', room(sink(a, 1200), 0.2), 0.36);
// 3 불가사리: 물 위에서 부서지는 햇빛 같은 유리 소리
a = track();
chords.forEach(([, c], bar) => { [[0, 3], [1, 1], [2, 2], [3, 3], [3.5, 1]].forEach(([t, i], k) => tone(a, bar * 4 + t, hz(c[i] + (k % 2 ? 24 : 12)), 0.6 - 0.07 * k, glass, 2.4, 0.01)); });
save('S_Reef_Glint', room(sink(a, 2600), 0.65), 0.12);
// 4 흰동가리: 산호 사이를 드나드는 나무 건반
a = track();
chords.forEach(([, c], bar) => { const run = bar % 2 ? [3, 2, 1, 2, 0, 1, 2, 3] : [0, 1, 2, 1, 3, 2, 1, 2]; run.forEach((i, k) => { tone(a, bar * 4 + k / 2, hz(c[i]), k % 2 ? 0.55 : 0.85, mallet, 0.9, 0.003); }); });
save('S_Reef_Dart', room(sink(a, 1900), 0.3), 0.2);
// 5 산호: 깊은 곳에서 부풀어 오르는 화음과 모래를 쓰는 물살
a = track();
chords.forEach(([, c], bar) => {
	for (const m of c) for (const cents of [-0.06, 0.06]) breath(a, bar * 4, m - 12 + cents, 4.7 * beat, 0.4, { overtones: 5, dull: 1.7, attack: 1.1, release: 1.2 });
	for (const t of [1, 3]) brush(a, bar * 4 + t, 0.22, 16, 0.25);
});
save('S_Reef_Swell', room(sink(a, 1000), 0.5), 0.2);
// 6 해파리: 멀리서 들리는 고래 노래 같은 멜로디
a = track();
song(a, [
	[70, 2], [74, 1], [75, 1], [79, 2.5], [77, 0.5], [75, 1], [72, 2], [75, 1], [79, 1], [77, 3], [0, 1],
	[79, 2], [75, 1], [74, 1], [70, 2.5], [72, 0.5], [74, 1], [75, 2], [79, 1], [80, 1], [77, 3], [0, 1],
	[80, 1.5], [79, 0.5], [77, 1], [75, 1], [74, 2], [70, 1], [74, 1], [75, 1.5], [77, 0.5], [79, 1], [75, 1], [74, 1], [72, 1], [70, 2]],
	(a, at, m, len) => breath(a, at, m, len * beat * 0.98, 1, { overtones: 3, dull: 2.3, attack: 0.12, release: 0.22, slide: len >= 1.5 ? -2 : -0.8, vibrato: len >= 1.5 ? 0.3 : 0.08, air: 0.15 }));
save('S_Reef_Song', room(sink(a, 2200), 0.6), 0.22);
// 산호 숲이 자랄 때: 물 위로 떠오르는 화음
a = new Float64Array(R * 6);
[39, 46, 51, 55, 58, 62, 63, 67, 70, 74, 75, 79, 82].forEach((m, i) => tone(a, i * 0.1 / beat, hz(m), 0.6 - i * 0.025, keys, 3.6, 0.006));
for (const m of [51, 58, 63, 67, 70, 74]) breath(a, 0.8 / beat, m, 4.8, 0.2, { overtones: 5, dull: 1.8, attack: 0.9, release: 2.4 });
for (const [t, m] of [[1.4, 87], [1.9, 91], [2.5, 94], [3.2, 98]]) tone(a, t / beat, hz(m), 0.24, glass, 2.6, 0.006);
save('S_Reef_Chime', a, 0.42);

metronome('S_Reef_Metronome', 4);

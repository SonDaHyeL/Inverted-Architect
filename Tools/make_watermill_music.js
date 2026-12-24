// 물레방아 큐브의 소리를 합성한다: node Tools/make_watermill_music.js <출력 폴더>
// 방앗간의 춤곡이다. 풀피리의 짧은 가락에서 시작해 손풍금의 멜로디가 마지막에 들어온다. 박자를 바꾸면 WatermillComponent.cpp의 BeatSeconds도 바꾼다.
const BPM = 100, BARS = 16, beat = 60 / BPM;
const { R, hz, tone, click, room, save, track, metronome, breath, drop, brush, song, strum } = require('./nature_sound.js')(process.argv[2], beat, BARS * 4, 17);

// 마디마다 [베이스, 화음]
const D = [38, [62, 66, 69]], G = [43, [62, 67, 71]], A = [45, [61, 64, 69]], Bm = [47, [62, 66, 71]], Em = [40, [64, 67, 71]], Fm = [42, [61, 66, 69]];
const chords = [D, G, D, A, Bm, G, A, D, G, D, Em, A, Bm, Fm, G, D];
const wood = [[1, 1, 9], [3.9, 0.35, 18], [9.4, 0.08, 32]], pluck = [[1, 1, 3.6], [2, 0.5, 5], [3, 0.25, 8], [4, 0.12, 12]], bass = [[1, 1, 4.5], [2, 0.5, 6], [3, 0.18, 9]], box = [[1, 1, 3], [3, 0.12, 6], [6.2, 0.1, 14]];

// 1 제비: 지저귀듯 오르내리는 풀피리
let a = track();
chords.forEach(([, c], bar) => {
	const n = bar % 4 === 3 ? [[0, c[2] + 12, 1.4], [2, c[1] + 12, 1.4]] : bar % 2 ? [[0, c[1] + 12, 0.45], [0.5, c[2] + 12, 0.45], [1, c[1] + 12, 0.9], [2.5, c[0] + 12, 0.45], [3, c[1] + 12, 0.9]] : [[0, c[0] + 12, 0.9], [1, c[1] + 12, 0.45], [1.5, c[2] + 12, 0.45], [2, c[2] + 12, 1.6]];
	for (const [t, m, l] of n) breath(a, bar * 4 + t, m, l * beat, 0.8, { overtones: 2, attack: 0.03, slide: 1.2, vibrato: l > 1 ? 0.25 : 0, air: 0.35 });
	if (bar % 4 === 3) for (let i = 0; i < 4; i++) breath(a, bar * 4 + 3.3 + i * 0.15, 90 + (i % 2) * 3, 0.07, 0.3, { overtones: 1, attack: 0.01, release: 0.03, slide: -4 });
	strum(a, bar * 4, c, 0.14, pluck, 1.2, 0.02);
});
save('S_Watermill_Chirp', room(a, 0.4), 0.18);
// 2 개구리: 개굴거리는 두 음의 베이스
a = track();
chords.forEach(([b, c], bar) => {
	const low = b > 43 ? b - 12 : b;
	for (const [t, m, g] of [[0, low, 1], [1.5, low + 12, 0.5], [2, low + 7, 0.9], [3, low, 0.6], [3.5, low + 12, 0.45]]) tone(a, bar * 4 + t, hz(m), g, bass, 0.45, 0.006);
	for (const t of bar % 2 ? [1, 3] : [1]) for (let i = 0; i < 5; i++) tone(a, bar * 4 + t + i * 0.055, hz(c[0] - 12 + i * 0.5), 0.2, [[1, 1, 30], [2, 0.8, 34], [3, 0.6, 38]], 0.07, 0.004);
});
save('S_Watermill_Croak', room(a, 0.16), 0.34);
// 3 오리: 물장구와 나무 건반
a = track();
chords.forEach(([, c], bar) => {
	[[0.5, 0], [1, 2], [1.5, 1], [2.5, 0], [3, 2], [3.5, 1]].forEach(([t, k], i) => tone(a, bar * 4 + t, hz(c[k] + 12), i % 3 ? 0.6 : 0.85, wood, 0.5));
	for (const t of [0, 2]) drop(a, bar * 4 + t, c[t ? 1 : 0] + 12, 0.35);
	for (const t of [1, 3]) brush(a, bar * 4 + t, 0.1, 22, 0.35);
});
save('S_Watermill_Paddle', room(a, 0.28), 0.2);
// 4 밀: 바람에 눕는 밀밭 같은 긴 화음
a = track();
chords.forEach(([b, c], bar) => {
	for (const m of [b > 43 ? b : b + 12, ...c]) for (const cents of [-0.06, 0.07]) breath(a, bar * 4, m + cents, 4.4 * beat, 0.34, { overtones: 6, dull: 1.6, attack: 0.5, release: 0.6, air: 0.08 });
	brush(a, bar * 4 + 1.2, 0.07, 1.8, 0.12, 0.9);
});
save('S_Watermill_Field', room(a, 0.35), 0.16);
// 5 바람개비: 팔랑팔랑 도는 상자 피아노
a = track();
chords.forEach(([, c], bar) => { const up = [c[0], c[1], c[2], c[0] + 12]; for (let i = 0; i < 16; i++) tone(a, bar * 4 + i / 4, hz(up[[0, 2, 1, 3][(i + (i >> 2)) % 4]] + 12), i % 4 ? 0.36 : 0.75, box, 0.9, 0.002); });
save('S_Watermill_Whirl', room(a, 0.45), 0.14);
// 6 물레바퀴: 손풍금의 멜로디. 바퀴가 삐걱이며 박자를 센다.
a = track();
const reed = (a, at, m, len) => { for (const cents of [-0.05, 0.06]) breath(a, at, m + cents, len * beat * 0.92, 0.5, { overtones: 9, dull: 1.15, attack: 0.025, release: 0.06, vibrato: len >= 1.5 ? 0.12 : 0 }); };
song(a, [
	[69, 1], [74, 0.5], [76, 0.5], [78, 1], [76, 0.5], [74, 0.5], [71, 1.5], [74, 0.5], [79, 2], [78, 1], [74, 0.5], [76, 0.5], [78, 1], [81, 1], [76, 3], [69, 1],
	[71, 1], [74, 0.5], [76, 0.5], [78, 1], [74, 1], [79, 1.5], [78, 0.5], [76, 1], [74, 1], [73, 1], [76, 1], [81, 1], [79, 0.5], [76, 0.5], [74, 3], [74, 1],
	[83, 1.5], [81, 0.5], [79, 1], [78, 1], [81, 1.5], [78, 0.5], [74, 2], [79, 1], [78, 0.5], [76, 0.5], [71, 1], [76, 1], [73, 1], [76, 1], [81, 2],
	[78, 1.5], [76, 0.5], [74, 1], [71, 1], [73, 1], [78, 1], [81, 1], [78, 1], [79, 1], [78, 0.5], [76, 0.5], [74, 1], [71, 1], [74, 4]], reed);
for (let t = 0; t < BARS * 4; t++) click(a, t, t % 2 ? 0.12 : 0.22, 60, 0.3, t % 2 ? 220 : 150, 0.8);
save('S_Watermill_Song', room(a, 0.3), 0.22);
// 바퀴가 돌기 시작할 때: 쏟아지는 물과 춤곡의 끝맺음
a = new Float64Array(R * 6);
[50, 57, 62, 66, 69, 74, 78, 81, 86, 90].forEach((m, i) => tone(a, i * 0.09 / beat, hz(m), 0.55, pluck, 2.8, 0.002));
for (const m of [38, 50, 57, 62, 66, 69]) breath(a, 0.9 / beat, m, 4.4, 0.17, { overtones: 7, dull: 1.4, attack: 0.35, release: 2 });
brush(a, 0.3 / beat, 0.16, 0.9, 0.3, 1.2);
for (const [t, m] of [[1.2, 74], [1.5, 78], [1.8, 81], [2.1, 86]]) tone(a, t / beat, hz(m + 12), 0.3, box, 2);
save('S_Watermill_Chime', a, 0.42);

metronome('S_Watermill_Metronome', 4);

// 연못 큐브의 소리를 합성한다: node Tools/make_pond_music.js <출력 폴더>
// 해 질 녘의 연못이다. 다섯 음만 쓰는 느린 곡이고, 대나무 피리의 멜로디가 마지막에 들어온다. 박자를 바꾸면 PondComponent.cpp의 BeatSeconds도 바꾼다.
const BPM = 76, BARS = 12, beat = 60 / BPM;
const { R, hz, tone, room, save, track, metronome, breath, drop, brush, song } = require('./nature_sound.js')(process.argv[2], beat, BARS * 4, 23);

// 마디마다 [베이스, 세 음]. 라 단조의 다섯 음(라 도 레 미 솔)만 쓴다.
const Am = [45, [64, 69, 72]], C = [48, [64, 67, 72]], D = [50, [62, 69, 74]], Em = [40, [64, 67, 71]], F = [41, [65, 69, 72]], G = [43, [62, 67, 74]];
const chords = [Am, C, D, Am, F, C, G, Am, F, G, Em, Am];
const zither = [[1, 1, 2.6], [2, 0.6, 3.6], [3, 0.35, 5], [4, 0.2, 7], [5, 0.12, 9], [7, 0.05, 14]], glass = [[1, 1, 1.8], [2.76, 0.18, 4], [5.4, 0.08, 8]], bass = [[1, 1, 1.8], [2, 0.4, 3], [3, 0.1, 6]], bamboo = [[1, 1, 15], [2.7, 0.3, 26]];

// 1 연잎: 드문드문 뜯는 가야금과 잎에 구르는 물방울
let a = track();
chords.forEach(([b, c], bar) => {
	const line = bar % 2 ? [[0, c[2], 1], [1, c[1], 0.7], [1.5, c[2], 0.6], [2.5, c[0], 0.8], [3.5, c[1], 0.5]] : [[0, c[0], 1], [0.5, c[1], 0.7], [1, c[2], 0.9], [2.5, c[1], 0.7], [3, c[0], 0.6]];
	tone(a, bar * 4, hz(b + (b < 45 ? 12 : 0)), 0.7, zither, 2.6, 0.003);
	for (const [t, m, g] of line) tone(a, bar * 4 + t, hz(m), g, zither, 1.9, 0.003);
	for (const [t, m] of [[1.75, 88], [3.25, bar % 2 ? 91 : 84]]) drop(a, bar * 4 + t, m, 0.28);
});
save('S_Pond_Dew', room(a, 0.4), 0.2);
// 2 부들: 갈대밭을 지나는 바람
a = track();
chords.forEach(([, c], bar) => {
	for (const m of [c[0] - 12, c[1] - 12, c[2] - 12]) for (const cents of [-0.05, 0.06]) breath(a, bar * 4, m + cents, 4.6 * beat, 0.4, { overtones: 4, dull: 2, attack: 1, release: 1.1, air: 0.2 });
	brush(a, bar * 4 + (bar % 2 ? 1.4 : 0.3), 0.1, 1.3, 0.1, 1.2);
});
save('S_Pond_Reeds', room(a, 0.45), 0.17);
// 3 달팽이: 느릿한 낮은 줄과 대나무 물받이
a = track();
chords.forEach(([b, c], bar) => {
	const low = b > 45 ? b - 12 : b;
	tone(a, bar * 4, hz(low), 1, bass, 2.4, 0.01); tone(a, bar * 4 + 2.5, hz(low + 7), 0.6, bass, 1.3, 0.01);
	tone(a, bar * 4 + 2, hz(57), 0.4, bamboo, 0.4); if (bar % 4 === 3) { tone(a, bar * 4 + 3, hz(62), 0.35, bamboo, 0.4); tone(a, bar * 4 + 3.5, hz(62), 0.2, bamboo, 0.4); }
});
save('S_Pond_Stroll', room(a, 0.25), 0.34);
// 4 잉어: 물결처럼 오르내리는 유리 소리
a = track();
chords.forEach(([, c], bar) => { const run = [c[0], c[1], c[2], c[0] + 12, c[2], c[1] + 12, c[0] + 12, c[2]]; run.forEach((m, i) => tone(a, bar * 4 + i / 2 + 0.25, hz(m + 12), 0.5 + 0.25 * Math.sin(i * 0.8), glass, 1.8, 0.012)); });
save('S_Pond_Shoal', room(a, 0.55), 0.13);
// 5 잠자리: 잘게 떨다 멈추는 날개
a = track();
chords.forEach(([, c], bar) => {
	for (const [t, m] of [[0.5, c[2]], [2.5, c[1] + 12]]) for (let i = 0; i < 6; i++) tone(a, bar * 4 + t + i / 8, hz(m + 12), 0.24 + 0.08 * i, zither, 0.4, 0.002);
	for (let i = 0; i < 8; i++) brush(a, bar * 4 + i / 2, i % 2 ? 0.07 : 0.03, 45);
});
save('S_Pond_Skim', room(a, 0.4), 0.13);
// 6 연꽃: 대나무 피리의 노래
a = track();
song(a, [
	[69, 1.5], [72, 0.5], [76, 2], [79, 1], [76, 0.5], [74, 0.5], [72, 2], [74, 1.5], [76, 0.5], [74, 1], [72, 1], [69, 3], [0, 1],
	[72, 1.5], [74, 0.5], [77, 1], [76, 1], [76, 1], [79, 1], [84, 2], [83, 1], [79, 1], [74, 2], [76, 3], [0, 1],
	[81, 1.5], [79, 0.5], [77, 1], [72, 1], [74, 1.5], [79, 0.5], [83, 2], [79, 1], [76, 1], [74, 0.5], [71, 0.5], [74, 1], [69, 4]],
	(a, at, m, len) => breath(a, at, m, len * beat * 0.97, 1, { overtones: 4, dull: 2.1, attack: 0.09, release: 0.16, slide: len >= 1.5 ? -1.6 : -0.5, vibrato: len >= 1.5 ? 0.35 : 0.06, air: 0.6 }));
save('S_Pond_Song', room(a, 0.55), 0.22);
// 연꽃이 필 때: 물에서 떠오르는 화음과 종
a = new Float64Array(R * 6);
[45, 52, 57, 60, 64, 69, 72, 76, 81, 84, 88].forEach((m, i) => tone(a, i * 0.11 / beat, hz(m), 0.6 - i * 0.03, zither, 3.4, 0.003));
for (const m of [45, 57, 64, 69, 72]) breath(a, 0.8 / beat, m, 4.8, 0.2, { overtones: 5, dull: 1.8, attack: 0.9, release: 2.4 });
for (const [t, m] of [[1.4, 88], [1.9, 91], [2.5, 96], [3.2, 93]]) tone(a, t / beat, hz(m), 0.26, glass, 2.6, 0.004);
save('S_Pond_Chime', a, 0.42);

metronome('S_Pond_Metronome', 4);

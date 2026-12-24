// 큰 나무 큐브의 소리를 합성한다: node Tools/make_tree_music.js <출력 폴더>
// 숲의 옛이야기이다. 첼레스타의 작은 물음에서 시작해 낮은 현의 멜로디가 마지막에 들어온다. 박자를 바꾸면 GreatTreeComponent.cpp의 BeatSeconds도 바꾼다.
const BPM = 88, BARS = 16, beat = 60 / BPM;
const { R, hz, tone, room, save, track, metronome, breath, brush, song } = require('./nature_sound.js')(process.argv[2], beat, BARS * 4, 41);

// 마디마다 [베이스, 화음]
const F = [41, [60, 65, 69]], C = [40, [60, 64, 67]], Dm = [38, [62, 65, 69]], Bb = [46, [62, 65, 70]], Gm = [43, [62, 67, 70]], Am = [45, [60, 64, 69]], C7 = [48, [64, 67, 70]];
const chords = [F, C, Dm, Bb, F, Gm, C7, F, Bb, F, Gm, Dm, Bb, Am, C7, F];
const bell = [[1, 1, 2.6], [4, 0.22, 7], [2, 0.3, 4]], pluck = [[1, 1, 3.4], [2, 0.5, 5], [3, 0.22, 8]], knock = [[1, 1, 34], [2.6, 0.7, 44], [5.1, 0.3, 60]], bass = [[1, 1, 3], [2, 0.5, 5], [3, 0.16, 8]], harp = [[1, 1, 2.4], [2, 0.45, 4], [3, 0.18, 7]];

// 1 도토리: 첼레스타의 짧은 물음과 대답
let a = track();
chords.forEach(([, c], bar) => {
	const n = bar % 2 ? [[0, c[2], 1], [1, c[1], 0.6], [2, c[0], 0.8], [3, c[1], 0.5]] : [[0, c[0], 1], [0.5, c[1], 0.7], [1, c[2], 0.9], [1.5, c[0] + 12, 0.7], [2.5, c[2], 0.7], [3.5, c[1], 0.45]];
	for (const [t, m, g] of n) tone(a, bar * 4 + t, hz(m + 12), g, bell, 1.6, 0.002);
	tone(a, bar * 4, hz(c[0]), 0.4, harp, 2, 0.003);
});
save('S_Tree_Acorn', room(a, 0.45), 0.18);
// 2 새잎: 산들거리는 하프
a = track();
chords.forEach(([b, c], bar) => [b + 12, c[0], c[1], c[2], c[0] + 12, c[2], c[1], c[0]].forEach((m, i) => tone(a, bar * 4 + i / 2, hz(m), i ? 0.6 : 0.95, harp, 1.7, 0.004)));
save('S_Tree_Rustle', room(a, 0.4), 0.19);
// 3 무당벌레: 아장아장 걷는 낮은 줄
a = track();
chords.forEach(([b, c], bar) => {
	[b, b + 7, b + 12, b + 7].forEach((m, i) => tone(a, bar * 4 + i, hz(m > 55 ? m - 12 : m), i ? 0.65 : 1, bass, 0.65, 0.006));
	if (bar % 2) tone(a, bar * 4 + 3.5, hz(b + 4), 0.4, bass, 0.35, 0.006);
	for (const t of [0.5, 1.5, 2.5, 3.5]) tone(a, bar * 4 + t, hz(c[2]), 0.13, pluck, 0.2);
});
save('S_Tree_March', room(a, 0.2), 0.33);
// 4 딱따구리: 나무를 두드리는 장단
a = track();
for (let bar = 0; bar < BARS; bar++) {
	for (const [t, m, g] of [[0, 67, 1], [1, 72, 0.6], [2, 67, 0.8], [3, 72, 0.6]]) tone(a, bar * 4 + t, hz(m), g, knock, 0.2, 0.001);
	const roll = bar % 4 === 3 ? 8 : bar % 2 ? 4 : 3;
	for (let i = 0; i < roll; i++) tone(a, bar * 4 + (roll === 8 ? 2 : 1.5) + i / 8, hz(79), 0.4 + 0.3 * i / roll, knock, 0.16, 0.001);
	for (const t of [0.5, 2.5]) brush(a, bar * 4 + t, 0.05, 30, 0.6);
}
save('S_Tree_Knock', room(a, 0.35), 0.2);
// 5 꽃망울: 부풀어 오르는 따뜻한 화음
a = track();
chords.forEach(([b, c], bar) => { for (const m of [b > 43 ? b : b + 12, ...c, c[1] + 12]) for (const cents of [-0.07, 0, 0.07]) breath(a, bar * 4, m + cents, 4.5 * beat, 0.24, { overtones: 7, dull: 1.7, attack: 0.7, release: 0.9 }); });
save('S_Tree_Bloom', room(a, 0.4), 0.16);
// 6 열매: 첼로와 피리가 옥타브로 부르는 노래
a = track();
song(a, [
	[69, 1.5], [70, 0.5], [72, 2], [67, 1], [64, 1], [67, 2], [65, 1.5], [67, 0.5], [69, 1], [74, 1], [70, 3], [69, 0.5], [67, 0.5],
	[69, 1], [72, 1], [77, 2], [74, 1.5], [72, 0.5], [70, 1], [67, 1], [70, 1], [69, 0.5], [67, 0.5], [64, 1], [67, 1], [65, 3], [65, 1],
	[74, 1.5], [72, 0.5], [70, 1], [74, 1], [72, 1], [69, 1], [65, 1], [72, 1], [70, 1.5], [69, 0.5], [67, 1], [70, 1], [69, 2], [65, 1], [69, 1],
	[77, 1.5], [74, 0.5], [70, 1], [74, 1], [76, 1], [72, 1], [69, 2], [70, 1], [72, 0.5], [70, 0.5], [67, 1], [64, 1], [65, 4]],
	(a, at, m, len) => { const s = len * beat * 0.98; for (const cents of [-0.04, 0.05]) breath(a, at, m - 12 + cents, s, 0.5, { overtones: 10, dull: 1.35, attack: 0.07, release: 0.12, vibrato: len >= 1 ? 0.18 : 0 }); breath(a, at, m, s, 0.35, { overtones: 3, attack: 0.06, vibrato: len >= 1 ? 0.12 : 0, air: 0.3 }); });
save('S_Tree_Song', room(a, 0.45), 0.23);
// 우듬지가 펼쳐질 때: 낮은 데서 자라 오르는 화음과 새소리
a = new Float64Array(R * 6);
[41, 48, 53, 57, 60, 65, 69, 72, 77, 81, 84, 89].forEach((m, i) => tone(a, i * 0.1 / beat, hz(m), 0.6 - i * 0.03, harp, 3.2, 0.003));
for (const m of [29, 41, 53, 57, 60, 65]) breath(a, 0.4 / beat, m, 5, 0.2, { overtones: 7, dull: 1.5, attack: 1, release: 2.4 });
for (const [t, m] of [[1.8, 96], [1.95, 99], [2.1, 96], [3, 101], [3.12, 98], [3.24, 101]]) breath(a, t / beat, m, 0.1, 0.14, { overtones: 1, attack: 0.02, release: 0.05, slide: -5 });
save('S_Tree_Chime', a, 0.42);

metronome('S_Tree_Metronome', 4);

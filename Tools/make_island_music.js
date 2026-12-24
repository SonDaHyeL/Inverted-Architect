// 폭포섬 큐브의 소리를 합성한다: node Tools/make_island_music.js <출력 폴더>
// 한낮의 섬 노래이다. 두드리는 쇠북에서 시작해 휘파람의 멜로디가 마지막에 들어온다. 박자를 바꾸면 WaterfallIslandComponent.cpp의 BeatSeconds도 바꾼다.
const BPM = 112, BARS = 16, beat = 60 / BPM;
const { R, hz, tone, room, save, track, metronome, breath, brush, song, strum } = require('./nature_sound.js')(process.argv[2], beat, BARS * 4, 57);

// 마디마다 [베이스, 화음]
const C = [48, [64, 67, 72]], F = [41, [65, 69, 72]], G = [43, [62, 67, 71]], Am = [45, [64, 69, 72]], Dm = [50, [62, 65, 69]], G7 = [43, [65, 67, 71]], Em = [40, [64, 67, 71]];
const chords = [C, F, G, C, Am, F, G7, C, F, C, Dm, G, F, Em, G7, C];
const pan = [[1, 1, 4], [2, 0.55, 5], [3, 0.3, 8], [4.03, 0.16, 11], [5.9, 0.05, 18]], uke = [[1, 1, 6], [2, 0.6, 8], [3, 0.35, 11], [4, 0.15, 15]], bass = [[1, 1, 4.6], [2, 0.45, 7], [3, 0.12, 10]], wood = [[1, 1, 10], [3.93, 0.35, 20]], glass = [[1, 1, 2.4], [2.7, 0.15, 6]];

// 1 소라: 엇박으로 구르는 쇠북
let a = track();
chords.forEach(([, c], bar) => {
	const n = bar % 2 ? [[0, c[2], 1], [0.75, c[1], 0.7], [1.5, c[2], 0.8], [2, c[0] + 12, 0.8], [3, c[1], 0.7]] : [[0, c[0], 1], [0.75, c[1], 0.7], [1.5, c[2], 0.85], [2.5, c[1], 0.7], [3, c[2], 0.8], [3.5, c[1], 0.5]];
	for (const [t, m, g] of n) { tone(a, bar * 4 + t, hz(m), g, pan, 0.9, 0.004); tone(a, bar * 4 + t, hz(m + 0.06), g * 0.5, pan, 0.9, 0.004); }
	brush(a, bar * 4, 0.05, 1.6, 0.08, 1);
});
save('S_Island_Pan', room(a, 0.35), 0.2);
// 2 게: 옆걸음 치는 베이스와 딱딱이
a = track();
chords.forEach(([b], bar) => {
	const low = b > 45 ? b - 12 : b;
	for (const [t, m, g] of [[0, low, 1], [1.5, low + 7, 0.75], [2, low + 12, 0.8], [3, low + 7, 0.7]]) tone(a, bar * 4 + t, hz(m), g, bass, 0.5, 0.005);
	for (const t of [0, 0.75, 1.5, 2.5, 3]) tone(a, bar * 4 + t, hz(91), 0.12, [[1, 1, 40], [1.5, 0.6, 50]], 0.12, 0.001);
});
save('S_Island_Scuttle', room(a, 0.16), 0.33);
// 3 거북: 느긋한 나무 건반
a = track();
chords.forEach(([, c], bar) => { for (const [t, k] of [[0, 0], [1, 2], [2, 1], [2.5, 2], [3.5, 0]]) { tone(a, bar * 4 + t, hz(c[k]), 0.9, wood, 0.6); tone(a, bar * 4 + t, hz(c[k] - 12), 0.5, wood, 0.6); } });
save('S_Island_Drift', room(a, 0.3), 0.21);
// 4 갈매기: 바닷바람과 셰이커
a = track();
for (let bar = 0; bar < BARS; bar++) {
	for (let i = 0; i < 16; i++) brush(a, bar * 4 + i / 4, [0.2, 0.08, 0.13, 0.08][i % 4], 38);
	if (bar % 2 === 0) brush(a, bar * 4, 0.26, 0.9, 0.09, 1.9);
	if (bar % 4 === 2) for (const [t, m] of [[1, 88], [1.6, 86], [2.1, 84]]) breath(a, bar * 4 + t, m, 0.2, 0.12, { overtones: 4, dull: 1.2, attack: 0.04, release: 0.1, slide: -3 });
}
save('S_Island_Breeze', room(a, 0.3), 0.13);
// 5 히비스커스: 우쿨렐레
a = track();
chords.forEach(([, c], bar) => { const four = [c[1] - (c[1] > 67 ? 12 : 0), ...c]; for (const [t, g, up] of [[0, 1, 0], [1, 0.8, 0], [1.5, 0.5, 1], [2.5, 0.55, 1], [3, 0.85, 0], [3.5, 0.5, 1]]) strum(a, bar * 4 + t, up ? [...four].reverse() : four, 0.3 * g, uke, 0.55, 0.012); });
save('S_Island_Strum', room(a, 0.22), 0.2);
// 6 야자: 휘파람의 노래
a = track();
song(a, [
	[79, 1.5], [76, 0.5], [72, 1], [76, 1], [77, 1], [81, 1.5], [79, 0.5], [77, 1], [74, 1], [79, 1.5], [77, 0.5], [74, 1], [76, 3], [76, 1],
	[81, 1.5], [79, 0.5], [76, 1], [72, 1], [77, 1], [81, 1], [84, 2], [83, 1], [81, 0.5], [79, 0.5], [77, 1], [74, 1], [72, 3], [79, 1],
	[84, 1.5], [81, 0.5], [77, 1], [81, 1], [79, 1.5], [76, 0.5], [72, 2], [77, 1], [76, 0.5], [74, 0.5], [81, 1], [77, 1], [79, 3], [79, 1],
	[81, 1], [84, 1], [81, 0.5], [79, 0.5], [77, 1], [79, 1.5], [83, 0.5], [79, 2], [77, 1], [76, 0.5], [74, 0.5], [71, 1], [74, 1], [72, 4]],
	(a, at, m, len) => { breath(a, at, m, len * beat * 0.94, 1, { overtones: 2, dull: 3, attack: 0.04, slide: len >= 1.5 ? -1.4 : -0.5, vibrato: len >= 1.5 ? 0.3 : 0.05, air: 0.3 }); tone(a, at, hz(m), 0.35, pan, 0.8, 0.004); });
save('S_Island_Song', room(a, 0.4), 0.21);
// 폭포가 쏟아질 때: 물소리와 함께 올라가는 쇠북
a = new Float64Array(R * 6);
[48, 55, 60, 64, 67, 72, 76, 79, 84, 88, 91].forEach((m, i) => tone(a, i * 0.08 / beat, hz(m), 0.55, pan, 2.6, 0.003));
for (const m of [36, 48, 55, 60, 64, 67]) breath(a, 0.7 / beat, m, 4.6, 0.18, { overtones: 5, dull: 1.8, attack: 0.5, release: 2.2 });
brush(a, 0.2 / beat, 0.24, 0.8, 0.25, 1);
for (const [t, m] of [[1.3, 84], [1.55, 88], [1.8, 91], [2.05, 96]]) tone(a, t / beat, hz(m), 0.3, glass, 2.4, 0.003);
save('S_Island_Chime', a, 0.42);

metronome('S_Island_Metronome', 4);

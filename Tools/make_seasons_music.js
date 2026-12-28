// 사계절 큐브의 소리를 합성한다: node Tools/make_seasons_music.js <출력 폴더>
// 네 마디마다 계절이 바뀌는 노래이다. 봄은 밝게 시작해 여름에 가장 넓어지고, 가을은 단조로 저물고, 겨울은 고요하게 머물다 다시 봄으로 돌아간다. 박자를 바꾸면 SeasonsComponent.cpp의 BeatSeconds도 바꾼다.
const BPM = 92, BARS = 16, beat = 60 / BPM;
const { R, hz, tone, room, save, track, metronome, breath, drop, brush, song, strum } = require('./nature_sound.js')(process.argv[2], beat, BARS * 4, 71);

// 마디마다 [베이스, 화음]
const G = [43, [62, 67, 71]], C = [48, [64, 67, 72]], D = [50, [62, 66, 69]], Em = [40, [64, 67, 71]], Am = [45, [64, 69, 72]], Bm = [47, [62, 66, 71]], B7 = [47, [63, 66, 69]], D7 = [50, [60, 66, 69]], Cm = [48, [63, 67, 72]];
const chords = [G, D, C, G, C, D, Bm, Em, Am, Em, B7, Em, C, G, Cm, D7];
const box = [[1, 1, 5], [3, 0.22, 9], [5.4, 0.06, 16]], nylon = [[1, 1, 4.4], [2, 0.5, 6], [3, 0.26, 8], [4, 0.1, 11]], bass = [[1, 1, 3.4], [2, 0.4, 5.5], [3, 0.1, 8]], glass = [[1, 1, 1.9], [2.76, 0.2, 4.5], [5.4, 0.08, 9]], wood = [[1, 1, 11], [3.93, 0.3, 20]];

// 1 벚꽃: 꽃잎처럼 내려오는 오르골
let a = track();
chords.forEach(([, c], bar) => {
	const n = bar % 2 ? [[0, c[1] + 12, 0.9], [1, c[2], 0.7], [1.5, c[1], 0.6], [2, c[0] + 12, 0.8], [3, c[2], 0.65]] : [[0, c[2] + 12, 1], [0.5, c[1] + 12, 0.6], [1, c[0] + 12, 0.7], [2, c[2], 0.8], [2.5, c[1], 0.55], [3, c[2], 0.65]];
	for (const [t, m, g] of n) tone(a, bar * 4 + t, hz(m), g, box, 1.6, 0.003);
});
save('S_Seasons_Petal', room(a, 0.4), 0.2);
// 2 반딧불이: 여기저기서 깜빡이는 나무 건반과 풀벌레
a = track();
chords.forEach(([, c], bar) => {
	for (const [t, k, g] of [[0.5, 2, 0.7], [1.5, 1, 0.8], [2.5, 2, 0.75], [3.25, 0, 0.5], [3.5, 1, 0.8]]) tone(a, bar * 4 + t, hz(c[k] + 12), g, wood, 0.5, 0.002);
	for (let i = 0; i < 8; i++) brush(a, bar * 4 + i / 2, i % 2 ? 0.16 : 0.06, 42);
});
save('S_Seasons_Glow', room(a, 0.35), 0.17);
// 3 단풍: 나일론 기타
a = track();
chords.forEach(([b, c], bar) => {
	for (const [t, m, g] of [[0, b + 12 > 60 ? b : b + 12, 0.9], [0.5, c[0], 0.55], [1, c[1], 0.65], [1.5, c[2], 0.6], [2, c[0], 0.6], [2.5, c[1], 0.6], [3, c[2], 0.65], [3.5, c[1], 0.5]]) tone(a, bar * 4 + t, hz(m), g, nylon, 1.1, 0.004);
	if (bar % 4 === 0) strum(a, bar * 4, c, 0.28, nylon, 1.6, 0.03);
});
save('S_Seasons_Rustle', room(a, 0.26), 0.2);
// 4 새끼 곰: 숨 쉬듯 느린 베이스
a = track();
chords.forEach(([b], bar) => {
	const low = b > 45 ? b - 12 : b;
	for (const [t, m, g, l] of [[0, low, 1, 1.5], [2, low + 7, 0.6, 1], [3, low + 12, 0.55, 0.8]]) tone(a, bar * 4 + t, hz(m), g, bass, l * beat, 0.02);
	breath(a, bar * 4, low + 24, 1.9 * beat, 0.1, { overtones: 2, dull: 2.6, attack: 0.5, release: 0.6 });
});
save('S_Seasons_Doze', room(a, 0.18), 0.32);
// 5 눈꽃: 유리종과 얼음 물방울
a = track();
chords.forEach(([, c], bar) => {
	for (const [t, m, g] of [[0, c[2] + 12, 0.8], [2, c[1] + 24, 0.5]]) tone(a, bar * 4 + t, hz(m), g, glass, 2.6, 0.004);
	if (bar % 2) drop(a, bar * 4 + 3, c[0] + 24, 0.22);
	for (const m of c) breath(a, bar * 4, m, 3.8 * beat, 0.055, { overtones: 3, dull: 2.2, attack: 0.7, release: 0.9 });
});
save('S_Seasons_Frost', room(a, 0.5), 0.17);
// 6 흰 사슴: 네 계절을 지나는 피리의 노래
a = track();
song(a, [
	[74, 1.5], [71, 0.5], [67, 1], [71, 1], [69, 1.5], [66, 0.5], [69, 2], [72, 1], [76, 1], [74, 1], [72, 1], [71, 3], [74, 1],
	[79, 1.5], [76, 0.5], [79, 1], [84, 1], [81, 1.5], [78, 0.5], [74, 2], [78, 1], [81, 0.5], [78, 0.5], [74, 1], [71, 1], [76, 3], [74, 1],
	[72, 1.5], [76, 0.5], [81, 1], [76, 1], [79, 1.5], [76, 0.5], [71, 2], [75, 1], [78, 1], [81, 1], [78, 1], [76, 3], [0, 1],
	[79, 2], [76, 1], [72, 1], [74, 2], [71, 2], [72, 1], [75, 1], [79, 1], [75, 1], [74, 3], [74, 1]],
	(a, at, m, len) => { breath(a, at, m, len * beat * 0.95, 1, { overtones: 3, dull: 2.6, attack: 0.05, slide: len >= 1.5 ? -0.8 : -0.3, vibrato: len >= 1.5 ? 0.22 : 0.05, air: 0.4 }); tone(a, at, hz(m + 12), 0.16, box, 1.2, 0.004); });
save('S_Seasons_Song', room(a, 0.42), 0.21);
// 네 계절이 펼쳐질 때: 바람을 타고 오르는 종소리
a = new Float64Array(R * 7);
[43, 50, 55, 59, 62, 67, 71, 74, 79, 83, 86, 91].forEach((m, i) => tone(a, i / 8, hz(m), 0.5, box, 3, 0.003));
for (const m of [31, 43, 50, 55, 59, 62, 67]) breath(a, 1, m, 5.4, 0.17, { overtones: 5, dull: 1.9, attack: 0.8, release: 2.6 });
brush(a, 0, 0.2, 0.7, 0.12, 1.2);
for (const [t, m] of [[2, 86], [2.5, 91], [3, 88], [3.5, 95], [4, 98]]) tone(a, t, hz(m), 0.26, glass, 3, 0.003);
save('S_Seasons_Chime', a, 0.42);

metronome('S_Seasons_Metronome', 4);

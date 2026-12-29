// 로켓 큐브의 소리를 합성한다: node Tools/make_rocket_music.js <출력 폴더>
// 별 사이를 느긋하게 떠가는 둥근 전자음이다. 박자를 바꾸면 RocketComponent.cpp의 BeatSeconds도 바꾼다.
const BPM = 104, BARS = 12, beat = 60 / BPM;
const { R, hz, tone, room, save, track, metronome, breath, song } = require('./nature_sound.js')(process.argv[2], beat, BARS * 4, 57);

// 높은 소리를 덜어 낸다. 두 바퀴 돌려서 처음과 끝을 잇는다.
function soften(a, cut) {
	const k = 1 - Math.exp(-2 * Math.PI * cut / R), y = new Float64Array(a.length);
	let p = 0, q = 0;
	for (let i = 0; i < a.length * 2; i++) { p += k * (a[i % a.length] - p); q += k * (p - q); y[i % a.length] = q; }
	return y;
}
// 마디마다 [베이스, 네 음]. 바장조이다.
const F = [41, [60, 65, 69, 72]], C = [36, [60, 64, 67, 72]], Dm = [38, [62, 65, 69, 74]], Bb = [34, [62, 65, 70, 74]], Gm = [43, [62, 67, 70, 74]];
const chords = [F, C, Dm, Bb, F, C, Bb, C, Gm, Bb, F, C];
// 조금 어긋난 두 음이 겹쳐 물결친다.
const glass = [[1, 1, 2.2], [1.003, 0.6, 2], [2, 0.2, 4], [3, 0.06, 8]], pluck = [[1, 1, 5], [2, 0.35, 7], [3, 0.16, 10], [4, 0.07, 14]], round = [[1, 1, 2.4], [2, 0.35, 4], [3, 0.1, 8]], beep = [[1, 1, 9], [2, 0.08, 14]];
let a;

// 1 안테나: 멀리 보내는 신호. 두 번 울리고 메아리가 남는다.
a = track();
chords.forEach(([, c], bar) => { for (const [t, i, g] of [[0, 2, 1], [0.5, 3, 0.8], [1.5, 3, 0.3], [2, 2, 0.75], [2.5, 3, 0.55], [3.5, 3, 0.2]]) tone(a, bar * 4 + t, hz(c[i] + 12), g, beep, 0.7, 0.004); });
save('S_Rocket_Signal', room(soften(a, 3000), 0.6), 0.17);
// 2 둥근 창: 통통 떠다니는 베이스
a = track();
chords.forEach(([b], bar) => { for (const [t, m, g] of [[0, b, 1], [1.5, b + 12, 0.5], [2, b + 7, 0.8], [3, b + 12, 0.55], [3.5, b + 7, 0.4]]) tone(a, bar * 4 + t, hz(m), g, round, 1, 0.006); });
save('S_Rocket_Bass', room(soften(a, 1100), 0.15), 0.34);
// 3 부스터: 여덟 번씩 뛰는 화음
a = track();
chords.forEach(([, c], bar) => { for (let k = 0; k < 8; k++) for (const i of k % 2 ? [1, 3] : [0, 2]) tone(a, bar * 4 + k / 2, hz(c[i]), [1, 0.4, 0.7, 0.45, 0.9, 0.4, 0.7, 0.5][k], pluck, 0.7, 0.004); });
save('S_Rocket_Pulse', room(soften(a, 1900), 0.3), 0.17);
// 4 우주인: 반짝이며 오르내리는 별빛
a = track();
chords.forEach(([, c], bar) => { const run = bar % 2 ? [3, 2, 1, 0, 1, 2] : [0, 1, 2, 3, 2, 1]; run.forEach((i, k) => tone(a, bar * 4 + [0, 0.5, 1, 2, 2.5, 3][k], hz(c[i] + 12), k % 3 ? 0.55 : 0.9, glass, 1.6, 0.004)); });
save('S_Rocket_Stars', room(soften(a, 3200), 0.5), 0.15);
// 5 머리: 넓게 퍼지는 화음
a = track();
chords.forEach(([b, c], bar) => { for (const m of [b + 12, ...c]) for (const off of [-0.06, 0.06]) breath(a, bar * 4, m + off, 4.5 * beat, 0.4, { overtones: 6, dull: 1.7, attack: 0.35, release: 0.8 }); });
save('S_Rocket_Pad', room(soften(a, 1300), 0.5), 0.19);
// 6 엔진: 테레민처럼 미끄러지는 멜로디
a = track();
song(a, [
	[81, 1.5], [79, 0.5], [77, 1], [72, 1], [79, 1.5], [76, 0.5], [72, 2], [77, 1], [81, 1], [86, 1.5], [84, 0.5], [82, 3], [0, 1],
	[84, 1.5], [81, 0.5], [77, 1], [81, 1], [79, 1], [76, 1], [79, 1], [84, 1], [86, 1.5], [84, 0.5], [82, 1], [77, 1], [79, 3], [0, 1],
	[82, 1.5], [79, 0.5], [74, 2], [77, 1], [82, 1], [86, 1], [82, 1], [84, 1.5], [81, 0.5], [77, 1], [81, 1], [79, 3], [0, 1]],
	(a, t, m, len) => { tone(a, t, hz(m), 0.55, glass, Math.max(len * beat, 1.2), 0.004); breath(a, t, m, len * beat * 0.97, 0.5, { overtones: 3, dull: 2.2, attack: 0.03, release: 0.16, vibrato: len >= 1.5 ? 0.24 : 0.05, slide: -0.6 }); });
save('S_Rocket_Song', room(soften(a, 2700), 0.5), 0.2);
// 발사: 셋, 둘, 하나를 세고 화음이 솟아오른다. 세는 소리는 박자에 맞는다.
a = new Float64Array(Math.round(R * 6.5));
[72, 72, 72].forEach((m, i) => tone(a, i * 0.5, hz(m), 0.6, beep, 0.6, 0.004));
[65, 69, 72, 77, 81, 84, 89].forEach((m, i) => tone(a, 2 + i / 8, hz(m), 0.55 - i * 0.03, glass, 3, 0.004));
for (const m of [41, 53, 60, 65, 69, 72]) breath(a, 2, m, 4, 0.2, { overtones: 6, dull: 1.7, attack: 0.25, release: 2.4, slide: -5 });
save('S_Rocket_Chime', soften(a, 5000), 0.42);

metronome('S_Rocket_Metronome', 4);

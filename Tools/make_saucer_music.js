// 비행접시 큐브의 소리를 합성한다: node Tools/make_saucer_music.js <출력 폴더>
// 장난스럽게 통통 튀는 외계인의 노래이다. 박자를 바꾸면 SaucerComponent.cpp의 BeatSeconds도 바꾼다.
const BPM = 108, BARS = 12, beat = 60 / BPM;
const { R, hz, tone, room, save, track, metronome, breath, drop, song } = require('./nature_sound.js')(process.argv[2], beat, BARS * 4, 83);

// 높은 소리를 덜어 낸다. 두 바퀴 돌려서 처음과 끝을 잇는다.
function soften(a, cut) {
	const k = 1 - Math.exp(-2 * Math.PI * cut / R), y = new Float64Array(a.length);
	let p = 0, q = 0;
	for (let i = 0; i < a.length * 2; i++) { p += k * (a[i % a.length] - p); q += k * (p - q); y[i % a.length] = q; }
	return y;
}
// 마디마다 [베이스, 네 음]. 사장조이다.
const G = [43, [62, 67, 71, 74]], Em = [40, [64, 67, 71, 76]], C = [36, [60, 64, 67, 72]], D = [38, [62, 66, 69, 74]], B = [47, [63, 66, 71, 75]], Am = [45, [60, 64, 69, 72]];
const chords = [G, Em, C, D, G, B, Em, C, Am, D, G, D];
const glass = [[1, 1, 2.4], [1.004, 0.5, 2.2], [2, 0.2, 4], [3, 0.06, 8]], mallet = [[1, 1, 7], [3.9, 0.12, 22], [2, 0.2, 9]], round = [[1, 1, 3], [2, 0.35, 5], [3, 0.1, 9]];
let a;

// 1 외계인: 뾰롱뾰롱 말을 주고받는다.
a = track();
chords.forEach(([, c], bar) => { const say = bar % 2 ? [[0.5, 3], [1, 2], [2.5, 1], [3, 2]] : [[0, 2], [0.5, 3], [2, 3], [2.5, 2], [3.5, 3]]; say.forEach(([t, i], k) => { drop(a, bar * 4 + t, c[i] + 12, k % 2 ? 0.55 : 0.85); tone(a, bar * 4 + t, hz(c[i] + 12), 0.22, mallet, 0.5, 0.004); }); });
save('S_Saucer_Chatter', room(soften(a, 3000), 0.5), 0.17);
// 2 레버: 똑딱거리는 작은 건반
a = track();
chords.forEach(([, c], bar) => { for (let k = 0; k < 8; k++) tone(a, bar * 4 + k / 2, hz(c[[0, 2, 1, 2, 3, 2, 1, 2][k]]), k % 2 ? 0.5 : 0.85, mallet, 0.6, 0.003); });
save('S_Saucer_Tick', room(soften(a, 2400), 0.25), 0.18);
// 3 다리: 껑충거리는 베이스
a = track();
chords.forEach(([b], bar) => { for (const [t, m, g] of [[0, b, 1], [1, b + 7, 0.55], [1.5, b + 12, 0.45], [2, b, 0.85], [3, b + 7, 0.6], [3.5, b + 12, 0.4]]) tone(a, bar * 4 + t, hz(m), g, round, 0.8, 0.006); });
save('S_Saucer_Bass', room(soften(a, 1100), 0.15), 0.33);
// 4 안테나: 천천히 오르내리는 전파
a = track();
chords.forEach(([, c], bar) => { breath(a, bar * 4, c[2] + 12, 2.05 * beat, 0.55, { overtones: 2, dull: 2.4, attack: 0.12, release: 0.3, vibrato: 0.3, slide: -2 }); breath(a, bar * 4 + 2, c[1] + 12, 2.05 * beat, 0.5, { overtones: 2, dull: 2.4, attack: 0.12, release: 0.3, vibrato: 0.3, slide: 2 }); });
save('S_Saucer_Wave', room(soften(a, 2200), 0.55), 0.13);
// 5 돔: 유리잔처럼 맑게 번지는 화음
a = track();
chords.forEach(([b, c], bar) => { for (const m of [b + 12, ...c]) for (const off of [-0.05, 0.05]) breath(a, bar * 4, m + off, 4.5 * beat, 0.4, { overtones: 5, dull: 1.8, attack: 0.3, release: 0.8 }); tone(a, bar * 4, hz(c[3] + 12), 0.5, glass, 2, 0.004); });
save('S_Saucer_Pad', room(soften(a, 1500), 0.5), 0.18);
// 6 렌즈: 휘파람 같은 멜로디
a = track();
song(a, [
	[74, 1.5], [71, 0.5], [67, 2], [76, 1], [74, 1], [71, 2], [72, 1], [76, 1], [79, 1.5], [76, 0.5], [74, 3], [0, 1],
	[79, 1.5], [78, 0.5], [74, 1], [71, 1], [75, 1.5], [78, 0.5], [83, 2], [79, 1], [76, 1], [71, 2], [72, 1], [76, 1], [79, 2],
	[81, 1.5], [79, 0.5], [76, 1], [72, 1], [78, 1], [81, 1], [74, 2], [79, 1], [74, 1], [71, 1], [74, 1], [78, 1.5], [76, 0.5], [74, 1], [0, 1]],
	(a, t, m, len) => { breath(a, t, m, len * beat * 0.95, 0.7, { overtones: 3, dull: 2.5, attack: 0.03, release: 0.14, vibrato: len >= 1.5 ? 0.28 : 0.06, slide: -1.4 }); tone(a, t, hz(m), 0.32, glass, Math.max(len * beat, 1), 0.004); });
save('S_Saucer_Song', room(soften(a, 2800), 0.5), 0.2);
// 완성: 위잉 하고 떠올라 빛이 켜진다.
a = new Float64Array(Math.round(R * 6));
for (const m of [43, 55, 62, 67, 71, 74]) breath(a, 0, m, 4.6, 0.2, { overtones: 6, dull: 1.7, attack: 0.25, release: 2.4, slide: -5 });
[67, 71, 74, 79, 83, 86, 91].forEach((m, i) => { tone(a, 0.75 + i / 6, hz(m), 0.55 - i * 0.03, glass, 3, 0.004); drop(a, 0.75 + i / 6, m, 0.3); });
save('S_Saucer_Chime', soften(a, 5000), 0.42);

metronome('S_Saucer_Metronome', 4);

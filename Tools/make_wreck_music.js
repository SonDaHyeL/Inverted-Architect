// 난파선 큐브의 소리를 합성한다: node Tools/make_wreck_music.js <출력 폴더>
// 가라앉은 배에서 울리는 뱃노래이다. 뜯는 줄과 배의 종, 아코디언이 함께 부른다. 박자를 바꾸면 ShipwreckComponent.cpp의 BeatSeconds도 바꾼다.
const BPM = 84, BARS = 12, beat = 60 / BPM;
const { R, hz, tone, room, save, track, metronome, breath, song } = require('./nature_sound.js')(process.argv[2], beat, BARS * 4, 79);

// 높은 소리를 덜어 낸다. 두 바퀴 돌려서 처음과 끝을 잇는다. cut이 작을수록 깊다.
function sink(a, cut) {
	const k = 1 - Math.exp(-2 * Math.PI * cut / R), y = new Float64Array(a.length);
	let p = 0, q = 0;
	for (let i = 0; i < a.length * 2; i++) { p += k * (a[i % a.length] - p); q += k * (p - q); y[i % a.length] = q; }
	return y;
}
// 마디마다 [베이스, 네 음]. 레 단조이다.
const Dm = [38, [62, 65, 69, 74]], C = [36, [60, 64, 67, 72]], Bb = [46, [62, 65, 70, 74]], F = [41, [60, 65, 69, 72]], Gm = [43, [62, 67, 70, 74]], A = [45, [61, 64, 69, 73]];
const chords = [Dm, C, Dm, A, F, C, Gm, A, Dm, Bb, Gm, Dm];
const pluck = [[1, 1, 2.6], [2, 0.5, 4], [3, 0.24, 5.5], [4, 0.1, 8], [5, 0.05, 10]], bell = [[1, 1, 1.4], [2.02, 0.35, 2.2], [2.98, 0.2, 3.4], [4.2, 0.07, 6]], bass = [[1, 1, 1.6], [2, 0.4, 2.8], [3, 0.12, 5]], wood = [[1, 1, 9], [2.7, 0.3, 14], [4.1, 0.1, 20]];
let a;

// 1 키: 뱃노래의 뜯는 줄. 첫 박을 누르고 반 박으로 뒤따른다.
a = track();
chords.forEach(([, c], bar) => { [[0, 0, 1], [1, 2, 0.7], [1.5, 1, 0.5], [2, 3, 0.9], [3, 2, 0.7], [3.5, 1, 0.5]].forEach(([t, i, g]) => tone(a, bar * 4 + t, hz(c[i]), g, pluck, 1.6, 0.004)); });
save('S_Wreck_Strings', room(sink(a, 2000), 0.35), 0.26);
// 2 닻: 무거운 낮은 줄
a = track();
chords.forEach(([b], bar) => { for (const [t, m, g] of [[0, b, 1], [2, b + 7, 0.75], [3, b, 0.4]]) tone(a, bar * 4 + t, hz(m), g, bass, 1.8, 0.01); });
save('S_Wreck_Deep', room(sink(a, 1100), 0.2), 0.36);
// 3 나무통: 통을 두드리는 부드러운 나무 소리
a = track();
chords.forEach(([, c], bar) => { [[0, 0, 1], [1, 2, 0.6], [2, 0, 0.8], [2.5, 1, 0.5], [3, 2, 0.6]].forEach(([t, i, g]) => tone(a, bar * 4 + t, hz(c[i] - 12), g, wood, 0.7, 0.003)); });
save('S_Wreck_Wood', room(sink(a, 1800), 0.3), 0.24);
// 4 종: 마디마다 울리는 배의 종
a = track();
chords.forEach(([, c], bar) => { tone(a, bar * 4, hz(c[2] + 12), 0.9, bell, 3.2, 0.004); tone(a, bar * 4 + 2, hz(c[1] + 12), 0.6, bell, 2.8, 0.004); if (bar % 2) tone(a, bar * 4 + 3, hz(c[3] + 12), 0.5, bell, 2.4, 0.004); });
save('S_Wreck_Bell', room(sink(a, 2200), 0.5), 0.15);
// 5 열쇠: 멀리서 숨 쉬는 아코디언
a = track();
chords.forEach(([, c], bar) => { for (const m of c.slice(0, 3)) for (const cents of [-0.07, 0.07]) breath(a, bar * 4, m - 12 + cents, 4.2 * beat, 0.4, { overtones: 7, dull: 1.6, attack: 0.25, release: 0.5 }); });
save('S_Wreck_Squeeze', room(sink(a, 1300), 0.45), 0.2);
// 6 보물 상자: 휘파람과 줄이 함께 부르는 뱃노래
a = track();
song(a, [
	[74, 1.5], [76, 0.5], [77, 1], [74, 1], [72, 1.5], [74, 0.5], [76, 2], [74, 1], [69, 1], [77, 1], [76, 1], [73, 3], [0, 1],
	[77, 1.5], [79, 0.5], [81, 1], [77, 1], [79, 1.5], [77, 0.5], [76, 2], [74, 1], [70, 1], [79, 1], [77, 1], [76, 2], [73, 1], [0, 1],
	[74, 1], [77, 1], [81, 1.5], [79, 0.5], [77, 1], [74, 1], [70, 1], [74, 1], [79, 1], [77, 0.5], [76, 0.5], [74, 1], [73, 1], [74, 3], [0, 1]],
	(a, t, m, len) => { tone(a, t, hz(m), 0.7, pluck, Math.max(len * beat, 1.2), 0.004); breath(a, t, m, len * beat * 0.96, 0.4, { overtones: 3, dull: 2.2, attack: 0.05, release: 0.18, vibrato: len >= 1.5 ? 0.25 : 0.05, air: 0.12 }); });
save('S_Wreck_Song', room(sink(a, 2400), 0.5), 0.22);
// 상자가 열릴 때: 종이 울리고 금화가 반짝인다
a = new Float64Array(R * 6);
for (const [t, m, g] of [[0, 62, 0.8], [0.5, 69, 0.7], [1, 74, 0.8]]) tone(a, t / beat, hz(m), g, bell, 4, 0.004);
[74, 78, 81, 86, 90, 93, 98].forEach((m, i) => tone(a, (1.2 + i * 0.09) / beat, hz(m), 0.3 - i * 0.02, bell, 2.4, 0.003));
for (const m of [50, 57, 62, 66, 69]) breath(a, 1 / beat, m, 4.2, 0.2, { overtones: 6, dull: 1.7, attack: 0.5, release: 2.2 });
save('S_Wreck_Chime', a, 0.42);

metronome('S_Wreck_Metronome', 4);

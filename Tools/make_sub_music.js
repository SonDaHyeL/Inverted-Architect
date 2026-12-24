// 잠수함 큐브의 소리를 합성한다: node Tools/make_sub_music.js <출력 폴더>
// 깊은 바다를 미끄러지는 잠수함의 음파와 비브라폰이다. 박자를 바꾸면 SubmarineComponent.cpp의 BeatSeconds도 바꾼다.
const BPM = 100, BARS = 12, beat = 60 / BPM;
const { R, hz, tone, room, save, track, metronome, breath, song } = require('./nature_sound.js')(process.argv[2], beat, BARS * 4, 83);

// 높은 소리를 덜어 낸다. 두 바퀴 돌려서 처음과 끝을 잇는다. cut이 작을수록 깊다.
function sink(a, cut) {
	const k = 1 - Math.exp(-2 * Math.PI * cut / R), y = new Float64Array(a.length);
	let p = 0, q = 0;
	for (let i = 0; i < a.length * 2; i++) { p += k * (a[i % a.length] - p); q += k * (p - q); y[i % a.length] = q; }
	return y;
}
// 마디마다 [베이스, 네 음]. 다장조에서 넷째 음을 올린 화음(D)이 떠 있는 느낌을 준다.
const C = [36, [60, 64, 67, 71]], D = [38, [62, 66, 69, 72]], Em = [40, [59, 64, 67, 71]], G = [43, [59, 62, 67, 71]], Am = [45, [60, 64, 69, 72]], F = [41, [60, 65, 69, 72]];
const chords = [C, D, C, G, Am, D, F, G, Em, Am, D, G];
const vibe = [[1, 1, 1.5], [4, 0.24, 4], [9.2, 0.03, 12]], ping = [[1, 1, 1.3], [2, 0.12, 2.4]], bass = [[1, 1, 2], [2, 0.45, 3.4], [3, 0.18, 6]], tick = [[1, 1, 7], [3.9, 0.22, 14]];
let a;

// 1 밸브: 첫 박마다 퍼지는 음파
a = track();
chords.forEach(([, c], bar) => { tone(a, bar * 4, hz(c[2] + 12), 1, ping, 2.4, 0.006); tone(a, bar * 4 + 1, hz(c[2] + 12), 0.3, ping, 2, 0.006); tone(a, bar * 4 + 2, hz(c[1] + 12), 0.6, ping, 2, 0.006); });
save('S_Sub_Ping', room(sink(a, 2000), 0.55), 0.17);
// 2 어뢰: 통통 튀는 낮은 줄
a = track();
chords.forEach(([b], bar) => { for (const [t, m, g] of [[0, b, 1], [1, b + 12, 0.45], [2, b + 7, 0.8], [3, b + 12, 0.45], [3.5, b + 7, 0.4]]) tone(a, bar * 4 + t, hz(m), g, bass, 0.9, 0.006); });
save('S_Sub_Bass', room(sink(a, 1200), 0.15), 0.34);
// 3 둥근 창: 비브라폰
a = track();
chords.forEach(([, c], bar) => { [[0, [0, 2], 0.9], [1.5, [1, 3], 0.6], [2.5, [0, 2], 0.6], [3, [1, 3], 0.7]].forEach(([t, l, g]) => l.forEach(i => tone(a, bar * 4 + t, hz(c[i]), g, vibe, 1.8, 0.004))); });
save('S_Sub_Vibes', room(sink(a, 2300), 0.4), 0.2);
// 4 압력계: 째깍이며 굴러가는 작은 톱니
a = track();
chords.forEach(([, c], bar) => { const run = bar % 2 ? [3, 2, 1, 2, 0, 2, 1, 2] : [0, 1, 2, 3, 2, 1, 2, 3]; run.forEach((i, k) => tone(a, bar * 4 + k / 2, hz(c[i] + 12), k % 2 ? 0.45 : 0.75, tick, 0.6, 0.003)); });
save('S_Sub_Gears', room(sink(a, 2400), 0.3), 0.14);
// 5 드릴: 물속을 울리는 넓은 화음
a = track();
chords.forEach(([, c], bar) => { for (const m of c) for (const cents of [-0.05, 0.05]) breath(a, bar * 4, m - 12 + cents, 4.6 * beat, 0.4, { overtones: 5, dull: 1.8, attack: 0.6, release: 0.9 }); });
save('S_Sub_Pad', room(sink(a, 1100), 0.5), 0.19);
// 6 프로펠러: 느긋한 멜로디
a = track();
song(a, [
	[79, 1.5], [76, 0.5], [71, 1], [74, 1], [78, 1.5], [76, 0.5], [74, 2], [76, 1], [79, 1], [83, 1.5], [81, 0.5], [79, 3], [0, 1],
	[81, 1], [84, 1], [83, 0.5], [81, 0.5], [76, 1], [78, 1.5], [81, 0.5], [74, 2], [77, 1], [81, 1], [84, 1], [81, 1], [79, 1.5], [74, 0.5], [71, 1], [0, 1],
	[76, 1.5], [79, 0.5], [83, 2], [81, 1], [76, 1], [72, 1], [76, 1], [78, 1.5], [81, 0.5], [78, 1], [74, 1], [79, 3], [0, 1]],
	(a, t, m, len) => { tone(a, t, hz(m), 0.8, vibe, Math.max(len * beat, 1.4), 0.004); breath(a, t, m, len * beat * 0.96, 0.32, { overtones: 3, dull: 2.4, attack: 0.05, release: 0.2, vibrato: len >= 1.5 ? 0.2 : 0.04, air: 0.08 }); });
save('S_Sub_Song', room(sink(a, 2500), 0.5), 0.21);
// 출항: 음파가 두 번 울리고 화음이 떠오른다
a = new Float64Array(R * 6);
for (const [t, g] of [[0, 0.9], [0.45, 0.4], [0.9, 0.9], [1.35, 0.4]]) tone(a, t / beat, hz(83), g, ping, 2.4, 0.005);
[60, 64, 67, 71, 74, 79, 83].forEach((m, i) => tone(a, (1.7 + i * 0.1) / beat, hz(m), 0.45 - i * 0.03, vibe, 3.2, 0.004));
for (const m of [48, 55, 60, 64, 67, 71]) breath(a, 1.7 / beat, m, 3.6, 0.18, { overtones: 5, dull: 1.8, attack: 0.6, release: 2 });
save('S_Sub_Chime', a, 0.42);

metronome('S_Sub_Metronome', 4);

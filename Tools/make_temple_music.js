// 해저 신전 큐브의 소리를 합성한다: node Tools/make_temple_music.js <출력 폴더>
// 물에 잠긴 신전에서 울리는 옛 노래이다. 리라가 물결치고 갈대 피리가 부른다. 박자를 바꾸면 SeaTempleComponent.cpp의 BeatSeconds도 바꾼다.
const BPM = 80, BARS = 12, beat = 60 / BPM;
const { R, hz, tone, room, save, track, metronome, breath, song } = require('./nature_sound.js')(process.argv[2], beat, BARS * 4, 97);

// 높은 소리를 덜어 낸다. 두 바퀴 돌려서 처음과 끝을 잇는다. cut이 작을수록 깊다.
function sink(a, cut) {
	const k = 1 - Math.exp(-2 * Math.PI * cut / R), y = new Float64Array(a.length);
	let p = 0, q = 0;
	for (let i = 0; i < a.length * 2; i++) { p += k * (a[i % a.length] - p); q += k * (p - q); y[i % a.length] = q; }
	return y;
}
// 마디마다 [베이스, 네 음]. 라 도리아 선법이라 단조이면서도 밝다.
const Am = [45, [64, 69, 72, 76]], D = [38, [62, 66, 69, 74]], G = [43, [62, 67, 71, 74]], Em = [40, [64, 67, 71, 76]], C = [48, [64, 67, 72, 76]];
const chords = [Am, D, Am, G, C, G, D, Em, Am, D, G, Am];
const lyre = [[1, 1, 2.2], [2, 0.5, 3.4], [3, 0.26, 5], [4, 0.1, 7], [6, 0.04, 10]], bell = [[1, 1, 1.5], [2.76, 0.14, 3.6], [5.4, 0.03, 8]], bass = [[1, 1, 1.2], [2, 0.36, 2.2], [3, 0.1, 4]], drum = [[1, 1, 6], [1.6, 0.35, 10], [2.3, 0.12, 16]];
let a;

// 1 항아리: 물결치는 리라
a = track();
chords.forEach(([, c], bar) => { [[0, 0, 1], [0.5, 1, 0.55], [1, 2, 0.75], [1.5, 3, 0.6], [2, 2, 0.85], [2.5, 1, 0.5], [3, 3, 0.7], [3.5, 2, 0.45]].forEach(([t, i, g]) => tone(a, bar * 4 + t, hz(c[i]), g, lyre, 2, 0.004)); });
save('S_Temple_Lyre', room(sink(a, 2000), 0.45), 0.25);
// 2 월계관: 신전 바닥을 울리는 낮은 줄
a = track();
chords.forEach(([b], bar) => { for (const [t, m, g] of [[0, b, 1], [1.5, b, 0.45], [2, b + 7, 0.75]]) tone(a, bar * 4 + t, hz(m > 45 ? m - 12 : m), g, bass, 2.4, 0.012); });
save('S_Temple_Deep', room(sink(a, 1000), 0.25), 0.36);
// 3 돌 물고기: 돌을 두드리는 둥근 종
a = track();
chords.forEach(([, c], bar) => { [[0, 2, 0.9], [1.5, 3, 0.55], [2, 1, 0.75], [3, 2, 0.5]].forEach(([t, i, g]) => tone(a, bar * 4 + t, hz(c[i] + 12), g, bell, 2.4, 0.004)); });
save('S_Temple_Bells', room(sink(a, 2200), 0.5), 0.15);
// 4 메달: 행진하는 작은북
a = track();
chords.forEach((_, bar) => { [[0, 50, 1], [1, 57, 0.5], [1.5, 57, 0.4], [2, 50, 0.8], [3, 57, 0.55], ...(bar % 4 === 3 ? [[3.5, 57, 0.45]] : [])].forEach(([t, m, g]) => tone(a, bar * 4 + t, hz(m), g, drum, 0.9, 0.003)); });
save('S_Temple_Drum', room(sink(a, 1200), 0.3), 0.3);
// 5 삼지창: 기둥 사이로 번지는 합창
a = track();
chords.forEach(([, c], bar) => { for (const m of c.slice(0, 3)) for (const cents of [-0.06, 0.06]) breath(a, bar * 4, m - 12 + cents, 4.2 * beat, 0.4, { overtones: 5, dull: 2, attack: 0.4, release: 0.7 }); });
save('S_Temple_Choir', room(sink(a, 1200), 0.55), 0.2);
// 6 보주: 갈대 피리와 리라가 함께 부르는 노래
a = track();
song(a, [
	[69, 1.5], [71, 0.5], [72, 1], [76, 1], [74, 1.5], [72, 0.5], [74, 2], [76, 1], [72, 1], [69, 1], [71, 1], [67, 3], [0, 1],
	[72, 1.5], [74, 0.5], [76, 1], [79, 1], [78, 1], [76, 1], [74, 2], [78, 1.5], [76, 0.5], [74, 1], [69, 1], [71, 3], [0, 1],
	[76, 1.5], [74, 0.5], [72, 1], [76, 1], [78, 1], [74, 1], [69, 2], [71, 1], [74, 1], [72, 1], [71, 1], [69, 3], [0, 1]],
	(a, t, m, len) => { breath(a, t, m, len * beat * 0.96, 0.55, { overtones: 5, dull: 2, attack: 0.05, release: 0.2, vibrato: len >= 1.5 ? 0.25 : 0.05, air: 0.14 }); tone(a, t, hz(m), 0.45, lyre, Math.max(len * beat, 1.4), 0.004); });
save('S_Temple_Song', room(sink(a, 2400), 0.5), 0.22);
// 보주가 켜질 때: 리라를 길게 훑고 종과 합창이 번진다
a = new Float64Array(R * 6);
[57, 62, 66, 69, 74, 78, 81, 86, 90].forEach((m, i) => tone(a, i / 8, hz(m), 0.6 - i * 0.03, lyre, 3, 0.004));
[86, 93, 98].forEach((m, i) => tone(a, 2 + i / 2, hz(m), 0.3, bell, 3, 0.004));
for (const m of [50, 57, 62, 66, 69]) breath(a, 1, m, 4.4, 0.2, { overtones: 5, dull: 1.8, attack: 0.6, release: 2.2 });
save('S_Temple_Chime', a, 0.42);

metronome('S_Temple_Metronome', 4);

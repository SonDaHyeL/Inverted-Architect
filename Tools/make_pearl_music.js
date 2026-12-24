// 진주조개 큐브의 소리를 합성한다: node Tools/make_pearl_music.js <출력 폴더>
// 물속의 보석함에서 울리는 첼레스타와 하프이다. 박자를 바꾸면 PearlClamComponent.cpp의 BeatSeconds도 바꾼다.
const BPM = 92, BARS = 12, beat = 60 / BPM;
const { R, hz, tone, room, save, track, metronome, breath, song } = require('./nature_sound.js')(process.argv[2], beat, BARS * 4, 73);

// 높은 소리를 덜어 낸다. 두 바퀴 돌려서 처음과 끝을 잇는다. cut이 작을수록 깊다.
function sink(a, cut) {
	const k = 1 - Math.exp(-2 * Math.PI * cut / R), y = new Float64Array(a.length);
	let p = 0, q = 0;
	for (let i = 0; i < a.length * 2; i++) { p += k * (a[i % a.length] - p); q += k * (p - q); y[i % a.length] = q; }
	return y;
}
// 마디마다 [베이스, 네 음]. 라장조에서 넷째 음을 올린 화음(E)을 섞어 자개처럼 어른거리게 한다.
const D = [38, [62, 66, 69, 73]], Bm = [47, [62, 66, 69, 71]], G = [43, [62, 66, 67, 71]], A = [45, [61, 64, 69, 71]], E = [40, [62, 64, 68, 71]], Fsm = [42, [61, 64, 66, 69]], Em = [40, [62, 64, 67, 71]];
const chords = [D, E, G, D, Bm, E, G, A, Fsm, Bm, Em, A];
const harp = [[1, 1, 2], [2, 0.4, 3.4], [3, 0.16, 5], [4, 0.06, 8]], celesta = [[1, 1, 2.2], [3, 0.1, 6], [4, 0.22, 5], [8, 0.03, 14]], glass = [[1, 1, 1.5], [2.76, 0.1, 4], [5.4, 0.03, 8]], bass = [[1, 1, 1.4], [2, 0.35, 2.8], [3, 0.1, 5]];
let a;

// 1 첫 면: 물결처럼 오르내리는 하프
a = track();
chords.forEach(([, c], bar) => { const wave = bar % 2 ? [3, 2, 1, 0, 1, 2] : [0, 1, 2, 3, 2, 1]; wave.forEach((i, k) => tone(a, bar * 4 + [0, 0.5, 1, 2, 2.5, 3][k], hz(c[i]), [1, 0.65, 0.8, 0.95, 0.6, 0.7][k], harp, 2, 0.005)); });
save('S_Pearl_Harp', room(sink(a, 1700), 0.45), 0.26);
// 2 낮은 줄. 첫 박과 셋째 박을 눌러 준다.
a = track();
chords.forEach(([b], bar) => { for (const [t, m, g] of [[0, b, 1], [2, b + 7, 0.7], [3, b + 12, 0.45]]) tone(a, bar * 4 + t, hz(m), g, bass, 1.9, 0.012); });
save('S_Pearl_Depth', room(sink(a, 1200), 0.2), 0.36);
// 3 박마다 반짝이는 첼레스타
a = track();
chords.forEach(([, c], bar) => { [[0, 0], [1, 2], [2, 1], [3, 3]].forEach(([t, i], k) => tone(a, bar * 4 + t, hz(c[i] + 12), k ? 0.65 : 0.9, celesta, 1.8, 0.004)); });
save('S_Pearl_Glimmer', room(sink(a, 2600), 0.5), 0.17);
// 4 반 박으로 굴러가는 작은 구슬
a = track();
chords.forEach(([, c], bar) => { const run = bar % 2 ? [0, 2, 1, 3, 2, 3, 1, 2] : [3, 1, 2, 0, 2, 1, 3, 2]; run.forEach((i, k) => tone(a, bar * 4 + k / 2, hz(c[i] + (k % 4 === 3 ? 24 : 12)), k % 2 ? 0.45 : 0.75, glass, 1.1, 0.004)); });
save('S_Pearl_Beads', room(sink(a, 2300), 0.4), 0.13);
// 5 멀리서 부르는 듯한 화음
a = track();
chords.forEach(([, c], bar) => { for (const m of c) for (const cents of [-0.05, 0.05]) breath(a, bar * 4, m - 12 + cents, 4.6 * beat, 0.4, { overtones: 5, dull: 1.8, attack: 0.9, release: 1.1 }); });
save('S_Pearl_Choir', room(sink(a, 1100), 0.55), 0.2);
// 6 진주: 첼레스타와 숨소리가 함께 부르는 멜로디
a = track();
song(a, [
	[78, 1.5], [81, 0.5], [85, 2], [83, 1], [80, 1], [76, 2], [79, 1], [78, 1], [74, 1], [71, 1], [78, 3], [0, 1],
	[74, 1], [78, 1], [83, 2], [80, 1.5], [83, 0.5], [88, 2], [86, 1], [83, 1], [79, 1], [78, 1], [76, 3], [0, 1],
	[81, 1.5], [78, 0.5], [76, 1], [73, 1], [74, 1], [78, 1], [83, 2], [79, 1], [78, 1], [76, 1], [74, 1], [73, 1], [76, 1], [81, 2]],
	(a, t, m, len) => { tone(a, t, hz(m), 0.8, celesta, Math.max(len * beat, 1.6), 0.004); breath(a, t, m - 12, len * beat * 0.98, 0.45, { overtones: 3, dull: 2.2, attack: 0.06, release: 0.2, vibrato: len >= 1.5 ? 0.25 : 0.05, air: 0.1 }); });
save('S_Pearl_Song', room(sink(a, 2400), 0.55), 0.22);
// 조개가 열릴 때: 하프를 훑어 올리고 진주가 울린다
a = new Float64Array(R * 6);
[38, 45, 50, 54, 57, 62, 66, 68, 69, 74, 78, 80, 81, 86].forEach((m, i) => tone(a, i * 0.075 / beat, hz(m), 0.6 - i * 0.02, harp, 3.4, 0.005));
for (const m of [50, 57, 62, 66, 69, 73]) breath(a, 0.9 / beat, m, 4.6, 0.18, { overtones: 5, dull: 1.8, attack: 0.8, release: 2.4 });
for (const [t, m] of [[1.2, 86], [1.65, 90], [2.1, 93], [2.8, 98]]) tone(a, t / beat, hz(m), 0.24, celesta, 2.8, 0.005);
save('S_Pearl_Chime', a, 0.42);

metronome('S_Pearl_Metronome', 4);

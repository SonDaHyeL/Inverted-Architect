// 고래 큐브의 소리를 합성한다: node Tools/make_whale_music.js <출력 폴더>
// 아주 넓은 바다의 하프와 합창이고, 멜로디는 미끄러지듯 이어지는 고래의 목소리이다. 박자를 바꾸면 WhaleComponent.cpp의 BeatSeconds도 바꾼다.
const BPM = 72, BARS = 12, beat = 60 / BPM;
const { R, hz, tone, room, save, track, metronome, breath, song } = require('./nature_sound.js')(process.argv[2], beat, BARS * 4, 89);

// 높은 소리를 덜어 낸다. 두 바퀴 돌려서 처음과 끝을 잇는다. cut이 작을수록 깊다.
function sink(a, cut) {
	const k = 1 - Math.exp(-2 * Math.PI * cut / R), y = new Float64Array(a.length);
	let p = 0, q = 0;
	for (let i = 0; i < a.length * 2; i++) { p += k * (a[i % a.length] - p); q += k * (p - q); y[i % a.length] = q; }
	return y;
}
// 고래의 목소리. 음에서 음으로 미끄러진다. from과 to는 음높이, 길이는 초이다. 트랙의 끝을 넘으면 처음으로 이어진다.
function call(a, at, from, to, seconds, gain) {
	const n = Math.floor(seconds * R), start = Math.floor(at * R);
	let phase = 0;
	for (let i = 0; i < n; i++) {
		const t = i / n, slide = Math.min(t / 0.35, 1), m = from + (to - from) * slide * slide * (3 - 2 * slide) + 0.22 * Math.sin(2 * Math.PI * 4.6 * i / R) * Math.min(t * 3, 1);
		phase += 2 * Math.PI * hz(m) / R;
		const swell = Math.pow(Math.sin(Math.PI * Math.min(t * 1.06, 1)), 0.7);
		a[(start + i) % a.length] += gain * swell * (Math.sin(phase) + 0.32 * Math.sin(phase * 2) + 0.12 * Math.sin(phase * 3) + 0.04 * Math.sin(phase * 4));
	}
}
// 마디마다 [베이스, 네 음]. 마장조이다.
const E = [40, [59, 64, 68, 71]], B = [35, [59, 63, 66, 71]], Cs = [37, [61, 64, 68, 73]], A = [45, [57, 61, 64, 69]], Fs = [42, [57, 61, 66, 69]], Gs = [44, [59, 63, 68, 71]];
const chords = [E, B, Cs, A, E, Gs, A, B, Cs, Gs, A, B];
const harp = [[1, 1, 1.8], [2, 0.4, 3], [3, 0.14, 4.6], [4, 0.05, 7]], bell = [[1, 1, 1.4], [2.76, 0.12, 3.6], [5.4, 0.03, 8]], bass = [[1, 1, 1.1], [2, 0.35, 2], [3, 0.1, 4]], drum = [[1, 1, 5], [1.6, 0.3, 9]];
let a;

// 1 거북: 물결치는 하프
a = track();
chords.forEach(([b, c], bar) => { [b + 12, c[0], c[1], c[2], c[3], c[2], c[1], c[0]].forEach((m, k) => tone(a, bar * 4 + k / 2, hz(m), [1, 0.6, 0.75, 0.6, 0.9, 0.6, 0.7, 0.5][k], harp, 2.4, 0.005)); });
save('S_Whale_Harp', room(sink(a, 1700), 0.5), 0.26);
// 2 돌고래: 깊은 바닥
a = track();
chords.forEach(([b], bar) => { for (const [t, m, g] of [[0, b, 1], [2, b + 7, 0.65]]) { tone(a, bar * 4 + t, hz(m), g, bass, 2.8, 0.015); } });
save('S_Whale_Deep', room(sink(a, 900), 0.25), 0.36);
// 3 복어: 방울처럼 둥근 종
a = track();
chords.forEach(([, c], bar) => { [[0, 3, 0.9], [1, 1, 0.6], [2, 2, 0.8], [3, 3, 0.55], [3.5, 2, 0.4]].forEach(([t, i, g]) => tone(a, bar * 4 + t, hz(c[i] + 12), g, bell, 2.2, 0.004)); });
save('S_Whale_Bells', room(sink(a, 2300), 0.55), 0.16);
// 4 가오리: 심장처럼 느린 북
a = track();
chords.forEach(([b], bar) => { for (const [t, g] of [[0, 1], [1.5, 0.45], [2, 0.7], [3.5, 0.4]]) tone(a, bar * 4 + t, hz(b + 5), g, drum, 0.9, 0.006); });
save('S_Whale_Pulse', room(sink(a, 700), 0.35), 0.3);
// 5 새끼 고래: 넓은 합창
a = track();
chords.forEach(([, c], bar) => { for (const m of c) for (const cents of [-0.06, 0.06]) breath(a, bar * 4, m + cents, 4.8 * beat, 0.4, { overtones: 5, dull: 1.8, attack: 0.9, release: 1.2 }); });
save('S_Whale_Choir', room(sink(a, 1300), 0.6), 0.2);
// 6 일각고래: 고래의 노래. 음마다 바로 앞의 음에서 미끄러져 온다.
a = track();
{
	let last = 68;
	song(a, [
		[71, 2], [76, 2], [75, 2], [71, 2], [73, 1], [76, 1], [80, 2], [78, 1], [76, 1], [73, 2],
		[71, 1], [76, 1], [83, 2], [80, 2], [78, 1], [75, 1], [76, 2], [73, 1], [76, 1], [75, 3], [0, 1],
		[80, 2], [76, 1], [73, 1], [75, 2], [71, 2], [73, 1], [76, 1], [81, 2], [78, 2], [75, 1], [0, 1]],
		(a, t, m, len) => { call(a, t * beat, last, m, len * beat * 1.12, 0.6); tone(a, t, hz(m), 0.35, harp, Math.max(len * beat, 1.6), 0.005); last = m; });
}
save('S_Whale_Song', room(sink(a, 2000), 0.6), 0.22);
// 바다가 펼쳐질 때: 어미 고래가 길게 부르고 새끼가 대답한다
a = new Float64Array(R * 7);
call(a, 0.1, 47, 59, 2.6, 0.6); call(a, 2.5, 66, 76, 1.3, 0.32); call(a, 3.6, 71, 68, 1.6, 0.28);
[52, 59, 64, 68, 71, 76, 80, 83, 88].forEach((m, i) => tone(a, (1 + i * 0.13) / beat, hz(m), 0.42 - i * 0.02, harp, 3.6, 0.005));
for (const m of [40, 52, 59, 64, 68, 71]) breath(a, 0.8 / beat, m, 5.2, 0.2, { overtones: 5, dull: 1.8, attack: 1, release: 2.6 });
save('S_Whale_Chime', a, 0.42);

metronome('S_Whale_Metronome', 4);

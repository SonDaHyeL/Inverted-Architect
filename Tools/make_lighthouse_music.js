// 등대 큐브의 소리를 합성한다: node Tools/make_lighthouse_music.js <출력 폴더>
// 바닷가의 왈츠이다. 파도에서 시작해 한 겹씩 커지고 피리의 멜로디가 마지막에 들어온다. 여섯 겹은 길이와 박자가 같다. 박자를 바꾸면 LighthouseComponent.cpp의 BeatSeconds도 바꾼다.
const BPM = 132, BARS = 24, beat = 60 / BPM;
const { R, hz, tone, room, save, track, metronome } = require('./sound.js')(process.argv[2], beat, BARS * 3), N = track().length;
let seed = 41;
const noise = () => { seed = (seed * 1103515245 + 12345) & 0x7fffffff; return seed / 0x3fffffff - 1; };

// 마디마다 [베이스, 화음]
const D = [38, [62, 66, 69]], A = [45, [61, 64, 69]], Bm = [47, [62, 66, 71]], G = [43, [62, 67, 71]], Fm = [42, [61, 66, 69]], Em = [40, [64, 67, 71]];
const chords = [D, A, Bm, G, D, G, A, D, Bm, Fm, G, D, G, D, Em, A, D, A, Bm, G, D, G, A, D];

// 밀려왔다 부서지는 파도. at은 박, 길이는 초이다.
function surf(a, at, seconds, gain) {
	const start = Math.round(at * beat * R), n = Math.round(seconds * R);
	let low = 0, slow = 0;
	for (let i = 0; i < n; i++) {
		const t = i / n, swell = t < 0.35 ? Math.pow(t / 0.35, 2) : Math.pow(1 - (t - 0.35) / 0.65, 1.7);
		low += (0.04 + 0.4 * swell) * (noise() - low); slow += 0.01 * (low - slow);
		a[(start + i) % a.length] += gain * (low - slow) * swell;
	}
}
// 떨리는 소리. 손풍금과 피리에 쓴다. at은 박 단위이다.
function reed(a, at, note, seconds, gain, { overtones = 6, dull = 1.2, vibrato = 0, attack = 0.03, release = 0.06, slide = 0, breath = 0 } = {}) {
	const start = Math.round(at * beat * R), n = Math.round(seconds * R);
	let phase = 0, low = 0;
	for (let i = 0; i < n; i++) {
		const t = i / R;
		phase += 2 * Math.PI * hz(note + slide * Math.exp(-t * 30) + vibrato * Math.sin(2 * Math.PI * 5.2 * t) * Math.min(1, t / 0.35)) / R;
		let s = 0;
		for (let k = 1; k <= overtones; k++) s += Math.sin(k * phase) / Math.pow(k, dull);
		low += 0.3 * (noise() - low);
		a[(start + i) % a.length] += gain * (s + breath * low) * Math.min(1, t / attack) * Math.min(1, (n - i) / (release * R));
	}
}

// 1 소라: 두 마디마다 밀려오는 파도
let a = track();
for (let i = 0; i < BARS / 2; i++) { surf(a, i * 6, 6.6 * beat, i % 2 ? 0.75 : 1); surf(a, i * 6 + 3.4, 3.4 * beat, 0.4); }
save('S_Lighthouse_Surf', room(a, 0.2), 0.2);

// 2 나침반: 한 마디에 여섯 번 뜯는 하프
a = track();
const harp = [[1, 1, 3.4], [2, 0.42, 5], [3, 0.16, 8], [4, 0.08, 12]];
chords.forEach(([, c], bar) => [c[0], c[1], c[2], c[0] + 12, c[2], c[1]].forEach((m, i) => tone(a, bar * 3 + i / 2, hz(m), i ? 0.6 : 1, harp, 1.3, 0.003)));
save('S_Lighthouse_Harp', room(a, 0.45), 0.2);

// 3 종: 마디의 첫 박에 하나, 네 마디마다 두 번 연달아 친다.
a = track();
const bell = [[1, 1, 1.5], [2.0, 0.5, 2.1], [2.76, 0.4, 3], [4.1, 0.22, 4.5], [5.4, 0.15, 7], [0.5, 0.35, 1.2]];
chords.forEach(([, c], bar) => {
	const m = [c[2], c[1]][bar % 2] + 12;
	tone(a, bar * 3, hz(m), 1, bell, 2.6, 0.002);
	if (bar % 4 === 3) { tone(a, bar * 3 + 1, hz(m), 0.6, bell, 1.8, 0.002); tone(a, bar * 3 + 1.5, hz(m), 0.75, bell, 1.8, 0.002); }
});
save('S_Lighthouse_Bell', room(a, 0.5), 0.19);

// 4 조타륜: 둘째, 셋째 박에 짧게 누르는 손풍금
a = track();
chords.forEach(([, c], bar) => {
	for (const m of c) for (const cents of [-0.07, 0.07]) {
		reed(a, bar * 3 + 1, m + cents, 0.62 * beat, 0.5, { dull: 1.0, release: 0.09 });
		reed(a, bar * 3 + 2, m + cents, 0.7 * beat, 0.42, { dull: 1.0, release: 0.1 });
		reed(a, bar * 3, m + cents, 2.9 * beat, 0.1, { dull: 1.5, attack: 0.15, release: 0.2 });
	}
});
save('S_Lighthouse_Concertina', room(a, 0.35), 0.2);

// 5 물고기: 첫 박의 베이스. 다음 마디로 건너가는 음을 하나씩 넣는다.
a = track();
const low = [[1, 1, 2.2], [2, 0.6, 3.6], [3, 0.24, 6], [4, 0.1, 10]];
chords.forEach(([b], bar) => {
	const to = chords[(bar + 1) % BARS][0];
	tone(a, bar * 3, hz(b), 1, low, 1.25, 0.006);
	if (bar % 2) tone(a, bar * 3 + 2, hz(to + (to > b ? -2 : 2)), 0.55, low, 0.45, 0.006);
	else tone(a, bar * 3 + 2, hz(b + 7), 0.45, low, 0.45, 0.006);
});
save('S_Lighthouse_Bass', room(a, 0.15), 0.36);

// 6 등불: 피리의 노래. [음, 박 수]
a = track();
let at = 0;
for (const [m, len] of [
	[74, 1], [78, 1], [81, 1], [81, 2], [79, 1], [78, 1.5], [76, 0.5], [74, 1], [71, 2], [74, 1], [78, 1], [78, 1], [81, 1], [83, 2], [81, 1], [79, 1], [76, 1], [73, 1], [74, 3],
	[83, 2], [83, 1], [81, 1], [78, 2], [79, 1], [83, 1], [86, 1], [81, 3], [83, 1.5], [81, 0.5], [79, 1], [78, 2], [74, 1], [76, 1], [79, 1], [83, 1], [81, 2], [79, 1],
	[78, 1], [81, 1], [86, 1], [85, 2], [81, 1], [83, 1.5], [81, 0.5], [78, 1], [79, 2], [74, 1], [78, 1], [78, 1], [81, 1], [83, 1], [81, 1], [79, 1], [76, 2], [73, 1], [74, 3]]) {
	reed(a, at, m, len * beat * 0.96, 1, { overtones: 3, dull: 2.2, slide: len >= 2 ? -0.8 : 0.5, vibrato: len >= 1.5 ? 0.22 : 0.05, breath: 0.35 });
	at += len;
}
if (at !== BARS * 3) throw new Error('멜로디 길이가 맞지 않습니다: ' + at);
save('S_Lighthouse_Whistle', room(a, 0.55), 0.24);

// 불이 켜질 때: 낮은 무적 소리 두 번과 파도
a = new Float64Array(R * 6);
for (const [from, seconds] of [[0, 1.3], [1.7, 2.2]]) {
	for (const [m, g] of [[38, 1], [45, 0.6], [50, 0.4]]) reed(a, from / beat, m, seconds, 0.4 * g, { overtones: 9, dull: 1.15, attack: 0.12, release: 0.5, slide: -1, breath: 0.4 });
}
surf(a, 0.6 / beat, 5, 0.9);
for (const [t, m] of [[0, 86], [0.45, 81], [0.9, 78]]) tone(a, t / beat, hz(m), 0.25, bell, 2.5, 0.002);
save('S_Lighthouse_Chime', a, 0.42);

metronome('S_Lighthouse_Metronome', 3);

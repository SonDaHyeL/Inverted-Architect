// 천구의 큐브의 소리를 합성한다: node Tools/make_globe_music.js <출력 폴더>
// 느린 밤의 노래이다. 드문 별소리에서 시작해 한 겹씩 넓어지고 달의 멜로디가 마지막에 들어온다. 여섯 겹은 길이와 박자가 같다. 박자를 바꾸면 CelestialGlobeComponent.cpp의 BeatSeconds도 바꾼다.
const BPM = 84, BARS = 16, beat = 60 / BPM;
const { R, hz, tone, room, save, track, metronome } = require('./sound.js')(process.argv[2], beat, BARS * 4);
let seed = 23;
const noise = () => { seed = (seed * 1103515245 + 12345) & 0x7fffffff; return seed / 0x3fffffff - 1; };

// 마디마다 [베이스, 화음]
const D = [38, [62, 66, 69, 73]], Bm = [35, [62, 66, 71, 74]], G = [43, [62, 66, 67, 71]], A = [45, [61, 64, 69, 71]], Fm = [42, [61, 64, 66, 69]], Em = [40, [62, 64, 67, 71]];
const chords = [D, Bm, G, A, D, Fm, G, A, Bm, G, D, Em, G, A, D, D];

// 천천히 부풀었다 가라앉는 소리. at은 박 단위이다.
function voice(a, at, note, seconds, gain, { overtones = 4, dull = 2, attack = 0.4, release = 0.6, vibrato = 0.08, slide = 0, breath = 0 } = {}) {
	const start = Math.round(at * beat * R), n = Math.round(seconds * R);
	let phase = 0, low = 0;
	for (let i = 0; i < n; i++) {
		const t = i / R;
		phase += 2 * Math.PI * hz(note + slide * Math.exp(-t * 14) + vibrato * Math.sin(2 * Math.PI * 4.8 * t) * Math.min(1, t / 0.6)) / R;
		let s = 0;
		for (let k = 1; k <= overtones; k++) s += Math.sin(k * phase) / Math.pow(k, dull);
		low += 0.2 * (noise() - low);
		a[(start + i) % a.length] += gain * (s + breath * low) * Math.min(1, t / attack) * Math.min(1, (n - i) / (release * R));
	}
}
const glass = [[1, 1, 2.6], [2.76, 0.3, 4.5], [5.4, 0.14, 8], [8.9, 0.05, 13]];
const pluck = [[1, 1, 3.6], [2, 0.5, 5], [3, 0.26, 7.5], [4, 0.12, 11], [5, 0.06, 15]];

// 1 별: 드문드문 반짝이는 유리 소리
let a = track();
chords.forEach(([, c], bar) => {
	tone(a, bar * 4, hz(c[2] + 12), 1, glass, 2.4, 0.003);
	tone(a, bar * 4 + 1.5, hz(c[3] + 12), 0.6, glass, 2, 0.003);
	if (bar % 2) tone(a, bar * 4 + 3, hz(c[1] + 24), 0.4, glass, 1.8, 0.003);
});
save('S_Globe_Stars', room(a, 0.6), 0.16);

// 2 해: 마디마다 밝아지는 따뜻한 화음
a = track();
chords.forEach(([, c], bar) => { for (const m of c) for (const cents of [-0.06, 0.06]) voice(a, bar * 4, m - 12 + cents, 4.6 * beat, 0.4, { attack: 1.1, release: 1.2, dull: 1.7, overtones: 6 }); });
save('S_Globe_Sun', room(a, 0.35), 0.17);

// 3 혜성: 두 마디마다 높은 곳에서 쏟아져 내리는 하프
a = track();
chords.forEach(([, c], bar) => {
	if (bar % 2) return;
	const fall = [c[2] + 24, c[1] + 24, c[0] + 24, c[3] + 12, c[2] + 12, c[1] + 12, c[0] + 12, c[3], c[2], c[1]];
	fall.forEach((m, i) => tone(a, bar * 4 + 4 + i * 0.25, hz(m), 0.9 - i * 0.06, pluck, 1.6, 0.003));
});
save('S_Globe_Comet', room(a, 0.55), 0.17);

// 4 토성: 낮게 도는 베이스
a = track();
const low = [[1, 1, 1.1], [2, 0.55, 1.8], [3, 0.2, 3.2], [4, 0.08, 5]];
chords.forEach(([b], bar) => { tone(a, bar * 4, hz(b), 1, low, 2.4, 0.012); tone(a, bar * 4 + 2.5, hz(b + 7), 0.45, low, 1.1, 0.012); });
save('S_Globe_Saturn', room(a, 0.2), 0.34);

// 5 화살: 여덟 번 튕기는 활시위. 둘째와 다섯째가 조금 세다.
a = track();
chords.forEach(([, c], bar) => [0, 2, 1, 3, 2, 1, 3, 2].forEach((k, i) => tone(a, bar * 4 + i / 2, hz(c[k]), i % 3 === 0 ? 1 : 0.62, pluck, 0.9, 0.002)));
save('S_Globe_Archer', room(a, 0.35), 0.18);

// 6 달: 멀리서 부르는 노래. [음, 박 수]
a = track();
let at = 0;
for (const [m, len] of [
	[78, 3], [76, 1], [74, 2], [71, 2], [74, 3], [71, 1], [73, 4],
	[78, 2], [81, 2], [81, 1], [78, 1], [76, 2], [79, 3], [78, 1], [76, 4],
	[78, 2], [83, 2], [81, 1], [79, 1], [78, 2], [81, 3], [78, 1], [79, 2], [76, 2],
	[74, 2], [79, 2], [78, 1], [76, 1], [73, 2], [74, 8]]) {
	voice(a, at, m, len * beat * 1.03, 1, { overtones: 3, dull: 2.6, attack: 0.09, release: 0.16, vibrato: len >= 2 ? 0.2 : 0.06, slide: -0.6, breath: 0.12 });
	at += len;
}
if (at !== BARS * 4) throw new Error('멜로디 길이가 맞지 않습니다: ' + at);
save('S_Globe_Moon', room(a, 0.65), 0.2);

// 별하늘이 펼쳐질 때: 위로 흩어지는 별소리와 넓은 화음
a = new Float64Array(R * 7);
[62, 66, 69, 74, 78, 81, 86, 90, 93, 98].forEach((m, i) => tone(a, i * 0.09 / beat, hz(m), 0.5 - i * 0.025, glass, 4, 0.002));
for (const [m, g] of [[38, 1], [50, 0.6], [57, 0.5], [62, 0.45], [66, 0.4], [69, 0.35]]) voice(a, 0.5 / beat, m, 5.6, 0.35 * g, { overtones: 6, dull: 1.7, attack: 0.9, release: 3 });
save('S_Globe_Chime', a, 0.42);

metronome('S_Globe_Metronome', 4);

// 증기 기관차 큐브의 소리를 합성한다: node Tools/make_train_music.js <출력 폴더>
// 들판을 달리는 기차 노래이다. 여섯 겹은 길이와 박자가 같다. 박자를 바꾸면 SteamTrainComponent.cpp의 BeatSeconds도 바꾼다.
const BPM = 126, BARS = 16, beat = 60 / BPM;
const { R, hz, tone, click, room, save, track, metronome } = require('./sound.js')(process.argv[2], beat, BARS * 4), N = track().length;
let seed = 23;
const noise = () => { seed = (seed * 1103515245 + 12345) & 0x7fffffff; return seed / 0x3fffffff - 1; };

// 마디마다 [베이스, 화음]: G G C G / G Em Am D / G G C G / C G D G
const G = [43, [67, 71, 74]], C = [48, [67, 72, 76]], D = [50, [66, 69, 74]], Em = [40, [67, 71, 76]], Am = [45, [69, 72, 76]];
const chords = [G, G, C, G, G, Em, Am, D, G, G, C, G, C, G, D, G];

// 증기가 뿜어져 나오는 소리. at은 초 단위이다.
function steam(a, at, seconds, gain, bright, attack = 0.012) {
	const start = Math.round(at * R), n = Math.round(seconds * R);
	let low = 0, slow = 0;
	for (let i = 0; i < n; i++) {
		const t = i / R;
		low += bright * (noise() - low); slow += 0.02 * (low - slow);
		a[(start + i) % a.length] += gain * (low - slow) * Math.min(1, t / attack) * Math.pow(1 - i / n, 1.8);
	}
}
// 리드가 떨리는 소리. 하모니카와 증기 오르간에 쓴다. at은 박 단위이다.
function reed(a, at, note, seconds, gain, { overtones = 7, dull = 1.1, vibrato = 0, attack = 0.03, release = 0.06, slide = 0, breath = 0 } = {}) {
	const start = Math.round(at * beat * R), n = Math.round(seconds * R);
	let phase = 0, low = 0;
	for (let i = 0; i < n; i++) {
		const t = i / R;
		phase += 2 * Math.PI * hz(note + slide * Math.exp(-t * 28) + vibrato * Math.sin(2 * Math.PI * 5.4 * t) * Math.min(1, t / 0.3)) / R;
		let s = 0;
		for (let k = 1; k <= overtones; k++) s += Math.sin(k * phase) / Math.pow(k, dull);
		low += 0.25 * (noise() - low);
		a[(start + i) % a.length] += gain * (s + breath * low) * Math.min(1, t / attack) * Math.min(1, (n - i) / (release * R));
	}
}

// 1 압력계: 반박마다 튕기는 밴조. 바늘이 같은 때에 튄다.
let a = track();
const pluck = [[1, 1, 7], [2, 0.7, 9], [3, 0.55, 12], [4, 0.35, 15], [5, 0.3, 19], [7, 0.15, 26]];
chords.forEach(([, c], bar) => [0, 2, 1, 3, 2, 1, 3, 2].forEach((k, i) => tone(a, bar * 4 + i / 2, hz(k === 3 ? c[0] + 12 : c[k]), i % 4 ? 0.65 : 1, pluck, 0.6)));
save('S_Train_Banjo', room(a, 0.25), 0.27);

// 2 동륜: 선로 이음매를 넘는 덜컹덜컹. 한 박에 두 번씩, 두 박마다 되풀이한다.
a = track();
for (let i = 0; i < BARS * 2; i++) for (const [at, g, body] of [[0, 1, 150], [0.25, 0.75, 185], [1, 0.55, 150], [1.25, 0.4, 185]]) {
	click(a, i * 2 + at, g, 42, 0.3, body, 1.8);
	tone(a, i * 2 + at, 1240 + body * 3, 0.05 * g, [[1, 1, 26], [2.7, 0.5, 40]], 0.2);
}
save('S_Train_Clack', room(a, 0.25), 0.3);

// 3 피스톤: 박마다 칙칙폭폭. 네 번 중 첫 번째가 세다.
a = track();
for (let i = 0; i < BARS * 4; i++) { steam(a, i * beat, 0.3, i % 4 ? 0.7 : 1.1, 0.5); steam(a, (i + 0.5) * beat, 0.16, 0.35, 0.75); tone(a, i, 62, i % 4 ? 0.12 : 0.22, [[1, 1, 16]], 0.25); }
save('S_Train_Chuff', room(a, 0.2), 0.2);

// 4 호루라기: 증기 오르간의 화음. 마디의 뒤에서 한 번 더 누른다.
a = track();
chords.forEach(([b, c], bar) => {
	for (const m of [b + 12, ...c]) for (const cents of [-0.06, 0.06]) {
		reed(a, bar * 4, m + cents, 2.3 * beat, 0.5, { overtones: 5, dull: 1.6, attack: 0.05, release: 0.14 });
		reed(a, bar * 4 + 2.5, m + cents, 1.3 * beat, 0.4, { overtones: 5, dull: 1.6, attack: 0.04, release: 0.12 });
	}
});
save('S_Train_Organ', room(a, 0.4), 0.17);

// 5 전조등: 쿵짝거리는 베이스
a = track();
const low = [[1, 1, 3.6], [2, 0.55, 5], [3, 0.2, 8], [4, 0.08, 12]];
chords.forEach(([b, c], bar) => {
	const root = b < 45 ? b : b - 12, next = chords[(bar + 1) % BARS][0], to = next < 45 ? next : next - 12;
	tone(a, bar * 4, hz(root), 1, low, 0.8, 0.005); tone(a, bar * 4 + 2, hz(root + 7 > 50 ? root - 5 : root + 7), 0.85, low, 0.7, 0.005);
	tone(a, bar * 4 + 3.5, hz(to + (to > root ? -2 : 2)), 0.5, low, 0.3, 0.005);
	for (const at of [1, 3]) for (const m of c) tone(a, bar * 4 + at, hz(m), 0.13, pluck, 0.25);
});
save('S_Train_Bass', room(a, 0.15), 0.36);

// 6 화덕: 하모니카의 노래. [음, 박 수]
a = track();
let at = 0;
for (const [m, len] of [
	[74, 1], [71, 0.5], [74, 0.5], [79, 1], [74, 1], [71, 1], [69, 0.5], [67, 0.5], [71, 2], [72, 1], [76, 0.5], [79, 0.5], [76, 1], [72, 1], [71, 1.5], [69, 0.5], [67, 2],
	[74, 1], [71, 0.5], [74, 0.5], [79, 1], [74, 1], [79, 1], [78, 0.5], [76, 0.5], [76, 2], [76, 1], [72, 1], [69, 1], [72, 1], [74, 3], [74, 1],
	[79, 1.5], [78, 0.5], [79, 1], [83, 1], [81, 0.5], [79, 0.5], [79, 1], [74, 2], [76, 1], [79, 1], [84, 1], [79, 1], [83, 1.5], [81, 0.5], [79, 2],
	[84, 1], [79, 0.5], [76, 0.5], [79, 1], [76, 1], [74, 1], [79, 0.5], [74, 0.5], [71, 2], [69, 1], [71, 0.5], [72, 0.5], [74, 1], [78, 1], [79, 3], [74, 1]]) {
	reed(a, at, m, len * beat * 0.94, 1, { slide: len >= 1 ? -1.2 : 0, vibrato: len >= 1.5 ? 0.28 : 0.06, breath: 0.25 });
	if (len >= 1) reed(a, at, m - (m % 12 === 7 ? 5 : 3), len * beat * 0.9, 0.22, { breath: 0.1 });	// 옆 구멍이 함께 울린다.
	at += len;
}
if (at !== BARS * 4) throw new Error('멜로디 길이가 맞지 않습니다: ' + at);
save('S_Train_Tune', room(a, 0.4), 0.24);

// 출발할 때: 짧고 긴 기적 소리와 점점 빨라지는 증기
a = new Float64Array(R * 5);
for (const [from, seconds, gain] of [[0, 0.35, 0.8], [0.55, 1.7, 1]]) {
	for (const m of [66, 69, 72, 75]) reed(a, from / beat, m, seconds, 0.3 * gain, { overtones: 4, dull: 1.8, attack: 0.05, release: 0.2, slide: -1.5, vibrato: 0.08, breath: 0.9 });
	steam(a, from, seconds, 0.5 * gain, 0.8, 0.03);
}
for (let k = 0, t = 1.9, gap = 0.5; t < 4.6; k++, t += gap, gap = Math.max(gap * 0.88, beat / 2)) steam(a, t, 0.3, 0.9, 0.5);
save('S_Train_Chime', a, 0.4);

metronome('S_Train_Metronome', 4);

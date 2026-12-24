// 정원 큐브의 소리를 합성한다: node Tools/make_garden_music.js <출력 폴더>
// 아침 뜰의 노래이다. 물방울 소리에서 시작해 한 겹씩 피어나고 오카리나의 멜로디가 마지막에 들어온다. 여섯 겹은 길이와 박자가 같다. 박자를 바꾸면 GardenComponent.cpp의 BeatSeconds도 바꾼다.
const BPM = 104, BARS = 16, beat = 60 / BPM;
const { R, hz, tone, click, room, save, track } = require('./sound.js')(process.argv[2], beat, BARS * 4);
let seed = 61;
const noise = () => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return seed / 0x3fffffff - 1; };

// 마디마다 [베이스, 화음]
const G = [43, [62, 67, 71]], D = [42, [62, 66, 69]], Em = [40, [64, 67, 71]], C = [48, [64, 67, 72]], Am = [45, [64, 69, 72]], Bm = [47, [62, 66, 71]], D7 = [38, [66, 69, 72]];
const chords = [G, D, Em, C, G, C, Am, D7, Em, Bm, C, G, Am, C, D7, G];

// 숨으로 내는 소리. 오카리나와 바람에 쓴다. at은 박 단위이다.
function breath(a, at, note, seconds, gain, { overtones = 3, dull = 2.4, attack = 0.05, release = 0.09, vibrato = 0, slide = 0, air = 0 } = {}) {
	const start = Math.round(at * beat * R), n = Math.round(seconds * R);
	let phase = 0, low = 0;
	for (let i = 0; i < n; i++) {
		const t = i / R;
		phase += 2 * Math.PI * hz(note + slide * Math.exp(-t * 28) + vibrato * Math.sin(2 * Math.PI * 5 * t) * Math.min(1, t / 0.35)) / R;
		let s = 0;
		for (let k = 1; k <= overtones; k++) s += Math.sin(k * phase) / Math.pow(k, dull);
		low += 0.25 * (noise() - low);
		a[(start + i) % a.length] += gain * (s + air * low) * Math.min(1, t / attack) * Math.min(1, (n - i) / (release * R));
	}
}
// 톡 떨어지며 음이 튀어 오르는 물방울
function drop(a, at, note, gain) {
	const start = Math.round(at * beat * R), n = Math.round(0.22 * R);
	let phase = 0;
	for (let i = 0; i < n; i++) {
		const t = i / R;
		phase += 2 * Math.PI * hz(note + 7 * (1 - Math.exp(-t * 22)) - 7) / R;
		a[(start + i) % a.length] += gain * Math.sin(phase) * Math.exp(-t * 20) * Math.min(1, t / 0.003);
	}
}
const wood = [[1, 1, 7], [3.93, 0.32, 16], [9.2, 0.08, 30]];
const pluck = [[1, 1, 3.4], [2, 0.5, 5], [3, 0.22, 8], [4, 0.1, 12]];
const thumb = [[1, 1, 3.2], [5.4, 0.12, 12], [2, 0.25, 6]];

// 1 씨앗: 물방울과 나무 건반. 한 마디에 다섯 번 튄다.
let a = track();
chords.forEach(([, c], bar) => {
	for (const [t, k, g] of [[0, 0, 1], [0.75, 2, 0.55], [1.5, 1, 0.8], [2.5, 2, 0.7], [3.25, 1, 0.5]]) { tone(a, bar * 4 + t, hz(c[k] + 12), g * 0.7, wood, 0.6); drop(a, bar * 4 + t, c[k] + 24, g * 0.45); }
});
save('S_Garden_Drops', room(a, 0.35), 0.2);

// 2 버섯: 통통 튀는 피치카토 베이스
a = track();
const bass = [[1, 1, 4.2], [2, 0.55, 6], [3, 0.2, 9], [4, 0.08, 14]];
chords.forEach(([b, c], bar) => {
	tone(a, bar * 4, hz(b), 1, bass, 0.7, 0.004); tone(a, bar * 4 + 2, hz(b + (bar % 2 ? 12 : 7) - (b > 44 ? 12 : 0)), 0.75, bass, 0.6, 0.004);
	if (bar % 2) tone(a, bar * 4 + 3.5, hz(b), 0.5, bass, 0.4, 0.004);
	for (const t of [1, 3]) for (const m of c) tone(a, bar * 4 + t, hz(m), 0.16, pluck, 0.3, 0.003);
});
save('S_Garden_Bounce', room(a, 0.18), 0.34);

// 3 튤립: 반 박마다 피었다 지는 하프
a = track();
chords.forEach(([, c], bar) => [c[0], c[1], c[2], c[0] + 12, c[1] + 12, c[0] + 12, c[2], c[1]].forEach((m, i) => tone(a, bar * 4 + i / 2, hz(m), i ? 0.62 : 1, pluck, 1.3, 0.003)));
save('S_Garden_Petals', room(a, 0.45), 0.19);

// 4 고사리: 바람처럼 부푸는 화음
a = track();
chords.forEach(([, c], bar) => { for (const m of c) for (const cents of [-0.07, 0.07]) breath(a, bar * 4, m + cents, 4.5 * beat, 0.4, { overtones: 5, dull: 1.8, attack: 0.9, release: 0.9, air: 0.12 }); });
save('S_Garden_Breeze', room(a, 0.4), 0.16);

// 5 번데기: 날갯짓처럼 떨리는 손가락 피아노
a = track();
chords.forEach(([, c], bar) => {
	const lift = bar % 2 ? [2, 1, 2, 0] : [0, 1, 2, 1];
	lift.forEach((k, i) => tone(a, bar * 4 + i + 0.5, hz(c[k] + 24), 0.8, thumb, 0.8, 0.002));
	for (let i = 0; i < 4; i++) tone(a, bar * 4 + 3 + i / 4, hz(c[i % 3] + 24), 0.3 + 0.08 * i, thumb, 0.5, 0.002);
});
save('S_Garden_Flutter', room(a, 0.45), 0.15);

// 6 해바라기: 오카리나의 노래. [음, 박 수]
a = track();
let at = 0;
for (const [m, len] of [
	[71, 1], [74, 1], [79, 2], [78, 1], [76, 0.5], [74, 0.5], [69, 2], [67, 1], [71, 1], [76, 2], [74, 1], [72, 0.5], [71, 0.5], [67, 2],
	[71, 1], [74, 1], [79, 1], [81, 1], [83, 1.5], [81, 0.5], [79, 2], [76, 1], [79, 1], [81, 1], [79, 0.5], [76, 0.5], [78, 3], [74, 1],
	[83, 1.5], [81, 0.5], [79, 1], [76, 1], [78, 1.5], [76, 0.5], [74, 2], [76, 1], [79, 1], [84, 2], [83, 1], [81, 0.5], [79, 0.5], [74, 2],
	[72, 1], [76, 1], [81, 1.5], [79, 0.5], [76, 1], [79, 1], [76, 1], [72, 1], [74, 1], [78, 1], [81, 1], [78, 1], [79, 4]]) {
	breath(a, at, m, len * beat * 0.95, 1, { slide: len >= 1.5 ? -0.7 : 0.4, vibrato: len >= 1.5 ? 0.2 : 0.04, air: 0.3 });
	at += len;
}
if (at !== BARS * 4) throw new Error('멜로디 길이가 맞지 않습니다: ' + at);
save('S_Garden_Song', room(a, 0.5), 0.22);

// 온실이 열릴 때: 위로 피어나는 하프와 넓은 화음, 새소리
a = new Float64Array(R * 6);
[55, 59, 62, 67, 71, 74, 79, 83, 86, 91, 95].forEach((m, i) => tone(a, i * 0.08 / beat, hz(m), 0.6 - i * 0.03, pluck, 3, 0.002));
for (const [m, g] of [[43, 1], [55, 0.6], [62, 0.5], [67, 0.45], [71, 0.4]]) breath(a, 0.6 / beat, m, 4.8, 0.3 * g, { overtones: 5, dull: 1.8, attack: 0.7, release: 2.4 });
for (const [t, m] of [[1.5, 98], [1.66, 101], [1.82, 98], [2.7, 103], [2.82, 100], [2.94, 103], [3.06, 100]]) breath(a, t / beat, m, 0.11, 0.16, { overtones: 1, attack: 0.02, release: 0.05, slide: -5 });
save('S_Garden_Chime', a, 0.42);

// 태엽 새 큐브의 소리를 합성한다: node Tools/make_bird_music.js <출력 폴더>
// 아침 숲의 네 박자 노래이다. 여섯 겹은 길이와 박자가 같다. 박자를 바꾸면 ClockworkBirdComponent.cpp의 BeatSeconds도 바꾼다.
const BPM = 108, BARS = 16, beat = 60 / BPM;
const { R, hz, tone, click, room, save, track, metronome } = require('./sound.js')(process.argv[2], beat, BARS * 4), N = track().length;
let seed = 11;
const noise = () => { seed = (seed * 1103515245 + 12345) & 0x7fffffff; return seed / 0x3fffffff - 1; };

// 마디마다 [베이스, 화음]: F Dm Bb C / F Am Bb C / Dm Am Bb F / Gm C F C
const F = [41, [65, 69, 72]], Dm = [38, [65, 69, 74]], Bb = [46, [65, 70, 74]], C = [36, [64, 67, 72]], Am = [45, [64, 69, 72]], Gm = [43, [67, 70, 74]];
const chords = [F, Dm, Bb, C, F, Am, Bb, C, Dm, Am, Bb, F, Gm, C, F, C];

// 음높이가 미끄러지는 휘파람. glide는 [시간 비율, 반음] 점들이고 breath는 바람 소리의 양이다.
function whistle(a, at, note, seconds, gain, { glide = [[0, 0], [1, 0]], vibrato = 0, breath = 0.04, attack = 0.02, release = 0.05, second = 0.12 } = {}) {
	const start = Math.round(at * beat * R), n = Math.round(seconds * R);
	let phase = 0, low = 0;
	for (let i = 0; i < n; i++) {
		const t = i / R, u = i / n, k = Math.max(1, glide.findIndex(([x]) => x >= u)), [x0, y0] = glide[k - 1], [x1, y1] = glide[k];
		const bend = y0 + (y1 - y0) * (u - x0) / (x1 - x0) + vibrato * Math.sin(2 * Math.PI * 5.6 * t) * Math.min(1, t / 0.25);
		phase += 2 * Math.PI * hz(note + bend) / R;
		low += 0.3 * (noise() - low);
		const env = Math.min(1, t / attack) * Math.min(1, (n - i) / (release * R));
		a[(start + i) % a.length] += gain * env * (Math.sin(phase) + second * Math.sin(2 * phase) + breath * low);
	}
}

// 1 피리: 여덟째 음표로 오르내리는 숨 섞인 분산화음. 장치의 피리 여덟 개와 순서가 같다.
let a = track();
chords.forEach(([, c], bar) => [0, 1, 2, 3, 2, 1, 2, 1].forEach((k, i) => whistle(a, bar * 4 + i / 2, k === 3 ? c[0] + 12 : c[k], 0.3, i % 4 ? 0.7 : 1, { breath: 0.35, attack: 0.025, release: 0.16, second: 0.25 })));
save('S_Bird_Pipes', room(a, 0.5), 0.23);

// 2 풀무: 두 마디에 걸쳐 들이쉬고 내쉬는 화음
a = track();
chords.forEach(([b, c], bar) => {
	const start = Math.round(bar * 4 * beat * R), n = Math.round(4 * beat * R), tail = Math.round(0.7 * R);
	for (let i = 0; i < n + tail; i++) {
		const t = i / R, env = Math.min(1, t / 0.7) * Math.min(1, (n + tail - i) / tail) * (0.7 + 0.3 * Math.sin(Math.PI * Math.min(1, i / n)));
		let s = 0;
		for (const m of [b + 12, ...c]) for (const cents of [-0.05, 0.05]) { const f = hz(m + cents); s += Math.sin(2 * Math.PI * f * t) + 0.3 * Math.sin(4 * Math.PI * f * t) + 0.12 * Math.sin(6 * Math.PI * f * t); }
		a[(start + i) % N] += env * s;
	}
});
save('S_Bird_Bellows', room(a, 0.4), 0.18);

// 3 딱따구리: 속 빈 나무를 쪼는 소리. 두 마디짜리 무늬이고 장치의 망치와 같은 때에 친다.
a = track();
const KNOCKS = [0, 1.5, 2, 3, 3.25, 3.5, 4, 5.5, 6, 6.5, 7, 7.25, 7.5, 7.75];
for (let pair = 0; pair < BARS / 2; pair++) KNOCKS.forEach(at => { const strong = at % 2 === 0; click(a, pair * 8 + at, strong ? 1 : 0.6, 65, 0.35, strong ? 520 : 700, 1.4); });
save('S_Bird_Knocks', room(a, 0.35), 0.28);

// 4 뻐꾸기: 두 마디마다 뻐꾹, 그 아래에 통통 튀는 베이스
a = track();
chords.forEach(([b, c], bar) => {
	const low = [[1, 1, 3.2], [2, 0.4, 5], [3, 0.12, 8]];
	tone(a, bar * 4, hz(b + 12), 1, low, 1.1, 0.005);
	tone(a, bar * 4 + 2, hz(b + 19), 0.7, low, 0.9, 0.005);
	tone(a, bar * 4 + 3.5, hz(b + 12), 0.45, low, 0.5, 0.005);
	if (bar % 2 === 0) { const top = c[1] + 12 > 84 ? c[1] : c[1] + 12; whistle(a, bar * 4 + 2, top, 0.34, 0.5, { breath: 0.1, second: 0.3 }); whistle(a, bar * 4 + 3, c[0] + (top - c[1]), 0.5, 0.5, { breath: 0.1, second: 0.3, release: 0.12 }); }
});
save('S_Bird_Cuckoo', room(a, 0.35), 0.37);

// 5 잎사귀: 엇박마다 짹, 네 마디마다 재잘재잘
a = track();
for (let i = 0; i < BARS * 4; i++) {
	const root = chords[i >> 2][1][i % 3] + 36, fill = i % 16 >= 14;
	if (!fill) whistle(a, i + 0.5, root, 0.075, i % 4 === 1 ? 1 : 0.6, { glide: [[0, 5], [0.4, 0], [1, 3]], attack: 0.006, breath: 0, second: 0.05 });
	else for (let k = 0; k < 4; k++) whistle(a, i + k / 4, root + (k % 2 ? 2 : 0), 0.07, 0.6, { glide: [[0, 4], [1, -2]], attack: 0.006, breath: 0, second: 0.05 });
	if (i % 8 === 5) whistle(a, i, root - 3, 0.16, 0.5, { glide: [[0, -4], [0.5, 3], [1, -1]], attack: 0.01, breath: 0, second: 0.05 });
}
save('S_Bird_Chirps', room(a, 0.55), 0.14);

// 6 새의 노래. [음, 박 수]
a = track();
let at = 0;
for (const [m, len] of [
	[81, 1], [84, 1], [89, 1.5], [88, 0.5], [86, 2], [81, 1], [84, 1], [82, 1], [86, 1], [89, 1], [86, 1], [84, 3], [79, 1],
	[81, 1], [84, 1], [89, 1], [93, 1], [91, 1.5], [88, 0.5], [84, 2], [86, 1], [89, 0.5], [86, 0.5], [82, 1], [81, 1], [79, 3], [84, 1],
	[89, 1.5], [88, 0.5], [86, 1], [81, 1], [84, 2], [88, 1], [84, 1], [86, 1], [82, 1], [89, 1], [86, 1], [84, 2], [81, 1], [84, 1],
	[82, 1], [86, 0.5], [82, 0.5], [79, 1], [82, 1], [84, 1], [88, 1], [91, 1], [88, 1], [89, 2], [84, 1], [81, 1], [79, 2], [84, 2]]) {
	if (len === 3) {
		// 긴 음은 떨다가 짧은 지저귐으로 끝난다.
		whistle(a, at, m, 2 * beat, 1, { glide: [[0, -2], [0.06, 0], [1, 0]], vibrato: 0.3 });
		for (let k = 0; k < 4; k++) whistle(a, at + 2 + k / 4, m + (k % 2 ? 12 : 14), 0.1, 0.4, { glide: [[0, 3], [1, -1]], attack: 0.008 });
	} else {
		whistle(a, at, m, len * beat * 0.92, 1, { glide: [[0, -1.5], [Math.min(0.5, 0.05 / (len * beat)), 0], [1, 0]], vibrato: len >= 1.5 ? 0.3 : 0.08 });
	}
	at += len;
}
if (at !== BARS * 4) throw new Error('멜로디 길이가 맞지 않습니다: ' + at);
save('S_Bird_Song', room(a, 0.6), 0.28);

// 새장이 열릴 때: 올라가는 화음 위로 지저귐
a = new Float64Array(R * 5);
[65, 69, 72, 77, 81, 84, 89].forEach((m, i) => tone(a, i * 0.18, hz(m), 0.6, [[1, 1, 2.2], [2, 0.3, 4], [4.08, 0.15, 9]], 3));
for (let k = 0; k < 10; k++) whistle(a, 1.6 + k * 0.2, 93 + [0, 3, 0, 3, 5, 3, 5, 8, 5, 8][k], 0.1, 0.45, { glide: [[0, 3], [1, -1]], attack: 0.008, breath: 0 });
whistle(a, 3.8, 101, 0.5, 0.4, { glide: [[0, -5], [0.3, 0], [1, 0]], vibrato: 0.4, breath: 0, release: 0.2 });
save('S_Bird_Chime', a, 0.4);

metronome('S_Bird_Metronome', 4);

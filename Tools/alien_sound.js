// 외계 묶음의 음악에 함께 쓰는 악기와 연주법. 곡은 네 박자 열두 마디이다.
// 넓은 우주를 떠다니는 느낌은 메아리와 긴 울림, 천천히 밝아지는 화음으로 낸다. 음을 어긋나게 겹치거나 떨면 윙윙거리므로 쓰지 않는다.
module.exports = (prefix, out, bpm, chords) => {
	const beat = 60 / bpm, kit = require('./sound.js')(out, beat, chords.length * 4), { R, hz, tone, save, track } = kit;
	const instruments = {
		kalimba: [[1, 1, 4], [2, 0.16, 8], [5.4, 0.05, 22]],
		pulse: [[1, 1, 5.5], [2, 0.34, 8], [3, 0.16, 12], [4, 0.07, 16]],
		celesta: [[1, 1, 3], [2, 0.1, 5], [4, 0.13, 9]],
		star: [[1, 1, 2.2], [2, 0.06, 5], [3, 0.05, 9]],
		voice: [[1, 1, 1.25], [2, 0.2, 2.2], [3, 0.06, 4], [4, 0.05, 7]],
		bass: [[1, 1, 1.5], [2, 0.32, 2.6], [3, 0.07, 5]]
	};
	// 반 박 반마다 어두워지며 되돌아오는 메아리
	function echo(a, amount) {
		if (!amount) return a;
		const n = a.length, d = Math.round(0.75 * beat * R), line = new Float64Array(d), y = new Float64Array(n);
		let lp = 0;
		for (let i = 0; i < n * 2; i++) { const v = line[i % d]; lp += 0.22 * (v - lp); line[i % d] = a[i % n] + lp * 0.55; y[i % n] = a[i % n] + v * amount; }
		return y;
	}
	// 아주 넓은 곳의 울림. 길이가 다른 여덟 줄을 서로 섞어 쇳소리 없이 번지게 하고, 웅웅거리는 낮은 소리는 뺀다. 두 바퀴 돌려서 끝과 처음을 잇는다.
	function space(a, wet) {
		const n = a.length, y = new Float64Array(n), lines = [2111, 2473, 2903, 3307, 3761, 4211, 4733, 5273].map(l => ({ b: new Float64Array(l), i: 0, lp: 0 }));
		let low = 0;
		for (let i = 0; i < n * 2; i++) {
			let sum = 0, s = 0;
			lines.forEach((l, k) => { l.lp += 0.4 * (l.b[l.i] - l.lp); sum += l.lp; s += k % 2 ? l.lp : -l.lp; });
			for (const l of lines) { l.b[l.i] = a[i % n] * 0.35 + 0.88 * (l.lp - sum / 4); l.i = (l.i + 1) % l.b.length; }
			low += 0.03 * (s - low);
			y[i % n] = a[i % n] + wet * (s - low);
		}
		return y;
	}
	const each = play => { const a = track(); chords.forEach(([b, c], bar) => play(a, bar * 4, b, c, bar)); return a; };
	const keep = (name, a, gain, { delay = 0, wet = 0.5 } = {}) => save(`S_${prefix}_${name}`, space(echo(a, delay), wet), gain);
	// 화음의 음을 고른다. 4부터는 한 옥타브 위이다.
	const pick = (c, i) => c[i % c.length] + 12 * Math.floor(i / c.length);
	return {
		// 마디마다 [박, 화음의 몇 번째 음, 세기]를 연주한다. 무늬를 여럿 주면 마디마다 번갈아 쓴다.
		pluck: (name, instrument, patterns, gain, { up = 0, seconds = 1.4, delay = 0.5, wet = 0.5 } = {}) => keep(name, each((a, at, b, c, bar) => { for (const [t, i, g] of patterns[bar % patterns.length]) tone(a, at + t, hz(pick(c, i) + up), g, instruments[instrument], seconds, 0.006); }), gain, { delay, wet }),
		// 길게 떠받치는 베이스. [박, 베이스에서의 음정, 세기]
		bass: (name, pattern, gain) => keep(name, each((a, at, b) => { for (const [t, up, g] of pattern) tone(a, at + t, hz(b + up), g, instruments.bass, 2.6, 0.03); }), gain, { wet: 0.1 }),
		// 별가루. 화음의 높은 음이 드문드문 반짝이고 메아리로 멀어진다.
		dust: (name, gain) => { let seed = 5; const next = n => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return Math.floor(seed / 0x7fffffff * n); }; keep(name, each((a, at, b, c, bar) => { const start = [0.5, 1, 0.25, 1.5][next(4)]; for (let k = 0; k < 3 + bar % 2; k++) tone(a, at + start + k * 0.5, hz(c[next(4)] + 24), 0.75 - k * 0.14, instruments.star, 1.8, 0.005); }), gain, { delay: 0.7, wet: 0.9 }); },
		// 오로라처럼 천천히 밝아졌다 어두워지는 화음
		aurora: (name, gain) => keep(name, each((a, at, b, c, bar) => {
			const start = Math.round(at * beat * R), n = Math.round(5.6 * beat * R), notes = [[b + 12, 0.6], [c[0], 1], [c[1], 1], [c[2], 1], [c[3] + (c[3] - c[2] < 5 ? 12 : 0), 0.45]];
			for (const [m, g] of notes) { const w = 2 * Math.PI * hz(m) / R; for (let i = 0; i < n; i++) { const t = i / n, bright = 0.5 - 0.5 * Math.cos(2 * Math.PI * t); let s = Math.sin(w * i); for (let k = 2; k <= 5; k++) s += Math.sin(k * w * i) * Math.pow(bright, k) * 0.42 / k; a[(start + i) % a.length] += g * Math.pow(Math.sin(Math.PI * t), 1.2) * s; } }
		}), gain, { wet: 0.8 }),
		// [음, 박 수]의 멜로디. 유리처럼 길게 울리고 메아리가 뒤를 채운다.
		lead: (name, notes, gain, sparkle = 0.2) => {
			const a = track();
			let at = 0;
			for (const [m, len] of notes) {
				if (m) { tone(a, at, hz(m), at % 4 ? 0.85 : 1, instruments.voice, Math.max(len * beat + 0.5, 1.2), 0.018); tone(a, at, hz(m + 12), sparkle, instruments.star, 1.4, 0.006); }
				at += len;
			}
			if (Math.abs(at - chords.length * 4) > 1e-6) throw new Error('멜로디 길이가 맞지 않습니다: ' + at);
			keep(name, a, gain, { delay: 0.45, wet: 0.75 });
		},
		// 완성했을 때: 별이 차례로 켜지고 화음이 천천히 밝아진다.
		chime: notes => {
			const a = new Float64Array(Math.round(R * 6)), n = Math.round(R * 5.4);
			notes.slice(0, 5).forEach(m => { const w = 2 * Math.PI * hz(m) / R; for (let i = 0; i < n; i++) { const t = i / n; a[i] += 0.16 * Math.min(t / 0.25, 1) * Math.pow(1 - t, 1.4) * (Math.sin(w * i) + 0.25 * t * Math.sin(2 * w * i)); } });
			notes.forEach((m, i) => { tone(a, i * 0.14 / beat, hz(m), 0.55, instruments.celesta, 2.6, 0.005); tone(a, (i * 0.14 + 0.42) / beat, hz(m + 12), 0.16, instruments.star, 2, 0.005); });
			save(`S_${prefix}_Chime`, a, 0.42);
			kit.metronome(`S_${prefix}_Metronome`, 4);
		}
	};
};

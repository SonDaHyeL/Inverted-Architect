// 과자 묶음의 음악에 함께 쓰는 악기와 연주법. 곡은 네 박자 열두 마디이다.
// 달콤하고 통통 튀는 느낌은 짧게 튕기는 소리와 작은 방의 울림으로 낸다. 길게 깔리는 소리는 쓰지 않는다.
module.exports = (prefix, out, bpm, chords) => {
	const beat = 60 / bpm, kit = require('./sound.js')(out, beat, chords.length * 4), { R, hz, tone, room, save, track } = kit;
	const instruments = {
		ukulele: [[1, 1, 6], [2, 0.5, 8], [3, 0.26, 11], [4, 0.12, 15], [5, 0.06, 20]],
		marimba: [[1, 1, 6.5], [3.93, 0.24, 16], [9.2, 0.05, 34]],
		toy: [[1, 1, 3.4], [2, 0.12, 6], [2.92, 0.2, 9], [5.4, 0.07, 18]],
		glock: [[1, 1, 2.8], [2.76, 0.2, 8], [5.4, 0.08, 16]],
		whistle: [[1, 1, 1.1], [2, 0.1, 2.4], [3, 0.03, 4]],
		bass: [[1, 1, 3.2], [2, 0.42, 5], [3, 0.12, 8]]
	};
	const each = play => { const a = track(); chords.forEach(([b, c], bar) => play(a, bar * 4, b, c, bar)); return a; };
	const pick = (c, i) => c[i % c.length] + 12 * Math.floor(i / c.length);
	return {
		// 마디마다 [박, 화음의 몇 번째 음, 세기]를 연주한다. 무늬를 여럿 주면 마디마다 번갈아 쓴다.
		pluck: (name, instrument, patterns, gain, { up = 0, seconds = 1, wet = 0.3 } = {}) => save(`S_${prefix}_${name}`, room(each((a, at, b, c, bar) => { for (const [t, i, g] of patterns[bar % patterns.length]) tone(a, at + t, hz(pick(c, i) + up), g, instruments[instrument], seconds, 0.003); }), wet), gain),
		// 화음을 아래에서 위로 살짝 훑는다. [박, 세기]
		strum: (name, pattern, gain) => save(`S_${prefix}_${name}`, room(each((a, at, b, c) => { for (const [t, g] of pattern) c.forEach((m, i) => tone(a, at + t + i * 0.022, hz(m), g * (1 - 0.1 * i), instruments.ukulele, 0.8, 0.002)); }), 0.25), gain),
		// 통통 튀는 베이스. [박, 베이스에서의 음정, 세기]
		bass: (name, pattern, gain) => save(`S_${prefix}_${name}`, room(each((a, at, b) => { for (const [t, up, g] of pattern) tone(a, at + t, hz(b + up), g, instruments.bass, 0.9, 0.006); }), 0.1), gain),
		// [음, 박 수]의 멜로디. 장난감 피아노에 작은 휘파람을 얹는다.
		lead: (name, notes, gain) => {
			const a = track();
			let at = 0;
			for (const [m, len] of notes) {
				if (m) { tone(a, at, hz(m), at % 4 ? 0.85 : 1, instruments.toy, Math.max(len * beat + 0.3, 0.8), 0.003); tone(a, at, hz(m), 0.3, instruments.whistle, len * beat + 0.12, 0.03); }
				at += len;
			}
			if (Math.abs(at - chords.length * 4) > 1e-6) throw new Error('멜로디 길이가 맞지 않습니다: ' + at);
			save(`S_${prefix}_${name}`, room(a, 0.35), gain);
		},
		// 완성했을 때: 종이 또르르 굴러 올라간다.
		chime: notes => {
			const a = new Float64Array(Math.round(R * 4.5));
			notes.forEach((m, i) => { tone(a, i * 0.085 / beat, hz(m), 0.6, instruments.glock, 2.4, 0.002); tone(a, i * 0.085 / beat, hz(m), 0.35, instruments.toy, 1.6, 0.002); });
			for (const m of notes.slice(-4)) tone(a, (notes.length * 0.085 + 0.1) / beat, hz(m), 0.4, instruments.glock, 2.8, 0.002);
			save(`S_${prefix}_Chime`, a, 0.42);
			kit.metronome(`S_${prefix}_Metronome`, 4);
		}
	};
};

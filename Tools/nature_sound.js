// 자연을 담은 큐브의 음악에 함께 쓰는 악기. beat와 beats는 sound.js와 같고, 숨소리의 난수는 seed로 정한다.
module.exports = (out, beat, beats, seed) => {
	const kit = require('./sound.js')(out, beat, beats), { R, hz, tone } = kit;
	const noise = () => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return seed / 0x3fffffff - 1; };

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
	// 채나 솔로 치는 소리. low가 작을수록 어둡다.
	function brush(a, at, gain, decay, low = 1, swell = 0) {
		const start = Math.round(at * beat * R), n = Math.round((swell + 5 / decay) * R);
		let dark = 0;
		for (let i = 0; i < n; i++) {
			const t = i / R, v = noise();
			dark += low * (v - dark);
			a[(start + i) % a.length] += gain * (low < 1 ? dark : v) * (t < swell ? t / swell : Math.exp(-(t - swell) * decay)) * Math.min(1, t * 2000);
		}
	}
	// 멜로디를 [음, 박 수]의 목록으로 연주한다. 음이 0이면 쉰다. 길이가 곡과 다르면 멈춘다.
	function song(a, notes, play) {
		let at = 0;
		for (const [note, length] of notes) { if (note) play(a, at, note, length); at += length; }
		if (Math.abs(at - beats) > 1e-6) throw new Error('멜로디 길이가 맞지 않습니다: ' + at);
	}
	// 여러 음을 한꺼번에 낸다. gap(초)만큼씩 늦추면 줄을 훑는 소리가 된다.
	const strum = (a, at, notes, gain, partials, seconds, gap = 0) => notes.forEach((m, i) => tone(a, at + i * gap / beat, hz(m), gain, partials, seconds, 0.003));
	return { ...kit, breath, drop, brush, song, strum };
};

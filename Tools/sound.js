// 소리를 합성하는 도구. make_*_music.js가 함께 쓴다. beat는 한 박의 길이(초)이고 at은 박 단위이다.
const fs = require('fs'), R = 44100;

module.exports = (out, beat, beats) => {
	fs.mkdirSync(out, { recursive: true });
	let seed = 7;
	const noise = () => { seed = (seed * 1103515245 + 12345) & 0x7fffffff; return seed / 0x3fffffff - 1; };
	const hz = m => 440 * Math.pow(2, (m - 69) / 12);

	// partials: [주파수 배수, 크기, 감쇠]. 끝을 넘는 울림은 처음으로 이어져서 반복해도 끊기지 않는다.
	function tone(a, at, f, gain, partials, len, attack = 0.002) {
		const start = Math.round(at * beat * R), n = Math.round(len * R);
		for (let i = 0; i < n; i++) {
			const t = i / R, env = Math.min(1, t / attack) * Math.min(1, (n - i) / (0.02 * R));
			let s = 0;
			for (const [k, g, d] of partials) s += g * Math.sin(2 * Math.PI * f * k * t) * Math.exp(-t * d);
			a[(start + i) % a.length] += gain * env * s;
		}
	}
	function click(a, at, gain, decay, bright, body, bodyGain) {
		const start = Math.round(at * beat * R);
		let low = 0;
		for (let i = 0; i < 0.12 * R; i++) {
			const t = i / R;
			low += bright * (noise() - low);
			a[(start + i) % a.length] += gain * (low * Math.exp(-t * decay) + bodyGain * Math.sin(2 * Math.PI * body * t) * Math.exp(-t * decay * 0.6)) * Math.min(1, t * 4000);
		}
	}
	// 두 바퀴 돌려서 울림도 이어지게 한다.
	function room(a, wet) {
		const y = new Float64Array(a.length), lines = [1557, 1867, 2269, 2801].map(n => ({ b: new Float64Array(n), i: 0, lp: 0 }));
		for (let i = 0; i < a.length * 2; i++) {
			let s = 0;
			for (const l of lines) {
				const v = l.b[l.i];
				l.lp += 0.35 * (v - l.lp);
				l.b[l.i] = a[i % a.length] + l.lp * 0.8;
				l.i = (l.i + 1) % l.b.length;
				s += v;
			}
			y[i % a.length] = a[i % a.length] + wet * s * 0.25;
		}
		return y;
	}
	function save(name, a, peak) {
		const m = a.reduce((x, v) => Math.max(x, Math.abs(v)), 0), b = Buffer.alloc(44 + a.length * 2);
		b.write('RIFF', 0); b.writeUInt32LE(36 + a.length * 2, 4); b.write('WAVEfmt ', 8); b.writeUInt32LE(16, 16); b.writeUInt16LE(1, 20); b.writeUInt16LE(1, 22);
		b.writeUInt32LE(R, 24); b.writeUInt32LE(R * 2, 28); b.writeUInt16LE(2, 32); b.writeUInt16LE(16, 34); b.write('data', 36); b.writeUInt32LE(a.length * 2, 40);
		a.forEach((v, i) => b.writeInt16LE(Math.round(v / m * peak * 32767), 44 + i * 2));
		fs.writeFileSync(`${out}/${name}.wav`, b);
		console.log(name, (a.length / R).toFixed(2) + 's');
	}
	// 음악이 없을 때 깔리는 작은 나무 소리. 네 마디이고, 마디의 첫 박만 조금 높다. bar는 한 마디의 박 수이다.
	function metronome(name, bar) {
		const a = new Float64Array(Math.round(bar * 4 * beat * R));
		for (let i = 0; i < bar * 4; i++) {
			const first = i % bar === 0, f = first ? 1080 : 860;
			tone(a, i, f, first ? 1 : 0.75, [[1, 1, 75], [0.5, 0.45, 50], [2.71, 0.16, 160]], 0.16, 0.0015);
		}
		save(name, a, 0.5);
	}
	const track = () => new Float64Array(Math.round(beats * beat * R));
	return { R, hz, tone, click, room, save, track, metronome };
};

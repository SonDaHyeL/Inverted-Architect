// 여러 큐브가 함께 쓰는 소리를 합성한다: node Tools/make_common_music.js <출력 폴더>
const seconds = 8;
const { R, hz, room, save } = require('./sound.js')(process.argv[2], 1, seconds);
let seed = 17;
const random = () => { seed = (Math.imul(seed, 1103515245) + 12345) & 0x7fffffff; return seed / 0x7fffffff; };

// 쏴아아 흐르는 물. 낮은 소리와 높은 소리를 덜어 낸 바람 같은 소리이고, 세기가 느리게 일렁인다. 끝이 처음으로 이어진다.
const a = new Float64Array(R * seconds), N = a.length;
const FADE = R;	// 끝을 처음에 겹쳐 이음매를 감춘다.
let low = 0, soft = 0, deep = 0;
const hiss = new Float64Array(N + FADE);
for (let i = -R; i < N + FADE; i++) {
	low += 0.32 * (random() * 2 - 1 - low);
	soft += 0.45 * (low - soft);
	deep += 0.035 * (soft - deep);
	if (i >= 0) hiss[i] = soft - deep;
}
for (let i = 0; i < N; i++) {
	const w = Math.min(i / FADE, 1), turn = 2 * Math.PI * i / N;
	a[i] = (hiss[i] * Math.sqrt(w) + (i < FADE ? hiss[N + i] * Math.sqrt(1 - w) : 0)) * (1 + 0.1 * Math.sin(turn * 3) + 0.07 * Math.sin(turn * 5 + 1));
}
save('S_Water', a, 0.24);

// 공기방울이 부품을 감싸는 소리. 물속에서 둥글게 한 번만 울린다.
const b = new Float64Array(Math.round(R * 0.5));
let phase = 0;
for (let i = 0; i < b.length; i++) {
	const t = i / R;
	phase += 2 * Math.PI * (210 + 330 * (1 - Math.exp(-t * 16))) / R;
	b[i] = (Math.sin(phase) + 0.18 * Math.sin(2 * phase)) * Math.min(1, t / 0.012) * Math.exp(-t * 11);
}
save('S_Bubble', b, 0.4);

// 테마마다 한 벌씩 있는 효과음. 이름은 S_<테마>_<이름>이다. 노래와 맞아야 하므로 가장 센 소리가 맨 앞에 온다.
// 돌릴 때는 Turn(큐브)과 Bias(중력 화살표), 부딪히면 Land, 끼워지면 Lock이 나고, Note는 그 순간의 화음에 맞춰 높이를 바꿔 낸다.
const NOTE = 76;	// Note의 높이. GravityCubeManager.cpp의 SampledNote와 같아야 한다.
const blank = seconds => new Float64Array(Math.round(R * seconds));
// 울림. partials는 [주파수, 크기, 감쇠]이고 bend(반음)만큼 높은 데서 내려온다. at은 초이다.
function ring(a, at, gain, partials, { attack = 0.0015, bend = 0 } = {}) {
	const start = Math.round(at * R), n = a.length - start, phases = partials.map(() => 0);
	for (let i = 0; i < n; i++) {
		const t = i / R, up = Math.pow(2, bend * Math.exp(-t * 45) / 12);
		let s = 0;
		partials.forEach(([f, g, d], k) => { phases[k] += 2 * Math.PI * f * up / R; s += g * Math.sin(phases[k]) * Math.exp(-t * d); });
		a[start + i] += gain * s * Math.min(1, t / attack) * Math.min(1, (n - i) / (0.02 * R));
	}
}
// 스치는 소리. from과 to(Hz) 사이만 남긴다.
function rustle(a, at, gain, decay, from, to, attack = 0.001) {
	const start = Math.round(at * R), n = a.length - start, high = 1 - Math.exp(-2 * Math.PI * to / R), low = 1 - Math.exp(-2 * Math.PI * from / R);
	let p = 0, q = 0, base = 0;
	for (let i = 0; i < n; i++) {
		const t = i / R;
		p += high * (random() * 2 - 1 - p); q += high * (p - q); base += low * (q - base);
		a[start + i] += gain * (q - base) * Math.min(1, t / attack) * Math.exp(-t * decay) * Math.min(1, (n - i) / (0.02 * R));
	}
}
// 뽀글 올라오는 공기방울
function bubble(a, at, from, to, gain, decay = 26) {
	const start = Math.round(at * R);
	let turn = 0;
	for (let i = 0; start + i < a.length; i++) {
		const t = i / R;
		turn += 2 * Math.PI * (from + (to - from) * (1 - Math.exp(-t * 24))) / R;
		a[start + i] += gain * Math.sin(turn) * Math.min(1, t / 0.004) * Math.exp(-t * decay);
	}
}
const pitched = list => list.map(([k, g, d]) => [hz(NOTE) * k, g, d]);
let e;

// 공방: 나무 상자 안에서 황동 톱니가 걸리는 소리
e = blank(0.35); ring(e, 0, 1, [[190, 1, 30], [430, 0.5, 45], [1480, 0.22, 38], [2310, 0.1, 50]]); rustle(e, 0, 0.9, 130, 700, 5000); ring(e, 0.055, 0.3, [[620, 1, 80], [1730, 0.5, 70]]);
save('S_Workshop_Turn', e, 0.68);
e = blank(0.4); ring(e, 0, 1, [[880, 0.7, 40], [1960, 0.5, 26], [3130, 0.18, 34]]); rustle(e, 0, 0.6, 180, 1500, 7000); ring(e, 0.07, 0.45, [[1170, 0.7, 45], [2480, 0.4, 30]]);
save('S_Workshop_Bias', e, 0.45);
e = blank(0.45); ring(e, 0, 1, [[118, 1, 17], [236, 0.5, 26], [520, 0.25, 40], [1240, 0.07, 22]], { bend: 5 }); rustle(e, 0, 0.7, 90, 200, 2600);
save('S_Workshop_Land', e, 0.75);
e = blank(0.6); ring(e, 0, 1, [[260, 1, 34], [700, 0.5, 50], [2093, 0.2, 13], [3520, 0.09, 18]]); rustle(e, 0, 1, 150, 900, 7000); ring(e, 0.05, 0.6, [[340, 0.8, 50], [1050, 0.5, 60]]); rustle(e, 0.05, 0.6, 170, 1200, 7000);
save('S_Workshop_Lock', e, 0.8);
// 오르골의 빗살
e = blank(1.6); ring(e, 0, 1, pitched([[1, 1, 3.6], [2, 0.26, 6], [4.08, 0.2, 13], [6.7, 0.07, 24]]));
save('S_Workshop_Note', e, 0.55);

// 자연: 대나무와 나무토막, 잎사귀가 스치는 소리
e = blank(0.4); ring(e, 0, 1, [[310, 1, 32], [845, 0.35, 48], [1650, 0.08, 70]], { attack: 0.002, bend: 1.5 }); rustle(e, 0, 0.55, 16, 2200, 6500, 0.02);
save('S_Nature_Turn', e, 0.68);
e = blank(0.4); ring(e, 0, 1, [[590, 1, 40], [1590, 0.3, 60]], { attack: 0.002, bend: 1.5 }); ring(e, 0.075, 0.5, [[790, 1, 48], [2130, 0.25, 70]]); rustle(e, 0, 0.35, 18, 3000, 8000, 0.02);
save('S_Nature_Bias', e, 0.45);
e = blank(0.5); ring(e, 0, 1, [[98, 1, 17], [205, 0.35, 30]], { attack: 0.003, bend: 6 }); rustle(e, 0, 0.8, 42, 150, 1300, 0.002); rustle(e, 0.02, 0.22, 13, 2200, 6000, 0.03);
save('S_Nature_Land', e, 0.75);
e = blank(0.5); ring(e, 0, 1, [[392, 1, 24], [1530, 0.28, 50], [3500, 0.06, 80]], { attack: 0.002 }); rustle(e, 0, 0.5, 200, 800, 5000); bubble(e, 0.06, 520, 1250, 0.4, 24);
save('S_Nature_Lock', e, 0.8);
// 나무 건반과 엄지피아노의 사이
e = blank(1.3); ring(e, 0, 1, pitched([[1, 1, 4.6], [2, 0.12, 9], [3.93, 0.3, 16], [9.2, 0.05, 34]]), { attack: 0.002 });
save('S_Nature_Note', e, 0.55);

// 바다: 물속이라 높은 소리가 먹먹하고, 뒤에 공기방울이 따라온다.
e = blank(0.6); ring(e, 0, 1, [[150, 1, 15], [320, 0.4, 24]], { attack: 0.004, bend: 3 }); rustle(e, 0, 1.1, 11, 180, 1100, 0.02); bubble(e, 0.09, 330, 680, 0.25);
save('S_Sea_Turn', e, 0.68);
e = blank(0.5); bubble(e, 0, 420, 860, 1, 24); bubble(e, 0.075, 560, 1180, 0.6, 28); bubble(e, 0.15, 720, 1500, 0.3, 32);
save('S_Sea_Bias', e, 0.45);
e = blank(0.7); ring(e, 0, 1, [[82, 1, 12], [168, 0.4, 20]], { attack: 0.004, bend: 5 }); rustle(e, 0, 0.9, 20, 90, 700, 0.004); bubble(e, 0.1, 380, 800, 0.2); bubble(e, 0.19, 540, 1150, 0.13);
save('S_Sea_Land', e, 0.64);
e = blank(0.7); ring(e, 0, 1, [[294, 1, 20], [812, 0.4, 30], [1760, 0.12, 24]], { attack: 0.003 }); rustle(e, 0, 0.7, 90, 400, 2600, 0.002); bubble(e, 0.07, 480, 1150, 0.45, 20); bubble(e, 0.15, 700, 1600, 0.22, 24);
save('S_Sea_Lock', e, 0.8);
// 해치: 솟거나 들어간 뚜껑이 한 번 통 걸린다. 회전이 걸리는 소리와 겹치므로 짧고, 노래의 화음에 맞춰 높이를 바꿔 낸다.
e = blank(0.5); ring(e, 0, 1, pitched([[1, 1, 13], [0.5, 0.5, 18], [2.76, 0.12, 30]]), { attack: 0.003, bend: 1 });
save('S_Hatch', e, 0.5);
// 물에 잠긴 유리종
e = blank(2); ring(e, 0, 1, pitched([[1, 1, 2.8], [1.004, 0.4, 2.6], [2.76, 0.12, 6], [4, 0.06, 9]]), { attack: 0.006 });
save('S_Sea_Note', e, 0.55);

// 외계: 무중력에 뜬 유리와 별빛. 한 번 울리고 메아리로 멀어진다. 어느 노래에도 어울리도록 라와 미만 쓴다.
const LA = 220, MI = 329.63;
// gap(초)마다 점점 작고 어두워지는 메아리
function faraway(a, gap, amount) {
	const d = Math.round(gap * R), end = Math.round(0.08 * R);
	let lp = 0;
	for (let i = d; i < a.length; i++) { lp += 0.3 * (a[i - d] - lp); a[i] += amount * lp; }
	for (let i = 0; i < end; i++) a[a.length - 1 - i] *= i / end;
	return a;
}
// 큐브: 가볍게 웅 하고 떠오른다. 가장 자주 나는 소리라 한 가지 소리만 내고, 떨림 없이 살짝 올라갔다가 가라앉는다.
e = blank(0.75);
for (let i = 0, turn = 0; i < e.length; i++) {
	const t = i / R, bend = -2.5 * Math.exp(-t * 28) - 1.2 * t;
	turn += 2 * Math.PI * LA * Math.pow(2, bend / 12) / R;
	e[i] = (Math.sin(turn) + 0.3 * Math.sin(2 * turn) * Math.exp(-t * 5) + 0.1 * Math.sin(3 * turn) * Math.exp(-t * 9)) * Math.min(1, t / 0.022) * Math.exp(-t * 5.5) * Math.min(1, (e.length - i) / (0.12 * R));
}
save('S_Space_Turn', e, 0.36);
// 중력 화살표: 유리 막대를 두 번 두드린다.
e = blank(1.2); ring(e, 0, 1, [[MI * 2, 1, 9], [MI * 4, 0.16, 15]], { attack: 0.004 }); ring(e, 0.09, 0.8, [[LA * 4, 1, 7], [LA * 8, 0.1, 14]], { attack: 0.004 });
save('S_Space_Bias', faraway(e, 0.18, 0.45), 0.34);
// 부딪힘: 조약돌이 유리에 톡 닿는다.
e = blank(0.4); ring(e, 0, 1, [[LA * 2, 1, 24], [MI * 4, 0.3, 40], [LA, 0.45, 26]], { attack: 0.002, bend: 1 });
save('S_Space_Land', e, 0.46);
// 끼워짐: 폭 들어가 맞물리면 별이 차례로 켜진다.
e = blank(1.6); ring(e, 0, 1, [[LA / 2, 1, 14], [LA, 0.6, 18], [LA * 2, 0.25, 20]], { attack: 0.003, bend: 3 }); [[0.05, MI * 2], [0.11, LA * 4], [0.17, MI * 4], [0.23, LA * 8]].forEach(([t, f], i) => ring(e, t, 0.42 - i * 0.07, [[f, 1, 6], [f * 2, 0.08, 12]], { attack: 0.004 }));
save('S_Space_Lock', faraway(e, 0.19, 0.42), 0.66);
// 화음에 맞춰 높이를 바꿔 내는 별빛
e = blank(2.2); ring(e, 0, 1, pitched([[1, 1, 2.6], [2, 0.16, 5], [3, 0.05, 9]]), { attack: 0.006 });
save('S_Space_Note', faraway(e, 0.24, 0.35), 0.48);
// 웜홀: 쏙 빨려들었다가 다른 쪽에서 퐁 튀어나와 메아리로 사라진다.
e = blank(1.3); bubble(e, 0, LA * 4, LA, 0.75, 22); bubble(e, 0.12, LA, MI * 2, 1, 15); ring(e, 0.14, 0.4, [[MI * 4, 1, 6], [LA * 8, 0.35, 8]], { attack: 0.01 });
save('S_Warp', faraway(e, 0.2, 0.45), 0.42);
// 통로: 빈 관 속을 슈웅 지나간다.
e = blank(0.9); rustle(e, 0, 1.6, 11, 450, 1900, 0.06); bubble(e, 0.02, LA * 1.5, MI * 2, 0.32, 12); ring(e, 0.03, 0.16, [[LA, 1, 9], [MI * 2, 0.4, 9]], { attack: 0.05 });
save('S_Tunnel', faraway(e, 0.11, 0.45), 0.36);

// 과자: 비스킷과 사탕. 짧고 폭신하며, 어느 노래에도 어울리도록 도와 솔만 쓴다.
const DO = 261.63, SOL = 392;
// 말랑한 것이 튀는 소리. from에서 to로 미끄러진 뒤 wobble(반음)만큼 출렁이며 잦아든다.
function boing(a, at, from, to, gain, { decay = 14, wobble = 0, rate = 15, slide = 45 } = {}) {
	const start = Math.round(at * R), n = a.length - start;
	let turn = 0;
	for (let i = 0; i < n; i++) {
		const t = i / R, f = (to + (from - to) * Math.exp(-t * slide)) * Math.pow(2, wobble * Math.sin(2 * Math.PI * rate * t) * Math.exp(-t * 9) / 12);
		turn += 2 * Math.PI * f / R;
		a[start + i] += gain * (Math.sin(turn) + 0.18 * Math.sin(2 * turn) * Math.exp(-t * 20) + 0.08 * Math.sin(3 * turn) * Math.exp(-t * 35)) * Math.min(1, t / 0.003) * Math.exp(-t * decay) * Math.min(1, (n - i) / (0.02 * R));
	}
}
// 큐브: 젤리를 뽁 누른다. 가장 자주 나는 소리라 짧게 한 번만 낸다.
e = blank(0.28); boing(e, 0, DO * 1.3, SOL * 2, 1, { decay: 21, slide: 38 });
save('S_Candy_Turn', e, 0.46);
// 중력 화살표: 사탕 두 알이 부딪힌다.
e = blank(0.6); ring(e, 0, 1, [[SOL * 4, 1, 22], [SOL * 9.2, 0.18, 40]]); ring(e, 0.07, 0.75, [[DO * 8, 1, 17], [DO * 18.4, 0.14, 36]]);
save('S_Candy_Bias', e, 0.32);
// 부딪힘: 마시멜로가 뽀용 튄다.
e = blank(0.5); boing(e, 0, SOL * 1.5, DO * 2, 1, { decay: 10, wobble: 2.4, rate: 13 }); ring(e, 0, 0.35, [[DO / 2, 1, 26]], { attack: 0.004, bend: 4 });
save('S_Candy_Land', e, 0.52);
// 끼워짐: 뽁 들어가고 설탕이 또르르 반짝인다.
e = blank(1.1); bubble(e, 0, DO, SOL * 2, 1, 26); ring(e, 0, 0.6, [[DO / 2, 1, 18]], { attack: 0.003, bend: 3 }); [[0.07, DO * 4], [0.13, SOL * 4], [0.19, DO * 8]].forEach(([t, f], i) => ring(e, t, 0.36 - i * 0.06, [[f, 1, 7], [f * 2.76, 0.16, 16]]));
save('S_Candy_Lock', e, 0.66);
// 장난감 피아노
e = blank(1.5); ring(e, 0, 1, pitched([[1, 1, 3.6], [2, 0.12, 6], [2.92, 0.2, 10], [5.4, 0.07, 20]]), { attack: 0.002 });
save('S_Candy_Note', e, 0.5);
// 캐러멜: 쫀득하게 달라붙어 쭈욱 늘어나다가, 끝에 달콤한 방울이 맺힌다.
e = blank(1);
bubble(e, 0, SOL, DO / 1.5, 1, 20);
for (let i = 0, turn = 0, start = Math.round(0.035 * R); start + i < e.length; i++) {
	// 도에서 솔까지 천천히 끌려 올라간다. 입을 오므렸다 벌리듯 가운데에서 밝아진다.
	const t = i / R, pull = Math.min(t / 0.42, 1), open = Math.sin(Math.PI * Math.min(t / 0.5, 1));
	turn += 2 * Math.PI * DO * Math.pow(SOL / DO, pull * pull * (3 - 2 * pull)) * Math.pow(2, 0.25 * Math.sin(2 * Math.PI * 7 * t) * pull / 12) / R;
	let s = 0;
	for (let k = 1; k <= 6; k++) s += Math.sin(k * turn) / k * Math.exp(-(k - 1) * (1.5 - 1.05 * open));
	e[start + i] += 0.6 * s * Math.min(1, t / 0.03) * Math.exp(-t * 4.2) * Math.min(1, (e.length - start - i) / (0.1 * R));
}
[[0.4, SOL * 2], [0.47, DO * 4]].forEach(([t, f], i) => ring(e, t, 0.24 - i * 0.05, [[f, 1, 8], [f * 2, 0.15, 14]], { attack: 0.006 }));
save('S_Caramel', e, 0.5);
// 젤리: 띠용 튀어 오른다.
e = blank(0.55); boing(e, 0, DO * 1.2, DO * 2.6, 1, { decay: 9, wobble: 3.4, rate: 11 }); ring(e, 0.02, 0.22, [[SOL * 4, 1, 16]]);
save('S_Jelly', e, 0.5);

// 단추와 진열장: 공방의 서랍과 자물쇠. 노래가 이어지는 동안에도 나므로 음이 있는 소리는 작게 낸다.
// 단추를 가리킴: 시계 톱니가 한 칸 넘어간다.
e = blank(0.08); ring(e, 0, 1, [[2350, 1, 110], [3900, 0.4, 150]]); rustle(e, 0, 0.35, 260, 2000, 8000);
save('S_UI_Hover', e, 0.09);
// 단추를 누름: 황동 걸쇠가 딸깍 걸린다.
e = blank(0.3); ring(e, 0, 1, [[320, 0.9, 48], [980, 0.6, 42], [2240, 0.28, 34]]); rustle(e, 0, 0.8, 170, 900, 7000); ring(e, 0.05, 0.5, [[1310, 0.8, 40], [2780, 0.35, 30]]); rustle(e, 0.05, 0.35, 200, 1500, 8000);
save('S_UI_Click', e, 0.36);
// 뒤로 가기: 걸쇠가 낮게 풀린다.
e = blank(0.3); ring(e, 0, 0.6, [[1150, 0.8, 46], [2300, 0.3, 40]]); rustle(e, 0, 0.5, 190, 1200, 7000); ring(e, 0.055, 1, [[240, 1, 40], [610, 0.5, 46]]); rustle(e, 0.055, 0.5, 150, 500, 3500);
save('S_UI_Back', e, 0.34);
// 선반의 큐브를 가리킴: 나무 위에서 살짝 들린다.
e = blank(0.16); ring(e, 0, 1, [[430, 1, 48], [1120, 0.25, 70]], { attack: 0.003, bend: -2 }); rustle(e, 0, 0.3, 90, 700, 3500, 0.004);
save('S_UI_Touch', e, 0.14);
// 큐브를 고름: 선반에서 집어 들면 오르골 두 음이 울린다.
e = blank(1.1); ring(e, 0, 1, [[210, 1, 30], [520, 0.45, 42]], { attack: 0.002, bend: 2 }); rustle(e, 0, 0.7, 60, 400, 3000, 0.003); [[0.05, 72], [0.14, 79]].forEach(([t, n]) => ring(e, t, 0.42, [[hz(n), 1, 6], [hz(n) * 2, 0.22, 9], [hz(n) * 4.08, 0.12, 20]]));
save('S_UI_Pick', e, 0.42);
// 새 선반이 나옴: 나무 건반이 또르르 올라가고, 폭신하게 멈춘다. 음은 ShelfSet.cpp의 선반처럼 빠르게 시작해 느려진다.
e = blank(1.9); ring(e, 0, 0.5, [[330, 1, 38], [880, 0.3, 50]], { attack: 0.003, bend: 2 });
[[0.3, 67], [0.39, 69], [0.49, 72], [0.61, 74], [0.76, 76], [0.95, 79]].forEach(([t, n], i) => ring(e, t, 0.55 + 0.06 * i, [[hz(n), 1, 8.5], [hz(n) * 3.93, 0.16, 26], [hz(n) / 2, 0.22, 11]], { attack: 0.004 }));
rustle(e, 0.3, 0.35, 5, 200, 800, 0.18);	// 선반이 스치는 바람
ring(e, 1.13, 0.9, [[131, 1, 11], [196, 0.4, 14], [hz(84), 0.3, 7]], { attack: 0.005, bend: 2 });
save('S_UI_Slide', e, 0.46);
// 새 큐브가 선반에 내려앉음: 나무토막 하나
e = blank(0.3); ring(e, 0, 1, [[262, 1, 32], [690, 0.4, 46], [1480, 0.1, 60]], { attack: 0.002, bend: 3 }); rustle(e, 0, 0.6, 110, 250, 2600);
save('S_UI_Place', e, 0.42);
// 새 테마가 열림: 오르골이 도, 미, 솔, 도로 올라가고 작은 종이 받쳐 준다.
e = blank(3); [72, 76, 79, 84].forEach((n, i) => ring(e, i * 0.1, 0.8, [[hz(n), 1, 3.4], [hz(n) * 2, 0.24, 6], [hz(n) * 4.08, 0.16, 14]]));
ring(e, 0.4, 0.55, [[hz(60), 0.9, 1.9], [hz(67), 0.6, 2.1], [hz(88), 0.28, 2.6], [hz(96), 0.14, 3.4]], { attack: 0.006 });
save('S_UI_Unlock', room(e, 0.3), 0.55);

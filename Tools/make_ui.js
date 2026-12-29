// 로고에 맞춘 단추와 판의 그림을 그린다: node make_ui.js <출력 폴더>
// 크기와 모서리의 폭은 SPuzzleScreen.cpp의 GetArtBrush와 같아야 한다. 가운데는 늘어나므로 모서리에만 무늬를 둔다.
const fs = require('fs'), { writePng } = require('./png.js');
const out = process.argv[2], SS = 4;
fs.mkdirSync(out, { recursive: true });

const mix = (a, b, t) => a.map((v, i) => v + (b[i] - v) * t), clamp = (v, a = 0, b = 1) => Math.min(b, Math.max(a, v));
const DARK = [70, 45, 18], MID = [168, 124, 62], LIGHT = [250, 224, 164];
const brass = v => v < 0.5 ? mix(DARK, MID, clamp(v * 2)) : mix(MID, LIGHT, clamp(v * 2 - 1));

// paint(x, y, put)은 한 점에 밑에서부터 색을 겹친다. put([r, g, b], 불투명도)
function draw(name, w, h, paint) {
	const d = Buffer.alloc(w * h * 4);
	for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) {
		let sum = [0, 0, 0], cover = 0;
		for (let j = 0; j < SS; j++) for (let i = 0; i < SS; i++) {
			let c = [0, 0, 0], a = 0;
			paint(x + (i + 0.5) / SS, y + (j + 0.5) / SS, (color, alpha) => {
				alpha = clamp(alpha);
				const next = alpha + a * (1 - alpha);
				if (next > 0) c = c.map((v, k) => (color[k] * alpha + v * a * (1 - alpha)) / next);
				a = next;
			});
			sum = sum.map((v, k) => v + c[k] * a); cover += a;
		}
		const t = (y * w + x) * 4;
		for (let k = 0; k < 3; k++) d[t + k] = cover ? clamp(Math.round(sum[k] / cover), 0, 255) : 0;
		d[t + 3] = Math.round(255 * cover / (SS * SS));
	}
	writePng(`${out}/${name}.png`, w, h, d);
	console.log(name, w, h);
}

// 네 귀퉁이가 둥글게 파인 이름판. 안쪽이 음수이다.
const notched = (w, h, inset, r) => (x, y) => {
	const dx = Math.min(x, w - x) - inset, dy = Math.min(y, h - y) - inset;
	return Math.max(-Math.min(dx, dy), r - Math.hypot(dx, dy));
};
const rounded = (w, h, inset, r) => (x, y) => {
	const dx = Math.abs(x - w / 2) - w / 2 + inset + r, dy = Math.abs(y - h / 2) - h / 2 + inset + r;
	return Math.min(Math.max(dx, dy), 0) + Math.hypot(Math.max(dx, 0), Math.max(dy, 0)) - r;
};
// 테두리를 왼쪽 위에서 비춘 밝기. 폭의 앞뒤 모서리가 반대로 빛나 도톰해 보인다.
function bevel(sd, x, y, from, to) {
	const e = 0.05, d = sd(x, y), nx = sd(x + e, y) - d, ny = sd(x, y + e) - d, size = Math.hypot(nx, ny) || 1;
	const side = (d - from) / (to - from) * 2 - 1;
	return 0.52 + 0.46 * side * -(nx * 0.45 + ny * 0.89) / size;
}
function screw(x, y, cx, cy, r, turn, put) {
	const dx = x - cx, dy = y - cy, d = Math.hypot(dx, dy);
	if (d > r + 1.6) return;
	put([5, 3, 2], (1 - Math.max(d - r, 0) / 1.6) * 0.8);
	if (d > r) return;
	put(brass(0.56 - 0.42 * (dx * 0.45 + dy * 0.89) / r), 1);
	if (d > r * 0.78) put(brass(0.5 + 0.4 * (dx * 0.45 + dy * 0.89) / r), 0.6);
	if (d < r * 0.74 && Math.abs(dx * Math.sin(turn) - dy * Math.cos(turn)) < r * 0.15) put([28, 17, 7], 0.95);
}

function button(name, top, bottom, line, glow) {
	const N = 48, sd = notched(N, N, 1.5, 7);
	draw(name, N, N, (x, y, put) => {
		const d = sd(x, y);
		if (d > 0) return put([0, 0, 0], 0.5 * (1 - d / 1.5));
		put(mix(top, bottom, y / N), 0.94);
		if (glow) put([255, 176, 74], glow * Math.exp((d + 2) / 5));
		if (d > -2.4) put(brass(bevel(sd, x, y, -2.4, 0) * line), 1);
		else if (d > -3.4) put([4, 2, 1], 0.55);
		if (d < -5.2 && d > -6.1) put(brass(0.6 * line), 0.5);
	});
}
button('T_UI_Button', [44, 29, 17], [20, 12, 7], 0.86, 0);
button('T_UI_ButtonHot', [112, 70, 28], [62, 35, 13], 1.22, 0.4);
button('T_UI_ButtonDown', [48, 28, 11], [92, 56, 22], 1.05, 0.2);

// 글을 담는 판. 로고처럼 가는 선이 귀퉁이에서 엇갈려 뻗고, 엇갈린 곳에 나사를 박는다.
{
	const N = 128, I = 13;
	draw('T_UI_Frame', N, N, (x, y, put) => {
		const px = Math.min(x, N - x), py = Math.min(y, N - y), d = Math.min(px, py) - I;
		if (d > 0) put(mix([20, 13, 8], [9, 6, 4], y / N), 0.84);
		else if (d > -5) put([0, 0, 0], 0.3 * Math.pow(1 + d / 5, 2));
		const line = (p, along, half, alpha) => { if (Math.abs(p - I) < half && along > 3) put(brass(0.62 + 0.3 * (p - I) / half * (p === py ? (y < N / 2 ? -1 : 1) : (x < N / 2 ? -1 : 1))), alpha * clamp((along - 3) / 7)); };
		line(px, py, 0.95, 1); line(py, px, 0.95, 1);
		// 안쪽의 가는 선과, 귀퉁이를 감는 제도선
		if (Math.min(px, py) > I + 4.6 && Math.min(px, py) < I + 5.3) put(brass(0.55), 0.38);
		const far = Math.hypot(px - I, py - I);
		if (Math.abs(far - 11) < 0.4) put(brass(0.6), 0.5);
		for (const [p, q] of [[px, py], [py, px]]) if (p > I + 1 && p < I + (Math.round((q - I) / 3) % 4 ? 3 : 4.6) && q > I + 20 && q < I + 34 && Math.abs((q - I) / 3 - Math.round((q - I) / 3)) < 0.13) put(brass(0.6), 0.55);
		screw(x, y, x < N / 2 ? I : N - I, y < N / 2 ? I : N - I, 5.6, (x < N / 2 ? 0.6 : 2.3) + (y < N / 2 ? 0 : 0.9), put);
	});
}

// 선반 앞에 박는 이름표. 양 끝에 못이 있고, 높이는 늘리지 않는다.
function plate(name, top, bottom, line, shine) {
	const W = 56, H = 28, sd = rounded(W, H, 1.5, 4);
	draw(name, W, H, (x, y, put) => {
		const d = sd(x, y);
		if (d > 0) return put([0, 0, 0], 0.55 * (1 - d / 1.5));
		put(mix(top, bottom, y / H), 0.97);
		if (shine) put([255, 236, 190], shine * Math.exp(-Math.pow((y - 8) / 4, 2)));
		if (d > -1.7) put(brass(bevel(sd, x, y, -1.7, 0) * line), 1);
		screw(x, y, x < W / 2 ? 9 : W - 9, H / 2, 2.4, x < W / 2 ? 0.7 : 2.2, put);
	});
}
plate('T_UI_PlateDark', [38, 27, 18], [22, 15, 10], 0.6, 0);
plate('T_UI_Plate', [216, 170, 96], [164, 118, 56], 1.2, 0.25);
plate('T_UI_PlateHot', [246, 204, 122], [206, 148, 66], 1.4, 0.4);

// 제목 아래의 가름줄. 양 끝으로 사라진다.
draw('T_UI_Rule', 360, 20, (x, y, put) => {
	const far = Math.abs(x - 180), fade = clamp((176 - far) / 90);
	if (Math.abs(y - 10) < 0.9 && far > 12) put(brass(0.7 - 0.3 * (y - 10)), fade);
	if (Math.abs(y - 14) < 0.4 && far > 30) put(brass(0.55), 0.45 * fade);
	if (far > 40 && far < 100 && y > 3.5 + (Math.round(far / 5) % 4 ? 2.4 : 0) && y < 9 && Math.abs(far / 5 - Math.round(far / 5)) < 0.09) put(brass(0.6), 0.6 * fade);
	if (Math.abs(Math.hypot(far, y - 10) - 9) < 0.4) put(brass(0.6), 0.6);
	screw(x, y, 180, 10, 5, 0.6, put);
});

// 소리 크기 막대의 손잡이
draw('T_UI_Knob', 26, 26, (x, y, put) => {
	const d = Math.hypot(x - 13, y - 13);
	if (d > 11) return put([0, 0, 0], 0.5 * (1 - (d - 11) / 2));
	put(brass(0.58 - 0.45 * ((x - 13) * 0.45 + (y - 13) * 0.89) / 11), 1);
	if (d < 7.6) put(brass(0.55 + 0.4 * ((x - 13) * 0.45 + (y - 13) * 0.89) / 7.6), 1);
	if (d < 6.4) put([92, 58, 22], 0.9);
	if (d < 2.2) put([255, 206, 92], 1);
});

// 단계를 보여주는 막대. 파인 홈에 빛이 차오르고, 단계가 끝날 때마다 등이 켜진다.
{
	const groove = rounded(32, 14, 1, 6), light = rounded(16, 8, 0, 4);
	draw('T_UI_Track', 32, 14, (x, y, put) => {
		const d = groove(x, y);
		if (d > 0) return put([0, 0, 0], 0.5 * (1 - d));
		put(mix([6, 4, 3], [30, 20, 12], y / 14), 0.96);
		if (d > -1.6) put(brass(bevel(groove, x, y, -1.6, 0) * 0.85), 1);
	});
	draw('T_UI_Fill', 16, 8, (x, y, put) => {
		if (light(x, y) > 0) return;
		put(mix([255, 226, 130], [226, 128, 28], y / 8), 1);
		put([255, 250, 220], 0.75 * Math.exp(-Math.pow((y - 2.4) / 1.1, 2)));
	});
}
function lamp(name, lit) {
	draw(name, 40, 40, (x, y, put) => {
		const dx = x - 20, dy = y - 20, d = Math.hypot(dx, dy), slope = (dx * 0.45 + dy * 0.89);
		if (lit) put([255, 180, 60], 0.6 * Math.pow(clamp(1 - (d - 10) / 10), 2));
		if (d > 11) return put([0, 0, 0], 0.55 * (1 - (d - 11) / 1.6));
		put(brass(0.56 - 0.45 * slope / 11), 1);
		if (d < 8.6) put([14, 8, 4], 1);
		if (d < 7.8) {
			put(lit ? mix([255, 244, 180], [240, 150, 30], clamp(d / 7.8)) : mix([58, 42, 28], [26, 18, 12], clamp(d / 7.8)), 1);
			put([255, 255, 245], (lit ? 0.8 : 0.22) * Math.exp(-(Math.pow(dx + 2.4, 2) + Math.pow(dy + 3, 2)) / 5));
		}
	});
}
lamp('T_UI_Lamp', false);
lamp('T_UI_LampLit', true);

// 벽에 걸어 둔 테마의 표지판. 못 하나에 사슬 두 줄로 매단다. 또렷하게 보이도록 두 배로 그리고, 화면에는 절반 크기로 놓는다.
{
	const W = 128, H = 134, TOP = 52, NAIL = [64, 9], RINGS = [[24, 62], [104, 62]];
	const hash = (x, y) => { const v = Math.sin(x * 127.1 + y * 311.7) * 43758.5453; return v - Math.floor(v); };
	const smooth = t => t * t * (3 - 2 * t);
	const noise = (x, y) => { const i = Math.floor(x), j = Math.floor(y), u = smooth(x - i), v = smooth(y - j), a = hash(i, j), b = hash(i, j + 1); return (a + (hash(i + 1, j) - a) * u) * (1 - v) + (b + (hash(i + 1, j + 1) - b) * u) * v; };
	const sd = (x, y) => {	// 손으로 깎은 듯 가장자리가 조금 울퉁불퉁하다.
		const wave = 0.9 * (noise(x / 9, y / 9 + 7) - 0.5) * 2;
		const dx = Math.abs(x - 64) - 58 + 7, dy = Math.abs(y - (TOP + 38)) - 36 + 7;
		return Math.min(Math.max(dx, dy), 0) + Math.hypot(Math.max(dx, 0), Math.max(dy, 0)) - 7 + wave;
	};
	draw('T_UI_Sign', W * 2, H * 2, (px, py, put) => {
		const x = px / 2, y = py / 2;
		const shadow = sd(x - 2.5, y - 4);
		if (shadow < 6) put([0, 0, 0], 0.5 * clamp((6 - shadow) / 9));
		const d = sd(x, y);
		if (d < 0) {
			const bend = 5 * noise(x / 46, y / 30), grain = noise(x / 34, (y + bend) * 0.95) * 0.6 + noise(x / 12, (y + bend) * 2.6) * 0.4;
			const seam = Math.abs(y - (TOP + 38) - 1.2 * (noise(x / 25, 3) - 0.5));	// 널빤지 두 장을 이어 붙였다.
			put(mix([72, 40, 18], [138, 84, 42], grain), 1);
			put([255, 214, 150], 0.13 * clamp(1 - (y - TOP) / 50));
			if (seam < 1.1) put([24, 12, 5], 0.7 * (1 - seam / 1.1));
			if (d > -3) put(noise(x / 5, y / 5) > 0.35 ? (y < TOP + 38 ? [196, 136, 76] : [38, 20, 9]) : [70, 38, 18], 0.55 * clamp((d + 3) / 3));
			if (d < -5.4 && d > -6.5) put(brass(0.62 - 0.2 * (d + 5.9)), 0.85);
		}
		// 사슬. 고리를 눕혔다 세웠다 하며 잇는다.
		for (const [rx, ry] of RINGS) {
			const vx = rx - NAIL[0], vy = ry - NAIL[1], size = Math.hypot(vx, vy), ax = vx / size, ay = vy / size;
			const s = (x - NAIL[0]) * ax + (y - NAIL[1]) * ay, t = -(x - NAIL[0]) * ay + (y - NAIL[1]) * ax;
			if (s < 2 || s > size) continue;
			const step = size / 13, k = Math.floor(s / step), u = s - (k + 0.5) * step, flat = k % 2;
			const link = flat ? Math.abs(Math.hypot(Math.max(Math.abs(u) - 1.6, 0), t) - 1.7) - 0.65 : Math.hypot(Math.max(Math.abs(u) - 2.6, 0), t) - 0.8;
			if (link < 0.6) put([8, 4, 2], 0.6 * clamp((0.6 - link) / 0.6));
			if (link < 0) put(brass(0.6 - 0.22 * t), 1);
		}
		for (const [rx, ry] of RINGS) screw(x, y, rx, ry, 3.6, rx < 64 ? 0.5 : 2, put);
		screw(x, y, NAIL[0], NAIL[1], 5, 0.9, put);
	});
}

// 표지판 위에 다는 테마의 문양. 황동 메달에 새긴다. 안쪽이 음수이다.
{
	const circle = (x, y, r) => Math.hypot(x, y) - r;
	const line = (x, y, x1, y1, x2, y2, r) => { const vx = x2 - x1, vy = y2 - y1, t = clamp(((x - x1) * vx + (y - y1) * vy) / (vx * vx + vy * vy)); return Math.hypot(x - x1 - vx * t, y - y1 - vy * t) - r; };
	const marks = {
		// 톱니바퀴
		Workshop: (x, y) => { const a = Math.atan2(y, x), r = Math.hypot(x, y); return Math.max(r - (Math.cos(a * 8) > 0 ? 9.6 : 7.4), 3.2 - r); },
		// 잎사귀
		Nature: (x, y) => { const u = (x + y) * 0.707, v = (y - x) * 0.707; return Math.max(Math.min(Math.max(Math.hypot(u, v - 6.4), Math.hypot(u, v + 6.4)) - 11.2, line(u, v, 7, 0, 11, 0, 0.8)), 0.7 - Math.abs(v) - (u > 7 ? 2 : 0)); },
		// 물결 세 줄
		Sea: (x, y) => Math.max(Math.min(...[-5.5, 0, 5.5].map(k => Math.abs(y - k - 1.7 * Math.sin(x * 0.75)) - 1.15)), Math.abs(x) - 9.2 + Math.abs(y) * 0.22),
		// 고리를 두른 별
		Space: (x, y) => { const u = x * 0.93 + y * 0.37, v = y * 0.93 - x * 0.37, ring = Math.abs(Math.hypot(u, v * 3.1) - 10.4) - 1.5, ball = circle(x, y, 5.6); return Math.min(Math.max(ball, v > 0 ? 1.4 - Math.abs(Math.hypot(u, v * 3.1) - 10.4) : -9), v < 0 && ball < 1.3 ? 9 : ring); },
		// 껍질에 싼 사탕
		Candy: (x, y) => { const side = Math.abs(x) - 5.2, a = Math.atan2(y, x) + Math.hypot(x, y) * 0.3; return Math.min(Math.max(circle(x, y, 5.6), 0.8 - Math.abs(Math.sin(a * 1.5)) * Math.hypot(x, y)), side > 1 ? Math.max(Math.abs(y) - side * 0.9 - 0.8, side - 5.4 + 0.7 * Math.cos(y * 2.2)) : 9); }
	};
	for (const [name, mark] of Object.entries(marks)) draw('T_UI_Mark' + name, 68, 68, (px, py, put) => {
		const x = px / 2 - 17, y = py / 2 - 17, d = Math.hypot(x, y), slope = (x * 0.45 + y * 0.89) / 15;
		if (d > 15) return put([0, 0, 0], 0.55 * clamp(1 - (d - 15) / 1.8));
		put(brass(0.6 - 0.45 * slope), 1);
		if (d < 13) put(brass(0.42 + 0.3 * slope), 1);
		if (d < 12.4) put(mix([214, 168, 94], [150, 104, 48], (y + 13) / 26), 1);
		const m = mark(x * 1.02, y * 1.02);
		if (mark(x * 1.02, (y - 0.7) * 1.02) < 0 && d < 12) put([255, 236, 184], 0.75);	// 새긴 자리의 아래쪽 모서리가 빛난다.
		if (m < 0) put([52, 28, 10], clamp(-m * 2 + 0.35));
	});
}

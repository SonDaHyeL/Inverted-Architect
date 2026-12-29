// 검은 바탕의 로고 그림(PNG)에서 바탕을 지우고 로고만 남긴다: node make_logo.js <그림> <출력 폴더> <왼쪽> <위> <너비> <높이>
const fs = require('fs'), { readPng, writePng } = require('./png.js');
const [, , input, out, X, Y, W, H] = process.argv, [x0, y0, w, h] = [X, Y, W, H].map(Number);

const Floor = 7, Solid = 2.6;	// 이보다 어두우면 바탕이다. 글자 속 그늘이 비치지 않게 어두운 곳도 넉넉히 불투명하게 둔다.
const { width, n, d } = readPng(input), o = Buffer.alloc(w * h * 4);
for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) {
	const p = ((y + y0) * width + x + x0) * n, t = (y * w + x) * 4, c = [0, 1, 2].map(k => Math.max(d[p + k] - Floor, 0) * 255 / (255 - Floor)), top = Math.max(...c);
	const edge = Math.min(1, Math.min(x, y, w - 1 - x, h - 1 - y) / 8), a = Math.min(1, top * Solid / 255);
	for (let k = 0; k < 3; k++) o[t + k] = a ? Math.min(255, Math.round(c[k] / a)) : 0;
	o[t + 3] = Math.round(255 * a * edge);
}
fs.mkdirSync(out, { recursive: true });
writePng(`${out}/T_Logo.png`, w, h, o);
console.log('T_Logo', w, h);

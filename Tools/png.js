// PNG 그림을 읽고 쓰는 도구. make_logo.js와 make_ui.js가 함께 쓴다.
const fs = require('fs'), zlib = require('zlib');

function readPng(file) {
	const b = fs.readFileSync(file), width = b.readUInt32BE(16), height = b.readUInt32BE(20), n = b[25] === 6 ? 4 : 3, parts = [];
	for (let p = 8; p < b.length;) { const size = b.readUInt32BE(p); if (b.toString('latin1', p + 4, p + 8) === 'IDAT') parts.push(b.subarray(p + 8, p + 8 + size)); p += size + 12; }
	const raw = zlib.inflateSync(Buffer.concat(parts)), line = width * n, d = Buffer.alloc(line * height);
	for (let y = 0; y < height; y++) {
		const filter = raw[y * (line + 1)];
		for (let x = 0; x < line; x++) {
			const a = x >= n ? d[y * line + x - n] : 0, u = y ? d[(y - 1) * line + x] : 0, c = x >= n && y ? d[(y - 1) * line + x - n] : 0, q = a + u - c;
			const near = Math.abs(q - a) <= Math.abs(q - u) && Math.abs(q - a) <= Math.abs(q - c) ? a : Math.abs(q - u) <= Math.abs(q - c) ? u : c;
			d[y * line + x] = raw[y * (line + 1) + 1 + x] + [0, a, u, (a + u) >> 1, near][filter];
		}
	}
	return { width, height, n, d };
}

function writePng(file, width, height, d) {
	const table = Array.from({ length: 256 }, (_, v) => { for (let k = 0; k < 8; k++) v = v & 1 ? 0xedb88320 ^ (v >>> 1) : v >>> 1; return v >>> 0; });
	const crc = b => { let c = ~0; for (const v of b) c = table[(c ^ v) & 255] ^ (c >>> 8); return (~c) >>> 0; };
	const chunk = (name, data) => { const size = Buffer.alloc(4), sum = Buffer.alloc(4), t = Buffer.concat([Buffer.from(name), data]); size.writeUInt32BE(data.length); sum.writeUInt32BE(crc(t)); return Buffer.concat([size, t, sum]); };
	const head = Buffer.alloc(13), raw = Buffer.alloc((width * 4 + 1) * height);
	head.writeUInt32BE(width); head.writeUInt32BE(height, 4); head[8] = 8; head[9] = 6;
	for (let y = 0; y < height; y++) d.copy(raw, y * (width * 4 + 1) + 1, y * width * 4, (y + 1) * width * 4);
	fs.writeFileSync(file, Buffer.concat([Buffer.from([137, 80, 78, 71, 13, 10, 26, 10]), chunk('IHDR', head), chunk('IDAT', zlib.deflateSync(raw)), chunk('IEND', Buffer.alloc(0))]));
}

module.exports = { readPng, writePng };

"""Static libraries: putting objects together."""
from __future__ import annotations

import struct


def library(parts: list) -> bytes:
    """Build a static library from [(member name, contents, [public names])]."""
    longs, heads = b'', []
    for name, _, _ in parts:
        n = name.encode('latin-1') + b'/'
        if len(n) > 16:
            n, longs = b'/%d' % len(longs), longs + name.encode('latin-1') + b'\0'
        heads.append(n)
    index = [(n, i) for i, (_, _, names) in enumerate(parts) for n in names]
    order = sorted(index, key=lambda x: x[0].encode('latin-1'))
    text = lambda rows: b''.join(n.encode('latin-1') + b'\0' for n, _ in rows)
    head = lambda name, size: b'%-16s%-12d%-6s%-6s%-8d%-10d`\n' % (name, 0, b'', b'', 0, size)
    pad = lambda x: x + b'\n' * (len(x) & 1)
    one, two = 4 + 4 * len(index) + len(text(index)), 8 + 4 * len(parts) + 2 * len(order) + len(text(order))
    at, starts = 8 + 60 + one + (one & 1) + 60 + two + (two & 1) + (60 + len(longs) + (len(longs) & 1) if longs else 0), []
    for _, data, _ in parts:
        starts.append(at)
        at += 60 + len(data) + (len(data) & 1)
    out = b'!<arch>\n' + head(b'/', one) + pad(struct.pack('>I', len(index)) + b''.join(struct.pack('>I', starts[i]) for _, i in index) + text(index))
    out += head(b'/', two) + pad(struct.pack('<I', len(parts)) + struct.pack('<%dI' % len(starts), *starts) + struct.pack('<I', len(order)) + b''.join(struct.pack('<H', i + 1) for _, i in order) + text(order))
    if longs:
        out += head(b'//', len(longs)) + pad(longs)
    return out + b''.join(head(h, len(d)) + pad(d) for h, (_, d, _) in zip(heads, parts))

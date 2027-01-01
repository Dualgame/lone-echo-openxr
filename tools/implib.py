"""Make the import library of a DLL from a list of names: no code, just what link.exe needs to refer to the DLL.

config/link.json ("import_libraries") holds, for each library, the DLL and the functions with their hints (place in the
export table of the DLL).
"""
from __future__ import annotations

import struct

import coff

DATA, ALIGN2, ALIGN4, ALIGN8 = 0xC0000040, 0x200000, 0x300000, 0x400000
SECTION_SYMBOL, STATIC, EXTERNAL = 104, 3, 2


def _object(stamp: int, sections: list, symbols: list) -> bytes:
    """sections: [(name, flags, contents, [(offset, symbol)])], symbols: [(name, value, section, class)]"""
    symbols = [('@comp.id', stamp, -1, STATIC), *symbols]
    at, heads, body = 20 + 40 * len(sections), b'', b''
    for name, flags, data, relocations in sections:
        raw = at + len(body)
        body += data
        rel = at + len(body) if relocations else 0
        for offset, symbol in relocations:
            body += struct.pack('<IIH', offset, symbol + 1, 3)                 # 3: address relative to the image
        heads += struct.pack('<8s6I2HI', name.encode(), 0, 0, len(data), raw, rel, 0, len(relocations), 0, flags)
    table, strings = b'', b''
    for name, value, section, kind in symbols:
        field = name.encode('latin-1')
        if len(field) > 8:
            field, strings = struct.pack('<II', 0, 4 + len(strings)), strings + field + b'\0'
        table += struct.pack('<8sIhHBB', field, value, section, 0, kind, 0)
    return struct.pack('<HHIIIHH', 0x8664, len(sections), 0, at + len(body), len(symbols), 0, 0) + heads + body + table + struct.pack('<I', 4 + len(strings)) + strings


def make(spec: dict) -> bytes:
    dll, stamp = spec['dll'], spec['stamp']
    stem = dll.rsplit('.', 1)[0]
    text = dll.encode() + b'\0'
    descriptor, end, thunks = f'__IMPORT_DESCRIPTOR_{stem}', '__NULL_IMPORT_DESCRIPTOR', f'\x7f{stem}_NULL_THUNK_DATA'
    parts = [
        (dll, _object(stamp, [('.idata$2', DATA | ALIGN4, bytes(20), [(12, 2), (0, 3), (16, 4)]), ('.idata$6', DATA | ALIGN2, text + bytes(len(text) & 1), [])],
                      [(descriptor, 0, 1, EXTERNAL), ('.idata$2', DATA, 1, SECTION_SYMBOL), ('.idata$6', 0, 2, STATIC), ('.idata$4', DATA, 0, SECTION_SYMBOL),
                       ('.idata$5', DATA, 0, SECTION_SYMBOL), (end, 0, 0, EXTERNAL), (thunks, 0, 0, EXTERNAL)]), [descriptor]),
        (dll, _object(stamp, [('.idata$3', DATA | ALIGN4, bytes(20), [])], [(end, 0, 1, EXTERNAL)]), [end]),
        (dll, _object(stamp, [('.idata$5', DATA | ALIGN8, bytes(8), []), ('.idata$4', DATA | ALIGN8, bytes(8), [])], [(thunks, 0, 1, EXTERNAL)]), [thunks])]
    for name, hint in spec['functions']:
        names = name.encode() + b'\0' + text
        parts.append((dll, struct.pack('<HHHHIIHH', 0, 0xFFFF, 0, 0x8664, 0, len(names), hint, 4) + names, ['__imp_' + name, name]))
    return coff.library(parts)

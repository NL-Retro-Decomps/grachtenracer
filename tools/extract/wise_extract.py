#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Unpack the game's files, with their names, from the Setup.EXE on your own CD.

Usage: python3 -I tools/extract/wise_extract.py Setup.EXE output-folder

Nothing from the installer is run. Setup.EXE is a Wise installer: a row of
deflate streams, each followed by its CRC-32. One of the first streams is the
install script. It has a record for every file it installs, with the place of the
file's stream, its size, its CRC-32 and its name. This script unpacks the files that
go to the game's folder (%MAINDIR%) and checks every size and CRC-32.

wise_scan.py finds the streams without the script, and so without names.
The files are the game's: never commit or share them.
"""
import struct
import sys
import zlib
from pathlib import Path

MAIN_FOLDER = b'%MAINDIR%\\'
# A file record, up to the name: flags, start and end of the stream, date, time,
# unpacked size, 20 bytes we don't use, CRC-32.
RECORD = struct.Struct('<HIIHHI20xI')
MAX_SIZE = 256 << 20
FIRST_STREAMS = 0x100000  # the script is within the first megabyte


def inflate(data, start, end=None):
    """The unpacked deflate stream at start and its packed size, or None."""
    stream = zlib.decompressobj(-15)
    parts, size, at, step = [], 0, start, 512
    end = len(data) if end is None else min(end, len(data))
    try:
        while not stream.eof and at < end:
            stop = min(at + step, end)
            part = stream.decompress(data[at:stop], MAX_SIZE + 1 - size)
            parts.append(part)
            size += len(part)
            if size > MAX_SIZE:
                return None
            at, step = stop, 1 << 16
    except zlib.error:
        return None
    if not stream.eof:
        return None
    return b''.join(parts), at - start - len(stream.unused_data)


def find_script(data):
    """The unpacked install script and the place where its stream ends."""
    at = 0
    while at < min(len(data), FIRST_STREAMS):
        found = inflate(data, at)
        if found:
            content, packed = found
            after = at + packed
            if data[after:after + 4] == struct.pack('<I', zlib.crc32(content)):
                if MAIN_FOLDER in content:
                    return content, after + 4
                at = after + 4
                continue
        at += 1
    sys.exit('no Wise install script found: is this the Setup.EXE from the CD?')


def read_records(script, limit):
    records = []
    at = script.find(MAIN_FOLDER)
    while at >= 0:
        name_start = at + len(MAIN_FOLDER)
        name_end = script.find(b'\0', name_start)
        if at >= RECORD.size and name_end > name_start:
            _, start, end, _, _, size, crc = RECORD.unpack_from(script, at - RECORD.size)
            # The name also occurs outside file records; those bytes make no sense as one.
            if start < end <= limit and 0 < size <= MAX_SIZE and end - start <= size + 4096:
                records.append((start, end, size, crc, script[name_start:name_end].decode('cp1252')))
        at = script.find(MAIN_FOLDER, name_start)
    return records


def unpack(data, base, record):
    start, end, size, crc, _ = record
    found = inflate(data, base + start, base + end)
    if found and len(found[0]) == size and zlib.crc32(found[0]) == crc:
        return found[0]
    return None


def find_base(data, after_script, records):
    """The place that the records count from: the first one where a file unpacks."""
    probe = min(records, key=lambda record: record[2])
    last = max(record[1] for record in records)
    for base in range(after_script, len(data) - last + 1):
        if unpack(data, base, probe) is not None:
            return base
    sys.exit('the files named in the install script are not in this Setup.EXE')


def safe_path(folder, name):
    parts = name.replace('/', '\\').split('\\')
    if any(part in ('', '.', '..') or ':' in part for part in parts):
        sys.exit(f'refusing the file name {name!r}')
    return folder.joinpath(*parts)


def main():
    if len(sys.argv) != 3:
        sys.exit('usage: python3 -I tools/extract/wise_extract.py Setup.EXE output-folder')
    folder = Path(sys.argv[2])
    if folder.exists() and (not folder.is_dir() or any(folder.iterdir())):
        sys.exit(f'{folder} already exists and is not an empty folder')
    data = memoryview(Path(sys.argv[1]).read_bytes())
    script, after_script = find_script(data)
    records = read_records(script, len(data))
    if not records:
        sys.exit('the install script names no files')
    base = find_base(data, after_script, records)
    failed, written = [], set()
    for record in records:
        name = record[4]
        path = safe_path(folder, name)
        content = unpack(data, base, record)
        if content is None:
            failed.append(name)
            continue
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(content)
        written.add(str(path).lower())
    print(f'{folder}: {len(written)} files, every size and CRC-32 checked. Never commit or share them.')
    if failed:
        print(f'{len(failed)} files did not unpack:', *failed, sep='\n  ')
        sys.exit(1)


if __name__ == '__main__':
    main()

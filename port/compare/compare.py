#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Compare two race logs (see README.md in this folder).

Usage: python3 -I port/compare/compare.py ORIGINAL PORT [--every N]

Prints how far apart the boats are, and the first frame in which something other than
the last digits differs.
"""
import argparse
import math
import struct

HEAD = struct.Struct('<4i')         # frame, state of the race, a random number, boats
RECORD = struct.Struct('<3i16f')    # character, laps, waypoint; time, 12 of the matrix, 3 of the speed


def read(path):
    data = open(path, 'rb').read()
    frames, at = [], 0
    while at + HEAD.size <= len(data):
        head = HEAD.unpack_from(data, at)
        at += HEAD.size
        if at + RECORD.size * head[3] > len(data):
            break
        boats = {}
        for _ in range(head[3]):
            record = RECORD.unpack_from(data, at)
            boats[record[0]] = record
            at += RECORD.size
        frames.append((head, boats))
    return frames


def position(record):
    return record[7], record[11], record[15]  # the last column of the matrix


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('original')
    parser.add_argument('port')
    parser.add_argument('--every', type=int, default=250, help='print every N frames (default: 250)')
    options = parser.parse_args()
    original, port = read(options.original), read(options.port)
    count = min(len(original), len(port))
    print(f'{len(original)} and {len(port)} frames')

    first = {}

    def note(what, frame, detail=''):
        first.setdefault(what, f'frame {frame} {detail}')

    worst = 0.0
    print('frame  state  boat furthest apart  in a straight line')
    for i in range(count):
        (head, boats), (other_head, other_boats) = original[i], port[i]
        if head[1] != other_head[1]:
            note('state of the race', i, f'{head[1]} and {other_head[1]}')
        if head[2] != other_head[2]:
            note('random number', i)
        if boats.keys() != other_boats.keys():
            print(f'frame {i}: not the same boats')
            break
        far, who = 0.0, 0
        for character, record in boats.items():
            other = other_boats[character]
            if record != other:
                note('any bit', i, f'boat {character}')
            if record[1:3] != other[1:3]:
                note('lap or waypoint', i, f'boat {character}')
            apart = math.dist(position(record), position(other))
            if apart > far:
                far, who = apart, character
            for limit in (0.001, 0.01, 0.1, 1.0, 10.0):
                if apart > limit:
                    note(f'more than {limit}', i, f'boat {character}')
        worst = max(worst, far)
        if i % options.every == 0 or i == count - 1:
            print(f'{i:5}  {head[1]:5}  {who:4}                {far:.6f}')
    print(f'most: {worst:.6f}')
    for what, text in first.items():
        print(f'first with a different {what}: {text}' if not what.startswith('more') else f'first {what}: {text}')
    if not first:
        print('the same to the last bit')


if __name__ == '__main__':
    main()

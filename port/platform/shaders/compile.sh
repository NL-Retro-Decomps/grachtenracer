#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
# Compiles the shaders to shaders.h, which is in the repository so that building
# the port takes no shader compiler. Run it after changing a shader; it needs
# glslangValidator (Ubuntu: glslang-tools).
set -e
cd "$(dirname "$0")"
out=shaders.h
work=$(mktemp -d)
trap 'rm -r "$work"' EXIT
{
    echo "// Made by compile.sh from face.vert and face.frag: SPIR-V. Don't edit."
    echo
    echo "#include <stdint.h>"
} > "$out"
for shader in face.vert face.frag; do
    name=g_$(echo "$shader" | tr . _)
    ${GLSLANG:-glslangValidator} -V --quiet --vn "$name" -o "$work/$name.h" "$shader"
    { echo; grep -v '^\s*//' "$work/$name.h" | grep -v '#pragma once' | sed 's/[[:space:]]*$//'; } >> "$out"
done

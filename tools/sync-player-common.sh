#!/bin/sh
set -eu
source_dir=$(CDPATH= cd -- "$(dirname -- "$0")/../player_common" && pwd)
mode=${1:---check}
case "$mode" in --check|--write) shift ;; *) echo "Usage: $0 --check|--write PLAYER_DIR..." >&2; exit 2 ;; esac
if [ "$#" -eq 0 ]; then echo "Specify at least one player repository." >&2; exit 2; fi
for player_dir do
    test -f "$player_dir/default/Makefile"
    if [ "$mode" = --write ]; then mkdir -p "$player_dir/player_common"; fi
    for source_file in "$source_dir"/*; do
        name=${source_file##*/}
        if [ "$mode" = --write ]; then
            cp "$source_file" "$player_dir/player_common/$name"
        else
            cmp "$source_file" "$player_dir/player_common/$name"
        fi
    done
done

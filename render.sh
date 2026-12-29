#!/usr/bin/env bash
set -eu
mkdir -p Demos
names=(Velvet-Strings Amber-Drawbars Midnight-Tines Felt-Air Afterglow Coastal-Nylon)
ids=(129 131 130 133 134 135)
for i in 0 1 2 3 4 5; do
  ffmpeg -loglevel error -y -f f32le -ar 48000 -ac 2 -i "${ids[i]}.raw" -af 'afade=t=out:st=10:d=1' -metadata title="${names[i]}" -c:a aac -b:a 256k -movflags +faststart "Demos/${names[i]}.m4a"
done
cat 129.raw 131.raw 130.raw 133.raw 134.raw 135.raw | ffmpeg -loglevel error -y -f f32le -ar 48000 -ac 2 -i - -metadata title="Velora • Sound preview" -c:a aac -b:a 256k -movflags +faststart Velora.m4a

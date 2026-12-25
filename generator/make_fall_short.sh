#!/usr/bin/env bash
# "Fall into a black hole" Short: VOICE=<folder with fa0..5.wav> make_fall_short.sh <out.mp4>. Picture: one 30 s Muse clip (Eyal), 24 fps.
set -euo pipefail
cd "$(dirname "$0")"; OUT=$(realpath -m "$1"); C=../scenes/fall_clip/fall_full.mp4; TD=$(mktemp -d); U="scale=1080:1920:flags=lanczos,unsharp=5:5:0.45:5:5:0,setsar=1,format=yuv420p"
python3 fall_audio.py "$TD/a.wav" "$VOICE"
python3 fall_text.py | ffmpeg -v error -y -i "$C" -f rawvideo -pix_fmt rgba -s 1080x420 -r 24 -i - -i "$TD/a.wav" -filter_complex "[0:v]split=3[x][y][z];[x]trim=9.3:13.15,setpts=PTS-STARTPTS,$U,fps=24[p];[y]trim=0.6:9.3,setpts=(PTS-STARTPTS)/17.4,fps=24,reverse,$U,trim=end_frame=12,setpts=PTS-STARTPTS[q];[z]trim=0.6:30,setpts=PTS-STARTPTS,$U,fps=24[r];[p][q][r]concat=n=3:v=1[v0];[v0][1:v]overlay=0:150[v]" -map "[v]" -map 2:a -af "loudnorm=I=-15:TP=-2" -ar 44100 -r 24 -c:v libx264 -preset veryfast -crf 18 -pix_fmt yuv420p -g 48 -c:a aac -b:a 160k -t 33.6 -movflags +faststart "$OUT"
rm -rf "$TD"; ls -la "$OUT"

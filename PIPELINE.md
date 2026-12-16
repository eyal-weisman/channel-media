# ew Rain & Sleep — production pipeline

- `generator/*.c` — procedural scenes (rain = city skyline, window = rain on glass with bokeh, snow = pine forest). Raw RGB frames to stdout; `-DW -DH -DSECS` set size/length; loops are seamless.
- `generator/audio_v2.py out.wav secs "thunder,times" drops_per_sec seed` — original rain audio, seamless loop, no clicks.
- `generator/make_short.sh scene out.mp4 "line1" "line2" [secs] [seed] [hook]` — finished vertical Short.
- Finished Shorts go in `shorts/` (<100 MB each); upload via Windsor `youtube_upload_video` from the raw.githubusercontent.com URL, always **private**. Publishing needs Eyal's explicit OK.
- `shorts/LOG.md` — what was uploaded, when, video id.

Channel: "ew Rain & Sleep" (@ewRainSleep), Windsor YouTube account id 213843. Windsor trial: 1 upload/day, resets midnight Pacific.
Strategy: (1) "real night" non-repeating 8h videos that fade to dark, no thunder after 30 min; (2) viewer-requested scenes; (3) functional videos (study timer, breathing). Shorts open with a hook in the first second.

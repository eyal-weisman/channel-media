# ew Rain & Sleep — production pipeline

- `generator/*.c` — procedural scenes (rain = city skyline, window = rain on glass with bokeh, snow = pine forest). Raw RGB frames to stdout; `-DW -DH -DSECS` set size/length; loops are seamless.
- `generator/audio_v2.py out.wav secs "thunder,times" drops_per_sec seed` — original rain audio, seamless loop, no clicks.
- `generator/make_short.sh scene out.mp4 "line1" "line2" [secs] [seed] [hook]` — finished vertical Short. `scene` can also be an image scene in `scenes/<name>/` (e.g. `cabin`): the animated still is shown large in the middle over a blurred copy, audio = rain + that scene's fire_audio.py. Mark "altered or synthetic" in Studio for these.
- Finished Shorts go in `shorts/` (<100 MB each); upload via Windsor `youtube_upload_video` from the raw.githubusercontent.com URL, always **private**. Publishing needs Eyal's explicit OK.
- `shorts/LOG.md` — what was uploaded, when, video id.

Channel: "ew Rain & Sleep" (@ewRainSleep), Windsor YouTube account id 213843. Windsor trial: 1 upload/day, resets midnight Pacific.
Strategy: (1) "real night" non-repeating 8h videos that fade to dark, no thunder after 30 min; (2) viewer-requested scenes; (3) functional videos (study timer, breathing). Shorts open with a hook in the first second.

## Image-based scenes (Gemini images by Eyal, animated here)
- `scenes/cabin/` — cabin_source.jpg (Gemini, realistic → mark "altered or synthetic" on upload), cabin.c (rain on window, fire flicker, cup steam; reads bg.rgb 1920x1080: `ffmpeg -i cabin_source.jpg -vf scale=1920:1080 -f rawvideo -pix_fmt rgb24 bg.rgb`), fire_audio.py (crackle + roar loop).
- `generator/night_audio.py HOURS` — non-repeating "real night" audio (s16le 48 kHz stereo to stdout; heavy rain, thunder only in first 25 min, softens over the night).
- Long "real night" video = 15 min of scene fading to black + black segment + night audio, assembled on Eyal's PC with `long/<slug>/Build-NightVideo.ps1` (downloads a 20 s seamless scene loop + night_audio.py from this repo, pipes the audio into ffmpeg; needs ffmpeg + Python/numpy). Each long video folder also has thumbnail.jpg and UPLOAD.md (title, description, tags, Studio settings).
- Plan doc: https://claude.ai/artifact/VV2y3N8or7WH6jpjMMGeNf

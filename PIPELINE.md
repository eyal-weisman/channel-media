# Science-disaster Shorts (current format, since 2026-12-23)

- Reference look: `shorts/short10_moon_falls.mp4`. Match its realism, pacing, typography and sound level.
- `generator/moon.c` - realistic space renderer (NASA maps from `scenes/space/`, linear light, clouds, city lights, atmosphere, bloom, shaded rock fragments, burning surface). Copy it as the base for a new scene. Accepts `first_frame end_frame` for parallel rendering, so every frame must depend only on t.
- `generator/moon_audio.py` - sound design. `generator/make_moon_short.sh out.mp4` - parallel render, captions, live counter, loudness (-15 LUFS). About 3-5 minutes on 2 cores.
- `generator/space.h` - shared helpers. `generator/sun.c`, `sun_audio.py`, `make_sun_short.sh` - Sun scene with the cold open: video time tv is remapped to scene time (climax clip, rewind, story); captions, counters and audio use the same remap. Copy this for new Shorts. Full render about 6-9 minutes, so run it in the background.
- Fast preview: `MOON_CFLAGS=-DSTEP=15 RATE=2 bash make_moon_short.sh preview.mp4`, then look at a contact sheet. Do this before every full render.
- Lessons: pure black space (no haze); captions at the top, y 190-330; nothing collides with them; counter at y 1600; bodies large in frame; no hard-edged glow; rocks irregular, not round.
- `branding/` - channel profile picture and banner.
- Maps come only from this repo or from npm/PyPI packages with a clear license. Do not download from other GitHub repositories.

- `generator/rogue.c`, `rogue_audio.py`, `make_rogue_short.sh` - rogue planet flyby (short19): Earth stretch, tidal floods on the coasts, glowing crack network, ice spreading from the poles, receding Sun; reusable for any close-pass or freeze story. About 4 min on 2 cores. Audio uses one fixed gain + limiter instead of loudnorm, because dynamic loudnorm made the quiet opening louder than the climax.

# Long videos (since 2026-12-29)
- `long/five_ways/`: script.txt -> narrate.py -> timeline.py (shots cut on narration lines) -> render.py (scenes.c + shots.h) -> score.py -> overlay.py -> assemble.py. New video = new script, shots.h, CUES in timeline.py, overlays and score cues. Preview any shot with `./scenes <shot> <seconds> <f0> <f1>`.

- **Shorts on the same renderer (best look so far, short20):** `generator/mars.h` + `make_mars_short.py` compile scenes.c with W=1080, H=1920, 30 fps and a custom shot. Copy mars.h for new Shorts. Textures in the work dir: earth_day.rgb 4096x2048, earth_night.rgb 2048x1024, earth_clouds.g 4096x2048, earth_spec.g 2048x1024, moon.rgb 4096x2048, moon_bump.g 2048x1024 (ffmpeg rawvideo from scenes/space/).

- **Short sound - RULE (Eyal, 31.12): every Short gets its OWN score.** He does not like hearing the same music in every video (short20-22 all used the dread palette). Write a new score file per Short (like `generator/score_vanish.py`), with different instruments, rhythm and key from the last few, still dramatic and tonal, no noise layers. `space_music2.py dread` is no longer the default; do not reuse a score palette for two Shorts in a row. List the palette of each Short in LOG.md.

# Old rain format (retired, kept for reference)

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

## Narration (free, runs locally)
Kokoro-82M (Apache-2.0). Weights: npm `kokoro-q8-shards` (join the 6 parts, sha256 fbae9257...a1478); voices: npm `kokoro-js` (package/voices); runtime: pip `kokoro-onnx soundfile`. Example with ducked background: `generator/narrate_sample.py` (paths expect those packages unpacked next to it). **Chosen by Eyal 2026-12-24: am_michael (American), speed 0.92.** Use it for all long videos.

## Higher realism (Eyal asked 2026-12-24)
- Blender works here for free: `pip install --break-system-packages bpy` (5.3.1, Cycles on CPU). `generator/blender_test.py`: real shadows, crater relief, depth of field. Measured 37 s per 1080x1920 frame at 32 samples with denoising on 2 cores, so a whole Short would take about 12 hours.
- Therefore: use Blender only for hero shots (2-3 s: impact, breakup), at 720x1280 with fewer samples, then upscale; render in the background in chunks. Everything else stays in the C renderer. Rocks need finer subdivision, smooth shading and real rock textures; the test rocks look like clay.
- Black hole: do not use Blender. Trace bent light paths per pixel in the C renderer (gravitational lensing, photon ring, Doppler-brightened disk).
- Cheap gains everywhere: motion blur (average 4 sub-frames), camera moving in 3D with parallax, foreground debris out of focus, shadows of bodies on each other, a sense of scale.

- `generator/bh.c`, `bh_audio.py`, `bh_lines.py`, `make_bh_short.sh` (needs VOICE=folder with the narration wavs) - black hole with traced light, planet erosion into blocks and a stream, narration with ducking. Best current base for narrated Shorts. Full render about 6 minutes.

- `generator/giant.h` + `giant_cam.py` + `make_giant_short.py <work dir> <out>` (short21): three phases in extra(): star swelling behind Earth, wide solar-system view in AU with orbits and labels, Earth inside the star's gas. Reusable for size comparisons and heat stories. giant_cam.py repeats the timing and camera in Python for labels: keep both in step. `STEP=6` = quick preview (4 min); full render about 20 min.
- `space_music2.py` now takes a 6th argument: semitone shift (short21 uses -2), so Shorts do not all sound in the same key.

- `generator/arrive.h` + `arrive_cam.py` + `arrive_cues.py` + `make_arrive_short.py` (short21): labelled solar system seen from above, a body gliding in and swallowing planets, smooth log zooms, dissolve into a close-up of Earth. Best base for any solar-system story.
- `space_music2.py` 7th argument: a cue sheet (.py) with hits, STR, CHO, FAL, BEAT at the video's own times; use it for every video longer than 30 s.

- `generator/vanish.h` + `vanish_cam.py` + `vanish_cues.py` + `make_vanish_short.py <work dir> <out>` (short22): inner solar system from above with a light-speed front (ring) that darkens planets and releases them from orbit, dive + dissolve to an Earth close-up whose light, ice and city lights follow a days/years table. Reusable for any "signal travels outward" story. Full render about 12 min, STEP=6 preview 3 min. Big soft glows: use sglow() there, not splat() (splat's square cut-off shows as a box).

- **Highest quality so far (short23, 1.1.2027): `generator/teaspoon/`.** `kitchen.py` = path-traced real-world scene in Blender Cycles (pip bpy) with pybullet physics, 1/r^2 pull and Voronoi shattering; CC0 wood and HDRI from npm `aframe-enviropacks` (unpack, pass its `asset` folder). `blast.c` = ray-traced Earth with a volumetric fireball, shock wall, ash layer and ballistic debris (3 s a frame). `make.py` joins both, bloom, captions, counter, `score.py`. Time on 2 cores: kitchen 240 frames at 67% and 20 samples about 3 h 45 min, space 40 min. Run the kitchen in one process (the physics is not identical between runs; it prints the break times for score.py). Preview: kitchen at 30%, 14 samples, step 2, then `make.py ... half`, about 25 min.
- Idea to reuse: start in an ordinary place filmed like a real video, then go out to space.

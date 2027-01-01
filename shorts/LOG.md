# Upload log

| date | file | video id | status | experiment |
|---|---|---|---|---|
| 2026-12-16 | short01_rainy_city_night.mp4 | hYH8CJsIWUY | public | lightning hook (baseline) |
| 2026-12-16 | short02 (v2, uploaded manually) | j8wFltUicm4 | public | lightning hook (baseline) |
| 2026-12-17 | short03_snow_forest.mp4 | EE1JDUyABic | public (approved 2026-12-17) | hook test: quiet POV-text opening, no lightning (vs short01/02); measure "stayed to watch" 72h after publish |
| 2026-12-18 | short04_window_quiet.mp4 | D0SrqFVJE4U | public (published by Eyal) | hook test: quiet POV-text opening, no lightning, same window scene as lightning-hook short02 (direct A/B); measure "stayed to watch" 72h after publish |
| 2026-12-19 | short05_city_quiet.mp4 | cIi55Wj1oT8 | private – awaiting approval | hook test: quiet POV-text opening, no lightning, same city scene as lightning-hook short01 (direct A/B); measure "stayed to watch" 72h after publish |
| 2026-12-20 | short06_cabin_fire.mp4 | qcWziYb5VvI | private – awaiting approval | scene test 1/3: Gemini cabin (realistic) vs illustrated short03-05, quiet POV text, no lightning; measure "stayed to watch" 72h after publish; mark "altered or synthetic" |
| 2026-12-21 | short07_cabin_embers.mp4 | mlNpbtM9f_w | private – awaiting approval | scene test 2/3: Gemini cabin (realistic) vs illustrated short03-05, quiet POV text ("POV: 2am and you're still warm"), no lightning, seed 7; measure "stayed to watch" 72h after publish; mark "altered or synthetic" |
| 2026-12-22 | short08_cabin_nowifi.mp4 | iOMBcYXlk90 | private – awaiting approval | scene test 3/3: Gemini cabin (realistic) vs illustrated short03-05, quiet text opening ("This cabin has no Wi-Fi"), no lightning, seed 13; measure "stayed to watch" 72h after publish; mark "altered or synthetic" |
| 2026-12-23 | short09_cabin_stay.mp4 | 38RTHa1Msac | private – awaiting approval | scene test extra sample 4: Gemini cabin (realistic) vs illustrated short03-05, quiet text opening ("Nobody knows you're here"), no lightning, seed 21; added while 3/3 window awaits publish+72h; mark "altered or synthetic" |
| 2026-12-23 | short10_moon_falls.mp4 | uploaded manually by Eyal (id to be filled in from Windsor get_data) | public, published by Eyal himself on 2026-12-23. DO NOT UPLOAD AGAIN; make a new Short on 2026-12-24 | hook test, type = question ("What if the Moon fell to Earth?"); new science-disaster format, realistic renderer |
| 2026-12-24 | short11_earth_sun.mp4 | uploaded manually by Eyal (id to be filled in from Windsor get_data) | public, published by Eyal 2026-12-24 | opening type = claim ("Earth would hit the Sun in just 65 days") + first COLD OPEN: 2.2 s of the climax, 0.7 s rewind, "65 days earlier..." |
| 2026-12-24 (for 25.12) | short12_black_hole.mp4 | l3L_nFEvyMg | private - REPLACED by short12b, keep private, do not publish | narration test 1: claim hook + cold open + am_michael voice; traced light bending |
| 2026-12-27 | short13_asteroid.mp4 | OKNHEesSSw0 | private - Eyal marks AI use and publishes | claim hook + cold open; narration + AI shots (does not decide the narration test) |
| 2026-12-31 | short21_stephenson.mp4 | 3kPWDjMoEys | public, published by Eyal 31.12 (comment pinned) | question hook, no cold open; calm wide solar-system story (not a clean fast/slow data point) |
| 2027-01-01 | short23_teaspoon.mp4 | uV8rPPg64gE | public, AI use marked and published by Eyal 1.1 | claim hook, no cold open; FAST type (first damage ~1.2 s); new realistic look (path-traced kitchen) |

## Data check 2026-12-19 (Windsor; analytics lag ~2 days, lifetime views as of today)
| video | hook | lifetime views | day-1 views | engaged/views day 1 |
|---|---|---|---|---|
| short01 hYH8CJsIWUY | lightning | 419 | 416 | 56/416 = 13% |
| short02 j8wFltUicm4 | lightning | 140 | 131 | 17/131 = 13% |
| short03 EE1JDUyABic | quiet POV | 20 | 6 | 4/6 (too few) |
| short04 D0SrqFVJE4U | quiet POV | 5 | n/a yet | n/a |
| long mPcLywxSwWM (8h) | — | 4 | 3 | avg view 0.5% |
Reading: first two Shorts got YouTube's new-channel test batch, but ~87% swiped away; distribution then dropped. Quiet-vs-lightning is confounded with that drop, so no verdict yet.

## Experiment change 2026-12-19 (approved by Eyal)
Next 3 Shorts (2026-12-20..22): scene = Gemini cabin (`make_short.sh cabin ... hook 0`), quiet POV text opening, new text each. Compare "stayed to watch" at 72h vs short03-05. Hypothesis: 13% -> 25%+. Mark "altered or synthetic" in Studio.

## Channel conversion 2026-12-23 (decided by Eyal)
Rain & sleep -> realistic science-disaster simulations. Rain Shorts short05-09 stay private and are not to be published. The cabin scene test closed without a result.
Eyal approved the look of short10 as THE channel format, and asked for one Short a day in this format. Later the same day he chose: Claude uploads PRIVATE, Eyal marks "AI use: yes" and makes it public.
Hook test: alternate the opening type (question / surprising claim), 3 of each, label the type in every row. Next = claim.

## Upload metadata for short10
Title: What If the Moon Fell to Earth? 🌕💥 #space #science #whatif
Category 28, public, not made for kids. Tags: what if, moon, moon falls to earth, roche limit, space simulation, astronomy, physics, science explained, earth, shorts
Description:
What if the Moon fell to Earth? It would never hit us in one piece.

• At half its distance, the Moon's tidal pull would be about 8x stronger (tidal force grows with 1/distance³).
• Around 18,000 km from Earth's center it would cross the Roche limit, where Earth's gravity pulls it apart.
• The debris would spread into a ring, and part of it would rain down.
• In reality the Moon is moving away from us, about 3.8 cm every year.

This is a thought experiment, not a prediction. Animation is not to scale.
More on the drifting Moon: https://www.space.com/astronomy/moon/the-moon-is-getting-slightly-farther-away-from-the-earth-each-year-a-physicist-explains-why

Earth and Moon maps: NASA. Original animation and sound design, made from scratch for this channel.

Which disaster should we simulate next?

#space #science #whatif #moon #earth #physics #astronomy #shorts

## Early reading for short10 (2026-12-23 22:42 Israel, from Eyal's Studio)
100 views, 35% stayed to watch (rain Shorts: 13%; day-30 target: 50%). Early and small sample, not the 72h measurement. Opening type = question.

## 2026-12-24: DONE IN CHAT, SCHEDULED RUN SHOULD NOT MAKE OR UPLOAD A SHORT TODAY
Eyal asked Claude to build the Sun Short in the live chat and uploads it himself. The 2026-12-24 run only reads this, makes nothing, uploads nothing and sends no message.

## Topic of 2026-12-24 (short11, built in chat)
Title: "What If Earth Fell Into the Sun?" Opening type = surprising claim. Hook: "Earth would hit the Sun / in just 65 days".
Premise: Earth's orbital motion stops and it falls. Live counter: days left + distance to the Sun.
Own calculations, verify all before use: free fall from 1 AU = 365.25/(4*sqrt(2)) = 64.6 days; arrival speed about 600 km/s; the Sun's tides tear a fluid Earth apart only about 1.5 solar radii from its centre.
Story: Sun grows in frame, oceans boil, atmosphere stripped, surface melts, Earth stretched and swallowed. Calming twist: Earth moves about 30 km/s sideways and nothing known could stop it.

## short10 update (2026-12-24 06:07 Israel, from Eyal's Studio)
1,700 views, almost 60% stayed to watch (first reading: 100 views, 35%). Above the day-30 target of 50% and the best result on the channel so far (rain best: 419 views, 13%). Final reading at 72h, 2026-12-26 evening.
short10, same morning: 6.6 watch hours (about 14 s per view, about 23 s per viewer who stayed, if the hours are for this video only), maybe 1 new subscriber. Weak point = subscribers, not retention.

## Format change 2026-12-24 (Eyal): cold open
Every Short now starts with about 2 s of its climax (impact within the first second), then a fast rewind, then the story from the start. Note: short11 differs from short10 in opening type AND cold open, so the two alone cannot separate the effects. From short11 on, all have the cold open and only question/claim alternates.
short11 facts: 65 days, day 41 Venus, day 57 Mercury: universetoday.com/articles/earth-stopped-orbiting-sun. Mass 332,900x, escape velocity 617.6 km/s: NASA Sun Fact Sheet. Own estimates: sunlight 1.9x / 6.7x (1/r^2); absorbed heat is under 1% of what boiling the oceans dry needs; 1500 K at the subsolar point about 12 h before impact.

## Schedule until 2026-12-30 (agreed direction with Eyal, 2026-12-24)
(Dates below were moved, see the short12b section.) Shorts: 25.12 Earth pulled into a black hole (hook = claim, narrated); 26.12 a 10 km asteroid (claim); 27.12 Earth stops spinning (question); 28-29.12 free choice from the topic list. NARRATION TEST (approved by Eyal 2026-12-24): the 25.12 black hole Short is built with narration from the start: voice am_michael, setup in PIPELINE.md, script and scene timing written for the voice, ducked original sound, short on-screen words that do not repeat the narration word for word, hook text still on screen from the first frame (many people watch muted) and spoken within the first second. Question/claim alternation is paused while narration is tested: use a claim hook, like short11. If it does well, make two more narrated Shorts before deciding on a default. Do not re-upload short11.
First long video, "5 Ways Earth Could End", 8-10 min, 1920x1080, under 100 MB: Moon, Sun, black hole, asteroid, stopped spin; open with the climax of the best-performing one.
- From 25.12, keep every new scene renderable in landscape too, and draft that scene's narration script with sources in long/five_ways/SCRIPT.md.
- 27-29.12: render the landscape scenes in the background, narrate with am_michael (see PIPELINE.md), few on-screen words (numbers and key terms only), ducked original sound, chapters, thumbnail.
- 30.12: upload it PRIVATE instead of a Short, send Eyal title, description with hashtags, thumbnail, and the AI-use step.
Eyal has no separate tags field on his phone: always give him hashtags inside the description block.

Realism upgrade (24.12): see "Higher realism" in PIPELINE.md. 25.12 black hole = physically traced light bending plus motion blur. 26.12 asteroid = first Short with a Blender hero shot of the impact, if it renders in time; otherwise the C renderer.

## One day ahead since 2026-12-24
Eyal may have little time, so short12 (black hole, for 25.12) was built and uploaded a day early. Scheduled run of 25.12: replaced by the short12b section below. Keep staying one day ahead: every run builds the next day's Short.
short12 estimates (parabolic free fall, 10 solar masses): 3.6 h from 10 million km; tides 15,000x the Moon's there, 51,000x at 6.7 million km; tidal pull equals surface gravity at 1.2 million km, 9 min before the end. Gaia BH1 about 1,600 light-years, about 10 solar masses (CfA); disk about 12 million C (NASA SVS 11206).

## Views reported by Eyal (2026-12-24, ~11:00 Israel)
short10 Moon falls (hook = question, published 23.12): 1.8K views. short11 Earth into the Sun (hook = claim, published 24.12): 56 views. Not yet comparable: short10 had about 12 hours more (corrected from Studio). Ask for "stayed to watch" for both in the Friday review before deciding anything.
Studio screenshot, 24.12 (later the same day): short11 at 2h58m: 578 views, 20 likes, 3 comments (includes Eyal's own replies, if any). short10 at 14h59m: 1.8K views, 27 likes, 1 comment. Channel, last 28 days: 2.4K views, 7.9 watch hours. Eyal reported 5 subscribers. short12 stays private until the morning of 25.12, as agreed.

## Topic expansion requested by Eyal (2026-12-24)
After the current disaster run, widen the range: size comparisons between stars, and other interesting galactic topics. The schedule until 30.12 does not change; the free slots on 28-29.12 may be used for the first one. Ideas proposed by Claude, not yet chosen by Eyal: a giant star (Stephenson 2-18, size uncertain) in the Sun's place; size ladder from Earth to the largest stars; Milky Way and Andromeda colliding; a trip to the black hole at the centre of the galaxy. Keep "What If" titles. In the Friday review, place this in the plan doc.
Eyal agreed (24.12): the first one is Stephenson 2-18 in the Sun's place, for 28.12 (moved to January, see short12b). The other ideas stay open.

## No runs and no messages on Saturdays (Eyal, 2026-12-24)
The daily task runs Sunday to Friday. Never send Eyal a message or notification from Friday 15:00 until Saturday night, Israel time; if a Friday run is still going at 15:00, finish quietly and send the result on Sunday. On Fridays do everything that needs him early in the day. The asteroid Short is built on Friday 25.12 and uploaded on Sunday 27.12 (see short12b). Do not ask him to publish anything on a Saturday during the day. The Sunday 27.12 run uploads the asteroid (short13), then builds the next Short that is missing.

Studio, 24.12, about 4 h after publishing: short11 (Sun) 1.3K views, 5.1 watch hours (about 14 s per view of 39 s, rounded), "stayed to watch" 64.2% as given by Eyal. Still needed: the same number for short10 (Moon). The public view counter lags Studio (873 against 1.3K), so use Studio numbers.
short10 (Moon) "stayed to watch": 60.8% as given by Eyal on 24.12. Against short11 (Sun) 64.2%: a 3.4-point gap, early numbers, and the two differ in topic, hook type and cold open, so no conclusion about any one of them. Both are above the plan's 50% target. Measure both again 72 h after publishing.

## short12b: more realistic black hole (Eyal asked, 2026-12-24)
shorts/short12b_black_hole.mp4, NOT UPLOADED. Same narration, captions and timing as short12 (l3L_nFEvyMg); new picture: solid molten teardrop instead of a hollow shell, stream on integrated orbits that is bent by the traced light, brighter cold open. Generator: bh2.c + make_bh2_short.sh (render about 11 min). PENDING UPLOAD: Eyal approved on 24.12 that the 25.12 run uploads it PRIVATE. This replaces every earlier instruction in this log about 25.12.

### STOP - changed by Eyal live on 25.12, before the 10:37 run. This overrides everything below and every PENDING UPLOAD mark.
The 25.12 scheduled run must NOT upload anything (keep the day's single upload free) and must NOT build any Short. Eyal is replacing today's video in the live chat, which will build and upload it. The run does only the Friday review from the plan (step 2 below), updates the plan doc, commits, and sends Eyal one short message with the review. short12b (black hole) moves to Monday 28.12.

### Run of Friday 25.12, in this order
1. First thing: upload short12b_black_hole.mp4 (account 213843, category 28, private, not made for kids) with the metadata below, then notify Eyal at once so he can mark AI use and publish it in the morning. Say clearly that he publishes the NEW one and leaves the old l3L_nFEvyMg private. Do not publish, delete or change the old one.
2. Friday review from the plan.
3. The asteroid Short is already built (short13, below): do NOT build it again. Build the next one instead, Earth stops spinning (for 28.12), and commit it as PENDING UPLOAD for 28.12. No messages after 15:00.

Title: What If a Black Hole Swallowed Earth? 🕳️🌍 #space #science #whatif
Tags: what if, black hole, black hole swallows earth, spaghettification, space simulation, astronomy, physics, science explained, earth, shorts
Pinned comment: Which disaster should we simulate next? 🕳️
Description:
What if a black hole with 10 times the mass of the Sun came for Earth? It would be only about 60 km wide.

• From 10 million km away, falling in would take about 3.5 hours.
• Its tides would already be tens of thousands of times stronger than the Moon's.
• About 9 minutes before the end, it would pull on the near side of Earth harder than Earth's own gravity can hold it.
• The planet would be stretched into a stream of glowing rock.
• The gas spiralling in would heat up to millions of degrees.
• Relax: the closest black hole we know of, Gaia BH1, is about 1,600 light-years away.

This is a thought experiment, not a prediction. Animation is not to scale. Times and tides are our own estimates.

Sources:
https://cfa.harvard.edu/index.php/news/astronomers-discover-closest-black-hole-earth
https://svs.gsfc.nasa.gov/11206/

Earth maps: NASA. Original animation and sound design, made from scratch for this channel.

Which disaster should we simulate next?

#space #science #whatif #blackhole #earth #physics #astronomy #shorts

### Schedule after the change
25.12 black hole (short12b); 26.12 nothing; 27.12 asteroid; 28.12 Earth stops spinning; 29.12 zoom from the largest structure to a quark (short14, built); 30.12 first long video. Stephenson 2-18 in the Sun's place moves to January.

## Google Flow clips for the asteroid Short (Eyal, 2026-12-24)
Eyal makes clips in Google Flow (free, 50 credits a day, 5 clips of 8 s, 720x1280, 24 fps, no visible logo seen). Files in scenes/asteroid_flow/ for the asteroid Short built on 25.12:
- fall.mp4: very good. Use 1.0-8.0 s, sped up about 2.6x. The fire trail starts while the asteroid is still in space, which is wrong: prefer the last seconds, near the atmosphere.
- impact.mp4: only 0-0.6 s is usable (flash and expanding dome), slowed about 2.4x. After that a pillar of fire rises, which is not how an impact looks: never show it.
- Join: fall -> 0.35 s white flash -> impact -> our own render for the shock wave, ejecta and aftermath. Upscale with lanczos to 1080x1920, 30 fps, match grain and colour. Tested, works.
- More clips may be added to that folder before the run. Without them, build the rest in code.
- Mute the clips' sound; use our own sound design. AI use = yes when publishing, as always.
- Description: write "Animation by us, with some AI-generated shots" instead of "Original animation ... from scratch". Do not claim the AI shots as our own simulation.
- Experiment note: this Short changes two things at once (narration and AI shots), so do not use it to decide on narration alone.
- Prompt lessons: one event per clip; say what must NOT appear; the model turns every big explosion into a mushroom or a pillar, so cut early.
- ejecta.mp4 (added later on 24.12): excellent, the best clip. Glowing debris sprays above the horizon, night side with city lights. Use 0.5-6 s, sped up about 1.25x, after a second white flash. This is the climax, and the best candidate for the cold open. It shows debris going OUT, so do not caption it as debris falling back.
- Tested order: fall -> white flash -> impact (0-0.6 s) -> white flash -> ejecta. Works.
- Eyal also sent a dust-cloud clip. NOT used and not saved: a smoke tower rises out of the planet and a small moon floats in front. Build the dust-covered Earth in code (NASA map slowly darkening under brown clouds).

## short13_asteroid.mp4 - UPLOADED 27.12 ~10:45 Israel, id OKNHEesSSw0, private - Eyal marks AI use and publishes (claim hook, narration + AI shots; overall comparison only)
Eyal watched version 2 and approved it on 24.12. Upload it as it is.
Version 2 (Eyal, 24.12: version 1 was impressive but had no real continuity like our other videos). Now one continuous shot, 42.6 s, narrated (am_michael), claim hook, cold open. Scenes in code (asteroid.c) + Flow clips fall, impact, ejecta. Build: VOICE=<folder> generator/make_asteroid_short.sh (about 16 min). LESSON for every video with AI clips: never cut between separate clips. Match camera, horizon and light at each join, keep one ground plate, put effects from other clips on top of it (asteroid_comp.py). If Eyal asks for changes, rebuild before the upload.
Eyal cannot play mp4 files sent in chat: show videos on his private page https://claude.ai/artifact/HLDLbwXRY5aUCqWEpaghdQ ("סרטונים לצפייה") as a 720p copy, or send the private YouTube link.
Title: What If a 10 km Asteroid Hit Earth? ☄️🌍 #space #science #whatif
Tags: what if, asteroid, asteroid impact, dinosaurs, chicxulub, space simulation, astronomy, physics, science explained, shorts
Pinned comment: Which disaster should we simulate next? ☄️
Description:
What if a 10 km asteroid hit Earth? A rock about this size ended the age of the dinosaurs 66 million years ago.

• At 20 km per second, it gets from the Moon to Earth in about 5 hours.
• It crosses the atmosphere (about 100 km) in about 5 seconds.
• The crater would be roughly 150 km wide or more, like Chicxulub in Mexico.
• Molten rock is thrown into space and falls back all over the planet.
• Fine dust could stop plants from growing for almost 2 years.
• Last time, about 75% of species disappeared.
• Relax: about 95% of near-Earth asteroids over 1 km are already found, and one study says none is likely to hit us for at least 1,000 years.

This is a thought experiment, not a prediction. Animation is not to scale. Speed and times are our own estimates for a typical impact.

Sources:
https://www.nhm.ac.uk/discover/how-an-asteroid-caused-extinction-of-dinosaurs.html
https://www.smithsonianmag.com/science-nature/what-happened-seconds-hours-weeks-after-dino-killing-asteroid-hit-earth-180960032/
https://www.nature.com/articles/s41561-023-01290-4
https://www.space.com/earth-probably-safe-devastating-asteroid-impact-thousand-years

Earth and Moon maps: NASA. Animation by us, with some AI-generated shots. Original sound design.

Which disaster should we simulate next?

#space #science #whatif #asteroid #dinosaurs #earth #astronomy #shorts

Studio realtime, 24.12 about 20:25 Israel: 3,571 views in 48 h; short10 2.1K, short11 1.3K (no visible growth since about 13:00). Both had the same shape: slow first hours, one burst of 1-3 hours, then a low trickle. Do not judge a Short by its first quiet hours. Measure at 72 h.

## 20 topic ideas proposed by Claude on 24.12 (for after 29.12; all facts still to be verified). On 24.12 Eyal left the choice and order to Claude and asked for a professional, impressive result: start with the suggested five, one continuous shot each
Suggested first five: Sun disappears; Jupiter as close as the Moon; Sun replaced by a black hole of the same mass; all the planets between Earth and the Moon; Betelgeuse explodes.
Others: rogue planet passes; Mars hits Earth; Moon disappears; Earth has rings; Earth loses its air for 5 seconds; no magnetic field; gravity off for 10 seconds; all ice melts; falling through a tunnel in Earth; Sun becomes a red giant; two neutron stars collide nearby; gamma-ray burst hits Earth; a teaspoon of neutron star; Milky Way and Andromeda collide; falling into the galaxy's central black hole.
Eyal's own idea, still on the list: an atomic bomb over a fictional city (rules in the task prompt).

## short14_zoom.mp4 - ON HOLD, do not upload until Eyal says so (27.12), private (Eyal's idea; he approved the date on 24.12)
46.2 s, one continuous zoom from the largest known structure to a quark, narrated, cold open on a giant star. All in code (no AI clips): zoom_web.py, zoom.c, zoom_text.py, zoom_audio.py, make_zoom_short.sh (about 45 min; render in 60-frame chunks because long background jobs get killed here). If he asks for changes before then, rebuild first. Already built: the 28.12 run does not need to build a Short for 29.12, so use that time for the long video.
Title: What If You Could Zoom From the Biggest Thing to the Smallest? 🌌⚛️ #space #science #whatif
Tags: what if, scale of the universe, universe zoom, size comparison, milky way, stephenson 2-18, atom, quark, science explained, shorts
Pinned comment: Where would you stop the zoom? 🔭
Description:
One zoom, from the biggest thing we know to the smallest.

• Hercules-Corona Borealis Great Wall: about 10 billion light-years, but astronomers still debate whether it is a real structure.
• Milky Way: about 100,000 light-years across.
• Stephenson 2-18, one of the largest known stars: about 2,150 times the Sun's radius. Its size is uncertain.
• The Sun: 1.4 million km. Earth: 12,742 km.
• A grain of sand: about half a millimeter. A virus: about 100 nanometers.
• An atom is mostly empty space. The proton at its center is about 100,000 times smaller.
• Quarks: no size has ever been measured. If they have one, it is below about 10^-19 meters.

Object sizes are real. Positions, colors and textures are an artist's view.

Sources:
https://en.wikipedia.org/wiki/List_of_largest_cosmic_structures
https://www.star-facts.com/stephenson-2-18/
https://openstax.org/books/astronomy/pages/1-8-the-universe-of-the-very-small
https://www.pbs.org/wgbh/nova/article/smaller-than-small

Earth maps: NASA. Original animation and sound design, made from scratch for this channel.

Which disaster should we simulate next?

#space #science #whatif #universe #scale #atom #physics #shorts

## Channel name: do NOT use "Worst Case Physics" (checked 2026-12-25)
Another active channel already has this name and handle (@WorstCasePhysics, UCh7AwJcvgAB-L_RW-L482Xg), same niche, daily Shorts, with a "What If Earth ___?" series. Also taken: @EarthsWorstDay, @CosmicWhatIf, @WhatIfPhysics. No page found, so probably free: @EdgeCaseUniverse, @WorstDayInTheUniverse. Eyal says "Worst Case Universe" is also taken. NAME CHOSEN 25.12: Cosmoclysm, handle @Cosmoclysm (on 25.12 Studio showed it as free, but YouTube blocks both the name and the handle change until 31.12; backups Astroclysm, Zero Hour Universe). New banner and picture: branding/cosmoclysm_*.png; the older files there are obsolete. He changes it on 31.12 (reminder set). Until then the channel is still "ew Rain & Sleep". Do not put a channel name inside videos until then.

Studio realtime, 25.12 about 07:20 Israel: 3,685 views in 48 h; short10 2.2K, short11 1.4K. Only about 110 more since 20:25 the evening before: both are in their quiet phase.

## Channel direction agreed with Eyal (2026-12-25)
He thinks collision videos are common and wants something more distinctive, but not a fixed setting: he turned down "always the same beach" as the channel's home because it limits us (black holes, galaxies). Decision: widen the range and run an experiment here and there to see what catches on.
- Lanes: 1) disasters; 2) sizes and scale (zoom on 29.12 is the first); 3) journeys and surprises (fall into a black hole, tunnel through Earth, view from the ground once in a while).
- What stays the same everywhere and makes us recognisable: one unbroken shot, a live counter with real numbers, honest facts.
- January rhythm proposed by Claude: about two disasters for every one experiment from lanes 2-3. Compare "stayed to watch", average watch time and new subscribers at 72 h; a lane needs at least 3 videos before a conclusion.
- Friday review of 25.12: add this to the plan doc in short form.

Traffic sources, whole channel, last 28 days (Studio, 25.12): Shorts feed 93.0%, YouTube search 3.2%, other YouTube features 2.4%, channel pages 1.1%, other 0.2%. Includes the old rain videos. Compare again after the first long video.

## Clip for "Earth stops spinning" (28.12), sent by Eyal on 25.12
scenes/spin_clip/spin_full.mp4: 15 s, 720x1280, 24 fps, one unbroken shot, engine not named yet. No visible logo. Eyal said on 25.12 that the engine allows uploading to YouTube, so the clip may be used in the 28.12 Short. Still open: the engine's name and whether commercial (monetised) use is allowed. The channel is not monetised yet; clear this up before joining the partner program.
- 0-10 s excellent: calm orbit, clouds streak, dust, the giant wave, pull-back to the whole Earth. Use as the backbone. The wave (about 5-8 s) is the cold open.
- 6.5-8 s: white streaks fly through black space above the horizon: darken the sky there.
- After about 10 s: the night side slides over Earth as a hard straight line. Wrong. Leave the clip at the full-Earth view (about 9.8 s) with a matched dissolve into our own globe (asteroid.c globe, same position and size, Africa and the Atlantic in view) with a soft day/night edge and dust bands.
- It has no slow story part: add our own opening (rotating Earth, live counter 1,670 km/h at the equator dropping to 0) that matches the first frame of the clip. Verify all numbers. Mute the clip's sound.

## Run of Friday 25.12 (scheduled, 10:37): review only, as Eyal set live before the run
No upload, no new Short (the day's upload is left to the live chat). short12b stays PENDING UPLOAD for Monday 28.12.
Weekly review: Windsor has data only up to 22.12, so the new Shorts are not in it; numbers come from Eyal's Studio readings above. "Stayed to watch" short10 60.8%, short11 64.2% (target 50%, early readings). Watch hours about 12 this week (target 50 by day 30). Subscribers 5 in total (target 25 new a week): the weak point. No long video yet, so no CTR or average percentage viewed.
Decision: no change to the experiment. Narration test runs from short12b (28.12) against short10/short11 (text only); short13 (narration + AI shots) and short14 (other lane) do not decide it.
Plan doc updated 25.12: name Cosmoclysm (change 31.12), three content lanes, Google Flow clips in the product table, current numbers in the metrics table, weekly review line, experiment dates.
Asked Eyal for 72 h numbers: short10 on 26.12 evening, short11 on 27.12 (stayed to watch, average percentage viewed, watch hours, new subscribers).

## STANDING RULE: no calming ending (Eyal, 2026-12-25). Overrides "a calming twist at the end" in the task prompt and in the plan
He says it costs watch time. End every Short on its strongest or darkest moment, right after the last fact, and make the last frame lead back into the first so that it loops. No "Relax..." line in the voice or on screen. Still required, because the scenes look real: "Not to scale" on screen, a "What If" title, and "This is a thought experiment, not a prediction" in the description. The reassuring fact may stay in the description.
Done on 25.12: short13 (asteroid) cut from 42.6 to 35.0 s, short12b (black hole) cut from 41.3 to 34.6 s. The longer versions are in the git history. short14 (zoom) never had such an ending. The build scripts of short12b and short13 still make the long version: trim after a rebuild.

Fact for a "fall into a black hole" Short: 12.8 s from the horizon of a 4.3-million-Sun black hole to being torn apart; horizon about 25 million km wide; a distant observer sees you freeze (NASA: science.nasa.gov/supermassive-black-holes/new-nasa-black-hole-visualization-takes-viewers-beyond-the-brink/).

## STANDING RULE: critical review before building (Eyal, 2026-12-25)
When Eyal sends a clip, or a render is finished, review it critically BEFORE rendering or building anything, and tell him. He had to point out himself that Earth was barely pulled in and that the ending moved away from the black hole; Claude had only praised the clip. Check and report:
1. Does it show what the story needs, strongly enough to be noticed on a phone?
2. Does the camera move in the right direction from start to end? Is any part static or empty?
3. Does the last shot land? Physics mistakes, things that pop in, objects that change?
4. What is weak, and is it good enough to publish: yes, no, or fix first? Give the fix.
Problems first, praise second and only if earned. If something important is wrong, wait for his answer before building.

## short15_fall_black_hole.mp4 - UPLOADED 25.12 11:31, id ntxRv0s6IB4, private - Eyal marks AI use and publishes (approved by him)
30.7 s, first person, narrated, two Muse (Meta) clips by Eyal joined into one shot (fall_comp.py), cold open on Earth torn apart, countdown 12.8 s at the end, no calming ending. Opening: claim, cold open. The upload of 25.12 is used.
Title: What If You Fell Into a Black Hole? 🕳️😱 #space #science #whatif
Tags: what if, black hole, falling into a black hole, event horizon, spaghettification, time dilation, space simulation, physics, science explained, shorts
Pinned comment: Would you jump in? 🕳️
Description:
What if you fell into a black hole with 4 million times the mass of the Sun?

• It is like the giant at the center of our galaxy. Its edge, the event horizon, is about 25 million km wide.
• At this distance its pull would tear Earth apart before it ever reached the edge.
• From far away, you would seem to slow down and freeze at the edge.
• You would cross it at almost the speed of light.
• After that, NASA's simulation gives you just 12.8 seconds before you are pulled into a thread.

This is a thought experiment, not a prediction. Not to scale. The distance counter is our own estimate.

Source:
https://science.nasa.gov/supermassive-black-holes/new-nasa-black-hole-visualization-takes-viewers-beyond-the-brink/

AI-generated visuals. Editing, narration script and sound design by this channel.

What should we simulate next?

#space #science #whatif #blackhole #physics #astronomy #shorts
Eyal: "not the most perfect, but we will improve from time to time". Known weak spots for next time: soft change of sky at 13 s, Earth sharpens like a mountain at 17 s, captions run over the bright ring, countdown is not in real time.
Experiment note: first person + narration + AI video, all new at once; use it only as an overall comparison with short10/short11.
Next: 27.12 asteroid (short13), 28.12 open: short12b shows the same topic (black hole) again, so ask Eyal whether to use "Earth stops spinning" instead (Muse clip and notes are ready).
Eyal, 25.12 (after the upload): short15 stays as it is. He expects little from it (nice graphics, but not one continuous shot: visible joins at about 13 s and 17 s). It is kept as a test of how this style (first person, AI clips) is received. No new rule about visible joins for now; decide after its 72 h numbers.
Eyal, 25.12 (corrected): short15 (ntxRv0s6IB4) is already PUBLIC, published by him on 25.12. If it does well by Saturday evening 26.12, the next step is another, higher-quality Muse Short (one continuous shot, no visible joins). If not, stay with the code-built style. Its 72 h reading for the experiment stays separate (about 28.12).
short15 early reading (Eyal, 25.12, a few hours after publishing): 15 views, "stayed to watch" 63.5%. Too few views to judge; retention is at the level of short10/short11.

## Second clip for "Earth stops spinning", sent by Eyal on 25.12 (scenes/spin_clip/spin_v2.mp4)
30 s, 720x1280 (rotation flag), 24 fps, one unbroken shot, has its own sound (mute it). Engine not named yet. Review by Claude:
- 0-8 s calm orbit, almost static: too slow as it is; speed up and put our counter (1,670 km/h -> 0) over it.
- 8-10 s one huge puffy cloud grows and drifts: looks oversized, acceptable.
- 10-15 s clouds streak: good. About 15 s the streaks vanish and the sky clears in half a second, just before the wave: physically backwards (winds should get stronger). Cut through it fast or cover it.
- 16.5-19 s giant wave along the coast, land turns brown: the best moment, the cold open.
- 20-26 s pull-back to the whole Earth with dust bands: good, continuous, no hard night line (better than spin_full.mp4).
- 26-30 s the bands fade and Earth looks calm again: weak ending, against the no-calm-ending rule. End about 26 s, or loop back to the wave.
Verdict: usable after fixes. Waiting for Eyal's answer before building.
## Third spin clip (final, Eyal's weekly budget for the engine is used up): scenes/spin_clip/spin_v3.mp4
30 s, 720x1280, 24 fps, no sound, one unbroken shot. USE THIS ONE for "Earth stops spinning". Review:
- 0-8 s slow push-in, a storm forms: works as the story start under the counter.
- 10-20 s winds build, land turns brown, surge along the coast: the most realistic part. Cold open candidate: about 17-21 s.
- 21-30 s pull-back to the whole Earth wrapped in storms and dust, ends at its strongest (fits the no-calm-ending rule).
- Weak: from about 22 s the breaking waves are continent-sized and look painted, not real; at the end puffs of spray stick out past the planet's edge. Cannot be regenerated: hide in the edit (keep that part fast, do not hold on the limb).

## short16_earth_stops_spinning.mp4 - UPLOADED 26.12 20:00, id OeqALJviZm0, private - Eyal marks AI use and publishes. Sunday 27.12 asteroid stays
31.4 s, built from spin_v3.mp4 (one unbroken clip, Eyal's engine, name not given yet), narrated (am_michael), claim hook, cold open on the coastal surge (clip 17-20.4 s), 0.5 s rewind, live counter (spin at the equator 1,670 -> 0 km/h, then wind 1,670 km/h, then "one day = 365 days"), dark ending, no calming line. Soft dark band behind the captions. -14 LUFS, peak -4 dBFS, 43 MB. Build: VOICE=<folder with sp0..7.wav from spin_lines.py> generator/make_spin_short.sh (about 1 minute).
Known weak spot (from the clip, cannot be regenerated this week): from about 26 s video time the waves are continent-sized and look painted.
Experiment note: narration + AI video + claim hook, like short15; overall comparison only.
Title: What If Earth Stopped Spinning? 🌍🌪️ #space #science #whatif
Tags: what if, earth stops spinning, earth rotation, what if earth stopped spinning, wind, tsunami, space simulation, physics, science explained, shorts
Pinned comment: Which disaster should we simulate next? 🌍
Description:
What if Earth suddenly stopped spinning? The planet would stop. The air and the oceans would not.

• At the equator, Earth's surface moves at about 1,670 km/h.
• If the ground stopped, the air would keep going at about that speed.
• That is about 4 times the strongest wind gust ever measured: 408 km/h, Barrow Island, Australia, 1996.
• The oceans would keep moving too, sweeping over the land.
• Afterwards, one day would last a whole year: about six months of daylight, then six months of night.
• In reality, Earth's spin slows very gently: tides add about 1.7 milliseconds to the day every century.

This is a thought experiment, not a prediction. Not to scale.

Sources:
https://www.universetoday.com/articles/what-would-happen-if-the-earth-stopped-spinning
https://www.space.com/what-would-happen-if-earth-stopped-spinning
https://wmo.int/asu-map?map=Wind_028
https://www.scientificamerican.com/article/earth-rotation-summer-solstice/

AI-generated visuals. Editing, narration script and sound design by this channel.

What should we simulate next?

#space #science #whatif #earth #physics #weather #shorts
Eyal, 26.12 evening: short15 (fall into a black hole, first person, Muse) did not catch on. Per his rule from 25.12: no new Muse Short for now; stay with the code-built style. Numbers still to get from him (views, stayed to watch). One video is not enough to rule the style out for good.
Eyal, 26.12 evening: short16 (Earth stops spinning, OeqALJviZm0) is now PUBLIC, published by him.
short15 (fall into a black hole) numbers from Eyal, 26.12 evening, about 1.5 days after publishing: 96 views, "stayed to watch" 51.8% (short10 60.8%, short11 64.2%, early readings). Retention is still above the 50% target but the lowest of the new format; YouTube did not push it. (Assumed these numbers are short15's, the ones asked for; correct if they belong to short16.)

## Schedule change (Eyal, 26.12 evening)
27.12 asteroid (short13), as planned, approved again. 28.12 (Monday): the zoom (short14_zoom.mp4, PENDING UPLOAD, metadata in its section), moved up from 29.12. 29.12: open, see Eyal's answer (proposed: a new code-built Short, the Sun replaced by a black hole of the same mass). short12b stays on hold (black hole again, right after short15 did not catch on). 30.12 first long video.
Eyal, 27.12 morning: 114 views, "stayed to watch" 46.9%. Taken as short16 (Earth stops spinning, published the evening before); correct if it is short15. Below the 50% target. Second AI-clip Short in a row under the code-built ones (short10 60.8%, short11 64.2%), even though this clip is continuous.

## Narration under suspicion (Eyal, 27.12)
Eyal approved for Tuesday 29.12: "What If the Sun Became a Black Hole?" (same mass), built fully in code, WITHOUT narration: text on screen only, original sound design, like short10/short11. Claim hook, cold open. The Monday 28.12 run builds it and marks it PENDING UPLOAD for 29.12.
Why: every narrated Short so far is below the text-only ones (short15 51.8%, short16 46.9% vs 60.8% / 64.2%), but the narrated ones were also AI-clip videos. Clean comparison now: zoom (code + narration, 28.12) vs Sun -> black hole (code, no narration, 29.12). Asteroid (27.12) has both narration and AI shots. Measure all at 72 h before deciding on narration for good.

## short17_sun_black_hole.mp4 - SHELVED, DO NOT UPLOAD (Eyal 27.12: not interesting; keep the topic for the long video) (built 27.12 by the scheduled run)
37.0 s, fully in code (no AI clips), NO narration: text on screen only, original sound design, like short10/short11. Claim hook + cold open (day side goes dark from the sub-solar point outward, city lights come on), 0.7 s rewind, then one unbroken shot: Sun collapses into a black hole with traced light bending, camera turns and rides the last sunlight to Earth (counter LAST SUNLIGHT 0:00 -> 8:20, million km to Earth), day side goes dark, camera adapts to starlight, Earth freezes (counter DAY 0 -> 365, average surface 15 -> -73 C). Dark ending, no calming line (standing rule). -18 LUFS, peak -0.6 dBTP, 12.9 MB.
Build: generator/make_sunbh_short.sh <out.mp4> (sunbh.c + sunbh_audio.py; about 5 min on 2 cores). Preview copy on Eyal's page "סרטונים לצפייה".
Experiment: clean narration comparison: this (code, no narration) vs short14 zoom (code + narration, 28.12). Measure both at 72 h.
Known weak spots (own review): the ice front reads as a band across the tropics for about 2 s; the ride to Earth (about 11-19 s) has a small Earth and relies on the counter; the temperature curve is a smooth interpolation between the sourced points (below freezing within about a week, about -73 C / 200 K after a year), not a climate model.
Title: What If the Sun Became a Black Hole? 🌑☀️ #space #science #whatif
Tags: what if, black hole, sun, sun black hole, space simulation, astronomy, physics, science explained, earth, shorts
Pinned comment: Earth wouldn't fall in, but would you survive the cold? Which disaster should we simulate next? 🌑
Description:
What if the Sun were suddenly crushed into a black hole with the same mass?

• Earth would NOT fall in: with the same mass, its pull on Earth stays the same.
• The Sun would shrink from about 700,000 km to about 3 km in radius (about 6 km wide).
• Sunlight takes about 8 minutes 20 seconds to reach Earth, so for 8 minutes nothing would look different.
• Even a change in gravity travels at the speed of light (measured in 2017 with gravitational waves and light from the same neutron-star merger), and here the pull does not change at all.
• Then the day side goes dark in about 1/50 of a second (the time light needs to cross Earth's radius).
• Within about a week the surface would drop below the freezing point of seawater and the oceans would start to ice over.
• After about a year: around 200 K, about -73°C.
• The deepest oceans would need about 1,000 years to freeze solid.
• Good news: the Sun is far too light to ever become a black hole. It will end as a white dwarf.

This is a thought experiment, not a prediction. Animation is not to scale. The temperature counter is a smooth curve between the sourced points.

Sources:
https://imagine.gsfc.nasa.gov/educators/blackholes/imagine/page26.html
https://www.iflscience.com/if-the-sun-turned-into-a-black-hole-earth-would-continue-its-orbit-73947
https://howthingsfly.si.edu/ask-an-explainer/how-long-does-it-take-light-sun-get-earth
https://experts.caltech.edu/news/caltech-question-month-if-sun-ceased-exist-right-now-how-long-would-mankind-survive-would
https://arxiv.org/abs/1710.05834

Earth maps: NASA.
Original animation and sound design, made from scratch for this channel.

Which disaster should we simulate next?

#space #science #whatif #blackhole #sun #earth #astronomy #shorts
Eyal, 27.12 midday: short13 (asteroid, OKNHEesSSw0) at 2 views so far, shortly after publishing. Early reading only; measure at 72 h.
Eyal, 27.12: daily updates in the chat are enough, no email. Keep the push notification; also put the full update (video link, two steps, pinned comment) in a SendUserMessage in the session, because the push on 27.12 did not reach him.
Eyal, 27.12 afternoon: short13 traffic is 100% channel pages (about 5 views), 0% Shorts feed: YouTube has not started testing it yet. To check: Content tab Restrictions column, that it is listed under the Shorts tab, Shorts-feed share again in the evening and the next morning.

Eyal, 27.12 afternoon (approved): SWAP. Monday 28.12 = short17 (Sun -> black hole, code, no narration). Tuesday 29.12 = short14 (zoom, code + narration). Reason: the last three Shorts (narration and/or AI clips) did badly; short17 is the formula of short10/short11. The narration comparison stays the same, only the order changes. The 28.12 run uploads short17 with the metadata in its section and does not build a Short for 29.12 (zoom is built); use the time for the first long video (due 30.12).

### 27.12 evening - overrides the SWAP note above
Eyal found short17 not interesting (no climax, empty stretches, static dark second half) and asked to hold the zoom and get something mind-blowing. Also his request: NO cold open this time. (Fact: short11, 64.2%, did have one; short10, 60.8%, did not.)
Lesson from short10/short11: Earth stays large on screen the whole time, damage escalates in visible steps, one shot, text only, saturated colours. A topic whose surprise is "nothing happens" does not work as a Short.
Tuesday 29.12 is open: the 28.12 run builds a new Short on the same lines (idea: a rogue planet passes too close; the ejection part of a prompt Eyal pasted on 27.12).

## short18_neutron_stars.mp4 - UPLOADED 28.12 ~10:45 Israel, id RfVMN0TjFCI, private - Eyal marks AI use and publishes (question hook, no cold open, code, no narration). Suggest publishing at 17:00-19:00 Israel time
33.0 s, one shot, all in code (no AI clips), no narration, no cold open, question hook, dark ending. About -14 LUFS. Two neutron stars at the Sun's distance spiral in (real chirp: counter 100 s -> 0, 12 -> 300+ orbits per second, 400 -> about 25 km), merge at 11.5 s, jets and kilonova; Earth boils, melts, and is broken into 620 Voronoi blocks when the debris arrives at 26 s.
Build: WORK=<folder> generator/make_nstar_short.sh <out.mp4> (nstar.c + nstar_audio.py; about 13 min, 60-frame chunks, resumable). The block break-up code is reusable for any planet.
Experiment: no cold open + question hook, code, no narration (closest to short10). Changes more than one thing against the recent Shorts, so read it as "back to the formula", not as a clean test.
Our own estimates (say so if asked): debris 0.05 solar masses at 0.2 c = 1.8e44 J, Earth catches 4.5e-10 of it = 8e34 J, about 300x Earth's binding energy (80-400x over the plausible range, "about 100x" on screen); 10^42 erg/s is about 260 million Suns; debris needs about 33 min more than the light.
Title: What If Two Neutron Stars Collided Near Earth? 💥🌍 #space #science #whatif
Tags: what if, neutron star, neutron star collision, kilonova, gravitational waves, space simulation, astronomy, physics, science explained, shorts
Pinned comment: The gold in your ring may have been made in a crash like this. 💍 Which disaster should we simulate next?
Description:
What if two neutron stars collided as close to us as the Sun?

• A neutron star packs more mass than the Sun into a ball about as wide as a city.
• One sugar cube of it would weigh about a billion tons.
• About 100 seconds before the crash they are 400 km apart and circle 12 times a second. At the end: hundreds of times a second.
• They send out gravitational waves. The rising sound at the start follows the real frequency pattern of such a signal.
• The 2017 collision GW170817 made roughly 10 Earth masses of gold and platinum, by one estimate.
• Its glow peaked at about 10^42 erg per second: more than 100 million Suns.
• Debris flies out at 10-30% of the speed of light. We used 20%, about 60,000 km per second.
• By our own estimate, the debris hitting Earth would carry about 100 times the energy needed to tear the planet apart.
• The real one happened about 130 million light-years away.

This is a thought experiment, not a prediction. Animation is not to scale and is slowed down. The visible ripples are exaggerated: real gravitational waves cannot be seen.

Sources:
https://science.nasa.gov/universe/neutron-stars-are-weird
https://ligo.org/science-summaries/GW170817BNS/
https://www.ligo.caltech.edu/news/ligo20171016
https://svs.gsfc.nasa.gov/12740/
https://www.livescience.com/60701-ligo-neutron-stars-heavy-metals-gold.html
https://arxiv.org/pdf/2012.04810

Earth maps: NASA.
Original animation and sound design, made from scratch for this channel.

Which disaster should we simulate next?

#space #science #whatif #neutronstar #kilonova #earth #astronomy #shorts

## short19_rogue_planet.mp4 - UPLOADED 29.12 ~10:06 Israel (live chat), id -oO-zXiqtL4, private - Eyal marks AI use and publishes (claim hook, no cold open, slow type)
33.0 s, one shot, all in code (rogue.c + rogue_audio.py, make_rogue_short.sh, about 15 min), no narration, no cold open (as Eyal asked for short18), claim hook, dark ending. Earth stays large the whole time; damage in visible steps: giant approaches -> Moon pulled away -> Earth stretched, floods -> crust cracks and glows -> slung away, Sun shrinks to a star, ice spreads.
Experiment: claim hook after short18's question hook; otherwise the short10/short11 formula (code, text only).
Our own estimates (say so if asked): Jupiter-mass rogue at 25 km/s, closest 150,000 km. Tidal pull vs the Moon's = 25,800 x (384,400/150,000)^3 = about 430,000. Fluid Roche limit of Earth for a Jupiter-mass body about 110,000 km, so Earth is not torn apart. Speed kick of order 30 km/s (hyperbolic flyby) added to 29.8 km/s can pass the 42.1 km/s escape speed at 1 AU (sqrt(2) x 29.78), depending on direction. Exit speed ~50 km/s -> past Jupiter's orbit (5.2 AU) in about 190 days; counter uses r = 1 + 4.2*(day/192)^0.85 AU, sunlight = 1/r^2.
Title: What If a Rogue Planet Passed Closer Than the Moon? 🪐🌍 #space #science #whatif
Tags: what if, rogue planet, rogue planet earth, jupiter, tides, earth ejected, space simulation, astronomy, physics, science explained
Pinned comment: There may be more planets drifting alone between the stars than there are stars. 🪐 Which disaster should we simulate next?
Description:
What if a planet with no star passed closer to Earth than the Moon?

• Rogue planets drift between the stars, bound to no sun. One NASA estimate: about 20 times more of them than stars.
• This one is as heavy as Jupiter: 318 times the mass of Earth.
• It passes 150,000 km away, less than half the Moon's distance, and pulls the Moon away.
• By our own estimate, its tides are about 400,000 times stronger than the Moon's. It stays just outside the distance (about 110,000 km) where it would tear Earth apart.
• Earth orbits the Sun at about 30 km/s. Above about 42 km/s, the Sun can no longer hold it.
• By our estimate, the flyby can push Earth past that speed. In less than a year Earth would be farther out than Jupiter, with under 4% of today's sunlight.
• The oceans freeze from the top, and Earth becomes a rogue planet itself.

This is a thought experiment, not a prediction. Animation is not to scale and is slowed down. The numbers marked as our estimate are simple calculations for one chosen flyby.

Sources:
https://www.nasa.gov/missions/roman-space-telescope/new-study-reveals-nasas-roman-could-find-400-earth-mass-rogue-planets
https://news.osu.edu/rogue-planets-could-outnumber-the-stars
https://nssdc.gsfc.nasa.gov/planetary/factsheet/jupiterfact.html
https://nssdc.gsfc.nasa.gov/planetary/factsheet/earthfact.html
https://www.space.com/rogue-star-kick-earth-out-solar-system.html
https://www.livescience.com/planet-earth/what-would-happen-to-earth-if-the-sun-suddenly-vanished

Earth and Moon maps: NASA.
Original animation and sound design, made from scratch for this channel.

Which disaster should we simulate next?

#space #science #whatif #rogueplanet #earth #jupiter #astronomy #shorts
Note for the 29.12 run: upload short19 as above (unless Eyal changed it), then build the first long video for 30.12 (no Short on 30.12; plan in "Schedule until 2026-12-30"). long/five_ways/ does not exist yet. Candidate segments made in code: moon (short10), sun (short11), neutron stars (short18), rogue planet (short19), Sun -> black hole (short17 topic, as Eyal said).
Critical review of short19 by the 28.12 run (problems first): the Moon's exit is small and quick (gone by 16 s); the stretch of Earth is subtle on a phone; from 21 s the glow of the cracks gives the oceans a purple-red tint; the rogue planet passes behind the counter at 11-14 s (text still legible after darkening that area). Good: Earth large all the time, clear escalation, live counters, the Sun shrinking to a star at the end.
Eyal, 28.12: short18 (RfVMN0TjFCI) is public. First viewer comment: "New existential fear unlocked 😂" (@MattE87548, ~31 min before he sent it).
Eyal, 28.12 (live): short18 already has 407 views, a few hours after publishing. Better than short15 (96 after ~1.5 days), short16 (114 after ~half a day) and short13 (~5), but NOT the best start: short11 had 578 at 2h58m and 1.3K at ~4 h, short10 1.8K at ~15 h. Code + no narration + no cold open + question hook.
Eyal, 28.12 (live, a few hours after publishing): short18 "stayed to watch" 51.5%, traffic 93.8% Shorts feed. YouTube is testing it in the feed (unlike short13, 0%). Retention above the 50% target but below short10 (60.8%) and short11 (64.2%), about like short15 (51.8%). Early reading; measure again at 72 h.

### PROVISIONAL TEMPLATE for Shorts (approved by Eyal live, 28.12; also in the plan doc). Review on 31.12 with short18's 72 h numbers
All in code (no AI clips), one continuous shot, text only, NO narration, Earth large the whole time, damage escalating in visible steps, no empty stretches, live counter, dark ending. Undecided: cold open or not, question vs claim hook. Narration experiment closed for Shorts (long videos keep am_michael).
Current experiment: time until the first visible damage to Earth, within 3 s vs 10 s or more; 3 Shorts each, 72 h. short18 (~11 s) and short19 (~13 s) are both the SLOW type; the next new Shorts should be the fast type.
Eyal, 28.12 (live, later the same day): short18 at 574 views (up from 407).
Eyal, 28.12 (live, later the same day): short18 at 1.2K views, "stayed to watch" 54.9% (up from 51.5% at ~407 views), 10 likes, 3 new subscribers. Retention rose while the audience grew. Still below short10 (60.8%) and short11 (64.2%).

Eyal, 29.12 (live): daily run moved from 10:37 to 10:00 Israel (the upload quota resets at 10:00). The 10:37 run of 29.12 is replaced by this chat: short19 is uploaded.
(OUTDATED, see the end of this log) Note for the 30.12 run: the first long video is NOT built and Eyal has not approved its scenarios yet. Unless this log says otherwise, build and upload a new Short of the FAST type (visible damage to Earth within 3 s), by the provisional template.

## First long video "5 Ways Earth Could End" (29.12, live)
Eyal approved the five scenarios in this order: rogue planet, Sun -> black hole, Moon falls, Earth into the Sun, neutron stars. Script draft (about 1,200 words, about 8-9 min with am_michael 0.92, sources and own estimates listed): https://claude.ai/artifact/NyBeXBb44Xcx1hPLhg8H52 (doc id b1e81fd6-8464-4ae2-b8a1-c081e9664271). WAITING for Eyal's OK on the script; do not record the narration or render before it. All scenes must be rendered again in landscape 1920x1080 with new shots, not cropped Shorts.
Eyal, 29.12 (live): "I trust you to build the best". Decision by Claude: narrated (am_michael 0.92), script as drafted, new landscape renderer; upload when it is good, not necessarily 30.12.

## Long video 1: long/five_ways/five_ways_earth_could_end.mp4 - EYAL UPLOADS IT HIMSELF (said live on 29.12). DO NOT UPLOAD IT, it would be a duplicate
9:00, 1920x1080, 24 fps, 97.4 MB, narrated (am_michael), original score, live counters. Title, description with chapters, tags: long/five_ways/UPLOAD.md. 30.12 run: build and upload a new FAST-type Short as usual (the long video does not use the Windsor quota), and ask Eyal in one line whether the long video is up.
Unless Eyal writes here or in the chat that he wants changes first. Claude cannot listen to audio: levels were measured, but Eyal should listen to the voice before publishing.
Measure after 7 days: CTR (target 4%), average percentage viewed (target 40%), watch hours, subscribers.
Build: scenes.c + shots.h (3D landscape renderer, about 60 shots), narrate.py, score.py, overlay.py, timeline.py, render.py (about 90 min on 2 cores, resumable), assemble.py (about 15 min). Reuse for the next long videos.

### Long video 1 is PUBLIC: id gpQAiGxX71k, uploaded and published by Eyal on 29.12 (link sent live). Never upload it again.
Tags added by Claude through Windsor. Measure on 5.1.2027 (7 days): CTR, average percentage viewed, watch hours, subscribers; early look in the Friday review of 1.1. The retention curve decides whether the black hole chapter (2:05-3:43) is too slow.
Related video: Eyal links it from short18 and short19 in Studio. From now on, remind him to pick this video as "related video" for each new Short.
Eyal, 29.12 (live): linked the long video from 2 Shorts; advised to link short10 and short11 too.
Topic proposed to Eyal for the 30.12 Short (short20): "What If Mars Hit Earth?" FAST type: contact by about second 2, then one continuous shot of the shock wave, molten surface, debris ring. Provisional template (code, text only, Earth large, live counter, dark ending). Consider the 3D renderer in long/five_ways/scenes.c (W/H can be set to 1080x1920). Verify all facts first (Mars mass and size, impact speed at least the escape speed, Theia and the origin of the Moon). Waiting for his yes or another topic; if he does not answer, use this one.

## short20_mars_impact.mp4 - UPLOADED 30.12 ~10:05 Israel (scheduled run), id 487NBTnCxEA, private - Eyal marks AI use and publishes (question hook, no cold open, FAST type 1.7 s, scary score)
30.0 s, one shot, all in code, text only, no cold open needed (impact at 1.7 s), FAST type, question hook, dark ending. About -14 LUFS. Built on the 3D renderer: generator/mars.h + long/five_ways/scenes.c, mars_audio.py, make_mars_short.py <work dir with textures, see render notes> <out> (about 14 min).
Experiment: first FAST Short (time to damage 1.7 s) against short18 (~11 s) and short19 (~13 s).
After uploading it, the 30.12 run builds the next FAST Short for 31.12 on the same renderer.
Our own estimates (say so if asked): impact speed at least 9.5 km/s = 34,200 km/h (mutual escape speed of Earth + Mars from the fact sheets); energy 2.6e31 J against about 5e23 J for a 12 km asteroid at 20 km/s, so about 55 million times; the wave takes about an hour to reach the far side. Debris follows computed ballistic paths.
Title: What If Mars Hit Earth? 🔴🌍 #space #science #whatif
Tags: what if, mars hits earth, mars, planet collision, theia, giant impact, moon formation, space simulation, astronomy, science explained
Pinned comment: A crash like this may be why we have a Moon. 🌕 Which planet should hit Earth next: 🪐 Saturn or 🔵 Neptune?
Description:
What if Mars hit Earth?

• Mars is about half as wide as Earth and has about a tenth of its mass.
• Gravity alone would pull it in at more than 34,000 km per hour (our estimate).
• The blast would carry tens of millions of times the energy of the asteroid that ended the dinosaurs (our estimate).
• The oceans would turn to vapor, and the surface would become a magma ocean hundreds of kilometers deep.
• For a while the sky would be vaporized rock, at roughly 2,000 K (about 1,700°C).
• This may have happened before: about 4.5 billion years ago, a Mars-sized body called Theia probably hit the young Earth, and the debris became the Moon.
• One NASA-backed simulation suggests the Moon could have formed within hours. Other models say months or years.

This is a thought experiment, not a prediction. Animation is not to scale. The timing of the shock wave is our own estimate.

Sources:
https://nssdc.gsfc.nasa.gov/planetary/factsheet/marsfact.html
https://nssdc.gsfc.nasa.gov/planetary/factsheet/earthfact.html
https://www.nasa.gov/centers-and-facilities/ames/collision-may-have-formed-the-moon-in-mere-hours-simulations-reveal/
https://news.uchicago.edu/explainer/formation-earth-and-moon-explained
https://arxiv.org/abs/1012.5323

Earth maps: NASA. Mars is our own drawing, not a real map.
Original animation and sound design, made from scratch for this channel.

Which planet should hit Earth next?

#space #science #whatif #mars #earth #moon #astronomy #shorts
Eyal, 29.12 (live): the sound of short20 (noise, rumble, crackle) is ANNOYING; he wants something galactic. Two original music versions made with generator/space_music.py (a = floating, b = rhythmic). The file in shorts/ now has version a (default); if he picks b, replace the sound with space_music.py b before the upload. STANDING for future Shorts: music from space_music.py plus a soft deep hit, no noise layers.
Eyal, 29.12 (live): versions a and b sounded the SAME to him; he wants it a bit SCARY and dramatic. short20 now has the "dread" score (generator/space_music2.py dread: heartbeat, huge low hits, dissonant strings, low choir). This replaces the notes above about versions a/b. If he approves it, it is the standard sound for Shorts. Alternative made: "organ".
Eyal, 29.12 (live): APPROVED the scary score ("excellent version"). STANDARD SOUND for all new Shorts: generator/space_music2.py out.wav dread <secs> <impact time> <second big moment>; move the hits, heartbeat and falling glides to the beats of each video, and vary key and melody so that Shorts do not sound identical. No noise, rumble or crackle layers. short20 in shorts/ is final and approved.
Eyal, 30.12 morning (live): sent a 10 s Kling clip (848x480 landscape, burned-in captions): Earth thrown out of the solar system, ice covering city lights, deep sea under ice, Earth alone. Claude's review: do not publish or cut it into a Short (low resolution, captions baked in, vents drawn as underwater FIRE, same topic as short19). Worth rebuilding in our own renderer: ice front swallowing city lights, orbit lines with Earth slung out, warm vents under the ice. Proposed as long video 2: "Could anything survive on a sunless Earth?". Waiting for his answer.


30.12 scheduled run: short20 uploaded through Windsor, id 487NBTnCxEA, private, metadata as above. Next: build short21 (FAST type, for 31.12) on the same renderer and mark it PENDING UPLOAD.

## short21_stephenson.mp4 - UPLOADED 31.12 ~10:10 Israel (scheduled run), id 3kPWDjMoEys, private - Eyal marks AI use and publishes (question hook, calm wide solar-system story)
VERSION 3 is the file in shorts/ (30.12 evening). Eyal REJECTED versions 1 and 2: too fast, uncomfortable (flashes, jumps), and not what he asked for: he wants to see the SOLAR SYSTEM, a giant star arriving and replacing the Sun, and what that does to the planets, Earth above all. v3: 44.0 s, 47.6 MB, all in code, text only, no cuts and no flashes: calm solar system with labels, the giant already at the edge of frame 1 -> glides in and swallows Saturn 4.1 s, Jupiter 5.6, Mars 7.5, Venus 8.8, Sun 9.1, Mercury 9.5, Earth 10.7 (counter PLANETS SWALLOWED) -> size comparison -> pull back: only Uranus and Neptune outside -> slow dive, dissolve to Earth: steam, lava, fades. Question hook, dark ending. -13.8 LUFS, peak -3.6 dBFS. Waiting for his reaction.
Build: generator/arrive.h (includes giant.h) + arrive_cam.py (same timing in Python) + arrive_cues.py (music cues) + make_arrive_short.py <work dir> <out> (about 20 min; STEP=6 preview 4 min).
Experiment: NOT a clean data point for fast vs slow damage (first planet at 4.1 s, Earth at 10.7 s, 44 s long, wide view). Read it as a test of a calm, wide solar-system story.
Our own estimates (say so if asked): oceans gone in roughly half a day to a day (flux about 440,000 x the solar constant on Earth's cross-section against the energy to boil the oceans); the on-screen timeline is illustrative. Size and brightness are published estimates with large uncertainty (distance disputed; luminosity estimates range from about 90,000 to 440,000 Suns).
Title: What If Stephenson 2-18 Replaced the Sun? 🔴☀️ #space #science #whatif
Tags: what if, stephenson 2-18, biggest star, largest star, red supergiant, sun replaced, star size comparison, space simulation, astronomy, science explained
Pinned comment: Earth wouldn't orbit this star. It would be INSIDE it. 🔴 Which giant star should we try next: Betelgeuse or UY Scuti?
Description:
What if Stephenson 2-18 replaced the Sun?

• Stephenson 2-18 is a red supergiant about 19,000 light-years away, one of the largest stars known.
• By one estimate its radius is about 2,150 times the Sun's. Its true size is uncertain, mainly because its distance is uncertain.
• At that size, nearly 10 billion Suns would fit inside it, and its surface would lie beyond Saturn's orbit.
• In the Sun's place it would cover the orbits of Mercury, Venus, Earth, Mars, Jupiter and Saturn. Only Uranus and Neptune would stay outside, under hundreds of times the sunlight Earth gets today (our estimate).
• It may shine up to about 440,000 times brighter than the Sun (estimates vary widely).
• With that much energy, the oceans would boil away and the crust would melt (our estimate).
• A planet inside a star is slowed by drag from the gas and spirals inward.

This is a thought experiment, not a prediction. Animation is not to scale. The timeline and the way the star arrives are our own illustration. Planets are drawn far larger than they are.

Sources:
https://www.sterngucker.de/en/stars/stephenson-2-18
https://www.wikiwand.com/simple/Stephenson_2-18
https://news.ucsc.edu/2022/06/planetary-engulfment/

Earth maps: NASA.
Original animation and sound design, made from scratch for this channel.

Which disaster should we simulate next?

#space #science #whatif #stephenson218 #biggeststar #sun #astronomy #shorts
Eyal, 30.12 (live): published short20 (487NBTnCxEA) himself; pinned comment sent to him.

Eyal, 30.12 (live): the channel must NOT be locked to disasters, or the ideas will run out; he wants a wide range of topics (example he liked but is taken: putting out the Sun with all of Earth's water). NEW NAME: Universe Simulation, handle @UniverseSimulation (his idea; Studio showed the handle as free on 30.12; @RunTheUniverse is taken). It replaces Cosmoclysm; YouTube blocks the change until 31.12. A similar channel exists, SimulaVerse (simulations of Earth and the Solar System). New banner: branding/universe_simulation_banner_2560x1440.png; the profile picture stays cosmoclysm_profile_800.png (no text on it). Plan doc updated.
Ideas he liked (30.12), mix them with the disasters: a teaspoon of neutron star on Earth; jumping into a tunnel through Earth; all humans jump at once; how long a fall from the Moon to Earth takes.
Lesson from short21: show scale and threat from OUTSIDE too; a whole Short from one viewpoint can be dull.
STANDING (Eyal, 30.12): every text he has to copy, search for, type or publish (pinned comment, name, handle, description) goes in its own code block in the message, so he can copy it with one tap.
NAME, later on 30.12 (live): Eyal found "Universe Simulation" too generic. New leading candidate: "8 Minutes Left", handle @8MinutesLeft (free in Studio on 30.12; @EightMinutesLeft was not reported free). Waiting for his final yes; the plan doc still says Universe Simulation until then. Art: branding/8minutesleft_*.png (generator/brand8.h). Idea for the channel trailer: the 8 minutes and 20 seconds after the Sun vanishes, second by second.
NAME SETTLED (30.12, live): "8 Minutes Left", @8MinutesLeft. Eyal checked: handle free, no channel with this name. This overrides Universe Simulation above. He changes it on 31.12 (handle first); backup handle @Only8MinutesLeft (not checked). Plan doc updated.
PLAN for the runs: 31.12 = upload short21 (private), then build the Short for 1.1. Proposed topic for 1.1, unless Eyal says otherwise: "What If the Sun Vanished?", with a live countdown of the 8 min 20 s before Earth can notice; it also explains the channel name and can serve as the channel trailer. Verify first: light travel time 499 s, gravity's change also travels at light speed, how fast Earth would cool.
STANDING (Eyal, 30.12, second time he asks): in messages to him ALWAYS call a video by its title ("What If Mars Hit Earth?"), never by file number (short20). Numbers are for this log only.
Eyal, 30.12 (live): "What If Mars Hit Earth?" (short20) is gaining likes and views but apparently no subscribers yet. Long video gpQAiGxX71k: 2 views about a day after publishing, one of them his own. Asked him for its impressions number, to tell a distribution problem from a click problem.
Long video gpQAiGxX71k, Studio 30.12 12:31 (about 20 h after publishing): 22 thumbnail impressions (18 of them in the first ~3 h), 100% of views from channel pages, none from Shorts related-video links, browse, suggested or search. So it is a DISTRIBUTION problem; title and thumbnail are untested, do not change them yet. Recheck 5.1. Until then no second long video.
Benchmark from Eyal (30.12): "What If Earth Crashed Into Every Planet?" by @LightboundSpace (ivhcscr9IjA): LANDSCAPE, 4:24, about 8 chapters, 1M views and 2.9K likes in 2 months; frame 0 is already Earth ploughing through Saturn's rings (climax first, no intro). Only a screenshot was seen, not the video. Structure to learn from: one simple promise, escalating steps, 4-5 min. Do not copy the video; several near-identical ones exist.
Proposal to Eyal, waiting for his yes: next long video = 4-5 min, landscape, "What If We Kept Swapping the Sun for Bigger Stars?" (escalation; reuses giant.h and scenes.c), instead of a second 9-min one.
Benchmark channel Lightbound (@LightboundSpace), screenshot 30.12: only 6.35K subscribers, 33 videos, has a Join button (so it is monetized). Top videos: "What TON 618 Would Look Like From Earth at Different ..." 2.6M views in 1 month, 6:20, split thumbnail "100 LIGHT-YEARS | 1 LIGHT-YEAR" with a lake-and-mountains view from the ground; "What If Earth Crashed Into Every Planet?" 1M in 2 months, 4:24. Pattern: one object, escalating steps, 4-6 min landscape, before/after thumbnail, sometimes seen from the ground. Its banner also shows the Sun rising over Earth's limb, like ours.
Refined proposal (waiting for Eyal's yes): "What If We Kept Swapping the Sun for Bigger Stars?", every star seen from the same spot on the ground and then from space, split thumbnail OUR SUN | STEPHENSON 2-18.
Eyal, 30.12 (live): Lightbound grew from 30 long videos and only 3 Shorts, thanks to curiosity-raising thumbnails. He makes thumbnails (and the channel banner) himself in another image engine; Claude gives him the prompt, in English, in a code block, INCLUDING the words to write on the image. Claude's first prompt (split before/after over a lake) copied Lightbound's look and he REJECTED it: he wants something unique. Proposed own signature look: an ordinary quiet room, and the catastrophe outside the window ("THIS IS ONLY #3", the Moon falls = chapter 3). Waiting for his reaction.
Test scene generator/land.py + erode.c (Blender Cycles, terrain with erosion, lake, trees; run in one folder, compile erode.c to ./erode): believable at a distance, trees near the camera look artificial; 1 min per frame at 960x540, over 5 min at 1920x1080, so only for still plates. The lake setting is also too close to Lightbound: do not use it as the look of the next long video.
Eyal made the window thumbnail for "What If Earth Ended?" (quiet kitchen, giant cracked Moon in the window, THIS IS ONLY #3): long/five_ways/thumbnail_window.jpg. Not yet set on YouTube. SIGNATURE LOOK candidate for all thumbnails: ordinary room, catastrophe in the window.
30.12 evening: thumbnail of the long video gpQAiGxX71k REPLACED with long/five_ways/thumbnail_window.jpg (Eyal said yes). Baseline before the change: 22 impressions at 20 h. The old one is long/five_ways/thumbnail.jpg. Compare impressions and CTR on 5.1.
LESSON (Eyal, 30.12): calm, comfortable pacing beats fast cuts; no flashes. When he describes a story, build THAT story and show him a contact sheet or preview before the full render.
Eyal, 30.12 evening (live): short21 v3 is "better than it was, it shows the size of this monster better". OK to upload on 31.12 as planned (private). Keep this wide solar-system view for size stories.
Eyal's favourite frame of short21 v3 (30.12): the giant in the centre with the orbits of Uranus and Neptune around it (about 22-24.5 s): "excellent scale". Use this composition as the key image for size stories and for each step of the "bigger stars" long video; hold it longer.
Eyal, 30.12 evening (live): he CHANGED the channel name (to 8 Minutes Left). He makes the logo and banner himself in his image engine from Claude's prompts: logo = an "8" made of two circles, blazing Sun above, dark Earth below; banner = a quiet dark room, a window with a fading Sun. Not the Sun rising over Earth's limb: Lightbound has that.
FINAL CHANNEL ART (30.12): branding/channel_banner_2560x1440.jpg and channel_logo_800.png, made by Eyal in his image engine; Claude moved the banner's content into the phone-safe strip and enlarged/brightened the logo. The earlier art files in branding/ are obsolete.
REBRAND LIVE (screenshot 30.12 22:50): name 8 Minutes Left, handle @8MinutesLeft, banner, logo and description are all in place. 11 subscribers (5 on 24.12), 10 public videos, neutron-star Short 1.7K views, long video 4 views. Open: the old public rain videos (short01-short04 and the 8 h video, if still public) do not fit the new identity; hiding them is Eyal's decision.
30.12 late evening: Eyal set the last rain videos to private. Checked through Windsor (field privacy_status works): 9 public videos, all from the new format: Moon mlpKndiooSU, Sun SMSevbuZtH4, fall into a black hole ntxRv0s6IB4, spinning OeqALJviZm0, asteroid OKNHEesSSw0, neutron stars RfVMN0TjFCI, rogue planet -oO-zXiqtL4, long video gpQAiGxX71k, Mars 487NBTnCxEA. Everything else is private.
30.12 late: Eyal made new versions of the art. New logo is better (the glow joins the two circles): prepared as branding/channel_logo_v2_800.png, recommended to him. New banner is practically the same as the first, with the text too far left again; keep the live one, channel_banner_2560x1440.jpg.
Channel totals, Studio all time, screenshot late 30.12: 9.7K views, 114 likes (1.2% of views), 9 comments, 3 shares, 11 subscribers (about 1 per 880 views). New logo v2 is live. Weakest: subscribers and shares. To try from the 1.1 Short on: in the last 2-3 s name tomorrow's question on screen ("Tomorrow: ...").

31.12 scheduled run: short21 uploaded through Windsor, id 3kPWDjMoEys, private, metadata as in its section. Next: build the Short for 1.1 ("What If the Sun Vanished?") and mark it PENDING UPLOAD.

## short22_sun_vanished.mp4 - PENDING UPLOAD on Saturday 2.1.2027, private (moved from 1.1 by Eyal; NOT on 1.1) (built by the 31.12 scheduled run; the 31.12 quota went to short21)
42.0 s, 19.3 MB, all in code, text only, one shot with a dive and dissolve (like short21): inner solar system from above, the Sun disappears at 0.8 s (no flash), the LAST SUNLIGHT ring leaves at light speed; Mercury goes dark at 6.1 s and Venus at 10.7 s and each leaves its orbit in a straight line (gravity's change moves at the same speed); dive to Earth; at 14.5 s (8 min 20 s) Earth's daylight goes out, city lights, Jupiter still shining; days -> a year -> 1,000 years: ice spreads, slow pull back into the dark. Counter: time since the Sun vanished, then day + average temperature, then years. Claim hook ("If the Sun vanished right now, you wouldn't notice for 8 minutes"), dark ending. -13.9 LUFS, peak -4.6 dBFS.
The "Tomorrow:" end line was REMOVED on 1.1, because the teaspoon now goes up first; the year counter runs to the end instead.
Experiment: NOT a clean fast/slow data point: the big visible event (the Sun vanishing) is at 0.8 s, but Earth itself changes only at 14.5 s. Hook type = claim.
Build: generator/vanish.h + vanish_cam.py (same timing in Python) + vanish_cues.py + make_vanish_short.py <work dir> <out> (about 12 min on 2 cores; STEP=6 preview 3 min).
Our own estimates (say so if asked): Jupiter's last reflected light reaches Earth 76-97 min after the Sun vanishes (43 min Sun->Jupiter + 33-54 min Jupiter->Earth, NASA distances), i.e. 68-89 min after Earth goes dark. Temperature counter: 15 - 88*ln(1+d/3)/ln(1+365/3) degC (about -3 at day 5, -73 at a year), a rough curve through Caltech's figures, not a model.
Title: You'd Have 8 Minutes Before Anyone Knew the Sun Was Gone ☀️⚫ #space #science #whatif  (changed 1.1 by Eyal's title rule)
Tags: what if, what if the sun vanished, sun disappeared, speed of gravity, speed of light, 8 minutes, frozen earth, space simulation, astronomy, science explained
Pinned comment: For 8 minutes and 20 seconds the Sun would already be gone, and nobody on Earth would know. ☀️ What should vanish next: the Moon or Jupiter?
Description:
What if the Sun vanished?

• Sunlight takes about 8 minutes 20 seconds to reach Earth, so for that long we would still see the Sun.
• Gravity is just as slow: gravitational waves travel at the speed of light, as measured in 2017. So Earth would keep circling the empty spot for those same 8 minutes.
• Then Earth would fly off in a straight line at its orbital speed, about 30 km/s (107,000 km/h).
• Jupiter would keep shining in our night sky for more than an hour, because its reflected sunlight is still on the way (our calculation from NASA distances).
• Within days to a week, the surface would cool below the freezing point of seawater.
• In about a year it would be below about -73°C (-100°F), and the oceans would be capped with ice.
• The water in the deepest oceans would freeze after about 1,000 years.

This is a thought experiment, not a prediction: the Sun cannot simply vanish. Animation is not to scale. The timeline is sped up, and the temperature counter is a rough illustration between the published estimates above.

Sources:
https://howthingsfly.si.edu/ask-an-explainer/how-long-does-it-take-light-sun-get-earth
https://arxiv.org/abs/1710.05834
https://nssdc.gsfc.nasa.gov/planetary/factsheet/earthfact.html
https://nssdc.gsfc.nasa.gov/planetary/factsheet/jupiterfact.html
https://experts.caltech.edu/news/caltech-question-month-if-sun-ceased-exist-right-now-how-long-would-mankind-survive-would
https://www.livescience.com/planet-earth/what-would-happen-to-earth-if-the-sun-suddenly-vanished

Earth and Moon maps: NASA.
Original animation and sound design, made from scratch for this channel.

Which disaster should we simulate next?

#space #science #whatif #sun #sunvanished #8minutesleft #astronomy #shorts
Plan doc said to review the provisional Shorts template on 31.12 with short18's 72 h numbers; the log has only the 28.12 reading (54.9%). Asked Eyal on 31.12 for short18's current "stayed to watch". Template unchanged until then.
Eyal, 31.12 (live): "I don't like that the music repeats in every video." STANDING RULE: every Short gets its own score (see PIPELINE.md). short22 re-scored with generator/score_vanish.py (ticking countdown + pulsing low ostinato + piano motif, silence and one timpani hit at lights out, then glass pads, celesta "ice", bowed drone, falling piano; D minor). The file in shorts/ is the new version (42.0 s, 19.3 MB, -14.1 LUFS, peak -3.0 dBFS). Palettes so far: short20, short21 = dread (space_music2); short22 = countdown/ice (score_vanish). Next Short: a different palette again.
Eyal, 31.12 (live): has not pinned the comment on "What If Stephenson 2-18 Replaced the Sun?" (3kPWDjMoEys) yet. Windsor cannot post a new YouTube comment (only reply, moderate, delete), so Eyal posts and pins it himself after the video is public; text resent to him.
Eyal, 31.12 (live): "What If Stephenson 2-18 Replaced the Sun?" (3kPWDjMoEys) is public (published by him) and the comment is pinned. Early reading: 171 views. Measure "stayed to watch" at 72 h (3.1).
Eyal, 31.12 (live): "What If Two Neutron Stars Collided?" (short18) "stayed to watch" 57.6% at about 3 days (51.5% early, 54.9% on 28.12). Above the 50% target, below short10 (60.8%) and short11 (64.2%). Template review done: the provisional template STAYS. Plan doc updated (template paragraph + one score per Short).
Windsor check 31.12 (Eyal asked, re a second channel): plan = TRIAL (not paid). Upload limit is per TEAM, not per channel: "1 upload a day for this team", resets midnight Pacific; paid plans allow up to 100 YouTube uploads a day (Basic $19/mo annual, $23 monthly; 3 data sources, 75 accounts). Free plan: 10 sources / 15 accounts for the first 30 days, then 1 source / 1 account. First Windsor action 16.12 18:41 UTC, so the extra capacity probably ends around 15.1.2027 (not confirmed; Eyal can see it in Windsor). A second channel would share the single daily upload.

## short23_teaspoon.mp4 - UPLOADED 1.1.2027 ~10:10 Israel (scheduled run), id uV8rPPg64gE, private - Eyal marks AI use and publishes (claim hook, FAST type ~1.2 s, path-traced kitchen + ray-traced Earth)
Eyal, 31.12 (live): wants the videos to go up a level, "the highest level you can make", drawing viewers in by realism.
New look: 0-7.6 s real path-traced kitchen (Blender Cycles + pybullet), spoon with glowing matter, everything on the table falls into it and shatters; release; white swell; 7.6-35.5 s new ray-traced Earth with a volumetric fireball and shock wall. Code: generator/teaspoon/ (kitchen.py, blast.c, score.py, make.py). CC0 textures/HDRI: npm aframe-enviropacks (Poly Haven, ambientCG).
Finished 1.1, 04:35: 35.5 s, 57 MB, -13.8 LUFS, peak -3.0 dBFS. Preview sent to Eyal; full version waiting for his reaction. Claim hook; first visible damage about 1.2 s (FAST type). No "Tomorrow" line. Score palette: spoon tap, glass harmonica, ceramic/glass modes, drums that speed up, low horns (score.py).
Our own estimates (say so if asked): 5 ml x ~4e17 kg/m3 = about 2 billion tonnes (published figures run from 1 to 10 billion tons); its pull equals Earth's at about 3-4 m and is hundreds of g at 10 cm. Energy from neutron decay alone (0.08% of the mass, Gizmodo's figure) for 1-2 billion tonnes = 0.7-1.5e26 J, against 1.3e24-5.8e25 J for the dinosaur asteroid. One star 20 km wide = about 8e17 teaspoons. How the blast looks and its timing are our illustration.
Title: What If a Teaspoon of Neutron Star Landed on Earth? 🥄💥 #space #science #whatif
Tags: what if, neutron star, teaspoon of neutron star, neutron star on earth, densest matter, gravity, shock wave, space simulation, astronomy, science explained
Pinned comment: One teaspoon. Over a billion tons. 🥄 What should we put on the kitchen table next: a piece of the Sun or a tiny black hole?
Description:
What if a teaspoon of neutron star landed on Earth?

• One teaspoon would weigh over a billion tons, about as much as a mountain. Published estimates run from about 1 to 10 billion tons.
• Its own gravity would pull in everything on the table. Within a few meters it would pull harder than Earth does (our estimate).
• Inside the star, crushing gravity keeps this matter squeezed. Take it away and it expands violently.
• The energy released would be more than the asteroid that ended the dinosaurs (our estimate from published figures).
• A shock wave can run around the whole planet: the pressure wave of Krakatoa in 1883 went around 3 to 4 times.
• After the dinosaur asteroid, debris falling back heated the upper atmosphere until the sky glowed red.
• One neutron star, only about 20 km wide, holds roughly a billion billion teaspoons (our estimate).

This is a thought experiment, not a prediction. Nobody can bring neutron star matter to Earth. Animation is not to scale, the kitchen is shown in extreme slow motion, and the look and timing of the blast are our own illustration.

Sources:
https://science.nasa.gov/universe/neutron-stars-are-weird
https://www.astronomy.com/science/what-would-happen-if-tablespoonful-neutron-star-was-brought-to-earth/
https://gizmodo.com/5805244/what-would-a-teaspoonful-of-neutron-star-do-to-you
https://arxiv.org/abs/1403.6391
https://nautil.us/the-sound-so-loud-that-it-circled-the-earth-four-times-235101/
https://www.colorado.edu/today/2013/03/27/cu-study-provides-new-evidence-ancient-asteroid-caused-global-firestorm-earth

Earth maps: NASA. Wood texture and window view: Poly Haven and ambientCG (CC0).
Original animation and sound design, made from scratch for this channel.

Which disaster should we simulate next?

#space #science #whatif #neutronstar #gravity #astronomy #physics #shorts

Eyal, 1.1 (live, about 08:00): ORDER CHANGED. This overrides every earlier date for these two: Friday 1.1 = short23 teaspoon, Saturday 2.1 = short22 Sun vanished. One upload a day, both private. The 2.1 run uploads short22 and builds the next Short for 3.1.

1.1 scheduled run: short23 uploaded through Windsor, id uV8rPPg64gE, private, metadata as in its section. Nothing built (per the log). Saturday 2.1: upload short22 (PENDING) and build the Short for 3.1.
Weekly review 1.1 (scheduled): Windsor views (may lag): Moon 2359, neutron stars 1736, Earth-Sun 1540, rogue 1406, spin 254, fall BH 108, asteroid 7, long 2. Subscribers ~6/week vs target 25 = weakest. Fast/slow experiment not decided (slow: short18, short19; fast: short20, short23); template unchanged. Asked Eyal for 72 h 'stayed to watch' of short19/20/21, watch hours, subscribers, long-video CTR/impressions. Plan doc: weekly-review paragraph added (1.1), nothing else changed.
Correction, 1.1 (live): the daily task runs Sunday to Friday only, so nothing runs on Saturday 2.1. short22 (Sun vanished) goes up with the Sunday 3.1 run, unless Eyal asks in the live chat for a Saturday upload (then it is marked as uploaded above).
Eyal, 1.1 (live): short23 (uV8rPPg64gE) marked AI use = Yes and made PUBLIC by him. Pinned comment not confirmed yet. Measure 'stayed to watch' at 72 h (4.1). AI-disclosure question discussed: he keeps marking.
Eyal, 1.1 ~10:10 (Studio screenshots, Shorts list): Moon 2.3K (8 d), Earth-Sun 1.5K (8 d), neutron stars 1.7K (3 d), rogue 1.5K (2 d), Mars 1.5K (1 d), Stephenson 1.3K (23 h), spin 258 (5 d), fall BH 110 (6 d), asteroid 10 (4 d, public), short12 3 (private), teaspoon just published. PATTERN: every code-only, text-only Short reached 1.3-2.3K; all three with narration and/or AI clips (short13, short15, short16) stalled at 10-258. Supports the template (code, no narration, no AI clips). Views per day: Mars (fast) and Stephenson lead, early hint for the fast type, not decisive (views, not 'stayed to watch'). Asteroid 10 views is an outlier: asked Eyal for its Shorts-feed impressions and 'stayed to watch'.
Eyal, 1.1 (live): pinned comment on short23 (uV8rPPg64gE) is posted and pinned.
Eyal, 1.1 10:10 (Studio): 11 subscribers total (same as 30.12: zero new in ~2 days despite ~4K new views); last 28 days 9.7K views, 36.2 watch hours (~9/week vs target 50). Asteroid (OKNHEesSSw0) traffic: 70% channel page, 20% Shorts feed, 10% search; 'stayed to watch' 83.3% on ~6 viewers (meaningless). Conclusion: the Shorts feed essentially never tested it; not a hook/retention problem. It is one of the three AI-clip/narration Shorts that all got little feed reach; cause unknown (do not claim YouTube penalises AI clips). Template stays code-only. Subscribers are the weakest metric; candidate next experiment after fast/slow: subscribe conversion (end card / series framing).
Eyal, 1.1 10:12 (Studio, 'stayed to watch'): Stephenson (short21) 58.8% at ~23 h; Mars (short20, FAST) 61.4% at ~47 h, average view 0:22 (73.2%). Fast/slow so far: fast short20 61.4% vs slow short18 57.6% = +3.8 pts, below the +10 hypothesis; still missing short19 (rogue, slow) and short23 (fast). Not decided.
Eyal, 1.1 10:13 (Studio): Rogue planet (short19, SLOW) 'stayed to watch' 64.0% at ~2.5 days. INTERIM fast/slow: slow short18 57.6%, short19 64.0% (avg 60.8%); fast short20 61.4% => +0.6 pts, far from +10. Heading to REJECTED; formal close after short23 at 72 h (4.1). All template Shorts 57-64% (above 50% target): retention is not the bottleneck, subscribers are (0 new since 30.12). Proposed to Eyal: next experiment targets subscriber conversion instead of question vs claim.

## short24_jupiter_moon.mp4 - PENDING UPLOAD on Monday 4.1.2027, private (built live 1.1 from Eyal's Muse clip). The Sunday 3.1 run uploads short22 as planned and builds the Short for 5.1, NOT a new one for 4.1.
31.0 s, 53 MB, 1080x1920 24 fps (clip is 720p, upscaled). Picture = ONE Muse Video 2 clip by Eyal (scenes/jupiter_moon/muse_clip_v1.mp4, 30 s, one shot) from Claude's checked prompt (scenes/jupiter_moon/muse_prompt.md). AI clip => AI use = Yes (must). Code: generator/jupiter/ (timing.py, comp.py, score.py); render about 2 min.
Cold open 2.0 s (wall of water under Jupiter, clip 17.6-19.6 s), rewind 0.7 s, story; soft dissolve into space sped up 2x; final frame held 1.6 s with slow push-in. Dark ending (Earth = one more moon of Jupiter). Hook = QUESTION ("What if Jupiter replaced the Moon?" / "The oceans would rise to meet it"). Counter: size in the sky 0.5 -> 21.1 deg, pull on the oceans x1 -> x25,839, one orbit 1.5 days. Label "Illustration. Not to scale".
Experiment: not a clean fast/slow point (first visible damage at 0 s in the cold open, in the story at ~15 s); it is the first Short with AI footage since the code-only template (AI-clip Shorts so far got little feed reach): a test Eyal chose.
Score palette (new): bowed string ensemble ostinato, wordless choir (vowel formants), low tubular bells, Karplus-Strong harp, timpani; E minor. -15.6 LUFS, peak -2.2 dBFS.
Checks done: 36 frames incl. 5 in the first second; captions clear of Jupiter (moved to y 132/224 for this clip); no hard cuts (scene detection); soft morph at clip 20-21 s (wave -> volcanic coast) accepted; Moon visible beside rising Jupiter for ~2 s (works as a size comparison).
Our calculations from NASA data (say so if asked): width 2*atan(71,492/384,400) = 21.1 deg vs Moon 0.52 deg (~40x); tidal pull ratio = Jupiter mass / Moon mass = 1.898e27/7.346e22 = 25,839; orbit period at 384,400 km around Jupiter ~1.5 days; brightness ~7,600x the full Moon ((71,492/1,737)^2 x 0.538/0.12); Earth's distance would be just inside Io's (~422,000 km); Roche limit ~110,000 km, so Earth is not torn apart.
Title: Jupiter Where the Moon Should Be 🪐🌕 #space #science #whatif  (changed 1.1 by Eyal's title rule)
Tags: what if, jupiter, jupiter replaced the moon, jupiter instead of the moon, tides, io, volcanoes, space simulation, astronomy, science explained
Pinned comment: Jupiter in the Moon's place would look 40 times wider, and Earth would end up as its moon. 🪐 Which planet should we put in the Moon's spot next: Saturn or Mars?
Description:
What if Jupiter replaced the Moon?

• Jupiter has 318 times Earth's mass.
• At the Moon's distance it would look about 40 times wider than the Moon, like a dinner plate held at arm's length (our calculation from NASA data).
• Its full disk would reflect thousands of times more light than the full Moon, so nights would be almost as bright as day (our estimate).
• Its pull on the oceans would be about 26,000 times the Moon's (our calculation from NASA masses).
• Jupiter's tides flex its moon Io by up to 100 meters, making Io the most volcanically active world in the Solar System. Earth's crust would crack in a similar way.
• Earth would no longer have a moon: it would become one of Jupiter's moons, circling it about every 1.5 days (our calculation).

This is a thought experiment, not a prediction. Animation is not to scale, time is sped up, and the size of the flood is an illustration.

Sources:
https://nssdc.gsfc.nasa.gov/planetary/factsheet/jupiterfact.html
https://nssdc.gsfc.nasa.gov/planetary/factsheet/moonfact.html
https://science.nasa.gov/jupiter/jupiter-moons/io/facts
https://www.sciencealert.com/this-incredible-video-shows-what-we-would-see-if-the-planets-replaced-the-moon

The footage was generated with an AI video model (Meta Muse) from our own prompt. Captions, numbers and sound design are original, made for this channel.

Which disaster should we simulate next?

#space #science #whatif #jupiter #moon #astronomy #physics #shorts

## STANDING RULE: titles (Eyal, 1.1.2027, live): not every Short title starts with "What If". Overrides "Titles always start with What If" in the task prompt and the plan.
UPDATED 1.1 (Eyal): no formula at all, not "If" either. Every title is written fresh for its own video, with its own shape and its most striking fact or image (e.g. "You'd Have 8 Minutes Before Anyone Knew the Sun Was Gone", "Jupiter Where the Moon Should Be"). Never reuse the opening word or structure of the last few titles; "What If" only rarely. Each title must still read clearly as hypothetical (If / Imagine / Could / a question), never as news. Keep an emoji and #space #science #whatif at the end. Already-published titles unchanged unless Eyal says so.

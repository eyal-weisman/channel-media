# Build-NightVideo.ps1 - builds the "real night" long video for ew Rain & Sleep on your PC.
# Picture: 15 min of the animated cabin, slowly fading to black, then a dark screen.
# Sound:   8 hours of original, non-repeating rain (thunder only in the first 25 min, softens through the night).
#
# Needs: ffmpeg and Python 3 on PATH (the script checks and tells you what to install).
# Run:   right-click > "Run with PowerShell", or in PowerShell:
#        powershell -ExecutionPolicy Bypass -File .\Build-NightVideo.ps1
# Result: Rain_That_Fades_8h.mp4 on your Desktop (about 0.5-1 GB). Takes roughly 20-60 min depending on the PC.

param(
  [double]$Hours = 8,
  [int]$SceneMinutes = 15,
  [string]$Out = (Join-Path ([Environment]::GetFolderPath('Desktop')) 'Rain_That_Fades_8h.mp4')
)
$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue'
$Base = 'https://raw.githubusercontent.com/eyal-weisman/channel-media/main'
$Work = Join-Path $env:TEMP 'ewNightVideo'
New-Item -ItemType Directory -Force -Path $Work | Out-Null

function Fail($msg) { Write-Host "`n$msg" -ForegroundColor Red; Read-Host 'Press Enter to close'; exit 1 }

# 1. Check tools
if (-not (Get-Command ffmpeg -ErrorAction SilentlyContinue)) {
  Fail "ffmpeg not found. Install it with:  winget install Gyan.FFmpeg   then open a NEW PowerShell window and run this script again."
}
$Py = $null
foreach ($c in @('python', 'py')) {
  if (Get-Command $c -ErrorAction SilentlyContinue) {
    try { & $c -c "import sys; assert sys.version_info >= (3,8)" 2>$null; if ($LASTEXITCODE -eq 0) { $Py = $c; break } } catch {}
  }
}
if (-not $Py) { Fail "Python 3 not found. Install it with:  winget install Python.Python.3.12   then open a NEW PowerShell window and run this script again." }

Write-Host "Installing numpy (once)..." -ForegroundColor Cyan
& $Py -m pip install --quiet --user numpy
if ($LASTEXITCODE -ne 0) { Fail "pip install numpy failed." }

# 2. Download the scene loop and the audio generator
Write-Host "Downloading scene and audio generator..." -ForegroundColor Cyan
$Loop  = Join-Path $Work 'cabin_loop.mp4'
$Audio = Join-Path $Work 'night_audio.py'
Invoke-WebRequest -UseBasicParsing "$Base/long/rain_that_fades/cabin_loop.mp4" -OutFile $Loop
Invoke-WebRequest -UseBasicParsing "$Base/generator/night_audio.py" -OutFile $Audio

# 3. Build: audio is generated live and piped into ffmpeg (no huge temp files)
$Total    = [int]($Hours * 3600)
$SceneSec = $SceneMinutes * 60
$LoopSec  = 20
$Repeats  = [math]::Ceiling($SceneSec / $LoopSec) - 1
$FadeAt   = $SceneSec - 60
$BlackSec = $Total - $SceneSec
$Tmp      = Join-Path $Work 'night_video.mp4'   # build in TEMP (plain path), then move to the Desktop
$Filter   = "[0:v]trim=duration=$SceneSec,setpts=PTS-STARTPTS,fade=t=out:st=${FadeAt}:d=60,tpad=stop_mode=add:stop_duration=${BlackSec}:color=black[v]"

Write-Host "Building $Hours h video -> $Out" -ForegroundColor Cyan
Write-Host "(progress line below shows time=HH:MM:SS of the video built so far; it ends at $([TimeSpan]::FromSeconds($Total)))"
# cmd /c keeps the raw audio pipe binary-safe (a PowerShell pipe would corrupt it)
$cmd = "$Py `"$Audio`" $Hours 2>nul | ffmpeg -hide_banner -loglevel error -stats -y " +
       "-stream_loop $Repeats -i `"$Loop`" -f s16le -ar 48000 -ac 2 -i pipe:0 " +
       "-filter_complex `"$Filter`" -map `"[v]`" -map 1:a " +
       "-c:v libx264 -preset veryfast -crf 23 -g 300 -pix_fmt yuv420p -c:a aac -b:a 160k " +
       "-t $Total -movflags +faststart `"$Tmp`""
cmd /c $cmd
if ($LASTEXITCODE -ne 0 -or -not (Test-Path $Tmp)) { Fail "ffmpeg failed (see the message above)." }
Move-Item -Force $Tmp $Out

$dur = & ffprobe -v error -show_entries format=duration -of default=nw=1:nk=1 "$Out"
$gb  = [math]::Round((Get-Item $Out).Length / 1GB, 2)
Write-Host "`nDone: $Out  ($gb GB, $([TimeSpan]::FromSeconds([double]$dur)))" -ForegroundColor Green
Write-Host "Upload it in YouTube Studio with the title, description and thumbnail from UPLOAD.md."
Read-Host 'Press Enter to close'

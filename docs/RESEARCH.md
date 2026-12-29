# Upstream findings and decisions

Reviewed 2026-12-29. Links are research references; no Ford firmware, binaries or UI assets are redistributed.

## Theralley/ford-sync-2-carplay (MIT)
- [README](https://github.com/Theralley/ford-sync-2-carplay/blob/main/README.md): verified wired/wireless CarPlay on a 2016 Mondeo, 3.10 EU; 3.08/3.10 listed as required. Explorer 3.6.2 is outside the stated support range. First installation on a stock system was not tested by its author. Requires a Carlinkit adapter for actual CarPlay, not needed for native Hello World.
- [Native build](https://github.com/Theralley/ford-sync-2-carplay/blob/main/s2am/native.py), [native Hello](https://github.com/Theralley/ford-sync-2-carplay/blob/main/s2am/native/hello.c): CeGCC ARM, COREDLL-only binary, runtime OS report. Reuse this proven compiler strategy, not their application source. They have demonstrated a USB job/report loop.
- [Performance](https://github.com/Theralley/ford-sync-2-carplay/blob/main/docs/PERFORMANCE.md): software video decoding saturates 600 MHz CPU (82/88 samples at 100%). Reduced resolution improved responsiveness; scheduling adjustments improved subjective smoothness but reverse camera and parking overlay are unverified. Don't modify Ford process priority or processor clock.
- [Troubleshooting](https://github.com/Theralley/ford-sync-2-carplay/blob/main/docs/TROUBLESHOOTING.md): launcher can hide the factory UI while an application remains alive; call echo/chop, intermittent wireless audio drops, radio switching issues, spontaneous restart. Camera untested in author's vehicle. Native Hello uses a small user-invoked modal dialog and exits normally, no launcher replacement.
- [Upstream independent incident and code discussion](https://github.com/chr0m1ng/syncextpack/issues/4): other vehicles reported both working and failing reverse-camera transitions. Separate commenter reports use of stock VPU driver and compiler alignment limitations; not validated here. No priority change, VPU work or full-screen takeover before camera gate.

## Theralley/sync-redesign
- [Recovery](https://github.com/Theralley/sync-redesign/blob/main/docs/RECOVERY.md) and [repository](https://github.com/Theralley/sync-redesign): theme, Apps, call history, Home and frame are distinct SWF/XML components. Learn the layout and preserve existing control bindings; create original UI. Ford's desktop process must remain intact.
- Transactional backup and per-change undo stick with byte verification are a useful model. Key windows expire, and a blank-screen recovery remains untested; an ordinary undo package is not a factory recovery guarantee. No startup-file updates initially. Establish complete restoration of stock 3.6.2 (or a separately approved North American firmware) before bootstrap.
- No native map design; maintain the ability to restore the original navigation/SD behavior.

## chr0m1ng/syncextpack
- [Custom applications](https://github.com/chr0m1ng/syncextpack/blob/main/MANUAL_APP_INSTALLATION.md): Windows CE executables + plugin DLL + menu registration; already installed framework is a prerequisite for manual installation.
- [Firmware guide](https://github.com/chr0m1ng/syncextpack/blob/main/FIRMWARE_INSTALLATION.md) references EU firmware, not our US Explorer. Do not flash it.
- [Boot-loop incident](https://github.com/ismetertekin/Ford-Sync2-MirrorLink-VideoPlayer-Navitel/issues/7) reinforces the need for a validated recovery path; no wallpaper exploit package produced in P0.

## OBDb/Ford-Explorer (CC BY-SA 4.0)
- [README](https://github.com/OBDb/Ford-Explorer/blob/main/README.md), [signal definitions](https://github.com/OBDb/Ford-Explorer/blob/main/signalsets/v3/default.json): model-year filtering, diagnostic requests and scaling, including tire pressure, odometer, battery and engine data. A definition is not evidence of availability on this 2013 FWD vehicle; some entries are debug or specific years.
- Keep telemetry separate, read-only, later. No CAN writes, no scanning in P0, no reliance on OBDb for climate, radio or reversing-camera authority. Use existing factory services, not raw CAN commands.
- If shipping a product using data, comply with CC BY-SA 4.0 and contact the project maintainers per its README. No data was copied into this repo.

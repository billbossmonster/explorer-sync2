# Explorer SYNC 2

A reversible modernization of the original 8-inch MyFord Touch system in a 2013 Ford Explorer XLT (North America). Target firmware: 3.6.2 / build 13171. No replacement head unit, display, wiring changes, or mandatory Raspberry Pi.

## Current milestone: P0 Hello World
Compile an original ARM Windows CE application that displays its detected OS version and screen dimensions and exits through a touchable OK button. This is a small, non-topmost, user-invoked dialog, not an installer; it does not write system files, registry, CAN, or change Ford's UI. Launch compatibility and rollback are not yet established on this car. **Do not insert any unverified install package into the car.**

## Build
Host checks: `make test`. Native build: `make native` with arm-mingw32ce-gcc and arm-mingw32ce-strip, or `make container` with Docker. CI runs host checks and builds the ARM executable in the same pinned CeGCC image used by the upstream project. `build/hello.exe` is an application only, not a deployable USB image.

## Required production functions
1. Factory reverse camera with unconditional priority.
2. Factory radio.
3. Factory climate control.
4. iPhone / CarPlay-like integration; navigation stays on the phone.

Factory audio and microphone remain accessible. Prefer the phone microphone and car speakers if iOS permits; normal calls must work reliably, and original hands-free is the fallback. No native map. Original UI design, large touch targets, minimal animation, and fast startup. Full restoration before sale is mandatory.

See [engineering plan](docs/PLAN.md), [vehicle test gates](docs/TEST.md), and [upstream findings](docs/RESEARCH.md).

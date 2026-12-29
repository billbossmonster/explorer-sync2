# Implementation plan

## Architecture
A native Windows CE application on the original APIM, hosted alongside original Ford software. Use a minimal visual layer and original Ford services / screens for mandatory functions while their interfaces are researched. A remote processor is optional, and only justified by measured need. Keep Ford processes, vehicle and camera behavior untouched.

## Staged delivery
| Stage | Deliverable | Gate |
|---|---|---|
| P0A | Original Hello World C app, reproducible pinned compiler CI, PE checks | Host tests + real ARM binary |
| P0B | Establish stock 3.6.2 application-entry and independent recovery paths | Confirm documented firmware compatibility; verified reversible backup and restoration plan |
| P0C | Parked Hello World on USB, then exit | Native dialog, touch, factory controls and camera pass; return to stock |
| P1 | Inventory read-only files, APIs, screen layout; no sensitive files committed | Model-specific evidence |
| P2 | Original UI, manual launch, Ford climate, radio and camera retained | Latency and safety regression tests; rollback |
| P3 | iPhone route, media and audio tests | Prefer no dedicated adapter; actual CarPlay via proven adapter only if approved; explore phone-side app as alternative |
| P4 | Optional read-only vehicle data | Verify year-specific definitions and permissions, avoid raw CAN writes |
| P5 | Optional Pi, only if performance warrants it | Fast wake, automotive power and loss-of-network fallback |
| Release | Full restoration, endurance and supported-feature tests | Factory functions flawless; unmodified Ford operation available |

## Requirement decisions
- No native map in our UI. Keep Ford map files and settings intact for rollback.
- User chooses functional UI and visual design; prototype around a minimal home with clearly labeled Radio, Climate, Phone/Projection and Factory mode.
- No autostart or global shell override initially; no always-on-top overlay.
- Audio: try iPhone mic/car speakers where iOS allows; keep factory hands-free prominently available. Calls, Siri and conversational apps each require separate validation. Do not promise split routing for ordinary calls.
- USB sticks: use 32 GB FAT32/MBR. Keep installation and recovery separate, with verified hashes and offline originals. No original vehicle dumps, APIM serial, VIN, phone numbers, locations or keys in GitHub.

## AI workflow
- GPT-6.2 Sol (medium): implementation, build scripts, routine fixes, UI prototypes, automated tests.
- GPT-6.3 Astra (high/xhigh): binary/driver analysis, compatibility, recovery design, audit of privilege boundaries and camera/fallback logic.
- Use independent review before deployment; higher reasoning never substitutes for real parked-car verification.
- One change per on-car visit until automation and rollback are proven. Build/test on every commit. Record exact binary hash, firmware, result and regression status privately.

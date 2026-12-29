# Vehicle testing and release gates

Status: initial Hello source and host test only. Firmware 3.6.2 deployment and stock recovery have not been validated. No USB installer is shipped.

## P0 host/CI
- [x] Host mock checks exercise successful OS version, unavailable OS version, and dialog failure.
- [x] Synthetic PE validator tests cover acceptance and rejection.
- [ ] Real CeGCC ARM build and PE32/Windows CE subsystem/COREDLL verification.
- [ ] Inspect build output, SHA-256 and compiler invocation. An accepted PE does not prove OS compatibility.

## Gate before any installation
- Parked vehicle; stock baseline for reverse camera (normal view, parking guidelines and warnings as equipped), AM/FM, volume controls, climate and defrost, phone pairing and calls.
- Identify correct non-EU firmware distribution; archive original files/config via a verified method. Do not assume a master reset removes modifications.
- Check stock firmware entry mechanism on 3.6.2 and identify an independent restoration method that works even if the app/screen cannot start. No unverified firmware update, launcher replacement, boot file change or priority alteration.
- Prepare and verify recovery media independently; backup original bytes; document hashes privately. If rollback cannot be verified, stop before any persistent modification.

## P0 car test (only after gate)
1. Park securely. Launch the manually selected Hello application through the already verified method; never while operating the vehicle.
2. Photograph dialog privately. Check OS/version and display dimensions; tap OK, verify original display returns.
3. Confirm no added background process and repeat launch/exit.
4. Under controlled stationary conditions, verify reverse camera behavior, radio, climate and controls from stock and during/after the test; discontinue immediately if camera behavior differs. No moving vehicle testing.
5. Repeat after ignition cycle. Restore all modified files and verify factory configuration/functions; compare recorded hashes where available.

## Later release gates
Measure boot/foreground latency; check camera priority from every UI state, after reconnect, sleep, crash and interrupted session. Test stock radio audio, HVAC, defrost, calls, navigation prompts, audio focus, hands-free and iPhone fallback. Verify stock restoration end-to-end and document any unresolved behavior. No public VIN, serial, personal logs or Ford binary assets.

# DMM-DIAG-A1
Base: upstream v0.23.16, 6e1d146373f51710fce128edf9ace2b45498ba20. Branch diagnostic/dmm-trace.
Device ANENG AOS03 / ZT703S. AUTO resistance, open probes: valid OL frames, then FF0000000000000000000004000000000004, then DC after 1312–1313 ms. Manual ranges reportedly remain OL. Same defect with factory firmware and disconnected relay bridge. P8WL feeds DMM and EEPROM 3 V, heats in AUTO; nominal part and transient supply behavior unverified.
SCPI result function 13 = Unknown, range index 0 = unidentified, AUTO bit remains set. Watchdog silence threshold 5000 ms, off 1000 ms, so ordinary silence trip does not explain the gap. UART5 9600, two-byte key commands. Range selection is inferred from display digits/unit, not a hardware register.
A1–A3 candidate: passive foreground trace of valid RX, queued TX, UART start/stop/timeout, watchdog actions, power requests, RX errors, rejected frames. No changes to control or protection. Does not capture raw rejected bytes, physical supply or actual transmitted bytes; timestamps are foreground milliseconds. TX completion observed in foreground; not a precise on-wire timestamp. Ring 128 entries, oldest/next cursor.
SCPI query argument whitelist patched. A4 pending actual compile and package verification. Do not flash unverified image. Main/recovery unchanged.

GitHub Actions enabled by owner; push to trigger first diagnostic build.

First CI run 47554400021: native tests PASS, all application objects compiled, linker rejected DTCM stack reserve (<48 KiB). Move 128-entry trace object to dedicated AXI SRAM NOLOAD section, initialized at application reset; retain all linker safety assertions. A4 pending rebuild.

Second CI run 47555478820 still failed the 48 KiB DTCM stack assertion; actual cause of remaining DTCM consumption unconfirmed. Third attempt uses a single explicitly sectioned trivial global object (no local static guard), linker verifies its complete size in AXI; always prints and uploads map even on failure. Adds ring wraparound native test. Do not lower stack threshold. A4 pending.

Third CI run 47561072911: native and ring tests PASS. Explicit AXI placement succeeded, but AXI only had 32 bytes free and overflowed by 4584. DTCM stack available without recorder was 0xc588 (50568 bytes), 1416 above 48 KiB. Fourth attempt: 32 entries, 1156 bytes, 1160 aligned, in zeroed DTCM .bss; predicted stack 49408 bytes (256 above 48 KiB). Continuous host draining recommended; about 10 seconds RX history at 3 Hz minus other events. Original stack assertion retained; actual build pending.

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


## A1 validated / A5.1
CI 47561714155 PASS, 270 native tests and ring test passed; stack 0xc100 (49408 bytes). A1 runs on physical ANENG AOS03.
User log dmm_trace_20261205_210015.txt: sequence 380 at 107172 ms valid resistance; 381/382 at 107483/107811 OL; 383 at 108277 RX_ERRORS total 2, overflow 0; 384 at 108384 valid blank AUTO packet; 385–435 resync rejects clustered near 108699, 109018, 109355, 109682 ms; 436 at 109695 DC. No TX, watchdog, UART stop/start or explicit power request in that failure window. Gap from blank to DC 1311 ms. 51 rejected candidates, not 51 independent transmitted frames. Physical rail and all indirect frontend writes not observed; reset not proven.
## A2 candidate
Separate branch diagnostic/dmm-raw, based on A1 R4 26f2a807. Same 32-entry ring, raw bytes in blocks of up to 18 from foreground DMA queue before framing; aggregate rejected/valid counts per poll, no duplicate valid-frame payload. IRQ error bitmask latched atomically, consumed in foreground: ORE=1 FE=2 NE=4 DMA FIFO=256 direct=512 transfer=1024. Flags indicate presence, not counts per flag or exact byte location. Data lost before DMA cannot be recovered. Time is foreground ms, not bit timing. Trace schema 2; use bundled reader. Existing watchdog/control behavior unchanged. Compare natural failure with leaving DMM for scope and returning after >2 s, in a separate capture; SCPI trace reads require DMM view, so do not poll during scope view. Build and HIL pending.

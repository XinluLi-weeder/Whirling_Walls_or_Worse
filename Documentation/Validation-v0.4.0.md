# Windows v0.4.0 verification — 2026-12-09

UE 5.7 Win64 Development BuildCookRun completed successfully (exit 0), including compilation, cooking Hallyway1, staging and archiving into Releases/v0.4.0/Windows.

The archived standalone RoomShiftDemo.exe was launched at 1280x720 with offscreen rendering, independent of Unreal Editor. Tools/test_packaged_v04.py completed with TUTORIAL_PASS, PACKAGED_V04_PASS and QUIT_BUTTON_PASS.

Verified through actual HUD hit boxes and loopback diagnostics:
- First start opens the tutorial without gameplay; three pages, next/previous, back, reopen and final start/resume work.
- Mouse and physical modes show different controls; screenshots inspected for all three pages, including controller shake and Space illustrations.
- Alignment and loss of alignment select the appropriate central prompt; simulated OSC shake restores the bed.
- Five simultaneous face angles, yaw gain 2.5 and pitch gain 2, all four furniture items (bed, cabinet, desk, window), undo/reset, disconnect/reconnect reference, and ignoring OSC in mouse mode passed.
- Duplicate diagnostic UI datagrams advance only one page. The local test transport now deduplicates UI commands, without changing ESP32 OSC messages.
- Quit uses the actual menu button and the standalone process exits normally.

Tutorial illustrations are drawn locally by the HUD, scale with the viewport, and require no downloaded media or texture imports. The first room illustration uses the gameplay face colors. Diagram geometry is intentionally schematic, not a physical controller wiring diagram or exact room plan. Interface text remains English.

This is simulated OSC input, not new physical ESP32/Wi-Fi hardware acceptance. Tests were performed on the development computer at 1280x720; no macOS or second-PC acceptance is claimed. Existing scene lighting and third-party material limitations remain; no light bake or material repair was performed. Source archives still exclude licensed source meshes; the Windows ZIP contains cooked runtime assets.

Only the UI/runtime source, tests, version configuration and release documentation are included in this update. Existing unrelated map modifications and local Arduino files are excluded from the commit.

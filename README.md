# touchless-control-ihs

A collection of documentation, firmware, and scripts to help teams build gesture-driven applications around the Interactive Hand Sensor (IHS) and its bundled Arduino Nano R4 board.

## Repository structure
- `CLAUDE.md`: This project’s governing document. All contributors (human and agent) must follow the rules recorded there, including how the project manager role is elected and how work is split into sub-agents.
- `AGENTS.md`: Local agent guidance that points to `CLAUDE.md` for the canonical rules and outlines how to treat documentation, communications, and feature work.
- `docs/`: Canonical documentation (idea bank, hardware setup, USB setup guide, IHS research notes, and manuals). Keep all new design docs under this directory.
- `firmware/`: Extracted Arduino Nano R4 sketch (`IHS11_Nano_R4.ino`) with `#define Monitor` enabled, plus bundled `CLED`/`Sensor` helper libraries and readme. Use this for local development and customization.
- `scripts/`: Utilities for the Raspberry Pi side. For example, `scripts/read_sensor_log.py` streams timestamped AD values from `/dev/ttyACM0` (57600 bps by default) so you can watch the eight-channel data in real time.

## Quick start
1. **Follow `CLAUDE.md` first**: it describes the project manager expectations, workflow patterns, and documentation conventions.
2. **Enable serial monitoring**: if you reflash the Arduino sketch from `firmware/...`, ensure `#define Monitor` remains uncommented so the board streams CSV data at 57600 bps.
3. **Run the monitoring helper**:
   ```sh
   scripts/read_sensor_log.py
   ```
   It prints timestamped lines like `[HH:MM:SS.sss] 402, 0, 0, ...,` and can be limited with `--lines` or pointed at another baud/port with `--baud`/`--port`.
4. **Record new documentation**: add any hardware experiments, observations, or new idea drafts under `docs/` and refer back to `CLAUDE.md` when changing project governance.

## Development notes
- Use `arduino-cli` (installed via the project tooling) to compile/upload the Nano R4 sketch. Boot into DFU mode (hold the reset/boot button while plugging in USB) before uploading; the existing bootloader simply flashes the application section.
- Keep serial access simple: add your user to `dialout`, install `pyserial`, and run the Python script above to verify data quickly.
- When splitting work, prefer sub-agents for long-running tasks (research, plan, implementation) so the PM can stay focused on coordination.

## License
MIT

# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [4.0.0] - 2026-11-26

### Added
- Structured repository layout (`src/`, `docs/`, `diagrams/`, `assets/`, `examples/`).
- `src/SmartHomeFan.ino` with `constexpr` configuration constants, null-pointer guards for `fan`, and consistent formatting while preserving all original functionality from `01_SimpleLightBulb.ino`.
- `examples/hardware-test/hardware-test.ino` for standalone GPIO 25 PWM and GPIO 32/27 button verification without Wi-Fi or HomeKit.
- Technical documentation in `docs/` covering architecture, hardware setup, software setup, Apple Home pairing, features, pin configuration, and troubleshooting.
- Mermaid diagrams in `diagrams/` for system architecture, hardware connections, and application flow.
- Project visual identity assets (logo and README banner) in `assets/`.
- `LICENSE` (MIT), `CONTRIBUTING.md`, `CODE_OF_CONDUCT.md`, and `.gitignore`.

### Preserved
- Original `01_SimpleLightBulb.ino` prototype sketch (FirmwareRevision `"4.0"`):
  - HomeSpan Bridge (`"HomeSpan Smart Fan Hub"`) exposing `SMART FAN` (`Service::LightBulb`), `BOOST MODE` (`Service::Switch`), and `SLEEP TIMER` (`Service::Switch`).
  - 5-level PWM output on `GPIO 25` (`20%`–`100%` in `20%` steps).
  - Non-blocking 800 ms Boost Mode auto-reset and 5-second demonstration Sleep Timer.
  - Physical `INPUT_PULLUP` push buttons on `GPIO 32` (Power) and `GPIO 27` (Speed) with 300 ms software debounce.

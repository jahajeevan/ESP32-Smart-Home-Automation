# Contributing to ESP32 Smart Home Automation

Thank you for your interest in contributing to this project. Contributions that improve code reliability, hardware documentation, or HomeSpan compatibility are welcome.

## How to Contribute

1. **Fork the repository** and create a feature branch from `main`:
   ```bash
   git checkout -b feature/your-feature-name
   ```
2. **Keep changes focused**:
   - Preserve existing GPIO assignments (`GPIO 25`, `GPIO 32`, `GPIO 27`) unless intentionally refactoring pin configuration.
   - Avoid blocking calls (`delay()`) inside `loop()` or HomeSpan `Service::loop()` methods—use `millis()`-based non-blocking timing.
   - Do not hardcode Wi-Fi SSIDs, passwords, or private HomeKit setup codes.
3. **Test on hardware when possible**:
   - Note in your pull request whether your changes were compiled and tested on physical ESP32 hardware, and specify your **ESP32 Arduino Core** and **HomeSpan** versions.
4. **Update documentation**:
   - If you add features, change pin mappings, or modify HomeKit characteristics, update the relevant files in `docs/` and `README.md`.

## Pull Request Checklist

- [ ] Code compiles cleanly under ESP32 Arduino Core v3.x.
- [ ] No credentials or personal information are included.
- [ ] Documentation and `CHANGELOG.md` are updated where applicable.
- [ ] Commit messages are clear and descriptive.

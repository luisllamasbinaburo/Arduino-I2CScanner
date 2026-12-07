# Changelog

## 1.0.2

- Fix the Execute example's uninitialized const declaration.
- Initialize the device count and update it consistently in Execute operations.
- Safely handle null arrays and reject addresses outside the 7-bit range.
- Preserve the exclusive upper range bound and existing public method signatures.
- Add native regression tests, three-core compilation CI, PlatformIO metadata,
  English documentation, wiring visuals and a selected-address example.
# Changelog

All notable changes to this package will be documented in this file.

The format is based on [Keep a Changelog](http://keepachangelog.com/en/1.0.0/)
and this project adheres to [Semantic Versioning](http://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- Configurable settings for Time module.
- Job module.
- World module.
- World hierarchy module.
- File module.
- Resource module.
- Resource pack module.
- Text resource module.
- World definition resource modules.
- WinAPI input module.
- Text compiler tool.
- Resource packer tool.
- GUI and console modes for Windows application.

### Changed

- IRawInputContext doesn't have functions for registering/unregistering devices and adding input any more. Now IInputProvider gets special interfaces for that in its Begin(), End() and Tick().
- All modules are optional now.
- Application architecture was simplified. Now it doesn't have services but have tickables and interfaces.
- Surface module was renamed as Display module and fully rewritten.
- Render device module was rewritten. Now it has a new interface and is more flexible.

### Removed

- Axis and DeviceType classes removed from raw input module. Now usual string views are used instead.
- Serialization C/++ module from Core module.
- Message pump module.
- Samples were removed from the repository. They were moved to a separate repository.

## [0.1.1] - 2026-04-21

### Fixed

- Incorrect GIT_TAG in samples.

## [0.1.0] - 2026-04-14

### Added

- Core module.
- Application module.
- Log module.
- Log file module.
- Time module.
- Message pump module.
- Surface module.
- Raw input module.
- Raw input keyboard module.
- Raw input mouse module.
- Raw input XInput module.
- Shader module.
- Render device module.
- Direct3D12 backend module.
- Windows platform support.
- MSVC compiler support.
- DXC compiler support.

[unreleased]: https://github.com/ZorPastaman/PonyEngine/compare/v0.1.1...HEAD
[0.1.1]: https://github.com/ZorPastaman/PonyEngine/releases/tag/v0.1.1
[0.1.0]: https://github.com/ZorPastaman/PonyEngine/releases/tag/v0.1.0

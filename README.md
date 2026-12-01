# AnalogVUMeterQt

Cross-platform desktop app replicating classic analog stereo VU meter (needle) via Qt 6 custom painting + native audio APIs.

## Features

- Stereo (L/R) analog VU meters, retro hardware aesthetic
- RMS level measurement
- Classic VU ballistics: vintage hi-fi attack/decay, slight transient overshoot, subtle needle jitter
- ~60 Hz refresh
- Audio capture off GUI thread
- System output monitoring (captures what you hear)
- Microphone input support
- Import custom meter skins at runtime
- Linux (PulseAudio/PipeWire) + macOS (CoreAudio)

## Dependencies

### Common

- C++20 compiler (GCC 11+, Clang 14+, Apple Clang)
- CMake 3.20+
- Qt 6 (Widgets)
- libzip

### Linux

- PulseAudio (libpulse)
- libzip

### macOS

- CoreAudio framework (ships with macOS)
- AudioToolbox framework (ships with macOS)
- libzip

## Installation

### macOS

```bash
# Install Xcode Command Line Tools (if not already installed)
xcode-select --install

# Install dependencies via Homebrew
brew install cmake qt@6 libzip

# You may need to add Qt to your PATH or set CMAKE_PREFIX_PATH
export CMAKE_PREFIX_PATH="$(brew --prefix qt@6)"
```

### Linux (Debian/Ubuntu)

```bash
sudo apt-get install -y build-essential cmake pkg-config qt6-base-dev libpulse-dev libzip-dev
```

### Linux (Fedora)

```bash
sudo dnf install -y @development-tools cmake pkgconf-pkg-config qt6-qtbase-devel pulseaudio-libs-devel libzip-devel
```

### Linux (Arch Linux)

```bash
sudo pacman -S base-devel cmake pkgconf qt6-base pulseaudio libzip
```

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

## Run

### Linux

```bash
./build/analog_vu_meter
```

### macOS

```bash
# Run the app bundle
open ./build/analog_vu_meter.app

# Or run directly
./build/analog_vu_meter.app/Contents/MacOS/analog_vu_meter
```

### Audio Source Options

**Microphone Input (Default on macOS)**:
```bash
./build/analog_vu_meter --device-type 1
```

**System Output (Linux)**:
```bash
./build/analog_vu_meter --device-type 0
```

**System Output (macOS)** - Requires a loopback driver like BlackHole:
```bash
# First install BlackHole: https://github.com/ExistentialAudio/BlackHole
# Then configure it as a multi-output device in Audio MIDI Setup
./build/analog_vu_meter --device-name "BlackHoleUID"
```

**Specific Device**:
```bash
# Linux (PulseAudio device name)
./build/analog_vu_meter --device-name "alsa_output.pci-0000_00_1b.0.analog-stereo.monitor"

# macOS (CoreAudio device UID)
./build/analog_vu_meter --device-name "BuiltInMicrophoneDevice"
```

**List available devices**:
```bash
./build/analog_vu_meter --list-devices
```

## macOS System Audio Capture

macOS lacks built-in system audio loopback. To capture system audio:

1. **Install BlackHole** (free, open-source):
   - Download: https://github.com/ExistentialAudio/BlackHole
   - Install 2ch or 16ch version

2. **Create Multi-Output Device**:
   - Open **Audio MIDI Setup** (/Applications/Utilities/)
   - Click **+**, select "Create Multi-Output Device"
   - Check speakers/headphones AND BlackHole
   - Set as system output in System Settings > Sound

3. **Run VU meter with BlackHole**:
   ```bash
   ./build/analog_vu_meter --list-devices  # Find the BlackHole UID
   ./build/analog_vu_meter --device-name "BlackHole2ch_UID"
   ```

## Calibration / assumptions

- Meter scale clamped to `[-22, +3]` VU for display
- Default reference mode-dependent:
  - system output (sink monitor): `-14 dBFS` for `0 VU`
  - microphone input: `0 dBFS` for `0 VU`
- Scale spacing manually shaped to resemble real analog meter face

Change reference:

```bash
./build/analog_vu_meter --ref-dbfs -18
```

## Command Line Options

- `--list-devices` - Show available audio devices + usage
- `--device-type <0|1>` - 0=system output, 1=microphone
- `--device-name <name>` - Specific device (PulseAudio name on Linux, CoreAudio UID on macOS)
- `--ref-dbfs <db>` - Override reference dBFS for 0 VU

## Platform Notes

### macOS
- CoreAudio AudioQueue API for capture
- Requires microphone permission (prompted on first run)
- System audio capture needs third-party loopback driver (BlackHole)
- Creates proper .app bundle

### Linux
- PulseAudio capture
- Full PipeWire compatibility
- System output monitoring works out of the box via sink monitors
- Remembers last skin + window size via QSettings

#### Tiling compositors (Hyprland, etc.)

Tiling managers override client window size. For remembered size to apply, float window:

```ini
# ~/.config/hypr/hyprland.conf
windowrule {
    name = "analog-vu-meter-float"
    match:title = "Analog VU Meter"
    float = on
}
```

If title match fails, find class via `hyprctl clients | grep -i vu`, use `match:class`. While tiled, compositor layout always wins over saved size.

## Contributions

Improvements (bug fixes, calibration tweaks, ideas) welcome via pull request. Small cleanups too.

## License

MIT. See `LICENSE`.

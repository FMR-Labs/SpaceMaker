# Space Maker

**From Small Rooms to Infinite Spaces.**

Every sound deserves its own space. Space Maker brings together eight algorithmic reverb designs inspired by the pioneering work of legendary audio engineers and designers, spanning decades of innovation from the 1960s to the 2010s.

From tight, controlled studio reflections to vast, immersive soundscapes, each algorithm offers a different way to shape the space around your sound.

An integrated, switchable Gate gives you additional control, cutting off the reverb tail when you stop playing for a tighter, more defined response.The wet signal can also be shaped with a simple one-knob compressor, adding density and control to your reverberation.

Eight spaces. Countless atmospheres. Your sound, your universe.

**Explore. Craft. Find. Enjoy your own sound!**

This plugin models a real digital pedal that we developed.

Distributed as a free **Windows VST3** plugin by [FMR Labs](https://github.com/FMR-Labs). Built with **iPlug2**.

<p align="center">
  <img alt="Space Maker" title="Space Maker" src="docs/SpaceMaker.png">
</p>

> **Note:** FMR Labs is an independent personal project and is not affiliated with FMR Audio.

---

## Features

* Reverb controls: **Size**, **Filter**, **Mix**, **Type**, **Foot switch**
* Gate controls: **Thresh**, **Speed**, **Clear**
* Compressor controls: **Comp**
* Mono or stereo (`1-1`, `2-2`), independent processing per channel
* Star-shaped activation LED
* Runs at any host sample rate: the engine works at 48 kHz, with automatic resampling when the host runs at another rate. The resampler latency is reported to the host.
* Lightweight: small algorithmic tasks, no allocation or lock on the audio thread

## How it works

Activated with the **footswitch**.

| Control | Function |
|---|---|
| Size | Adjust the size of the reverb. |
| Filter | Filtering of the signal sent into the reverb. |
| Mix | Adjust the amount of reverb mixed with the input signal. |
| Type | Select type reverb. |
| Thresh | Sets the gate threshold. Triggered by the dry input signal, it cuts the reverb tail without affecting the dry signal.|
| Speed | 3 selectable speeds for the gate. |
| Clear | When gate is totaly off, clear the tank. |
| Comp | One-knob compressor, apply only on wet-signal. |

## Signal chain

```
Host (any fs, 1-2 ch)
 → [fs ≠ 48 kHz] resampling → 48 kHz
 → Reverb
 → [fs ≠ 48 kHz] resampling → host fs
```

---

## Installation (Windows)

> Binaries will be published on the **[Releases](../../releases)** page. Until then, there is nothing to download.

1. Download the latest `.zip` from the **[Releases](../../releases)** page. It contains the plugin, a `README_FMR_SpaceMaker.txt` (installation, license, third-party notices) and the font license file.
2. Extract the `.vst3` file.
3. Copy it into your VST3 folder (usually `C:\Program Files\Common Files\VST3`).
4. Rescan plugins in your DAW.

---

## About this repository (source code notice)

This repository contains the **iPlug2 wrapper and UI** of Neural Preamp: plugin class, parameters, UI layout, resources and CMake project.

* **The DSP engine is closed source and not included.** `CMakeLists.txt`, `SpaceMaker.cpp`, `SpaceMakerDSP.cpp` and `SpaceMakerGUI.cpp` reference it through `../FMR_Library/` (neural network inference, weights, EQ, resampler, pot curves, filters, and a custom UI control). **The project cannot be compiled from this repository alone.**
* **Images are not included** (the knob and background bitmaps). See [THIRD_PARTY.md](THIRD_PARTY.md) for their origin and licenses.
* It is published to share iPlug2 UI and parameter patterns, track issues and host documentation. Pre-compiled binaries will be distributed through GitHub Releases.

### Layout

| File | Role |
|---|---|
| `SpaceMaker.h / .cpp` | Plugin class, parameters |
| `SpaceMakerDSP.h / .cpp` | Plugin audio callback |
| `SpaceMakerGUI.h / .cpp` | Plugin UI |
| `config.h` | iPlug2 plugin configuration (IDs, channels, UI size, resources) |
| `CMakeLists.txt` | iPlug2 CMake project (VST3 target) |
| `resources/` | Windows resources (`main.rc`, `resource.h`); images are not included |

### Building the wrapper structure (reference only)

Requires [iPlug2](https://github.com/iPlug2/iPlug2), CMake ≥ 3.14, a C++20 compiler, and the engine sources placed in `../FMR_Library/`:

```
cmake -B build -DIPLUG2_DIR=<path to iPlug2>
cmake --build build --config Release
```

---

## License

* **Source code in this repository** (iPlug2 UI and wrapper): [MIT License](LICENSE). The MIT license covers the code only. Fonts and images are not part of this repository and keep their own terms, see [THIRD_PARTY.md](THIRD_PARTY.md).
* **Compiled binaries (`.vst3`)**: **Freeware**. Free to use in both personal and commercial music productions. You may redistribute the original, unmodified archive, free of charge. Reverse engineering, decompiling, reselling, or redistributing modified binaries is prohibited.

*VST is a trademark of Steinberg Media Technologies GmbH.*

# GTA_WideRender

A mod that makes WORLD rendering behave like the PC version without WidescreenFix. It does not affect the UI.

## Android build targets

The native build produces both supported ARM ABIs:

- `armeabi-v7a` — 32-bit ARM.
- `arm64-v8a` — 64-bit ARM.

GitHub Actions publishes the libraries as the `widerender-android-libs` artifact. The files are placed under `libs/<abi>/libWideRender.so`. Install the library that matches the ABI of the running GTA: San Andreas process. The build output is a native AML mod, not an APK.

## Runtime requirements

- AndroidModLoader (AML).
- SAUtils **v1.4.0 or newer**, installed for the same ABI as GTA: San Andreas.

WideRender declares SAUtils as a dependency so the `SAUtils` interface is registered before WideRender registers its settings. The 64-bit SAUtils build uses the same `SAUtils` interface name as the 32-bit build.

## Runtime compatibility

Adding the ARM64 target makes the source buildable for 64-bit Android; it does not by itself prove compatibility with every GTA: San Andreas game build. The mod resolves the `CameraSize` symbol from `libGTASA.so`. Runtime support must be confirmed against the exact 64-bit game and matching 64-bit AML/SAUtils installation.

WideRender logs an explicit error when `libGTASA.so` or the SAUtils interface is unavailable, and reports whether its settings were registered successfully.

# GTA_WideRender

A mod that makes WORLD rendering behave like the PC version without WidescreenFix. It does not affect the UI.

## Android build targets

The native build produces both supported ARM ABIs:

- `armeabi-v7a` — 32-bit ARM.
- `arm64-v8a` — 64-bit ARM.

GitHub Actions publishes the libraries as the `widerender-android-libs` artifact. The files are placed under `libs/<abi>/libWideRender.so`. Install the library that matches the ABI of the running GTA: San Andreas process. The build output is a native AML mod, not an APK.

## Runtime compatibility

Adding the ARM64 target makes the source buildable for 64-bit Android; it does not by itself prove compatibility with every GTA: San Andreas game build. The mod resolves the `CameraSize` symbol from `libGTASA.so` and requires AML plus SAUtils. Runtime support must be confirmed against the exact 64-bit game and matching 64-bit AML/SAUtils installation.

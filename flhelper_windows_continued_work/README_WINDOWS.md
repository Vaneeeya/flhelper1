# flhelper V1 — Windows build

VST3 foundation: Input Gain, Output Gain, Bypass, mono/stereo layouts, host automation, and state save/restore.

## Local Windows 11 build
Requirements: Visual Studio 2022 (Desktop development with C++), CMake 3.22+, and JUCE 8.

```powershell
Set-ExecutionPolicy -Scope Process Bypass
.\build_windows.ps1 -JucePath "C:\JUCE"
```

`JucePath` can be a JUCE source checkout (contains `CMakeLists.txt`) or an installed package folder containing `JUCEConfig.cmake`.

To copy the plugin into the system VST3 folder after a successful build (may require elevated PowerShell):

```powershell
.\build_windows.ps1 -JucePath "C:\JUCE" -Install
```

## Windows cloud build through GitHub Actions
1. Upload the contents of this project to a GitHub repository.
2. Open **Actions** and run **Build flhelper VST3 (Windows)**.
3. Download artifact `flhelper-windows-x64-vst3` from the completed run.

The workflow builds on a Windows Server 2022 runner using JUCE 8.0.10.

## Compatibility
A VST3 binary works only in FL Studio versions that support VST3. Older versions limited to VST2 need a separate VST2 target and appropriate SDK/licensing setup. One binary cannot promise compatibility with every FL Studio release.

## Build status
This ChatGPT environment is Linux and does not have the Windows SDK or JUCE installed. This package prepares a repeatable Windows build, but does not contain a compiled or DAW-tested `.vst3`.

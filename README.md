# Autumn Leaves

## Description

Autumn Leaves is a harmless terminal prank inspired by Cascade, the classic DOS virus known for making on-screen characters fall and accumulate at the bottom of the screen.

Written in C++, Autumn Leaves recreates this visual effect without the malicious behavior of the original virus. It is intended as a small tribute to early computer culture and the history of computing, revisiting what once posed a genuine threat as a source of entertainment and nostalgia.

The project's name is derived from *Herbstlaub* (German for "autumn leaves"), a name by which the Cascade virus was known in German-speaking regions.

## Official Repository

The official repository of Autumn Leaves is:

https://github.com/KCyrusNF/Autumn-Leaves

Users are advised to obtain the source code and official releases directly from this repository.

Forks, derivative works, and independently distributed executables should not be assumed to represent the official project. Third-party distributions may contain modifications that have not been reviewed or endorsed by the official project maintainers, including potentially harmful functionality.

Reports of suspected malicious or impersonating distributions should be handled in accordance with the [Security Policy](SECURITY.md).

## General Information

- **Project:** Autumn Leaves
- **Development Status:** Under active development
- **Language:** C++17
- **Build System:** CMake
- **Build Backend:** Ninja
- **Supported Platforms:** Windows
- **Character Support:** Printable ASCII characters
- **Application Type:** Console application
- **Purpose:** Recreation of the falling-character effect of the Cascade DOS virus without its malicious behavior
- **Intended Use:** Entertainment, education, and preservation of computer culture
- **Technical Implementation:** Direct manipulation of the Windows console screen buffer
- **Historical Inspiration:** Cascade DOS virus (1987)
- **License:** GNU GPL v3.0 (`GPL-3.0-only`)

## Requirements

### Execution

- Microsoft Windows (64-bit for the current executable build).
- An interactive Windows console supporting the required Windows Console APIs, such as a classic Command Prompt or PowerShell console.
- The following runtime DLLs for the MinGW-w64 build, either available on the system or located beside the executable:
  - `libgcc_s_seh-1.dll`
  - `libstdc++-6.dll`
  - `libwinpthread-1.dll`

The program requires direct access to the console screen buffer. Compatibility with modern terminal emulators and IDE-integrated terminals may vary.

### Building from Source

- Microsoft Windows.
- A C++17-compatible compiler (MinGW-w64 with GCC is the current development toolchain).
- CMake 4.3 or later.
- Ninja or another compatible CMake build backend.
- Windows API headers and libraries provided by the compiler toolchain.

When building with MinGW-w64, CMake automatically copies the required runtime DLLs to the executable's output directory.

### Platform Support

The current implementation is Windows-specific due to its direct use of the Windows Console APIs. Linux and macOS are not currently supported.

## Build and Execution

### Building

Ensure that the MinGW-w64 compiler, CMake, and Ninja are available in your system's PATH.

From the root directory of the repository, configure and build the project using CMake:

```shell
cmake -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=g++ -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

The resulting executable and required MinGW runtime DLLs will be located in the `build` directory when using this configuration.

Alternatively, the project can be opened and built using a compatible IDE such as CLion.

### Execution

Open Command Prompt or PowerShell and navigate to the directory containing `Autumn_Leaves.exe`.

Make sure the console already contains some text, as the program animates the characters currently visible on the screen.

The current animation supports printable ASCII characters, excluding spaces. Non-ASCII characters may be temporarily overwritten during the animation.

Run the executable using:

**Command Prompt:**

```cmd
Autumn_Leaves.exe
```

**PowerShell:**

```powershell
.\Autumn_Leaves.exe
```

For the best experience, run the program from an existing console rather than launching it by double-clicking the executable. Leaving some empty space below the displayed text makes the falling-character effect more noticeable. Avoid resizing the console window while the animation is running.

Press `Esc`, `Ctrl+C`, or `Ctrl+Break` to interrupt the animation. The original screen contents and cursor settings are restored upon completion or graceful interruption. Restoration is not guaranteed if the process is forcibly terminated.

## Contributing

Contributions to Autumn Leaves are welcome, including improvements to the existing implementation, support for additional operating systems and programming languages, and improvements to documentation and testing.

See [CONTRIBUTING.md](CONTRIBUTING.md) for contribution guidelines.

## Security

Report suspected security vulnerabilities privately in accordance with the project's [Security Policy](SECURITY.md). General bug reports and feature requests may be submitted through GitHub Issues.

## Disclaimer

Autumn Leaves is intended for entertainment, education, and the preservation of computer culture. It is designed to be harmless and does not damage computer systems, modify user files, or replicate itself.

Third-party modifications and derivative works are the responsibility of their respective developers. The original author does not endorse or encourage malicious or unauthorized uses of this software.

## Contributors

- **Koorosh Nobakhtfar** — Creator & Lead Maintainer [[GitHub](https://github.com/KCyrusNF) | [LinkedIn](https://www.linkedin.com/in/kcyrusnf/)]

## Attribution

Copyright © 2026 Koorosh Nobakhtfar.

Acknowledgment of the original author and a link to the original repository are appreciated when referencing or building upon this project.

Redistributions must comply with the applicable copyright and license notice requirements of the GNU General Public License v3.0.

## License

Autumn Leaves is licensed under the **GNU General Public License v3.0** (`GPL-3.0-only`).

See [LICENSE](LICENSE) for the complete license terms.

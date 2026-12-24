
# Latte

![C++20](https://img.shields.io/badge/language-C%2B%2B20-00599C?logo=cplusplus&logoColor=white) ![Linux](https://img.shields.io/badge/platform-Linux-FCC624?logo=linux&logoColor=black) ![CMake](https://img.shields.io/badge/build-CMake-064F8C?logo=cmake&logoColor=white) ![License](https://img.shields.io/github/license/Kosmozir/Latte?color=green)

Latte is a lightweight, terminal-based note management application written in modern C++20 for Linux.

## Features

- Create, edit, and delete notes.
- Interactive terminal interface powered by FTXUI.
- Command-line argument support through CLI11.
- External text editor integration with Nano.
- Persistent binary storage.
- Automatic note creation timestamps.
- Randomized temporary file creation
- Owner-only permissions for the notes data file


## Demo

Insert gif or link to demo


## Build and Installation
Dependencies:
- Linux
- C++20-compatible compiler with the required standard library support
- CMake 4.0+
- Git
- Nano

```bash
git clone https://github.com/Kosmozir/Latte.git
cd Latte

cmake -S . -B build
cmake --build build
```


## Usage

Latte provides two ways to manage notes: an interactive terminal user interface and a command-line interface.

### Interactive Mode

Launch Latte without any arguments to enter the interactive interface.

```bash
latte
```
or
```bash
./build/latte
```

The interactive interface allows users to browse, preview, create, and edit notes directly from the terminal.

### Command-line Mode

Latte also supports command-line arguments for managing notes without launching the interactive interface.

| Option | Description |
| --- | --- |
| `-n, --new [title]` | Create a new note |
| `-e, --edit <id>` | Edit an existing note |
| `-d, --delete <id>` | Delete an existing note |
| `-v, --view <id>` | Display the content of the notes |
| `-s, --simple` | List all saved notes |
| `-h, --help` | Display available commands |

### Examples
**Create a new note:**
```bash
latte --new "Grocery List"
```

**List all saved notes:**
```bash
latte --simple
```

**View a note by its ID:**
```bash
latte --view 0
```

**Delete an existing note by its ID:**
```bash
latte --delete 0
```

**Edit an existing note by its ID:**
```bash
latte --edit 0
```

Nano is used as the external text editor when creating or editing notes.

## Data Storage

Latte uses a custom binary serialization format to persist notes between application sessions. Each note is stored as a fixed-sized 4,096-byte record.
| Field | Size |
| --- | --- |
| Title | 256 bytes |
| Body | 3,584 bytes |
| Creation timestamp | 256 bytes |
| Total | 4,096 bytes |

Notes are stored locally at:
```text
~/.config/latte/notes.dat
```
## License


Latte is licensed under the GNU General Public License v3.0.

See the [LICENSE](https://github.com/Kosmozir/Latte?tab=GPL-3.0-1-ov-file) file for details.
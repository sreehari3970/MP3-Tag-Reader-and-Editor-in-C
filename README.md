# MP3-Tag-Reader-and-Editor-in-C
Command-line MP3 tag reader and editor in C to view and modify ID3v2 metadata (title, artist, album, year, genre, comment) using binary file handling.
# 🎵 MP3 Tag Reader and Editor in C

![Language](https://img.shields.io/badge/language-C-blue) ![Platform](https://img.shields.io/badge/platform-Linux-lightgrey)

A command-line tool that views and edits the ID3v2 tags of an `.mp3` file. It reads and rewrites the raw bytes directly, using only the standard C library.

## ✨ Features

- View the Title, Artist, Album, Year, Genre and Comment tags
- Edit any one of these tags
- ID3 signature check to detect whether a file has an ID3v2 tag
- Edits are written through a temporary file (`temp.mp3`)
- Modular code with separate viewing, editing and conversion logic

## 📁 Project Structure

| File | Description |
|---|---|
| `main.c` | Entry point; selects help, view or edit mode |
| `mp3tagreader.h` | Library includes and function prototypes |
| `print_help.c` | Help menu |
| `view_details.c` | Tag parsing and display; frame lookup tables |
| `edit_tag.c` | Tag editing logic |
| `conversions.c` | Endianness, synchsafe and integer conversions |

## 🛠️ Build

```bash
gcc main.c view_details.c edit_tag.c conversions.c print_help.c -o mp3tag
```

## 🚀 Usage

Supply your own `.mp3` file with an ID3v2 tag.

### Help

```bash
./mp3tag -h
```

### View

```bash
./mp3tag -v <file.mp3>
```

### Edit

```bash
./mp3tag <option> <file.mp3>
```

The program then asks for the new value.

| Option | Frame ID | Tag |
|---|---|---|
| `-t` | `TIT2` | Title |
| `-a` | `TPE1` | Artist |
| `-A` | `TALB` | Album |
| `-y` | `TYER` | Year |
| `-g` | `TCON` | Genre |
| `-c` | `COMM` | Comment |

### Example

```bash
./mp3tag -v sample.mp3
./mp3tag -t sample.mp3
./mp3tag -v sample.mp3
```

## ⚙️ How It Works

An ID3v2 tag sits at the start of the file: a 10-byte header followed by frames. Sizes are stored in big-endian order, and the total tag size is a synchsafe integer (7 usable bits per byte).

| Part | Size in bytes | Content |
|---|---|---|
| Tag header | 3 | `ID3` identifier |
| | 2 | Version |
| | 1 | Flags |
| | 4 | Tag size (synchsafe) |
| Each frame | 4 | Frame ID |
| | 4 | Frame size |
| | 2 | Frame flags |
| | 1 | Text encoding |
| | size - 1 | Text |

When a tag is edited, the frame size and tag size are recalculated, the file is rebuilt in `temp.mp3`, and the result is copied back to the original.

## 🔭 Scope and Future Work

- Developed for Linux; binary file modes are needed for Windows support

# VobSub2SRT

VobSub2SRT converts VobSub subtitles (`.idx` / `.sub`) into `.srt` text subtitles
using Tesseract OCR. This project is a fork of the
[original VobSub2SRT](https://github.com/ruediger/VobSub2SRT).

It includes code from MPlayer and FFmpeg.

## Building and installing

The build requires a C and C++17 toolchain, CMake 3.10 or newer, Tesseract 5
development files, and libtiff. On Ubuntu 24.04 or newer, install the
dependencies with:

```sh
sudo apt-get install build-essential cmake pkg-config libtiff-dev libtesseract-dev tesseract-ocr-eng
```

Install the Tesseract language data for the subtitles you want to convert.
For example, on Ubuntu, `tesseract-ocr-por` provides Portuguese data.
Use a patched Tesseract release when available; version 5.5.6 or newer is
recommended: [Tesseract releases](https://github.com/tesseract-ocr/tesseract/releases).

From the project directory, build and optionally install the program:

```sh
./configure
make
sudo make install
```

The default installation location is `/usr/local/bin/vobsub2srt`. Without
installing, run the compiled program as `./build/bin/vobsub2srt`.

To run the tests after building:

```sh
cd build && ctest --output-on-failure
```

## Usage

Given `filename.idx` and `filename.sub`, run:

```sh
vobsub2srt filename
```

Pass the shared filename without an extension. An optional `filename.ifo` is
used if present. The output is `filename.srt`. VobSub subtitles embedded in a
container such as MKV must first be extracted into `.idx` and `.sub` files.

For files containing multiple languages, use `--langlist` to list them and
`--lang` to select one. The OCR language is normally detected automatically;
use `--tesseract-lang` to set it explicitly, for example:

```sh
vobsub2srt --tesseract-lang por filename
```

OCR can make mistakes, so review the resulting subtitles. Run
`vobsub2srt --help` or `man vobsub2srt` for all available options.

## License

VobSub2SRT is distributed under GPL-3.0-or-later. The included MPlayer code is
GPL-2.0-or-later. See [COPYING](COPYING) and [debian/copyright](debian/copyright)
for details.

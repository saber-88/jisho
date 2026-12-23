
# jisho

Minimal C++23 CLI tool for Linux that reads a PNG image from `stdin`, preprocesses it with Leptonica, runs single-word OCR with Tesseract, looks up definitions via the `wn` CLI, and displays the result in a Rofi popup.

## Pipeline

`stdin (PNG)` → **Leptonica** (grayscale, 2× scale, dark-mode invert, Otsu binarization) → **Tesseract** (LSTM single-word OCR) → **WordNet (`wn`)** → **Rofi**

## Dependencies

- CMake (3.16+) and a C++23 compiler (`g++` or `clang++`)
- `leptonica`
- `tesseract` (with English traineddata)
- `wn` (WordNet CLI; database installed separately via your distro or Princeton WordNet)
- `rofi`

## Build & Usage

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

Pipe a cropped word PNG into `jisho` (Wayland example with `grim` + `slurp`):

```bash
grim -g "\$(slurp)" - | ./build/jisho
```

## License & Attribution

- **Source code:** MIT License (see `LICENSE`).
- **Dictionary / `wn`:** Uses [Princeton WordNet](https://wordnet.princeton.edu/) (WordNet® is a registered tradename of Princeton University). See `LICENSE` for the full WordNet 3.0 copyright notice, warranty disclaimer, and no-endorsement terms.
- **Citation:**
  - Miller, George A. (1995). WordNet: A Lexical Database for English. *Communications of the ACM* Vol. 38, No. 11: 39–41.
  - Fellbaum, Christiane, ed. (1998). *WordNet: An Electronic Lexical Database*. Cambridge, MA: MIT Press.

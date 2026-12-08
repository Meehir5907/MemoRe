# MemoRe

A fast, distraction-free Dual N-Back trainer built to sharpen working memory and sustained focus.

MemoRe runs natively and completely offline with a minimal dark interface, crisp spoken audio cues, and zero clutter.

## How Dual N-Back Works

During each round, two streams play simultaneously on every beat:

1. **Visual:** A tile lights up on the 3×3 grid.
2. **Audio:** A consonant is spoken aloud (`C`, `H`, `K`, `L`, `Q`, `R`, `S`, `T`).

Your goal is to signal whenever the current **position**, **letter**, or **both** match what appeared **N turns earlier**. Start at 2-Back and work your way up as your accuracy improves.

## Highlights

- **Distraction-Free Board:** Clean 3×3 grid with a central fixation cross to keep your eyes anchored.
- **Instant Spoken Audio:** Crisp, zero-lag consonant cues synchronized directly with each visual flash.
- **Adaptive Progression:** Train anywhere from **1-Back to 12-Back**. After every session, MemoRe grades your accuracy, points, and max streak with a clear **Level Up**, **Hold**, or **Step Down** verdict and lets you jump straight into the next round.
- **Silent & Accessible Mode:** Mute audio on the fly or toggle **Show Letter** to display the audio cue in the center of the board when practicing in quiet spaces.
- **Lightweight & Offline:** Native desktop performance with no accounts, no telemetry, and no internet connection required.

## Controls

You can play entirely with the keyboard or use the on-screen controls:

| Key | Action |
| :--- | :--- |
| `A` | Position match |
| `L` | Audio match |
| `Space` | Start, pause, resume, or advance to the next session |
| `M` | Mute or unmute spoken audio |

Use the **`-`** and **`+`** buttons at the top left between sessions to pick your starting N-level.

## Installation (Build from Source)

Prebuilt binaries are not published yet. To build and run MemoRe on desktop, you need **CMake 3.30+**, a **C++26 compiler**, and **Qt 6** (`Quick`, `QuickControls2`, and `Multimedia`).

```bash
git clone [https://github.com/Meehir5907/MemoRe.git](https://github.com/Meehir5907/MemoRe.git)
cd MemoRe
cmake -B build -DCMAKE_BUILD_TYPE=Release -DMEMORE_BUILD_TESTS=OFF
cmake --build build
./build/src/app/memore
```

## Coming Soon

- **Progress & History:** Local session history to track your N-level, accuracy trends, and streaks over time.
- **Custom Sessions:** Adjustable trial counts, pacing intervals, and voice options.
- **Android App:** Native mobile release with a touch-first layout.

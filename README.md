# TAI XIU GAME

A console-based **Tài Xỉu (Sicbo)** dice game written in C — a practice project exploring game loops, RNG, and modular function design. The player deposits money, bets on **TÀI (Over, 11–17)** or **XỈU (Under, 4–10)**, and the game rolls three dice to settle each round until the player goes broke.

## Game Rules

- Deposit an amount of money to start (must be positive)
- Each round: choose a side — `TAI` (Over) or `XIU` (Under) — and a bet amount
- The bet may be any amount up to the full balance (going all-in is allowed)
- Three dice are rolled (each 1–6), with a short suspense delay between them
- Outcome:
  - **All three dice equal** → house wins (player loses the bet)
  - **Sum 4–10** → XỈU wins
  - **Sum 11–17** → TÀI wins
- Winning pays 1:1; the game ends with `CHÁY TÚI !!!` ("broke!") when the balance hits 0

## Program Design

```
main
 ├── NẠP_TIỀN      — deposit loop (validates positive input)
 ├── ĐẶT_CƯỢC      — betting loop (validates side + amount vs balance)
 ├── RAN_DICE ×3   — seeded RNG (srand(time(NULL))), 1–6 per die
 ├── SUM           — total of the three dice
 ├── ĐIỀU_KIỆN     — decides the winning side (triple / XỈU / TÀI)
 ├── KẾT_LUẬN      — settles the bet: payout or loss
 └── PRINT_DICE    — staged dice reveal with sleep() suspense
```

| Function | Responsibility |
|---|---|
| `NẠP_TIỀN` | Deposit loop; rejects non-positive amounts |
| `ĐẶT_CƯỢC` | Bet loop; validates side (`TAI`/`XIU`) and amount ≤ balance |
| `RAN_DICE` | Random die face 1–6, seeded once from the system clock |
| `ĐIỀU_KIỆN` | Rule engine: triple beats everything, else sum decides TÀI/XỈU |
| `KẾT_LUẬN` | Compares bet vs outcome, updates the balance |
| `PRINT_DICE` | Reveals dice one by one with `sleep()` for tension |

The game loop runs while `CASH > 0` — one iteration per round, each stage handled by a single-purpose function.

## Architecture

Flow of one round — from deposit through betting, the dice roll, rule evaluation, and settlement:

![Game round flow diagram](docs/game-flow.svg)

## Getting Started

### Prerequisites
- A C compiler (gcc, clang, or MSVC)
- A terminal with UTF-8 support (the source uses Vietnamese identifiers)

### Compile and run

```bash
gcc "TÀI-XỈU.c" -o tai_xiu
./tai_xiu
```

On Windows with MinGW:

```powershell
gcc "TÀI-XỈU.c" -o tai_xiu.exe
.\tai_xiu.exe
```

> `sleep()` requires a POSIX environment (Linux, macOS, WSL, MSYS2/MinGW). On raw Windows, replace with `Sleep(ms)` from `<windows.h>` if needed.

## Project Structure

```
TAI_XIU-GAME/
└── TÀI-XỈU.c   # full source (single file)
```

## License

This project is licensed under the [MIT License](LICENSE).

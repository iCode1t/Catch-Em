# Catch-Em

Catch-Em is a lightweight, interactive process monitor and management tool for Linux, written in C using ncurses.

It is designed to go beyond passive monitoring by allowing users to actively manage and inspect processes in real time.

---

##  Features

- Real-time process listing (PID, Name, State, VSZ, RSS)
- Interactive TUI using ncurses
- Keyboard navigation (↑ ↓)
- Process control:
  - `k` → Kill (SIGTERM)
  - `s` → Stop (SIGSTOP)
  - `c` → Continue (SIGCONT)
- Sorting:
  - `m` → Sort by memory (RSS)
  - `p` → Sort by PID
- Inspect mode (`e`):
  - View process details
  - Open file descriptor count
- Status bar with real-time feedback
- Color-coded process states

---

## Demo and Screenshots

***Working on em***

---

##  Build Instructions

```bash
git clone https://github.com/iCode1t/Catch-Em.git
cd Catch-Em

mkdir build
cd build

cmake ..
make
./catch-em
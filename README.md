# Catch-Em

Catch-Em is a lightweight, interactive process monitor and management tool for Linux, written in C using ncurses.

My goal is to design a tool that can go beyond passive monitoring. Unlike some traditional tool that does just that, Catch-em is plan and being design for active process management and inspection.

---

## Some Key Features

- Real-time process listing (PID, Name, State, VSZ, RSS)
- Interactive TUI using ncurses
- Auto refresh every second
- Keyboard navigation (↑ ↓)


  ***The controls:***
  - `k` → Kill (used SIGTERM)
  - `s` → Stop (SIGSTOP)
  - `c` → Continue (SIGCONT)

 ***Sorting:***
  - `m` → Sort by memory (RSS)
  - `p` → Sort by PID

 ***Inspect mode (`e`):***

   *process details*

  *Open file descriptor count*

  *Status bar with real-time feedback*

  *Color-coded process states*

---

## Screenshots
![Screenshot of Catch em](./assets/Screenshot%202026-04-21%20151719.png)


NOTE: testings and building done on wsl (Ubuntu). Adjust your installations accordingly.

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
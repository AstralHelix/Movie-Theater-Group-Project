# Movie Theater Ordering System

CIS164 group project by **Go Team Go**. It's a C++ ordering system for a movie theater concession stand: tickets, food, drinks, candy, combo deals, inventory, payments and receipts.

## Sections and owners

| # | Section | Owner | Files |
|---|---------|-------|-------|
| 1 | Menu and Product Management | Austin | `Product.h/.cpp`, `Menu.h/.cpp` |
| 2 | Ordering and Combo Meal Deals | Sabrina | `Order.h/.cpp` |
| 3 | Inventory and Data Management | Leo | `Inventory.h/.cpp` |
| 4 | Payments and Receipts | Zach | `Payment.h/.cpp` |

`main.cpp` is shared. Coordinate before changing it.

## Layout

```
theater/
├── CMakeLists.txt
├── include/   headers (.h)
└── src/       source (.cpp) + main.cpp
```

## Building

**Visual Studio:** File → Open → Folder, pick this folder. VS reads `CMakeLists.txt` automatically. Choose `theater.exe` as the startup item.

**g++:**
```
g++ -std=c++17 -Wall -Iinclude src/*.cpp -o theater
```

## Qt GUI (`theater_gui`)

`gui/` has a Qt Widgets version of the app. It uses the same Menu, Order, Inventory and Payment classes as the console app, so both follow the same rules. Tabs:

- **Register:** pick items from the menu, see the cart with combos applied automatically, pay by cash or card, and see the receipt.
- **Inventory:** stock counts and restocking.
- **Receipts:** every saved receipt, including ones from earlier sessions.
- **Sales Report:** the end-of-session report, updated after every sale.

The GUI only builds when Qt is installed. Without Qt, CMake builds the console app only.

**Setup (Windows, once):**
1. Install Qt 6 with the Qt Online Installer (qt.io/download-qt-installer). Under your Qt version, tick **MSVC 2022 64-bit**.
2. In Visual Studio, open this folder, then **Project → CMake Settings**. Under **CMake variables and cache**, set `CMAKE_PREFIX_PATH` to your Qt kit, e.g. `C:/Qt/6.8.0/msvc2022_64`. Save.
3. Choose `theater_gui.exe` as the startup item and run. The build copies the Qt DLLs next to the .exe.

**Command line:**
```
cmake -S . -B build -DCMAKE_PREFIX_PATH=C:/Qt/6.8.0/msvc2022_64
cmake --build build
```

## Saved receipts

Every sale is saved as a text file, `receipt_<number>.txt`, in a `receipts` folder. The GUI keeps it next to `theater_gui.exe`; the console app uses the folder it's run from. Numbering continues from the highest saved receipt, so a new session never overwrites an old one. The sales report still covers the current session only.

## Workflow

1. Never commit directly to `main`.
2. Make a branch for your section: `git checkout -b section4-zach`
3. Commit and push your branch: `git push -u origin section4-zach`
4. Open a pull request. Someone else reviews it before it's merged.
5. Before each work session, pull `main` and merge it into your branch:
   ```
   git checkout main
   git pull
   git checkout section4-zach
   git merge main
   ```

## Open decisions

- GUI library (Qt proposed on the `qt-gui` branch)
- Tax rate
- Which combo deals to offer

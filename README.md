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

- GUI library
- Tax rate
- Which combo deals to offer

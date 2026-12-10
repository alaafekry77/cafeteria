# Campus Cafeteria - Design Patterns Course Project

A cafeteria ordering system. The **engine is written in C++**; the **UI is a clean web page** served by a tiny Python launcher.

## Run
Requirements: `g++` (C++17) and Python 3.
```
python server.py          # compiles the engine on first run, opens http://localhost:8000
```
(Manual build: `g++ -std=c++17 -O2 engine/main.cpp -o build/engine`)

## Patterns used
| Pattern | Problem in the naive design (`docs/bad_design_example.cpp`) | Where |
|---|---|---|
| **Factory Method** | Order code uses `if/else` + `new` for every concrete meal, so each new meal/station means editing it | `engine/Kitchen.h` (`Kitchen` = Creator, `GrillStation`/`BreakfastStation` = Concrete Creators, `createMeal()` = factory method) |
| **Decorator** | One class per meal + add-on combination (class explosion), "double cheese" impossible | `engine/Meal.h` (Component + Concrete Components), `engine/AddOns.h` (`AddOnDecorator` + `ExtraCheese`, `Fries`, ...) |
| **Observer** | The order calls the app / kitchen / cashier directly, so each new channel (SMS) means editing the order | `engine/Order.h` (`Subject`, `Observer`, `Order`), `engine/Observers.h` (4 concrete observers) |

## Project layout
```
engine/   C++ code (patterns live here)   Meal.h AddOns.h Kitchen.h Order.h Observers.h main.cpp
ui/       index.html                      the interface
server.py launcher + bridge between UI and C++ engine
docs/     bad_design_example.cpp          the "before" design for the report comparison
```

## Extend it (shows the Open-Closed Principle)
* New station -> add one class deriving from `Kitchen`, register it in `Cafeteria()` (main.cpp).
* New add-on -> add one decorator class + one line in `AddOnCatalog::all()`.
* New channel -> add one class deriving from `Observer` + register it in `Cafeteria()`.

## Run online (Docker)
The project includes a `Dockerfile`, so it can be hosted on any Docker-based service (Hugging Face Spaces, Render, Railway, ...).
```
docker build -t cafeteria .
docker run -p 7860:7860 cafeteria     # then open http://localhost:7860
```
`server.py` reads `PORT` and `HOST` from the environment, so hosting platforms can set them. Locally nothing changes: `python server.py` still opens `http://localhost:8000`.

Note: all visitors share the same running engine, so everyone sees the same orders (fine for a demo).

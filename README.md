# Meal Planner

Our P1 project from the 1st semester of Software at AAU. You pick a recipe, say how many people are eating and what your budget is. The program then subtracts what you already have at home and tells you what the rest costs in 3 stores.

## How to run it

You need CMake and a C compiler. Open a terminal in this folder (the one with `CMakeLists.txt`) and run:

```
cmake -S . -B build; cmake --build build --target run
```

It has to be started from this folder, otherwise it can't find the files in `data/`.

## The web version

Run this from the same folder:

```
cmake -S . -B build; cmake --build build --target web
```

Then open `http://localhost:8000/web/index.html` in your browser. Press Ctrl+C in the terminal to stop it.


## What it asks you

1. Which recipe (1-5)
2. How many people are eating (1-100)
3. Your budget in DKK
4. If you need to buy spices
5. If you want to swap any ingredients
6. How much of each ingredient you already have
7. Which store you want to shop in

Type 0 to quit. If you type something wrong, it just asks again. At the end you get the shopping list and the steps for the recipe.

## Folders

- `bin/` has the programs: `main.c` is the terminal version, `web.c` and `stock.c` are used by the web version
- `lib/` has the code they share (loading data, prices, recipes and input)
- `data/` has the text files with stores, items, prices and recipes
- `web/` has the HTML pages and the CSS

The prices are made up by us and are saved in øre, so 12,95 DKK is written as 1295.

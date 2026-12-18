# Meal Planner

Our P1 project from the 1st semester of Software at AAU.

You pick a recipe, say how many people are eating and what your budget is. The program subtracts what you already have at home and tells you what the rest costs in 3 stores, so you can see which store is cheapest and how much is left of your budget. At the end you get a shopping list and the steps for the recipe.

The program comes in two versions that use the same engine (`lib/`):

- **Prototype 1:** a terminal program
- **Prototype 2:** a website

## What you need

- A C compiler (gcc, clang or MSVC)
- CMake 3.10 or newer
- Python 3, below version 3.15 (only for the website, since it uses `http.server --cgi`)

## Build it

Open a terminal in this folder (the one with `CMakeLists.txt`) and run:

```
cmake -S . -B build
cmake --build build
```

Always start the program from this folder. Otherwise it can't find the files in `data/`.

## Run the terminal version

```
cmake --build build --target run
```

The program asks you, in this order:

1. Which recipe (1-5)
2. How many people are eating (1-100)
3. Your budget in DKK (0-10.000)
4. If you need to buy spices
5. If you want to swap any ingredients
6. How much of each ingredient you already have
7. Which store you want to shop in

If you type something wrong, it asks again. Type 0 at the recipe or store question to quit.

## Run the website

```
cmake --build build --target web
```

Then open <http://localhost:8000/web/index.html> in your browser. Press Ctrl+C in the terminal to stop the server.

The website has four pages:

- **Homepage:** what the program does
- **Recipes:** the five recipes and their ingredients
- **Homestorage:** fill in what you have at home. It is saved in `data/stock.txt` and used in every calculation
- **Calculate:** choose recipe, people, budget and spices. The result is shown over four screens: the total in each store, the choice of store, the shopping list and the recipe steps

## Folders

- `bin/` has the programs. `main.c` is the terminal version, while `web.c` and `stock.c` are used by the website
- `lib/` has the code both versions share: loading data, prices, recipes and input
- `data/` has the text files with stores, items, prices, recipes and the saved home storage
- `web/` has the HTML pages and the CSS
- `cgi-bin/` is where the build puts `mealplan.cgi` and `stock.cgi`, which the web server runs

## Good to know
- The prices are made up by us and saved in øre, so 12,95 DKK is written as 1295.
- The program has room for 30 items, 8 recipes and 3 stores. They are set in `lib/include/functions.h`.
- If the website says the port is busy, another program is already using port 8000. Close it, or stop the old server with Ctrl+C.
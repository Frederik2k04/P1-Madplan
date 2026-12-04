#include "functions.h"
#include <stdio.h>
#include <stdlib.h>

int load_stock(int stock[])
{
FILE *file;
    int item_id;
    int amount;

    file = fopen("data/stock.txt", "r");

    if (file == NULL) {
        return 1;
    }

    while (fscanf(file, "%d %d", &item_id, &amount) == 2) {
        if (item_id >= 1 && item_id <= MAX_ITEMS) {
            stock[item_id] = amount;
        }
    }

    fclose(file);

    return 1;
            }

void print_hidden(int recipe_id, int people, int budget_kr, int include_spices)
{
printf("<input type='hidden' name='recipe' value='%d'>\n", recipe_id);
printf("<input type='hidden' name='people' value='%d'>\n", people);
printf("<input type='hidden' name='budget' value='%d'>\n", budget_kr);
printf("<input type='hidden' name='spices' value='%d'>\n", include_spices);
}

int main (void) {
int recipe_id = 0;
int people = 0;
int budget_kr = 0;
int include_spices = 0;
int found;
Item items[MAX_ITEMS + 1] = {0};
Store stores [MAX_STORES + 1] = {0};
Recipe recipes [MAX_RECIPES + 1] = {0};
int needed[MAX_ITEMS + 1] = {0};
int stock[MAX_ITEMS + 1] = {0};
int selected_ids[MAX_ITEMS + 1] = {0};
int budget_cent;
int step = 1;
int store_choice = 0;
int position = 0;
int used;
int item_id;
int amount;
int totals[MAX_STORES + 1] = {0};
int guide_step = 1;



printf("Content-Type: text/html; charset=utf-8\n\n");
printf("<style>\n");
printf("body { margin: 0; padding: 10px 10px 70px 10px; font-family: Arial, sans-serif; color: #222222; }\n");
printf("h2 { margin-top: 0; color: #388e3c; }\n");
printf("table { width: 100%%; border-collapse: collapse; }\n");
printf("th, td { padding: 10px; text-align: left; border-bottom: 1px solid #e2eadd; }\n");
printf("th { background-color: #eff7ec; }\n");
printf("form { display: inline-block; margin-right: 10px; }\n");
printf("select { padding: 8px; font-size: 15px; border-radius: 6px; }\n");
printf("button { padding: 10px 20px; font-size: 15px; color: white; background-color: #4CAF50; border: none; border-radius: 5px; cursor: pointer; }\n");
printf("button:hover { background-color: #388E3C; }\n");
printf(".bund { position: fixed; bottom: 0; left: 0; right: 0; height: 60px; background-color: white; border-top: 1px solid #e2eadd; }\n");
printf(".back { position: fixed; bottom: 10px; left: 10px; }\n");
printf(".next { position: fixed; bottom: 10px; right: 10px; }\n");
printf("body:has(.continue-actions) { padding-bottom: 90px; }\n");
printf("body:has(.continue-actions) .bund { height: 80px; }\n");
printf(".continue-actions { position: fixed; right: 10px; bottom: 10px; max-width: calc(100%% - 105px); text-align: right; }\n");
printf(".continue-actions h3 { margin: 0 0 8px; font-size: 16px; }\n");
printf(".continue-actions form { margin: 0 0 0 8px; }\n");
printf("body:has(.recipe-guide) { padding: 10px; }\n");
printf("body:has(.recipe-guide) .bund { display: none; }\n");
printf(".recipe-guide { display: flex; align-items: center; gap: 20px; max-width: 720px; margin: 0 auto; }\n");
printf(".guide-copy { flex: 1; min-width: 0; }\n");
printf(".guide-copy h2, .guide-copy h3 { margin: 0 0 8px; }\n");
printf(".guide-image { flex-shrink: 0; width: 38%%; max-width: 260px; aspect-ratio: 1; }\n");
printf(".guide-text { margin: 0 0 14px; font-size: 22px; }\n");
printf(".recipe-guide .back, .recipe-guide .next { position: static; }\n");
printf("@media (max-width: 440px) { .recipe-guide { flex-direction: column; align-items: flex-start; gap: 12px; } .guide-image { width: 100%%; } }\n");
printf("</style>\n");
printf("<div class='bund'></div>\n");

    if (getenv("QUERY_STRING") == NULL) {
        printf("<p>No input was received.</p>\n");
        return 0;
            }
found = sscanf(getenv("QUERY_STRING"),"recipe=%d&people=%d&budget=%d&spices=%d%n",
                   &recipe_id, &people, &budget_kr, &include_spices, &position);
    
    if (found != 4) {
        printf("<p>Please fill in every field.</p>\n");
        return 0;
            }

    if (sscanf(getenv("QUERY_STRING") + position, "&step=%d%n", &step, &used) == 1) {
        position = position + used;

            }
     if (sscanf(getenv("QUERY_STRING") + position, "&store=%d%n", &store_choice, &used) == 1) {
        position = position + used;
            }
    if (sscanf(getenv("QUERY_STRING") + position, "&guide=%d%n", &guide_step, &used) == 1) {
        position = position + used;
            }
    while (sscanf(getenv("QUERY_STRING") + position, "&%d=%d%n", &item_id, &amount, &used) == 2) {
        if (item_id >= 1 && item_id <= MAX_ITEMS && amount >= 0 && amount <= 100000) {
            stock[item_id] = amount;
        }
        position = position + used;
            } 
    if (load_stores(stores) == 0 || load_items(items) == 0 || load_prices(items) == 0) {
        printf("<p>The data files could not be loaded.</p>\n");
        return 0;
            }
    if (load_recipes(recipes) == 0 || load_ingredients(recipes) == 0) {
        printf("<p>The recipe files could not be loaded.</p>\n");
        return 0;
            }
    if (recipe_id < 1 || recipe_id > MAX_RECIPES || recipes[recipe_id].loaded == 0) {
        printf("<p>The recipe does not exist.</p>\n");
        return 0;
            }
    if (people < 1|| people > 100) {
        printf("<p>Number of people must be between 1 and 100</p>\n");
        return 0;
            } 
    if (budget_kr < 0 || budget_kr > 10000) {
        printf("<p>The budget must be between 0 and 10.000 DKK.</p>\n");
        return 0;
            }

for (int item_id = 1; item_id <= MAX_ITEMS; item_id = item_id + 1) {
    selected_ids[item_id] = item_id;
            }
build_needs(recipes[recipe_id], items, include_spices, selected_ids, needed);

for (int item_id = 1; item_id <=MAX_ITEMS; item_id = item_id + 1) {
    needed[item_id] = (needed[item_id] * people + 1) / 2;
            }
budget_cent = budget_kr * 100;
load_stock(stock); 

for (int store_id = 1; store_id <= MAX_STORES; store_id = store_id + 1) {
    totals[store_id] = calculate_store(items, needed, stock, store_id);
}

if (step == 4) {
    if (load_instructions(recipes) == 0) {
        printf("<p>The instructions could not be loaded.</p>\n");
        return 0;
    }

    if (guide_step < 1 || guide_step > recipes[recipe_id].instruction_count) {
        guide_step = 1;
    }

    printf("<main class='recipe-guide'>\n");
    printf("<div class='guide-copy'>\n");
    printf("<h2>%s</h2>\n", recipes[recipe_id].name);
    printf("<h3>Step %d of %d</h3>\n", guide_step, recipes[recipe_id].instruction_count);
    printf("<p class='guide-text'>%s</p>\n", recipes[recipe_id].instructions[guide_step]);

    printf("<form action='/cgi-bin/mealplan.cgi'>\n");
    print_hidden(recipe_id, people, budget_kr, include_spices);
    if (guide_step == 1) {
        printf("<input type='hidden' name='step' value='3'>\n");
        printf("<input type='hidden' name='store' value='%d'>\n", store_choice);
    } else {
        printf("<input type='hidden' name='step' value='4'>\n");
        printf("<input type='hidden' name='store' value='%d'>\n", store_choice);
        printf("<input type='hidden' name='guide' value='%d'>\n", guide_step - 1);
    }
    printf("<button class='back'>Back</button>\n");
    printf("</form>\n");

    if (guide_step < recipes[recipe_id].instruction_count) {
        printf("<form action='/cgi-bin/mealplan.cgi'>\n");
        print_hidden(recipe_id, people, budget_kr, include_spices);
        printf("<input type='hidden' name='step' value='4'>\n");
        printf("<input type='hidden' name='store' value='%d'>\n", store_choice);
        printf("<input type='hidden' name='guide' value='%d'>\n", guide_step + 1);
        printf("<button class='next'>Next</button>\n");
        printf("</form>\n");
    } else {
        printf("<p><b>Enjoy your meal!</b></p>\n");
        printf("<p><a href='/web/resultat.html' target='_top'>New calculation</a></p>\n");
    }
    printf("</div>\n");

    printf("<img class='guide-image' src='/web/images/kok-broccoli/recipe-%d-step-%d.png' alt=''>\n",
           recipe_id, guide_step);

    printf("</main>\n");
    return 0;
}

printf("<h2>%s - %d people</h2>\n", recipes[recipe_id].name, people);

printf("<p>Budget: %d,%02d DKK</p>\n", budget_cent / 100, budget_cent % 100);

        

if (step == 1) {
printf("<table>\n");


printf("<tr><th>Store</th><th>Total</th><th>Budget</th></tr>\n");


for (int store_id = 1; store_id <= MAX_STORES; store_id = store_id + 1) {
int total;
total = totals[store_id];

    if (total == -1) {
        printf("<tr><td>%s</td><td>Missing price</td><td>-</td></tr>\n", stores[store_id].name);
    } 
    else if (total <= budget_cent) {
        printf("<tr><td>%s</td><td>%d,%02d DKK</td><td>%d,%02d DKK left</td></tr>\n",
                   stores[store_id].name, total / 100, total % 100,
                   (budget_cent - total) / 100, (budget_cent - total) % 100);
        } 
                   else {
        printf("<tr><td>%s</td><td>%d,%02d DKK</td><td>Over budget</td></tr>\n",
                   stores[store_id].name, total / 100, total % 100);

            }
            }
      printf("</table>\n");

    printf("<form action='/cgi-bin/mealplan.cgi'>\n");
    print_hidden(recipe_id, people, budget_kr, include_spices);
    printf("<input type='hidden' name='step' value='2'>\n");
    printf("<button class='next'>Next</button>\n");
    printf("</form>\n");
}

if (step == 2) {
    printf("<form action='/cgi-bin/mealplan.cgi'>\n");
    print_hidden(recipe_id, people, budget_kr, include_spices);
    printf("<input type='hidden' name='step' value='1'>\n");
    printf("<button class='back'>Back</button>\n");
    printf("</form>\n");

    printf("<h3>Choose a store</h3>\n");
    printf("<form action='/cgi-bin/mealplan.cgi'>\n");
    printf("<input type='hidden' name='recipe' value='%d'>\n", recipe_id);
    printf("<input type='hidden' name='people' value='%d'>\n", people);
    printf("<input type='hidden' name='budget' value='%d'>\n", budget_kr);
    printf("<input type='hidden' name='spices' value='%d'>\n", include_spices);
    printf("<input type='hidden' name='step' value='3'>\n");
    printf("<select name='store'>\n");

    for (int store_id = 1; store_id <= MAX_STORES; store_id = store_id + 1) {
        if (totals[store_id] != -1) {
            printf("<option value='%d'>%s - %d,%02d DKK</option>\n",
                   store_id, stores[store_id].name, totals[store_id] / 100, totals[store_id] % 100);
        }
    }

    printf("</select>\n");
    printf("<button class='next'>Next</button>\n");
    printf("</form>\n");
}
    
if (step == 3) {
    if (store_choice < 1 || store_choice > MAX_STORES || totals[store_choice] == -1) {
        printf("<p>Please choose a store.</p>\n");
        return 0;
    }

    printf("<h3>Shopping list - %s</h3>\n", stores[store_choice].name);
    printf("<table>\n");
    printf("<tr><th>Item</th><th>Need</th><th>Home</th><th>Buy</th><th>Price</th></tr>\n");

    for (int item_id = 1; item_id <= MAX_ITEMS; item_id = item_id + 1) {
        int missing;
        int packages;
        int price;

        missing = missing_amount(needed[item_id], stock[item_id]);

        if (missing > 0) {
            packages = count_packages(missing, items[item_id].package_amount[store_choice]);
            price = packages * items[item_id].price_cent[store_choice];

            printf("<tr><td>%s</td><td>%d %s</td><td>%d %s</td><td>%d x %d %s</td><td>%d,%02d DKK</td></tr>\n",
                   items[item_id].name,
                   needed[item_id], items[item_id].unit,
                   stock[item_id], items[item_id].unit,
                   packages, items[item_id].package_amount[store_choice], items[item_id].unit,
                   price / 100, price % 100);
        }
        }

    printf("</table>\n");
    printf("<p><b>Total: %d,%02d DKK</b></p>\n", totals[store_choice] / 100, totals[store_choice] % 100);
        printf("<form action='/cgi-bin/mealplan.cgi'>\n");
    print_hidden(recipe_id, people, budget_kr, include_spices);
    printf("<input type='hidden' name='step' value='2'>\n");
    printf("<button class='back'>Back</button>\n");
    printf("</form>\n");

    printf("<div class='continue-actions'>\n");
    printf("<h3>Do you want to continue?</h3>\n");
    printf("<form action='/cgi-bin/mealplan.cgi'>\n");
    print_hidden(recipe_id, people, budget_kr, include_spices);
    printf("<input type='hidden' name='step' value='4'>\n");
    printf("<input type='hidden' name='store' value='%d'>\n", store_choice);
    printf("<button>Yes</button>\n");
    printf("</form>\n");

    printf("<form action='/web/resultat.html' target='_top'>\n");
    printf("<button>No</button>\n");
    printf("</form>\n");
    printf("</div>\n");
        }

return 0;

        }

#ifndef RECIPES_FROM_SUPPLIES_H
#define RECIPES_FROM_SUPPLIES_H

#include "vec.h"

/*
 * ingredients[i] lists what recipe i of n needs: supplies, of which there is no end, or other recipes. Returns the recipes
 * that can be made, in any order.
 */
StrVec find_all_recipes(char *const *recipes, const StrVec *ingredients, int n, char *const *supplies, int count);

#endif

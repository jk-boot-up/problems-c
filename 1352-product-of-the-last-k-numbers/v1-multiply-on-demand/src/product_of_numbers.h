#ifndef PRODUCT_OF_NUMBERS_H
#define PRODUCT_OF_NUMBERS_H

/* A list of numbers >= 0. Release it with product_of_numbers_free. */
typedef struct ProductOfNumbers ProductOfNumbers;

ProductOfNumbers *product_of_numbers_create(void);
void product_of_numbers_add(ProductOfNumbers *p, int num);
/* Returns the product of the last k numbers. All products of neighbouring numbers fit into an int. */
int product_of_numbers_get(const ProductOfNumbers *p, int k);
void product_of_numbers_free(ProductOfNumbers *p);

#endif

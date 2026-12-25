#ifndef PRODUCTS_H
#define PRODUCTS_H

#define MAX_PRODUCTS 100
#define MAX_SALES 1000
#define DATA_FILE "business_data.dat"

struct Product {
    int id;
    char name[50];
    float price;
    int quantity;
};

extern struct Product products[MAX_PRODUCTS];
extern int productCount;

int readInt(const char *prompt, int *value);
int readFloat(const char *prompt, float *value);

int findProductIndex(int id);

void registerProduct(void);
void viewProducts(void);
void searchProduct(void);
void editProduct(void);
void deleteProduct(void);

void saveData(void);

#endif
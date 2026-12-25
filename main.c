#include <stdio.h>
#include <stdlib.h>
#include "products.h"

struct Sale {
    int productID;
    int quantity;
    float total;
};

struct Product products[MAX_PRODUCTS];
struct Sale sales[MAX_SALES];

int productCount = 0;
int saleCount = 0;

void loadData(void);
void recordSale(void);
void viewSales(void);
void businessAnalytics(void);

int main(void) {
    int choice = -1;

    loadData();

    do {
        printf("\n========================================\n");
        printf("     BUSINESS MANAGEMENT SYSTEM\n");
        printf("========================================\n");
        printf("1. Register a product\n");
        printf("2. View all products\n");
        printf("3. Search for a product\n");
        printf("4. Edit a product\n");
        printf("5. Delete a product\n");
        printf("6. Record a sale\n");
        printf("7. View sales history\n");
        printf("8. Business analytics\n");
        printf("9. Save data\n");
        printf("0. Exit\n");
        printf("----------------------------------------\n");

        if (!readInt("Choose an option: ", &choice)) {
            if (feof(stdin)) {
                choice = 0;
                continue;
            }

            printf("Invalid input. Try again.\n");
            continue;
        }

        switch (choice) {
            case 1:
                registerProduct();
                break;

            case 2:
                viewProducts();
                break;

            case 3:
                searchProduct();
                break;

            case 4:
                editProduct();
                break;

            case 5:
                deleteProduct();
                break;

            case 6:
                recordSale();
                break;

            case 7:
                viewSales();
                break;

            case 8:
                businessAnalytics();
                break;

            case 9:
                saveData();
                break;

            case 0:
                saveData();
                printf("Data saved. Goodbye!\n");
                break;

            default:
                printf("Invalid option. Try again.\n");
        }

    } while (choice != 0);

    return 0;
}

void recordSale(void) {
    int id;
    int quantity;
    int index;
    float total;

    if (saleCount >= MAX_SALES) {
        printf("Sales history limit reached.\n");
        return;
    }

    if (!readInt("Product ID: ", &id) || id <= 0) {
        printf("Invalid ID.\n");
        return;
    }

    index = findProductIndex(id);

    if (index == -1) {
        printf("Product not found.\n");
        return;
    }

    printf("Product: %s | Price: %.2f EUR | Stock: %d\n",
           products[index].name,
           products[index].price,
           products[index].quantity);

    if (!readInt("Quantity sold: ", &quantity) || quantity <= 0) {
        printf("Quantity must be greater than zero.\n");
        return;
    }

    if (quantity > products[index].quantity) {
        printf("Not enough stock available.\n");
        return;
    }

    total = products[index].price * quantity;

    products[index].quantity -= quantity;

    sales[saleCount].productID = id;
    sales[saleCount].quantity = quantity;
    sales[saleCount].total = total;
    saleCount++;

    saveData();

    printf("Sale recorded successfully.\n");
    printf("Sale total: %.2f EUR\n", total);
    printf("Remaining stock: %d\n", products[index].quantity);
}

void viewSales(void) {
    if (saleCount == 0) {
        printf("No sales recorded.\n");
        return;
    }

    printf("\n%-10s %-15s %-15s %-12s\n",
           "SALE NO.", "PRODUCT ID", "QUANTITY", "TOTAL (EUR)");
    printf("--------------------------------------------------------\n");

    for (int i = 0; i < saleCount; i++) {
        printf("%-10d %-15d %-15d %-12.2f\n",
               i + 1,
               sales[i].productID,
               sales[i].quantity,
               sales[i].total);
    }
}

void businessAnalytics(void) {
    double inventoryValue = 0;
    double revenue = 0;
    int totalUnits = 0;
    int lowStock = 0;
    int totalUnitsSold = 0;
    int bestProductID = -1;
    int bestQuantity = 0;

    for (int i = 0; i < productCount; i++) {
        inventoryValue += (double)products[i].price *
                          products[i].quantity;
        totalUnits += products[i].quantity;

        if (products[i].quantity < 5) {
            lowStock++;
        }
    }

    for (int i = 0; i < saleCount; i++) {
        revenue += sales[i].total;
        totalUnitsSold += sales[i].quantity;

        if (sales[i].quantity > bestQuantity) {
            bestQuantity = sales[i].quantity;
            bestProductID = sales[i].productID;
        }
    }

    printf("\n========== BUSINESS ANALYTICS ==========\n");
    printf("Registered products: %d\n", productCount);
    printf("Units currently in stock: %d\n", totalUnits);
    printf("Inventory value: %.2f EUR\n", inventoryValue);
    printf("Total sales revenue: %.2f EUR\n", revenue);
    printf("Units sold: %d\n", totalUnitsSold);
    printf("Products with low stock: %d\n", lowStock);

    if (bestProductID != -1) {
        printf("Product ID with largest single sale quantity: %d\n",
               bestProductID);
        printf("Quantity in that sale: %d\n", bestQuantity);
    } else {
        printf("No sales available for analysis.\n");
    }
}

void saveData(void) {
    FILE *file = fopen(DATA_FILE, "wb");

    if (file == NULL) {
        printf("Error: Could not open data file for saving.\n");
        return;
    }

    if (fwrite(&productCount, sizeof(productCount), 1, file) != 1 ||
        fwrite(products, sizeof(struct Product), productCount, file)
            != (size_t)productCount ||
        fwrite(&saleCount, sizeof(saleCount), 1, file) != 1 ||
        fwrite(sales, sizeof(struct Sale), saleCount, file)
            != (size_t)saleCount) {
        printf("Error: Data could not be fully saved.\n");
    }

    if (fclose(file) != 0) {
        printf("Error: Could not finish writing the data file.\n");
    }
}

void loadData(void) {
    FILE *file = fopen(DATA_FILE, "rb");
    int savedProductCount;
    int savedSaleCount;

    if (file == NULL) {
        return;
    }

    if (fread(&savedProductCount, sizeof(savedProductCount), 1, file) != 1 ||
        savedProductCount < 0 || savedProductCount > MAX_PRODUCTS) {
        printf("Data file is invalid. Starting with empty data.\n");
        fclose(file);
        return;
    }

    if (fread(products, sizeof(struct Product), savedProductCount, file)
        != (size_t)savedProductCount) {
        printf("Data file is incomplete. Starting with empty data.\n");
        productCount = 0;
        fclose(file);
        return;
    }

    if (fread(&savedSaleCount, sizeof(savedSaleCount), 1, file) != 1 ||
        savedSaleCount < 0 || savedSaleCount > MAX_SALES) {
        printf("Sales data is invalid. Starting with empty data.\n");
        productCount = 0;
        fclose(file);
        return;
    }

    if (fread(sales, sizeof(struct Sale), savedSaleCount, file)
        != (size_t)savedSaleCount) {
        printf("Sales data is incomplete. Starting with empty data.\n");
        productCount = 0;
        fclose(file);
        return;
    }

    productCount = savedProductCount;
    saleCount = savedSaleCount;

    fclose(file);

    printf("Loaded %d products and %d sales record(s).\n",
           productCount, saleCount);
}

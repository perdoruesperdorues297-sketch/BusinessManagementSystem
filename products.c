#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>

#include "products.h"

static int readLine(const char *prompt, char *buffer, size_t size) {
    size_t length;
    int ch;

    printf("%s", prompt);

    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }

    length = strlen(buffer);

    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
        return 1;
    }

    if (feof(stdin)) {
        return 1;
    }

    while ((ch = getchar()) != '\n' && ch != EOF) {
    }

    printf("Input is too long. Try again.\n");
    return 0;
}

static int isBlank(const char *text) {
    while (*text != '\0') {
        if (!isspace((unsigned char)*text)) {
            return 0;
        }

        text++;
    }

    return 1;
}

int readInt(const char *prompt, int *value) {
    char line[100];
    char *end;
    long result;

    if (!readLine(prompt, line, sizeof(line))) {
        return 0;
    }

    errno = 0;
    result = strtol(line, &end, 10);

    if (end == line || errno == ERANGE ||
        result < INT_MIN || result > INT_MAX) {
        return 0;
    }

    while (isspace((unsigned char)*end)) {
        end++;
    }

    if (*end != '\0') {
        return 0;
    }

    *value = (int)result;
    return 1;
}

int readFloat(const char *prompt, float *value) {
    char line[100];
    char *end;
    float result;

    if (!readLine(prompt, line, sizeof(line))) {
        return 0;
    }

    errno = 0;
    result = strtof(line, &end);

    if (end == line || errno == ERANGE || !isfinite(result)) {
        return 0;
    }

    while (isspace((unsigned char)*end)) {
        end++;
    }

    if (*end != '\0') {
        return 0;
    }

    *value = result;
    return 1;
}

int findProductIndex(int id) {
    for (int i = 0; i < productCount; i++) {
        if (products[i].id == id) {
            return i;
        }
    }

    return -1;
}

void registerProduct(void) {
    struct Product p;

    if (productCount >= MAX_PRODUCTS) {
        printf("Product limit reached.\n");
        return;
    }

    if (!readInt("Product ID: ", &p.id) || p.id <= 0) {
        printf("Invalid product ID.\n");
        return;
    }

    if (findProductIndex(p.id) != -1) {
        printf("That product ID already exists.\n");
        return;
    }

    if (!readLine("Product name: ", p.name, sizeof(p.name))) {
        return;
    }

    if (isBlank(p.name)) {
        printf("Product name cannot be empty.\n");
        return;
    }

    if (!readFloat("Price (EUR): ", &p.price) ||
        p.price < 0.0f || p.price > 100000000.0f) {
        printf("Invalid price.\n");
        return;
    }

    if (!readInt("Stock quantity: ", &p.quantity) ||
        p.quantity < 0) {
        printf("Invalid stock quantity.\n");
        return;
    }

    products[productCount++] = p;

    saveData();
    printf("Product registered successfully.\n");
}

void viewProducts(void) {
    if (productCount == 0) {
        printf("No products registered.\n");
        return;
    }

    printf("\n%-8s %-25s %-14s %-10s\n",
           "ID", "NAME", "PRICE (EUR)", "STOCK");

    printf("------------------------------------------------------------\n");

    for (int i = 0; i < productCount; i++) {
        printf("%-8d %-25.25s %-14.2f %-10d\n",
               products[i].id,
               products[i].name,
               products[i].price,
               products[i].quantity);
    }
}

void searchProduct(void) {
    int id;
    int index;

    if (!readInt("Enter product ID: ", &id)) {
        printf("Invalid ID.\n");
        return;
    }

    index = findProductIndex(id);

    if (index == -1) {
        printf("Product not found.\n");
        return;
    }

    printf("\nProduct found\n");
    printf("ID: %d\n", products[index].id);
    printf("Name: %s\n", products[index].name);
    printf("Price: %.2f EUR\n", products[index].price);
    printf("Stock: %d units\n", products[index].quantity);
}

void editProduct(void) {
    int id;
    int index;
    float newPrice;
    int newQuantity;
    char newName[50];

    if (!readInt("Enter product ID to edit: ", &id)) {
        printf("Invalid ID.\n");
        return;
    }

    index = findProductIndex(id);

    if (index == -1) {
        printf("Product not found.\n");
        return;
    }

    printf("Current name: %s\n", products[index].name);

    if (!readLine(
            "New name (press Enter to keep current): ",
            newName,
            sizeof(newName))) {
        return;
    }

    if (!isBlank(newName) && strlen(newName) > 0) {
        if (isBlank(newName)) {
            printf("Invalid product name.\n");
            return;
        }
    }

    if (!readFloat("New price: ", &newPrice) ||
        newPrice < 0.0f || newPrice > 100000000.0f) {
        printf("Invalid price. No changes saved.\n");
        return;
    }

    if (!readInt("New stock quantity: ", &newQuantity) ||
        newQuantity < 0) {
        printf("Invalid quantity. No changes saved.\n");
        return;
    }

    if (strlen(newName) > 0) {
        strcpy(products[index].name, newName);
    }

    products[index].price = newPrice;
    products[index].quantity = newQuantity;

    saveData();
    printf("Product updated successfully.\n");
}

void deleteProduct(void) {
    int id;
    int index;
    char confirmation[20];

    if (!readInt("Enter product ID to delete: ", &id)) {
        printf("Invalid ID.\n");
        return;
    }

    index = findProductIndex(id);

    if (index == -1) {
        printf("Product not found.\n");
        return;
    }

    printf("Delete %s? Type YES to confirm: ",
           products[index].name);

    if (!readLine("", confirmation, sizeof(confirmation))) {
        return;
    }

    if (strcmp(confirmation, "YES") != 0) {
        printf("Deletion cancelled.\n");
        return;
    }

    for (int i = index; i < productCount - 1; i++) {
        products[i] = products[i + 1];
    }

    productCount--;

    saveData();
    printf("Product deleted successfully.\n");
}
#ifndef INVENTORY_H
#define INVENTORY_H

#include <stdbool.h> /* Provides bool, true, and false */

#define MAX_PARTS 100
#define MAX_NAME_LEN 50

/* Structure to store details of a single automotive spare part */
typedef struct
{
    int partId;
    char partName[MAX_NAME_LEN];
    int quantity;
    double unitPrice;
    int reorderLevel;
} SparePart;

/* Searches for a part by ID; returns its index or -1 if not found */
int findPartIndex(const SparePart parts[], int count, int partId);

/* Adds a new spare part; returns 1 on success, 0 on invalid input or duplicate/full inventory */
int addSparePart(SparePart parts[],
                 int *count,
                 int partId,
                 const char *partName,
                 int quantity,
                 double unitPrice,
                 int reorderLevel);

/* Displays all spare parts in tabular format */
void displayInventory(const SparePart parts[], int count);

/* Updates stock by quantityChange (+ to increase, - to decrease); returns 1 on success, 0 on failure */
int updateStock(SparePart parts[], int count, int partId, int quantityChange);

/* Calculates consumed quantity (openingStock - closingStock); returns -1 for invalid inputs */
int calculateConsumption(int openingStock, int closingStock);

/* Returns true if availableQty is at or below reorderLevel (and both are non-negative) */
bool isReorderRequired(int availableQty, int reorderLevel);

/* Counts how many parts in inventory are at or below their reorder level */
int countReorderParts(const SparePart parts[], int count);

/* Displays all spare parts that need reordering */
void displayReorderList(const SparePart parts[], int count);

/* Calculates value of one spare part (quantity * unitPrice); returns -1.0 for negative inputs */
double calculatePartValue(int quantity, double unitPrice);

/* Calculates total value of all spare parts in inventory; returns -1.0 for invalid input */
double calculateTotalInventoryValue(const SparePart parts[], int count);

#endif
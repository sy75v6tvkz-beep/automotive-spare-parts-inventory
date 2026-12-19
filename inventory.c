#include "inventory.h"
#include <stdio.h>
#include <string.h>

int findPartIndex(const SparePart parts[], int count, int partId)
{
    int i;

    if (parts == NULL || count <= 0 || partId <= 0)
    {
        return -1;
    }

    for (i = 0; i < count; i++)
    {
        if (parts[i].partId == partId)
        {
            return i;
        }
    }

    return -1;
}

int addSparePart(SparePart parts[],
                 int *count,
                 int partId,
                 const char *partName,
                 int quantity,
                 double unitPrice,
                 int reorderLevel)
{
    if (parts == NULL || count == NULL)
    {
        return 0;
    }

    if (*count < 0 || *count >= MAX_PARTS)
    {
        return 0;
    }

    if (partId <= 0 || partName == NULL || partName[0] == '\0')
    {
        return 0;
    }

    if (quantity < 0 || unitPrice < 0.0 || reorderLevel < 0)
    {
        return 0;
    }

    /* Prevent duplicate part IDs */
    if (findPartIndex(parts, *count, partId) != -1)
    {
        return 0;
    }

    parts[*count].partId = partId;
    strncpy(parts[*count].partName, partName, MAX_NAME_LEN - 1);
    parts[*count].partName[MAX_NAME_LEN - 1] = '\0';
    parts[*count].quantity = quantity;
    parts[*count].unitPrice = unitPrice;
    parts[*count].reorderLevel = reorderLevel;

    (*count)++;
    return 1;
}

void displayInventory(const SparePart parts[], int count)
{
    int i;

    if (parts == NULL || count <= 0)
    {
        printf("\nInventory is empty.\n");
        return;
    }

    printf("\n--------------------------------------------------------------------------------\n");
    printf("%-8s %-25s %-10s %-12s %-14s %-10s\n",
           "Part ID", "Part Name", "Quantity", "Unit Price", "Reorder Level", "Status");
    printf("--------------------------------------------------------------------------------\n");

    for (i = 0; i < count; i++)
    {
        const char *status = isReorderRequired(parts[i].quantity, parts[i].reorderLevel)
                                 ? "REORDER"
                                 : "OK";
        printf("%-8d %-25s %-10d %-12.2f %-14d %-10s\n",
               parts[i].partId,
               parts[i].partName,
               parts[i].quantity,
               parts[i].unitPrice,
               parts[i].reorderLevel,
               status);
    }

    printf("--------------------------------------------------------------------------------\n");
}

int updateStock(SparePart parts[], int count, int partId, int quantityChange)
{
    int index;
    int newQuantity;

    if (parts == NULL || count <= 0)
    {
        return 0;
    }

    index = findPartIndex(parts, count, partId);
    if (index == -1)
    {
        return 0;
    }

    newQuantity = parts[index].quantity + quantityChange;
    if (newQuantity < 0)
    {
        return 0;
    }

    parts[index].quantity = newQuantity;
    return 1;
}

int calculateConsumption(int openingStock, int closingStock)
{
    if (openingStock < 0 || closingStock < 0 || closingStock > openingStock)
    {
        return -1;
    }

    return openingStock - closingStock;
}

bool isReorderRequired(int availableQty, int reorderLevel)
{
    if (availableQty < 0 || reorderLevel < 0)
    {
        return false;
    }

    return availableQty <= reorderLevel;
}

int countReorderParts(const SparePart parts[], int count)
{
    int i;
    int reorderCount = 0;

    if (parts == NULL || count <= 0)
    {
        return 0;
    }

    for (i = 0; i < count; i++)
    {
        if (isReorderRequired(parts[i].quantity, parts[i].reorderLevel))
        {
            reorderCount++;
        }
    }

    return reorderCount;
}

void displayReorderList(const SparePart parts[], int count)
{
    int i;
    int reorderCount = 0;

    if (parts == NULL || count <= 0)
    {
        printf("\nInventory is empty. No parts to check for reorder.\n");
        return;
    }

    printf("\n--- Spare Parts Requiring Reorder ---\n");
    for (i = 0; i < count; i++)
    {
        if (isReorderRequired(parts[i].quantity, parts[i].reorderLevel))
        {
            printf("Part ID: %d | Name: %s | Available: %d | Reorder Level: %d\n",
                   parts[i].partId,
                   parts[i].partName,
                   parts[i].quantity,
                   parts[i].reorderLevel);
            reorderCount++;
        }
    }

    if (reorderCount == 0)
    {
        printf("All spare parts have sufficient stock above their reorder levels.\n");
    }
    else
    {
        printf("Total parts at or below reorder level: %d\n", reorderCount);
    }
}

double calculatePartValue(int quantity, double unitPrice)
{
    if (quantity < 0 || unitPrice < 0.0)
    {
        return -1.0;
    }

    return (double)quantity * unitPrice;
}

double calculateTotalInventoryValue(const SparePart parts[], int count)
{
    int i;
    double totalValue = 0.0;
    double partValue;

    if (parts == NULL || count < 0)
    {
        return -1.0;
    }

    for (i = 0; i < count; i++)
    {
        partValue = calculatePartValue(parts[i].quantity, parts[i].unitPrice);
        if (partValue < 0.0)
        {
            return -1.0;
        }
        totalValue += partValue;
    }

    return totalValue;
}
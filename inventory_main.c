#include "inventory.h"
#include <stdio.h>
#include <string.h>

/* Clears leftover characters from standard input after scanf */
static void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

int main(void)
{
    SparePart parts[MAX_PARTS];
    int count = 0;
    int choice = 0;

    do
    {
        printf("\n=== Automotive Spare Parts Inventory Management ===\n");
        printf("1. Add Spare Part\n");
        printf("2. Display Inventory\n");
        printf("3. Update Stock (Increase / Decrease)\n");
        printf("4. Consumption Analysis\n");
        printf("5. Reorder Management\n");
        printf("6. Calculate Total Inventory Value\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            clearInputBuffer();
            printf("Invalid input. Please enter a number from 1 to 7.\n");
            continue;
        }
        clearInputBuffer();

        switch (choice)
        {
        case 1:
        {
            int partId;
            char partName[MAX_NAME_LEN];
            int quantity;
            double unitPrice;
            int reorderLevel;
            size_t len;

            printf("Enter Part ID (positive integer): ");
            if (scanf("%d", &partId) != 1)
            {
                clearInputBuffer();
                printf("Invalid Part ID.\n");
                break;
            }
            clearInputBuffer();

            printf("Enter Part Name: ");
            if (fgets(partName, MAX_NAME_LEN, stdin) == NULL)
            {
                printf("Error reading Part Name.\n");
                break;
            }
            len = strlen(partName);
            if (len > 0 && partName[len - 1] == '\n')
            {
                partName[len - 1] = '\0';
            }
            else if (len == MAX_NAME_LEN - 1)
            {
                clearInputBuffer();
            }

            printf("Enter Available Quantity: ");
            if (scanf("%d", &quantity) != 1)
            {
                clearInputBuffer();
                printf("Invalid Quantity.\n");
                break;
            }
            clearInputBuffer();

            printf("Enter Unit Price: ");
            if (scanf("%lf", &unitPrice) != 1)
            {
                clearInputBuffer();
                printf("Invalid Unit Price.\n");
                break;
            }
            clearInputBuffer();

            printf("Enter Reorder Level: ");
            if (scanf("%d", &reorderLevel) != 1)
            {
                clearInputBuffer();
                printf("Invalid Reorder Level.\n");
                break;
            }
            clearInputBuffer();

            if (addSparePart(parts, &count, partId, partName, quantity, unitPrice, reorderLevel))
            {
                printf("Spare part added successfully.\n");
            }
            else
            {
                printf("Failed to add spare part. Check for duplicate ID, invalid values, or full inventory.\n");
            }
            break;
        }

        case 2:
            displayInventory(parts, count);
            break;

        case 3:
        {
            int partId;
            int action;
            int amount;
            int change;
            int index;

            printf("Enter Part ID to update: ");
            if (scanf("%d", &partId) != 1)
            {
                clearInputBuffer();
                printf("Invalid Part ID.\n");
                break;
            }
            clearInputBuffer();

            printf("1. Increase Stock\n");
            printf("2. Decrease Stock\n");
            printf("Select action: ");
            if (scanf("%d", &action) != 1)
            {
                clearInputBuffer();
                printf("Invalid action.\n");
                break;
            }
            clearInputBuffer();

            if (action != 1 && action != 2)
            {
                printf("Invalid action. Please choose 1 or 2.\n");
                break;
            }

            printf("Enter quantity: ");
            if (scanf("%d", &amount) != 1 || amount < 0)
            {
                clearInputBuffer();
                printf("Invalid quantity. Please enter a non-negative integer.\n");
                break;
            }
            clearInputBuffer();

            change = (action == 1) ? amount : -amount;

            if (updateStock(parts, count, partId, change))
            {
                index = findPartIndex(parts, count, partId);
                printf("Stock updated successfully. New Quantity: %d\n", parts[index].quantity);
                if (isReorderRequired(parts[index].quantity, parts[index].reorderLevel))
                {
                    printf("Alert: Stock is at or below reorder level (%d)!\n",
                           parts[index].reorderLevel);
                }
            }
            else
            {
                printf("Stock update failed. Part ID not found or insufficient stock.\n");
            }
            break;
        }

        case 4:
        {
            int openingStock;
            int closingStock;
            int consumed;

            printf("Enter Opening Stock: ");
            if (scanf("%d", &openingStock) != 1)
            {
                clearInputBuffer();
                printf("Invalid Opening Stock.\n");
                break;
            }
            clearInputBuffer();

            printf("Enter Closing Stock: ");
            if (scanf("%d", &closingStock) != 1)
            {
                clearInputBuffer();
                printf("Invalid Closing Stock.\n");
                break;
            }
            clearInputBuffer();

            consumed = calculateConsumption(openingStock, closingStock);
            if (consumed == -1)
            {
                printf("Invalid stock values. Ensure both are non-negative and Opening >= Closing.\n");
            }
            else
            {
                printf("Quantity Consumed: %d\n", consumed);
            }
            break;
        }

        case 5:
            displayReorderList(parts, count);
            break;

        case 6:
        {
            int i;
            double totalValue;

            if (count == 0)
            {
                printf("\nInventory is empty. Total Inventory Value: 0.00\n");
                break;
            }

            printf("\n--- Inventory Value Breakdown ---\n");
            for (i = 0; i < count; i++)
            {
                printf("Part ID: %d (%s) -> Value: %.2f\n",
                       parts[i].partId,
                       parts[i].partName,
                       calculatePartValue(parts[i].quantity, parts[i].unitPrice));
            }

            totalValue = calculateTotalInventoryValue(parts, count);
            printf("Total Inventory Value: %.2f\n", totalValue);
            break;
        }

        case 7:
            printf("Exiting program. Goodbye!\n");
            break;

        default:
            printf("Invalid choice. Please select a number from 1 to 7.\n");
            break;
        }
    } while (choice != 7);

    return 0;
}
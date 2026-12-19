#include <gtest/gtest.h>
#include <cstring>

extern "C"
{
    #include "inventory.h"
}

/* TC01: Adding a valid spare part stores all fields accurately */
TEST(InventoryTest, TC01AddValidSparePart)
{
    SparePart parts[MAX_PARTS];
    int count = 0;

    int result = addSparePart(parts, &count, 101, "Brake Pad", 25, 450.50, 10);

    EXPECT_EQ(1, result);
    EXPECT_EQ(1, count);
    EXPECT_EQ(101, parts[0].partId);
    EXPECT_EQ(0, std::strcmp("Brake Pad", parts[0].partName));
    EXPECT_EQ(25, parts[0].quantity);
    EXPECT_NEAR(450.50, parts[0].unitPrice, 0.001);
    EXPECT_EQ(10, parts[0].reorderLevel);
    EXPECT_EQ(0, findPartIndex(parts, count, 101));
}

/* TC02: Adding a duplicate part ID should fail */
TEST(InventoryTest, TC02AddDuplicatePartId)
{
    SparePart parts[MAX_PARTS];
    int count = 0;

    EXPECT_EQ(1, addSparePart(parts, &count, 101, "Brake Pad", 25, 450.50, 10));
    EXPECT_EQ(0, addSparePart(parts, &count, 101, "Clutch Plate", 10, 1200.00, 5));
    EXPECT_EQ(1, count);
}

/* TC03: Invalid inputs for addSparePart should be rejected */
TEST(InventoryTest, TC03AddInvalidInputs)
{
    SparePart parts[MAX_PARTS];
    int count = 0;

    EXPECT_EQ(0, addSparePart(parts, &count, 0, "Oil Filter", 10, 200.0, 5));
    EXPECT_EQ(0, addSparePart(parts, &count, -5, "Oil Filter", 10, 200.0, 5));
    EXPECT_EQ(0, addSparePart(parts, &count, 102, "", 10, 200.0, 5));
    EXPECT_EQ(0, addSparePart(parts, &count, 102, nullptr, 10, 200.0, 5));
    EXPECT_EQ(0, addSparePart(parts, &count, 102, "Oil Filter", -1, 200.0, 5));
    EXPECT_EQ(0, addSparePart(parts, &count, 102, "Oil Filter", 10, -20.0, 5));
    EXPECT_EQ(0, addSparePart(parts, &count, 102, "Oil Filter", 10, 200.0, -1));
    EXPECT_EQ(0, addSparePart(nullptr, &count, 102, "Oil Filter", 10, 200.0, 5));
    EXPECT_EQ(0, addSparePart(parts, nullptr, 102, "Oil Filter", 10, 200.0, 5));
    EXPECT_EQ(0, count);
}

/* TC04: Boundary test when inventory reaches MAX_PARTS */
TEST(InventoryTest, TC04AddWhenInventoryFull)
{
    SparePart parts[MAX_PARTS];
    int count = 0;

    for (int i = 1; i <= MAX_PARTS; i++)
    {
        EXPECT_EQ(1, addSparePart(parts, &count, i, "Generic Part", 5, 100.0, 2));
    }

    EXPECT_EQ(MAX_PARTS, count);
    EXPECT_EQ(0, addSparePart(parts, &count, MAX_PARTS + 1, "Extra Part", 5, 100.0, 2));
    EXPECT_EQ(MAX_PARTS, count);
}

/* TC05: Searching for existing, missing, and invalid parts */
TEST(InventoryTest, TC05FindPartIndex)
{
    SparePart parts[MAX_PARTS];
    int count = 0;

    addSparePart(parts, &count, 101, "Spark Plug", 40, 120.0, 10);
    addSparePart(parts, &count, 102, "Air Filter", 15, 350.0, 5);

    EXPECT_EQ(0, findPartIndex(parts, count, 101));
    EXPECT_EQ(1, findPartIndex(parts, count, 102));
    EXPECT_EQ(-1, findPartIndex(parts, count, 999));
    EXPECT_EQ(-1, findPartIndex(parts, 0, 101));
    EXPECT_EQ(-1, findPartIndex(nullptr, count, 101));
}

/* TC06: Normal and boundary cases for updating stock */
TEST(InventoryTest, TC06UpdateStockValid)
{
    SparePart parts[MAX_PARTS];
    int count = 0;

    addSparePart(parts, &count, 201, "Engine Belt", 20, 550.0, 5);

    EXPECT_EQ(1, updateStock(parts, count, 201, 15));
    EXPECT_EQ(35, parts[0].quantity);

    EXPECT_EQ(1, updateStock(parts, count, 201, -10));
    EXPECT_EQ(25, parts[0].quantity);

    /* Boundary: reducing stock exactly down to 0 */
    EXPECT_EQ(1, updateStock(parts, count, 201, -25));
    EXPECT_EQ(0, parts[0].quantity);
}

/* TC07: Invalid stock updates (underflow or missing part) */
TEST(InventoryTest, TC07UpdateStockInvalid)
{
    SparePart parts[MAX_PARTS];
    int count = 0;

    addSparePart(parts, &count, 201, "Engine Belt", 10, 550.0, 5);

    EXPECT_EQ(0, updateStock(parts, count, 201, -11));
    EXPECT_EQ(10, parts[0].quantity);

    EXPECT_EQ(0, updateStock(parts, count, 999, 5));
    EXPECT_EQ(0, updateStock(parts, 0, 201, 5));
    EXPECT_EQ(0, updateStock(nullptr, count, 201, 5));
}

/* TC08: Normal and boundary consumption calculations */
TEST(InventoryTest, TC08ConsumptionAnalysisValid)
{
    EXPECT_EQ(15, calculateConsumption(50, 35));
    EXPECT_EQ(0, calculateConsumption(50, 50));
    EXPECT_EQ(50, calculateConsumption(50, 0));
    EXPECT_EQ(0, calculateConsumption(0, 0));
}

/* TC09: Invalid consumption analysis inputs */
TEST(InventoryTest, TC09ConsumptionAnalysisInvalid)
{
    EXPECT_EQ(-1, calculateConsumption(30, 45));
    EXPECT_EQ(-1, calculateConsumption(-10, 5));
    EXPECT_EQ(-1, calculateConsumption(10, -5));
}

/* TC10: Boolean reorder checks (below, equal, above, invalid) */
TEST(InventoryTest, TC10ReorderConditions)
{
    EXPECT_TRUE(isReorderRequired(5, 10));
    EXPECT_TRUE(isReorderRequired(10, 10));
    EXPECT_TRUE(isReorderRequired(0, 5));
    EXPECT_TRUE(isReorderRequired(0, 0));

    EXPECT_FALSE(isReorderRequired(11, 10));
    EXPECT_FALSE(isReorderRequired(-1, 10));
    EXPECT_FALSE(isReorderRequired(5, -1));
}

/* TC11: Counting parts in inventory that require reorder */
TEST(InventoryTest, TC11CountReorderParts)
{
    SparePart parts[MAX_PARTS];
    int count = 0;

    EXPECT_EQ(0, countReorderParts(parts, count));

    addSparePart(parts, &count, 301, "Oil Filter", 5, 200.0, 10);
    addSparePart(parts, &count, 302, "Brake Disc", 10, 1500.0, 10);
    addSparePart(parts, &count, 303, "Headlight Bulb", 25, 300.0, 10);

    EXPECT_EQ(2, countReorderParts(parts, count));
    EXPECT_EQ(0, countReorderParts(nullptr, count));
}

/* TC12: Single part value and total inventory value calculations */
TEST(InventoryTest, TC12InventoryValueCalculations)
{
    SparePart parts[MAX_PARTS];
    int count = 0;

    /* 4 * 125.50 = 502.00 */
    EXPECT_NEAR(502.00, calculatePartValue(4, 125.50), 0.001);
    EXPECT_NEAR(0.00, calculatePartValue(0, 125.50), 0.001);
    EXPECT_NEAR(-1.0, calculatePartValue(-2, 100.0), 0.001);
    EXPECT_NEAR(-1.0, calculatePartValue(2, -100.0), 0.001);

    /* Empty inventory total is 0.00 */
    EXPECT_NEAR(0.00, calculateTotalInventoryValue(parts, count), 0.001);

    /* Part 1: 10 * 150.25 = 1502.50 */
    /* Part 2: 5 * 320.00  = 1600.00 */
    /* Part 3: 0 * 99.99   = 0.00    */
    /* Total               = 3102.50 */
    addSparePart(parts, &count, 401, "Coolant", 10, 150.25, 4);
    addSparePart(parts, &count, 402, "Battery", 5, 320.00, 2);
    addSparePart(parts, &count, 403, "Wiper Blade", 0, 99.99, 5);

    EXPECT_NEAR(3102.50, calculateTotalInventoryValue(parts, count), 0.001);
    EXPECT_NEAR(-1.0, calculateTotalInventoryValue(nullptr, count), 0.001);
}
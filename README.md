# Automotive Spare Parts Inventory, Consumption Analysis and Reorder Management System

A beginner-friendly C programming mini-project for managing automotive spare parts inventory, analyzing stock consumption, checking reorder levels, and calculating total inventory value, with unit tests written in C++ using Google Test.

## Project Structure

- `inventory.h` — Header file with `SparePart` structure, constants (`MAX_PARTS`, `MAX_NAME_LEN`), and function declarations.
- `inventory.c` — C implementation of all inventory, consumption, reorder, and valuation functions.
- `inventory_main.c` — Menu-driven console application (`main()`).
- `inventory_test.cpp` — 12 Google Test cases (`TC01`–`TC12`) testing normal, boundary, and invalid inputs.
- `Makefile` — Explicit build rules using `clang` and `clang++`.

## Features

1. **Add Spare Part:** Store Part ID, Part Name, Available Quantity, Unit Price, and Reorder Level (with duplicate ID and input validation).
2. **Display Inventory:** Print all spare parts in a formatted table with `OK` / `REORDER` status.
3. **Update Stock:** Increase or decrease stock for a given Part ID (prevents negative stock and alerts when stock reaches or drops below the reorder level).
4. **Consumption Analysis:** Calculate quantity consumed using `openingStock - closingStock`.
5. **Reorder Management:** List and count all spare parts whose available quantity is at or below their reorder level.
6. **Inventory Value:** Calculate each part's value (`quantity * unitPrice`) and the total inventory value.

## Prerequisites

### Ubuntu Linux
```bash
sudo apt update
sudo apt install clang build-essential libgtest-dev
```

### macOS (Apple Silicon with Homebrew)
Install Google Test if not already installed:
```bash
brew install googletest
```
Add Homebrew's include and library paths once to `~/.zshrc` so `make test` finds Google Test:
```bash
echo 'export CPATH=/opt/homebrew/include' >> ~/.zshrc
echo 'export LIBRARY_PATH=/opt/homebrew/lib' >> ~/.zshrc
source ~/.zshrc
```

## Build, Run, and Test

**Compile the application (`myapp`):**
```bash
make
```

**Run the application:**
```bash
./myapp
```

**Compile and run Google Test cases (`test_runner`):**
```bash
make test
```

**Clean generated build files:**
```bash
make clean
```

## Unit Tests (`inventory_test.cpp`)

| Test Case | Description |
| --- | --- |
| `TC01AddValidSparePart` | Verifies adding a valid spare part stores all fields accurately |
| `TC02AddDuplicatePartId` | Rejects adding a part with an existing Part ID |
| `TC03AddInvalidInputs` | Rejects invalid IDs, empty/null names, negative values, and null pointers |
| `TC04AddWhenInventoryFull` | Verifies behavior when inventory reaches `MAX_PARTS` (100) |
| `TC05FindPartIndex` | Tests searching for existing, missing, and invalid Part IDs |
| `TC06UpdateStockValid` | Tests increasing, decreasing, and zeroing stock |
| `TC07UpdateStockInvalid` | Rejects stock underflow, missing Part IDs, and invalid pointers |
| `TC08ConsumptionAnalysisValid` | Tests normal and boundary consumption calculations |
| `TC09ConsumptionAnalysisInvalid` | Rejects negative stocks and `closingStock > openingStock` |
| `TC10ReorderConditions` | Tests `isReorderRequired` below, equal to, above reorder level, and invalid inputs |
| `TC11CountReorderParts` | Counts parts at or below reorder level across an inventory array |
| `TC12InventoryValueCalculations` | Verifies single-part and total inventory value calculations |

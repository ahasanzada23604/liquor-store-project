# Liquor Store Management System

A simple command-line application written in C for managing a small liquor store inventory.

## Build and run

Compile the project with GCC:

```bash
gcc -Wall -Wextra -std=c99 main.c store.c input.c -o store
```

Start the interactive menu:

```bash
./store
```

## Features

- Add new items to the inventory.
- List all stored items.
- Edit or delete an item using its ID.
- Search items by an attribute.
- Filter items using multiple conditions.
- Sort items by an attribute.
- Display the number of stored items.
- Check user input before processing it.
- Save inventory data in `liquors.txt`.

## Command-line examples

The program also supports direct commands:

```bash
./store list
./store count
./store delete 3
./store sort 4
./store help
```

For sorting, the number selects the attribute. In the example above, `4` represents price.

## Stored item information

Each inventory item contains:

- ID
- Name
- Type
- Price
- Alcohol percentage
- Volume
- Quantity
- Supplier information (name, country, and phone number)

## Project files

| File | Purpose |
| --- | --- |
| `main.c` | Starts the program, displays the menu, and handles command-line arguments. |
| `store.c` | Contains inventory operations and file handling. |
| `store.h` | Defines the main data structures and store functions. |
| `input.c` | Reads and validates user input. |
| `input.h` | Declares the input functions. |

## Data storage

Inventory data is stored in `liquors.txt`. The file is used to keep the saved items between program runs.

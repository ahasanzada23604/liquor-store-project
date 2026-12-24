# Manual Testing Guide

This guide lists manual checks for the Liquor Store Management System. These are test instructions; run them on your own machine and record the actual results.

## 1. Compile the program

```bash
gcc -Wall -Wextra -std=c99 main.c store.c input.c -o store
```

The compiler should finish without errors. Review any warnings before testing.

## 2. Start the menu

```bash
./store
```

- Check that the menu is displayed.
- Enter `2` to list inventory.
- Enter `0` to exit.

## 3. Check command-line options

Run each command and check that it displays the expected kind of output:

```bash
./store list
./store count
./store sort 4
./store help
```

For `sort 4`, check that records are listed in price order. The help command is handled by the program's usage output for an unrecognized command.

## 4. Test inventory operations

Using the menu, try the following with sample data:

- Add an item and check that it appears in the list.
- Search for the item by one attribute.
- Filter using more than one condition.
- Edit one of its attributes and check the updated value.
- Delete the item after confirming the deletion.
- Sort the inventory by different attributes.

## 5. Check saved data

After adding an item, exit the program and start it again. List the inventory and check whether the item is still present in `liquors.txt`.

## 6. Check input validation

Try entering text where a number is requested, and try values outside the displayed limits. Confirm that the program asks for valid input rather than accepting an invalid value.

## Notes

- Use sample records while testing.
- Keep a backup of any inventory data you want to preserve.
- This guide does not claim that these checks have already been executed.

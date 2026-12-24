Liquor Store

This is the command line of my project 



    gcc -Wall -Wextra -std=c99 main.c store.c input.c -o store
    ./store



Features

Add, list, edit (by ID), delete (by ID)
 Search by any one attribute
 Filter by up to 10 conditions at once (equal / greater / less for numbers)
 Sort by any attribute (the new order is saved)
 Item count and input checking
  Data is saved to `liquors.txt`

Command-line arguments

    ./store list
    ./store count
    ./store delete 3
    ./store sort 4      (4 = price; run ./store help to see all numbers)

Item attributes

ID, name, type (enum), price, alcohol %, volume, quantity,
and supplier (nested struct: name, country, phone).

Files

main.c - menu and command-line arguments

store.h, store.c - data types, operations, file I/O

input.h, input.c - input validation

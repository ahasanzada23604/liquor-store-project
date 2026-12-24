#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "input.h"
#include "store.h"

/* Show the menu and run the selected store operation. */
static void run_menu(Store *store)
{
    int choice;

    do {
        printf("\nLiquor store (%d items)\n", store->count);
        printf("1.Add 2.List 3.Search 4.Filter 5.Edit 6.Delete 7.Sort 0.Exit\n");
        choice = read_int("Choice: ", 0, 7);

        switch (choice) {
        case 1: add_item(store); break;
        case 2: list_items(store); break;
        case 3: search_items(store, 1); break;
        case 4:
            search_items(store, read_int("How many conditions (1-10)? ", 1, FIELD_COUNT));
            break;
        case 5: edit_item(store, read_int("ID to edit: ", 1, 1000000)); break;
        case 6: delete_item(store, read_int("ID to delete: ", 1, 1000000)); break;
        case 7: sort_items(store, ask_field()); break;
        }
    } while (choice != 0);
}

/* Show the available command-line options. */
static void print_usage(const char *program)
{
    printf("Usage:\n");
    printf("  %s                 open the menu\n", program);
    printf("  %s list\n", program);
    printf("  %s count\n", program);
    printf("  %s delete <id>\n", program);
    printf("  %s sort <attribute 1-10>\n", program);
    print_fields();
}

/* Convert text to a positive number within the given limit. */
static int parse_number(const char *text, int max)
{
    char *end;
    long value = strtol(text, &end, 10);

    if (end == text || *end != '\0' || value < 1 || value > max)
        return 0;
    return (int)value;
}

/* Handle commands entered as command-line arguments. */
static void run_command(Store *store, int argc, char *argv[])
{
    int number;

    if (argc == 2 && (strcmp(argv[1], "help") == 0 || strcmp(argv[1], "--help") == 0)) {
        print_usage(argv[0]);
    } else if (argc == 2 && strcmp(argv[1], "list") == 0) {
        list_items(store);
    } else if (argc == 2 && strcmp(argv[1], "count") == 0) {
        printf("Total items: %d\n", store->count);
    } else if (argc == 3 && strcmp(argv[1], "delete") == 0
               && (number = parse_number(argv[2], 1000000)) != 0) {
        delete_item(store, number);
    } else if (argc == 3 && strcmp(argv[1], "sort") == 0
               && (number = parse_number(argv[2], FIELD_COUNT)) != 0) {
        sort_items(store, (Field)number);
    } else {
        print_usage(argv[0]);
    }
}

/* Load the data, run the requested action, and release memory. */
int main(int argc, char *argv[])
{
    Store store;

    load_store(&store);
    if (argc == 1)
        run_menu(&store);
    else
        run_command(&store, argc, argv);
    free_store(&store);
    return 0;
}

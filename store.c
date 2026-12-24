#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "input.h"
#include "store.h"

static const char *type_names[] = { "", "Whiskey", "Vodka", "Wine", "Beer", "Rum", "Gin" };

static const char *field_names[] = {
    "", "ID", "Name", "Type", "Price", "Alcohol %", "Volume (ml)",
    "Quantity", "Supplier name", "Supplier country", "Supplier phone"
};

/* Add an item to the array, growing it when there is no free space. */
static void append(Store *store, Liquor item)
{
    Liquor *bigger;

    if (store->count == store->capacity) {
        store->capacity = store->capacity * 2 + 4;
        /* Use a temporary pointer so the old array is not lost on failure. */
        bigger = realloc(store->items, store->capacity * sizeof(Liquor));
        if (bigger == NULL) {
            printf("Out of memory.\n");
            free(store->items);
            exit(1);
        }
        store->items = bigger;
    }
    store->items[store->count] = item;
    store->count++;
}

/* Read saved liquor records from the data file into memory. */
void load_store(Store *store)
{
    FILE *file = fopen(DATA_FILE, "r");
    char line[300];
    Liquor item;
    int type;

    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
    if (file == NULL)
        return;

    while (fgets(line, sizeof(line), file) != NULL) {
        if (sscanf(line, "%d|%30[^|]|%d|%lf|%lf|%d|%d|%30[^|]|%30[^|]|%30[^\r\n]",
                   &item.id, item.name, &type, &item.price, &item.alcohol,
                   &item.volume, &item.quantity, item.supplier.name,
                   item.supplier.country, item.supplier.phone) != FIELD_COUNT
            || type < WHISKEY || type > GIN) {
            printf("Error: %s is damaged.\n", DATA_FILE);
            fclose(file);
            free_store(store);
            exit(1);
        }
        item.type = (LiquorType)type;
        append(store, item);
    }
    fclose(file);
}

/* Write all current records back to the data file. */
void save_store(const Store *store)
{
    FILE *file = fopen(DATA_FILE, "w");
    const Liquor *p;
    int i;

    if (file == NULL) {
        printf("Error: could not save the data.\n");
        return;
    }
    for (i = 0; i < store->count; i++) {
        p = &store->items[i];
        fprintf(file, "%d|%s|%d|%.2f|%.2f|%d|%d|%s|%s|%s\n",
                p->id, p->name, p->type, p->price, p->alcohol, p->volume,
                p->quantity, p->supplier.name, p->supplier.country,
                p->supplier.phone);
    }
    if (fclose(file) != 0)
        printf("Error: could not finish saving the data.\\n");
}

/* Release the item array and reset the store fields. */
void free_store(Store *store)
{
    free(store->items);
    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
}

void print_fields(void)
{
    int i;

    for (i = 1; i <= FIELD_COUNT; i++)
        printf("  %d. %s\n", i, field_names[i]);
}

Field ask_field(void)
{
    print_fields();
    return (Field)read_int("Choose attribute: ", 1, FIELD_COUNT);
}

/* Read the value for the selected field from the user. */
static void read_field(Liquor *item, Field field)
{
    switch (field) {
    case F_ID:       item->id = read_int("ID: ", 1, 1000000); break;
    case F_NAME:     read_text("Name: ", item->name, TEXT_SIZE); break;
    case F_TYPE:
        printf("1.Whiskey 2.Vodka 3.Wine 4.Beer 5.Rum 6.Gin\n");
        item->type = (LiquorType)read_int("Type: ", WHISKEY, GIN);
        break;
    case F_PRICE:    item->price = read_double("Price: ", 0, 100000); break;
    case F_ALCOHOL:  item->alcohol = read_double("Alcohol %: ", 0, 100); break;
    case F_VOLUME:   item->volume = read_int("Volume (ml): ", 1, 100000); break;
    case F_QUANTITY: item->quantity = read_int("Quantity: ", 0, 1000000); break;
    case F_SUP_NAME:
        read_text("Supplier name: ", item->supplier.name, TEXT_SIZE);
        break;
    case F_SUP_COUNTRY:
        read_text("Supplier country: ", item->supplier.country, TEXT_SIZE);
        break;
    case F_SUP_PHONE:
        read_phone("Supplier phone: ", item->supplier.phone, TEXT_SIZE);
        break;
    }
}

/* Compare two strings without treating letter case as different. */
static int compare_text(const char *a, const char *b)
{
    while (*a != '\0' && tolower((unsigned char)*a) == tolower((unsigned char)*b)) {
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

/* Return whether the first number is smaller, equal, or greater. */
static int compare_number(double a, double b)
{
    if (a > b)
        return 1;
    if (a < b)
        return -1;
    return 0;
}

/* Compare two liquor records using the selected field. */
static int compare(const Liquor *a, const Liquor *b, Field field)
{
    switch (field) {
    case F_ID:          return compare_number(a->id, b->id);
    case F_NAME:        return compare_text(a->name, b->name);
    case F_TYPE:        return compare_number(a->type, b->type);
    case F_PRICE:       return compare_number(a->price, b->price);
    case F_ALCOHOL:     return compare_number(a->alcohol, b->alcohol);
    case F_VOLUME:      return compare_number(a->volume, b->volume);
    case F_QUANTITY:    return compare_number(a->quantity, b->quantity);
    case F_SUP_NAME:    return compare_text(a->supplier.name, b->supplier.name);
    case F_SUP_COUNTRY: return compare_text(a->supplier.country, b->supplier.country);
    case F_SUP_PHONE:   return compare_text(a->supplier.phone, b->supplier.phone);
    }
    return 0;
}

static void print_item(const Liquor *p)
{
    printf("[%d] %s | %s | price %.2f | %.2f%% | %d ml | qty %d\n",
           p->id, p->name, type_names[p->type], p->price, p->alcohol,
           p->volume, p->quantity);
    printf("     Supplier: %s, %s, %s\n",
           p->supplier.name, p->supplier.country, p->supplier.phone);
}

/* Find an item by ID and return its array position, or -1. */
static int find_by_id(const Store *store, int id)
{
    int i;

    for (i = 0; i < store->count; i++) {
        if (store->items[i].id == id)
            return i;
    }
    return -1;
}

/* Collect a new record, add it to the array, and save the file. */
void add_item(Store *store)
{
    Liquor item;
    int field, i;

    item.id = 1;
    for (i = 0; i < store->count; i++) {
        if (store->items[i].id >= item.id)
            item.id = store->items[i].id + 1;
    }
    for (field = F_NAME; field <= F_SUP_PHONE; field++)
        read_field(&item, (Field)field);

    append(store, item);
    save_store(store);
    printf("Added with ID %d.\n", item.id);
}

/* Print every item currently stored. */
void list_items(const Store *store)
{
    int i;

    for (i = 0; i < store->count; i++)
        print_item(&store->items[i]);
    printf("Total items: %d\n", store->count);
}

/* Ask for search conditions and print records that match them. */
void search_items(const Store *store, int conditions)
{
    Liquor wanted[FIELD_COUNT];
    Field fields[FIELD_COUNT];
    int ops[FIELD_COUNT];
    int i, j, result, match, found = 0;

    for (j = 0; j < conditions; j++) {
        printf("\nCondition %d\n", j + 1);
        fields[j] = ask_field();
        ops[j] = 1;

        if (fields[j] == F_ID || (fields[j] >= F_PRICE && fields[j] <= F_QUANTITY))
            ops[j] = read_int("1. Equal  2. Greater than  3. Less than: ", 1, 3);
        read_field(&wanted[j], fields[j]);
    }

    for (i = 0; i < store->count; i++) {
        match = 1;
        for (j = 0; j < conditions; j++) {
            result = compare(&store->items[i], &wanted[j], fields[j]);
            if ((ops[j] == 1 && result != 0) || (ops[j] == 2 && result <= 0)
                || (ops[j] == 3 && result >= 0))
                match = 0;
        }
        if (match) {
            print_item(&store->items[i]);
            found++;
        }
    }
    printf("Found: %d\n", found);
}

/* Find an item by ID and change one of its fields. */
void edit_item(Store *store, int id)
{
    int position = find_by_id(store, id);
    Field field;

    if (position == -1) {
        printf("No item with ID %d.\n", id);
        return;
    }
    print_item(&store->items[position]);
    field = ask_field();
    if (field == F_ID) {
        printf("ID cannot be changed.\n");
        return;
    }
    read_field(&store->items[position], field);
    save_store(store);
    printf("Updated.\n");
}

/* Remove the selected item and shift later records one place left. */
void delete_item(Store *store, int id)
{
    int i = find_by_id(store, id);

    if (i == -1) {
        printf("No item with ID %d.\n", id);
        return;
    }
    print_item(&store->items[i]);
    if (read_int("Delete it? 1. Yes  0. No: ", 0, 1) == 0)
        return;

    /* Fill the removed item's position with each following record. */
    for (; i < store->count - 1; i++)
        store->items[i] = store->items[i + 1];
    store->count--;
    save_store(store);
    printf("Deleted.\n");
}

/* Sort records by the selected field using bubble sort. */
void sort_items(Store *store, Field field)
{
    Liquor temp;
    int i, j;

    for (i = 0; i < store->count - 1; i++) {
        for (j = 0; j < store->count - 1 - i; j++) {
            /* Swap neighboring records when they are in the wrong order. */
            if (compare(&store->items[j], &store->items[j + 1], field) > 0) {
                temp = store->items[j];
                store->items[j] = store->items[j + 1];
                store->items[j + 1] = temp;
            }
        }
    }
    save_store(store);
    list_items(store);
}

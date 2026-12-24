/* Data types, constants, and function declarations for the store. */
#ifndef STORE_H
#define STORE_H

#define TEXT_SIZE 31
#define FIELD_COUNT 10
#define DATA_FILE "liquors.txt"

/* Available liquor categories. */
typedef enum { WHISKEY = 1, VODKA, WINE, BEER, RUM, GIN } LiquorType;

/* Identifies which attribute is being read, searched, or sorted. */
typedef enum {
    F_ID = 1, F_NAME, F_TYPE, F_PRICE, F_ALCOHOL, F_VOLUME,
    F_QUANTITY, F_SUP_NAME, F_SUP_COUNTRY, F_SUP_PHONE
} Field;

/* Supplier details saved with each liquor record. */
typedef struct {
    char name[TEXT_SIZE];
    char country[TEXT_SIZE];
    char phone[TEXT_SIZE];
} Supplier;

/* All information stored for one liquor product. */
typedef struct {
    int id;
    char name[TEXT_SIZE];
    LiquorType type;
    double price;
    double alcohol;
    int volume;
    int quantity;
    Supplier supplier;
} Liquor;

/* Dynamic array of liquor records and its current size/capacity. */
typedef struct {
    Liquor *items;
    int count;
    int capacity;
} Store;

void load_store(Store *store);
void save_store(const Store *store);
void free_store(Store *store);

void add_item(Store *store);
void list_items(const Store *store);
void search_items(const Store *store, int conditions);
void edit_item(Store *store, int id);
void delete_item(Store *store, int id);
void sort_items(Store *store, Field field);

void print_fields(void);
Field ask_field(void);

#endif

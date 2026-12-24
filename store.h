#ifndef STORE_H
#define STORE_H

#define TEXT_SIZE 31
#define FIELD_COUNT 10
#define DATA_FILE "liquors.txt"

typedef enum { WHISKEY = 1, VODKA, WINE, BEER, RUM, GIN } LiquorType;

typedef enum {
    F_ID = 1, F_NAME, F_TYPE, F_PRICE, F_ALCOHOL, F_VOLUME,
    F_QUANTITY, F_SUP_NAME, F_SUP_COUNTRY, F_SUP_PHONE
} Field;

typedef struct {
    char name[TEXT_SIZE];
    char country[TEXT_SIZE];
    char phone[TEXT_SIZE];
} Supplier;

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

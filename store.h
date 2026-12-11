#ifndef STORE_H
#define STORE_H


#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct Batch {
    int batch_id;
    int quantity;
    int unit_cost;

    struct Batch *next;
} Batch;

typedef struct Product {
    char id[16];
    char name[32];
    int price;

    Batch *batch_head;
    Batch *batch_tail;

    struct Product *next;
} Product;



typedef struct Promotion {
    int active;
    char product_a[16];
    char product_b[16];
    int quantity;
    int percent;

} Promotion;

typedef struct Cart Cart;
typedef struct CartItem CartItem;

typedef struct Cart {
    char cart_id[16];
    CartItem *item_head;
    Cart *next;

} Cart;

typedef struct CartItem {
    char product_id[16];
    int quantity;
    CartItem *next;
} CartItem;
typedef struct Store {
    Product *product_head;
    Promotion promotion;
    Cart *cart_head;
    int revenue;
    int cogs;
    int gift_cost;
    int next_batch_id;
    int robbery_loss;
} Store;
int add_batch(Product *product, int batch_id,
    int quantity, int unit_cost);
int add_cart_item(Cart *cart, char *product_id, int quantity);
Product *create_product(char *id, char *name);

void append_product(Product **head, Product *new_product);

void init_store(Store *store);
void free_products(Product *product);
void free_store(Store *store);
void free_carts(Cart *cart);
void free_cart(Cart *cart);
void remove_cart(Store *store,char *cart_id);
Cart *create_cart(Store *store, char *cart_id);
Cart *find_cart(Store *store, char *cart_id);
Product *find_product(Product *head, char *id);

int get_cart_item_quantity(Cart *cart, char *product_id);
int get_product_stock(Product *product);
int deduct_stock(Product *product, int quantity, int *total_cost);
int process_add(Store *store, char *cart_id, char *product_id, int quantity, int *total_quantity);
int process_cart(Store *store, char *cart_id);
int process_price(Store *store, char *product_id, int price);
int process_promotion(Store *store, char *product_a, int quantity, char *product_b, int percent);
int process_import(Store *store, char* filename, int *import_count);
int process_query(Store *store, char *product_id);
int get_product_stock_value(Product *product);
int check_cart(Store *store, Cart *cart, char *error_product_id);
int check_checkout(Store *store, char *cart_id);
int process_checkout(Store *store, char *cart_id);
int process_report(Store *store);
int process_save(Store *store, char *filename);
int process_load(Store *store, char *filename);

int process_stock(Store *store);
int process_robbery(Store *store);
#endif
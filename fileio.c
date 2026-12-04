#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

int process_load(Store *store, char *filename){
    if(store == NULL || filename == NULL){
        return -1;
    }
    FILE *fp = fopen(filename, "r");
    if(fp == NULL){
        return 0;
    }
    free_products(store->product_head);
    free_carts(store->cart_head);

    store->product_head = NULL;
    store->cart_head = NULL;
    char line[129];
    int product_count;
    // 1. NEXT_BATCH
    fgets(line, sizeof(line), fp);
    sscanf(line, "NEXT_BATCH %d", &store->next_batch_id);
    // 2. PRODUCTS
    fgets(line, sizeof(line), fp);
    sscanf(line, "PRODUCTS %d", &product_count);
    for(int i = 0; i < product_count; i++){
        char id[16];
        char name[32];
        int price;
        fgets(line, sizeof(line), fp);
        sscanf(line, "%15s %d", id, &price);
        fgets(name, sizeof(name), fp);
        name[strcspn(name, "\n")] = '\0';
        Product *new_product = create_product(id, name);
        if(new_product == NULL){
            fclose(fp);
            return -1;
        }
        new_product->price = price;
        append_product(&store->product_head, new_product);
    }
    // 3. PROMO
    int promo_count;
    fgets(line, sizeof(line), fp);
    sscanf(line, "PROMO %d", &promo_count);
    if(promo_count == 1){
        fgets(line, sizeof(line), fp);
        sscanf(line, "%15s %d %15s %d",
            store->promotion.product_a,
            &store->promotion.quantity,
            store->promotion.product_b,
            &store->promotion.percent);
        store->promotion.active = 1;
    }else{
        store->promotion.active = 0;
    }    
    // 4. TOTALS
    fgets(line, sizeof(line), fp);

    sscanf(line, "TOTALS %d %d %d",
        &store->revenue,
        &store->cogs,
        &store->gift_cost);
    // 5. BATCHES
    int batch_count;

    fgets(line, sizeof(line), fp);
    sscanf(line, "BATCHES %d", &batch_count);

    for(int i = 0; i < batch_count; i++){
        char product_id[16];
        int batch_id, quantity, unit_cost;

        fgets(line, sizeof(line), fp);

        sscanf(line, "%15s %d %d %d",
            product_id,
            &batch_id,
            &quantity,
            &unit_cost);

        Product *product = find_product(store->product_head, product_id);

        if(product == NULL ||
        add_batch(product, batch_id, quantity, unit_cost) == 0){
            fclose(fp);
            return -1;
        }
    }
        fclose(fp);
        return 1;
    }

int process_save(Store *store, char *filename){
    if(store == NULL || filename == NULL){
        return -1;
    }
    FILE *fp = fopen(filename, "w");
    if(fp == NULL){
        return 0;
    }
    // 1. NEXT_BATCH
    fprintf(fp, "NEXT_BATCH %d\n", store->next_batch_id);
    // 2. PRODUCTS
    int product_count = 0;
    Product *current = store->product_head;
    while(current != NULL){
        product_count++;
        current = current->next;
    }
    fprintf(fp, "PRODUCTS %d\n", product_count);
    // 寫入商品資料
    current = store->product_head;
    while(current != NULL){
        fprintf(fp, "%s %d\n", current->id, current->price);
        fprintf(fp, "%s\n", current->name);
        current = current->next;
    }
    // 3. PROMO
    if(store->promotion.active){
        fprintf(fp, "PROMO 1\n");
        fprintf(fp, "%s %d %s %d\n",
                store->promotion.product_a,
                store->promotion.quantity,
                store->promotion.product_b,
                store->promotion.percent);
    }else{
        fprintf(fp, "PROMO 0\n");
    }

    // 4. TOTALS
    fprintf(fp, "TOTALS %d %d %d\n",
            store->revenue,
            store->cogs,
            store->gift_cost);

    // 5. BATCHES
    int batch_count = 0;
    Product *p = store->product_head;

    // 計算剩餘 Batch 數量
    while(p != NULL){
        Batch *b = p->batch_head;

        while(b != NULL){
            batch_count++;
            b = b->next;
        }

        p = p->next;
    }
    fprintf(fp, "BATCHES %d\n", batch_count);
    // 寫入 Batch 資料
    p = store->product_head;
    while(p != NULL){
        Batch *b = p->batch_head;
        while(b != NULL){
            fprintf(fp, "%s %d %d %d\n",
                    p->id,
                    b->batch_id,
                    b->quantity,
                    b->unit_cost);
            b = b->next;
        }
        p = p->next;
    }
    fclose(fp);
    return 1;
}
int process_import(Store *store, char* filename, int *import_count){
    if(store == NULL || filename == NULL || import_count == NULL){
        return -1;
    }
    *import_count = 0;
    FILE *fp = fopen(filename, "r");
    if(fp == NULL){
        return 0;
    }
    char line[129];
    while(fgets(line,sizeof(line),fp)!=NULL){
        line[strcspn(line,"\n")] = '\0';
        char *p1 = strstr(line,"###");
        if(p1 == NULL) {
            fclose(fp);
            return -2;
        }
        *p1 = '\0';
        char *p2 = strstr(p1+3,"@@@");
        if(p2 == NULL){
            fclose(fp);
            return -2; 
        } 
        *p2 = '\0';
        char *p3 = strstr(p2+3,"&&&");
        if(p3 == NULL){
            fclose(fp);
            return -2;
        }
        *p3 = '\0';
        char *product_id = line;
        char *product_name = p1+3;
        int quantity = atoi(p2+3);
        int unit_cost = atoi(p3+3);

        Product *product = find_product(store->product_head,product_id);
        if(product == NULL){
            Product *new_product = create_product(product_id,product_name);
            if(new_product == NULL){
                fclose(fp);
                return -2;
            }else{
                append_product(&store->product_head, new_product);
                product = new_product;

            }
        }
        if(add_batch(product, store->next_batch_id, quantity,unit_cost)==0){
            fclose(fp);
            return -2;
        }
        store->next_batch_id++;
        (*import_count)++;
        

    }
    //讀取內容
    fclose(fp);
    return 1;
}
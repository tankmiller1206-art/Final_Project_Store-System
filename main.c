#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"


int main(){
    Store store;
    init_store(&store);

    char line[130];

    while(fgets(line, sizeof(line), stdin) != NULL){

        // 移除換行符號
        line[strcspn(line,"\n")] = '\0';
        char command[20];// 解析指令
        sscanf(line, "%s", command);
        if(strcmp(command, "IMPORT") == 0){
            // TODO
            char filename[100];
            int import_count =0;
            sscanf(line, "%*s %99s", filename);
            int result = process_import(&store, filename, &import_count);
            if(result == 1){
                printf("OK IMPORT %d\n", import_count);
            }
            else if(result == 0){
                printf("ERR FILE_OPEN\n");
            }
        }
        else if(strcmp(command, "PRICE") == 0){
            // TODO
            int price;
            char id[16];
            sscanf(line,"%*s %15s %d",id,&price);
            int result = process_price(&store, id, price);
            if(result==1){
                printf("OK PRICE %s %d\n", id, price);
            }else if(result==0){
                printf("ERR NO_PRODUCT\n");
            }

        }
        else if(strcmp(command, "CART") == 0){
            char cart_id[16];
            sscanf(line, "%*s %15s", cart_id);
            int result = process_cart(&store, cart_id);
            if(result == 1){
                printf("OK CART %s\n", cart_id);
            }
        }
        else if(strcmp(command, "ADD") == 0){
        char cart_id[16];
        char product_id[16];
        int quantity;
        int total_quantity = 0;

        sscanf(line, "%*s %15s %15s %d",
            cart_id, product_id, &quantity);

        int result = process_add(
            &store, cart_id, product_id, quantity, &total_quantity
        );

        if(result == 1){
            printf("OK ADD %s %s %d\n",
                cart_id, product_id, total_quantity);
        }
        else if(result == 0){
            printf("ERR NO_CART\n");
        }
        else if(result == -1){
            printf("ERR NO_PRODUCT\n");
        }
        }
        else if(strcmp(command, "CHECKOUT") == 0){
        char cart_id[16];
        sscanf(line, "%*s %15s", cart_id);
        process_checkout(&store, cart_id);
        }
        else if(strcmp(command, "QUERY") == 0){
        char product_id[16];
        sscanf(line, "%*s %15s", product_id);
        process_query(&store, product_id);
        }
        else if(strcmp(command, "REPORT") == 0){
        process_report(&store);
        }
        else if(strcmp(command, "SAVE") == 0){
        char filename[100];

        sscanf(line, "%*s %99s", filename);

        int result = process_save(&store, filename);

        if(result == 1){
            printf("OK SAVE\n");
        }
        else if(result == 0){
            printf("ERR FILE_OPEN\n");
        }
        }
        else if(strcmp(command, "QUIT") == 0){
        printf("BYE\n");
        free_store(&store);
        return 0;
        }
        else if(strcmp(command, "LOAD") == 0){
        char filename[100];

        sscanf(line, "%*s %99s", filename);

        int result = process_load(&store, filename);

        if(result == 1){
            printf("OK LOAD\n");
        }
        else if(result == 0){
            printf("ERR FILE_OPEN\n");
        }
        }
        else if(strcmp(command, "PROMO") == 0){
        char product_a[16], product_b[16];
        int quantity, percent;

        sscanf(line, "%*s %15s %d %15s %d",
            product_a, &quantity, product_b, &percent);

        int result = process_promotion(
            &store, product_a, quantity, product_b, percent
        );

        if(result == 1){
            printf("OK PROMO\n");
        }
        }
        else if(strcmp(command, "STOCK") == 0){
    process_stock(&store);
}
        else if(strcmp(command, "ROBBERY") == 0){
    process_robbery(&store);
}
        // 根據指令呼叫對應函式

    }

    free_store(&store);

    return 0;
}
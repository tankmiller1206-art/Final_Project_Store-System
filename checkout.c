#include <stdio.h>
#include <string.h>
#include "store.h"

int process_checkout(Store *store, char *cart_id){
    if(store == NULL || cart_id == NULL){
        return -2;
    }
    Cart *cart = find_cart(store, cart_id);

    if(cart == NULL){
        printf("ERR NO_CART\n");
        return 0;
    }
    char error_product_id[16];
    int status = check_cart(store, cart, error_product_id);
    if(status == 0){
        printf("ERR NO_PRICE\n");
        remove_cart(store, cart_id);
        return 0;
    }

    if(status == -1){
        printf("ERR INSUFFICIENT %s\n", error_product_id);
        remove_cart(store, cart_id);
        return 0;
    }
    int promo_applies = 0;

    if(store->promotion.active &&
    get_cart_item_quantity(cart, store->promotion.product_a)
    >= store->promotion.quantity){
        promo_applies = 1;
    }
    int total = 0;

    printf("RECEIPT %s\n", cart_id);

    Product *product = store->product_head;

    while(product != NULL){

        int quantity = get_cart_item_quantity(cart, product->id);

        if(quantity > 0){

            int percent = 100;

            if(promo_applies &&
            strcmp(product->id, store->promotion.product_b) == 0){
                percent = store->promotion.percent;
            }

            int subtotal = (product->price * quantity * percent + 50) / 100;

            total += subtotal;

            if(percent == 100){
                printf("  %s x%d @%d = %d\n",
                    product->id, quantity, product->price, subtotal);
            }else{
                printf("  %s x%d @%d *%d%% = %d\n",
                    product->id, quantity, product->price,
                    percent, subtotal);
            }
        }

        product = product->next;
    }

    printf("TOTAL %d\n", total);
    int cost = 0;

    product = store->product_head;

    while(product != NULL){

        int quantity = get_cart_item_quantity(cart, product->id);

        if(quantity > 0){
            int line_cost = 0;
            // 呼叫 deduct_stock()
            deduct_stock(product, quantity,&line_cost);
            // 將 line_cost 累加到 cost
            cost+=line_cost;
        }

        product = product->next;
    }
    printf("COST %d\n", cost);
    int gift_count = total / 1000;
    int given_gifts = 0;
    int gift_cost = 0;

    while(given_gifts < gift_count){

        Product *best_product = NULL;
        int min_difference = 0;

        // 尋找最適合的贈品
        product = store->product_head;

        while(product != NULL){

            // 必須有設定售價，而且還有庫存
            if(product->price != -1 &&
            product->batch_head != NULL){

                int difference =
                    product->price - product->batch_head->unit_cost;

                if(best_product == NULL ||
                difference < min_difference){

                    best_product = product;
                    min_difference = difference;
                }
            }

            product = product->next;
        }

        // 沒有任何商品可以當贈品
        if(best_product == NULL){
            break;
        }

        // 從最舊批次取出一個商品
        int line_cost = 0;

        deduct_stock(best_product, 1, &line_cost);

        gift_cost += line_cost;
        given_gifts++;

        printf("GIFT %s @%d\n",
            best_product->id, line_cost);
    }

    // 沒有送出任何贈品
    if(given_gifts == 0){
        printf("GIFT none\n");
    }

    // 贈品數量不足
    if(given_gifts < gift_count){
        printf("GIFT_SHORT %d\n",
            gift_count - given_gifts);
    }
    store->revenue += total;
    store->cogs += cost;
    store->gift_cost += gift_cost;

    printf("PROFIT %d\n", total - cost - gift_cost);

    remove_cart(store, cart_id);

    return 1;
}
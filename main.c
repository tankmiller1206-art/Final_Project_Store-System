
#include <stdio.h>
#include <stdlib.h>
#include "store.h"

int main(){

    Store store;
    init_store(&store);

    // 建立商品 P001
    Product *p1 = create_product("P001", "Coffee Beans");
    append_product(&store.product_head, p1);

    add_batch(p1, store.next_batch_id++, 2, 100);
    add_batch(p1, store.next_batch_id++, 4, 120);

    // 建立商品 P002
    Product *p2 = create_product("P002", "Mug");
    append_product(&store.product_head, p2);

    add_batch(p2, store.next_batch_id++, 4, 150);

    // 設定售價
    process_price(&store, "P001", 300);
    process_price(&store, "P002", 250);

    // 設定促銷：P001 買滿 3 個，P002 打 8 折
    process_promotion(&store, "P001", 3, "P002", 80);

    // 建立購物車
    create_cart(&store, "C1");

    add_cart_item(find_cart(&store, "C1"), "P001", 3);
    add_cart_item(find_cart(&store, "C1"), "P002", 1);

    // 結帳
    process_checkout(&store, "C1");

    // 檢查剩餘庫存與累積金額
    process_report(&store);

    // 釋放記憶體
    free_store(&store);

    return 0;
}

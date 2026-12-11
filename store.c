#include "store.h"

int add_batch(Product *product, int batch_id,
                int quantity, int unit_cost)
{
    Batch *new_batch = malloc(sizeof(Batch));
    if(product == NULL || batch_id <= 0 || quantity <= 0 ||
       unit_cost <= 0 || new_batch==NULL){
        return 0;
    }
    new_batch -> batch_id = batch_id;
    new_batch -> quantity = quantity;
    new_batch -> unit_cost = unit_cost;
    new_batch -> next = NULL;

    if(product -> batch_head == NULL){ //原本沒有任何batch
        product -> batch_head = new_batch;
        product -> batch_tail = new_batch;
    }else{
        product -> batch_tail -> next = new_batch;
        product -> batch_tail = new_batch;
    }
    return 1;

                }
int add_cart_item(Cart *cart, char *product_id, int quantity){
    if(cart == NULL || product_id == NULL || quantity <= 0){
        return 0;
    }

    CartItem *current = cart->item_head;

    while(current != NULL){
        if(strcmp(current->product_id, product_id) == 0){
            if(current->quantity + quantity > 1000){
                return 0;
            }

            current->quantity += quantity;
            return 1;
        }
        current = current->next;
    }

    if(quantity > 1000){
        return 0;
    }

    CartItem *new_cartitem = malloc(sizeof(CartItem));

    if(new_cartitem == NULL){
        return 0;
    }

    strcpy(new_cartitem->product_id, product_id);
    new_cartitem->quantity = quantity;
    new_cartitem->next = NULL;

    if(cart->item_head == NULL){
        cart->item_head = new_cartitem;
    }else{
        current = cart->item_head;

        while(current->next != NULL){
            current = current->next;
        }

        current->next = new_cartitem;
    }

    return 1;
}
Product *create_product(char *id, char *name)
{
    Product *new_product = malloc(sizeof(Product));

    if(new_product == NULL){
        return NULL;
    }
    strcpy(new_product -> id,id);
    strcpy(new_product -> name, name);
    new_product -> batch_head = NULL;
    new_product -> batch_tail = NULL;
    new_product -> price = -1;
    new_product -> next = NULL;
    return new_product;

}

void append_product(Product **head, Product *new_product)
{
    if(head == NULL || new_product == NULL){
        return;
    }

    Product *current = *head;
    Product *previous = NULL;
    while(current != NULL &&
          strcmp(current->id,new_product->id)<0){
            previous = current;
        current = current -> next;
    }
    new_product->next = current;

    if(previous == NULL){
        *head = new_product;
    }else{
        previous->next = new_product;
    }
}

Product *find_product(Product *head, char *id)
{
    Product *current = head;
    while(current != NULL){
        if(strcmp(current -> id, id) == 0){ //strcmp==0 代表字串內容相同
            return current;
        }
        current = current -> next;
    }
    return NULL;
}

int deduct_stock(Product *product, int quantity, int *total_cost){
    if(product == NULL || quantity <=0 || total_cost == NULL){
        return 0;
    }
    *total_cost=0;
    //計算庫存
    int total=0;
    Batch *current = product->batch_head;

    while(current != NULL){
        total += current->quantity;
        current = current->next;
    }
    //庫存不足 不扣除任何庫存
    if(total<quantity){
        return 0;
    }

    //按照FIFO扣除庫存
    current = product -> batch_head;
    while(quantity>0){ 
        if(current->quantity<=quantity){//扣除全部
            *total_cost += current->quantity * current->unit_cost;
            quantity -= current->quantity;
            Batch *temp = current;
            current = current->next;
            free(temp);
            product->batch_head = current;

        }else{
            //扣除部分
            *total_cost += quantity * current->unit_cost;
            current->quantity -=quantity;
            quantity = 0;
        }
    }
    if(product->batch_head == NULL){
        product->batch_tail = NULL;
    }
    return 1;
}
int get_cart_item_quantity(Cart *cart, char *product_id){
    if(cart == NULL || product_id == NULL){
        return 0;
    }
    CartItem *current = cart->item_head;
    while(current != NULL){
        if(strcmp(current->product_id, product_id)==0){
            return current->quantity;
        }
        current = current->next;
    }
    return 0;
}

int process_add(Store *store, char *cart_id, char *product_id, int quantity, int *total_quantity){
    if(store == NULL || cart_id == NULL || product_id == NULL || quantity<=0 || total_quantity == NULL){ //傳入參數不正確
        return -2; 
    }
    Cart *cart = find_cart(store, cart_id);
    if(cart==NULL){ //cart不存在或名稱錯誤
        return 0; 
    }
    Product *product = find_product(store->product_head, product_id);
    if(product == NULL){ //商品不存在或名稱錯誤
        return -1;
    }
    int total = 0;
    CartItem *current = cart->item_head;

    while(current != NULL){
        total += current->quantity;
        current = current->next;
    }

    if(total + quantity > 1000){
        return -2;
    }
    if(!add_cart_item(cart, product_id, quantity)){
    return -2;
    }
    *total_quantity = get_cart_item_quantity(cart, product_id);
    return 1; //執行成功

}

int process_cart(Store *store, char *cart_id){
    if(store == NULL || cart_id == NULL){
        return 0;
    }
    Cart *cart = create_cart(store, cart_id);
    if(cart == NULL){
        return 0;
    }
    return 1;
}
int process_price(Store *store, char *product_id, int price){
    if(store == NULL || product_id == NULL){
        return -1;
    }
    if(price>10000 || price<=0){
        return -1;
    }
    Product *product = find_product(store->product_head, product_id);
    if(product == NULL){
        return 0;
    }
    product->price = price;
    return 1;
}
int process_promotion(Store *store, char *product_a, int quantity, char *product_b, int percent){
    if(store == NULL){
        return -1;
    }
    if(product_a == NULL || product_b == NULL){
        return -1;
    }
    if(quantity>100 || quantity<=0 || percent>99 || percent<1 ){
        return -1;
    }
    Product *product_A = find_product(store->product_head, product_a);
    Product *product_B = find_product(store->product_head, product_b);
    if(product_A == product_B){
        return -1;
    }
    if(product_A == NULL || product_B == NULL){
        return 0;
    }
    store->promotion.active = 1;
    strcpy(store->promotion.product_a, product_a);
    strcpy(store->promotion.product_b, product_b);
    store->promotion.quantity = quantity;
    store->promotion.percent = percent;
    return 1;
}

int process_report(Store *store){
    if(store == NULL){
        return -1;
    }
    printf("REPORT\n");
    Product *temp = store->product_head;
    while(temp!=NULL){
        int stock = get_product_stock(temp);
        int value = get_product_stock_value(temp);
        if(stock>0){
            printf("  %s stock=%d value=%d\n",temp->id,stock,value);
        }
        temp = temp->next;
    }
    printf("REVENUE %d\n", store->revenue);
    printf("COGS %d\n", store->cogs);
    printf("GIFTCOST %d\n", store->gift_cost);
    printf("PROFIT %d\n",
       store->revenue - store->cogs - store->gift_cost);
       return 1;
}

void init_store(Store *store){
    if(store == NULL){
        return;
    }
    store ->product_head = NULL;
    store ->revenue = 0;
    store ->cogs =0;
    store ->gift_cost =0;
    store ->next_batch_id =1;
    store ->promotion.active=0;
    store ->cart_head = NULL;
    store->robbery_loss = 0;
}

Cart *create_cart(Store *store, char *cart_id){
    if(store == NULL || cart_id == NULL){
        return NULL;
    }
    int count = 0;
    Cart *temp = store->cart_head;

    while(temp != NULL){
        if(strcmp(temp->cart_id, cart_id) == 0){
            return NULL;
        }
        count++;
        temp = temp->next;
    }

    if(count >= 10){
        return NULL;
    }

    Cart *new_cart = malloc(sizeof(Cart));
    if(new_cart == NULL){
        return NULL;
    }
    strcpy(new_cart->cart_id, cart_id);
    new_cart->item_head = NULL;
    new_cart->next = NULL;

    if(store->cart_head == NULL){   //將新的購物車加進linked list
        store->cart_head = new_cart;
    }else{
        Cart *temp = store->cart_head;
        while(temp->next != NULL){  
            temp = temp->next;
        }
       temp->next = new_cart;
    }
    return new_cart;
}
Cart *find_cart(Store *store, char *cart_id){
    if(store == NULL || cart_id == NULL){
        return NULL;
    }
    Cart *temp = store->cart_head;
    while(temp != NULL){
        if(strcmp(temp->cart_id, cart_id) == 0){
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}
void free_products(Product *product){
    while(product != NULL){
        while(product->batch_head != NULL){
                Batch *temp =  product->batch_head;
                product->batch_head = temp->next;
                free(temp);
            }
        Product *p_temp = product;
        product = product->next;
        free(p_temp);   
    }
    return; 
}
void free_store(Store *store){
    if(store == NULL){
        return;
    }
    free_carts(store->cart_head);
    free_products(store->product_head);

    store->product_head = NULL;
    store->cart_head = NULL;
    
}
void free_cart(Cart *cart){
     if(cart == NULL){
        return;
    }

    while(cart->item_head != NULL){
        CartItem *temp = cart->item_head;
        cart->item_head = temp->next;
        free(temp);
    }

    free(cart);
}
void remove_cart(Store *store,char *cart_id){
    if(store==NULL || cart_id==NULL){
        return;
    }
    Cart *current = store->cart_head;
    Cart *previous = NULL;

    while(current != NULL){
        if(strcmp(current->cart_id,cart_id)==0){
            if(previous == NULL){
                store->cart_head = current->next;
            }else{
                previous->next = current->next;
            }
            free_cart(current);
            return;
        }
        previous = current;
        current = current->next;
    }
}
void free_carts(Cart *cart){
    while(cart != NULL){
        Cart *temp = cart;
        cart = cart->next;
        free_cart(temp);
    }
}
int get_product_stock(Product *product){
    if(product == NULL){
        return 0;
    }
    int total = 0;
    Batch *temp = product->batch_head;
    while(temp!=NULL){
        total += temp->quantity;
        temp = temp->next;
    }
    return total;
}
int get_product_stock_value(Product *product){
    if(product == NULL){
        return 0;
    }
    int total = 0;
    Batch *temp = product->batch_head;
    while(temp!=NULL){
        total += temp->quantity* temp->unit_cost;
        temp = temp->next;
    }
    return total;
}
int process_query(Store *store, char *product_id){

    if(store==NULL || product_id==NULL){
        return -1;
    }
    Product *product = find_product(store->product_head, product_id);
    if(product == NULL){
        printf("ERR NO_PRODUCT\n");
        return 0;
    }
    int total = get_product_stock(product);
    if(product->price == -1){
    printf("QUERY %s %s price=none stock=%d\n",
           product->id, product->name, total);
    }else{
        printf("QUERY %s %s price=%d stock=%d\n",
           product->id, product->name, product->price, total);
        }
    Batch *temp = product->batch_head;
    while(temp != NULL){
        printf("  #%d qty=%d cost=%d\n",temp->batch_id,temp->quantity,temp->unit_cost);
        temp = temp->next;
    }
    return 1;
}


int check_cart(Store *store, Cart *cart, char *error_product_id){
    if(store == NULL || cart == NULL || error_product_id == NULL){
        return -2;
    }
    Product *product = store->product_head;
    while(product != NULL){
        int quantity = get_cart_item_quantity(cart, product->id);
        // 購物車沒有購買這個商品
        if(quantity > 0){
            // 檢查是否有設定價格
            if(product->price == -1){
                strcpy(error_product_id, product->id);
                return 0;
            }
            // 檢查庫存是否足夠
            if(get_product_stock(product) < quantity){
                strcpy(error_product_id, product->id);
                return -1;
            }
        }
        product = product->next;
    }
    return 1;
}


int process_stock(Store *store){
    if(store == NULL){
        return 0;
    }
    int total_products = 0;
    int total_stock = 0;
    Product *p = store->product_head;
    while(p != NULL){
        // 計算目前商品庫存
        int stock = get_product_stock(p);
        // 印出商品資訊
        printf("\nProduct: %s\n", p->id);
        printf("Name: %s\n", p->name);
        if(p->price == -1){
            printf("Price: Not Set\n");
        }else{
            printf("Price: %d\n", p->price);
        }
        printf("Total Stock: %d\n", stock);
        // 印出 Batch 資訊
        Batch *b = p->batch_head;
        printf("  Batch ID    Quantity    Unit Cost\n");
        while(b != NULL){
            printf("  %-12d %-11d %d\n",
                b->batch_id,
                b->quantity,
                b->unit_cost
            );

            b = b->next;
        }
        // 更新全店統計
        total_products++;
        total_stock += stock;
        p = p->next;
    }
    // 印出全店統計
    printf("\n====================================\n");
    printf("Total Products: %d\n", total_products);
    printf("Total Stock Units: %d\n", total_stock);
    printf("====================================\n");

    return 1;
}

int process_robbery(Store *store){
    if(store == NULL){
        return -1;
    }
    // 記錄目前價值最高的 Batch
    int max_value = -1;
    Product *target_product = NULL;
    Batch *target_batch = NULL;
    Batch *target_prev = NULL;
    // 遍歷所有 Product
    Product *p = store->product_head;
    while(p != NULL){
        Batch *b = p->batch_head;
        Batch *prev = NULL;
        // 遍歷目前 Product 的所有 Batch
        while(b != NULL){
            int value = b->quantity * b->unit_cost;
            // 找到價值更高的 Batch
            if(value > max_value){
                max_value = value;
                target_product = p;
                target_batch = b;
                target_prev = prev;
            }
            prev = b;
            b = b->next;
        }
        p = p->next;
    }
    // 沒有任何 Batch，代表沒有庫存可以搶
    if(target_batch == NULL){
        printf("ERR NO_STOCK\n");
        return 0;
    }
    // 保存被搶 Batch 的資料
    int stolen_id = target_batch->batch_id;
    int stolen_quantity = target_batch->quantity;
    int stolen_unit_cost = target_batch->unit_cost;
    int stolen_value = max_value;
    // 從 Linked List 移除 Batch
    if(target_prev == NULL){
        // 被搶的是第一個 Batch
        target_product->batch_head = target_batch->next;
    }else{
        // 被搶的是中間或最後一個 Batch
        target_prev->next = target_batch->next;
    }
    // 如果被搶的是最後一個 Batch，更新 tail
    if(target_product->batch_tail == target_batch){
        target_product->batch_tail = target_prev;
    }
    // 釋放記憶體
    free(target_batch);
    // 累計損失
    store->robbery_loss += stolen_value;
    // 輸出搶劫結果
    printf("***** We've Been Robbed!!! *****\n");
    printf("Stolen Product: %s (%s)\n",
        target_product->id,
        target_product->name);
    printf("Stolen Batch ID: %d\n", stolen_id);
    printf("Quantity: %d\n", stolen_quantity);
    printf("Unit Cost: %d\n", stolen_unit_cost);
    printf("Loss: %d\n", stolen_value);
    printf("Total Robbery Loss: %d\n", store->robbery_loss);
    return 1;
}
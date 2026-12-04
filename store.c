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
void add_cart_item(Cart *cart, char *product_id, int quantity){
    if(cart == NULL || product_id == NULL || quantity <= 0){
        return;
    }
    CartItem *current = cart->item_head;
    while(current != NULL){
        if(strcmp(current->product_id, product_id) == 0){
            current->quantity += quantity;
            return;
        }
        current = current->next;
    }
    CartItem *new_cartitem = malloc(sizeof(CartItem));

    if(new_cartitem == NULL){
        return;
    }
    strcpy(new_cartitem->product_id, product_id);
    new_cartitem->quantity = quantity;
    new_cartitem->next = NULL;
    if(cart->item_head == NULL){
        cart->item_head = new_cartitem;
        return;
    }
    current = cart->item_head;
    while(current->next != NULL){
        current = current->next;
    }
    current->next = new_cartitem;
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
        return -1; 
    }
    Cart *cart = find_cart(store, cart_id);
    if(cart==NULL){ //cart不存在或名稱錯誤
        return 0; 
    }
    Product *product = find_product(store->product_head, product_id);
    if(product == NULL){ //商品不存在或名稱錯誤
        return 0;
    }
    add_cart_item(cart, product_id, quantity);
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
            printf("%s stock=%d value=%d\n",temp->id,stock,value);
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
}

Cart *create_cart(Store *store, char *cart_id){
    if(store == NULL || cart_id == NULL){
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
        printf("#%d qty=%d cost=%d\n",temp->batch_id,temp->quantity,temp->unit_cost);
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
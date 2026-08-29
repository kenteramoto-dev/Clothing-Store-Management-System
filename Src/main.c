#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "struct.h"
#include "utils.h"
#include "owner.h"
#include "employee.h"

static void seed_inventory(Store *s) {
    Item items[] = {
        {"T-Shirt", "M", "White", 12.99f, 50},
        {"T-Shirt", "L", "Black", 12.99f, 40},
        {"Jeans", "32", "Blue", 39.99f, 25},
        {"Jeans", "30", "Black", 39.99f, 20},
        {"Hoodie", "XL", "Grey", 29.99f, 8},
        {"Polo Shirt", "M", "Red", 19.99f, 15},
        {"Dress", "S", "Floral", 34.99f, 3},
        {"Cargo Pants", "34", "Khaki", 27.99f, 12},
        {"Jacket", "L", "Navy", 59.99f, 5},
        {"Sneakers", "42", "White", 49.99f, 2},
        {"Cap", "ONE", "Black", 9.99f, 60},
        {"Socks 3-pack", "ONE", "Mixed", 5.99f, 80},
    };
    int n = sizeof(items) / sizeof(items[0]);
    for (int i = 0; i < n; i++)
        inv_push(&s->inv, items[i]);
}

static void seed_employees(Store *s) {
    Employee e1 = {1001, "Alice", "Cashier", 800.0f, 0.02f, 0, 50, 2, 1.0};
    Employee e2 = {1002, "Bob", "Stockist", 750.0f, 0.01f, 0, 40, 0, 1.0};
    emp_push(&s->emp, e1);
    emp_push(&s->emp, e2);
}

static void seed_bills(Store *s) {
    s->utility.renting = 1200.0f;
    s->utility.electricity = 150.0f;
    s->utility.water = 40.0f;
    s->utility.garbage = 20.0f;
    s->utility.internet = 60.0f;
}

static void store_init(Store *s) {
    inv_init(&s->inv);
    emp_init(&s->emp);
    sales_init(&s->sales);
    restock_init(&s->restock);
    attend_init(&s->attend);

    strncpy(s->owner_creds.username, "owner",  sizeof(s->owner_creds.username) - 1);
    strncpy(s->owner_creds.password, "1234",   sizeof(s->owner_creds.password) - 1);
}


static void store_free(Store *s) {
    inv_free(&s->inv);
    emp_free(&s->emp);
    sales_free(&s->sales);
    restock_free(&s->restock);
    attend_free(&s->attend);
}

int main(void) {
    Store store;
    store_init(&store);

    // Load data
    if (!inv_load(&store.inv, INVENTORY_FILE) || store.inv.count == 0) {
        seed_inventory(&store);
        inv_save(&store.inv, INVENTORY_FILE); // create the file for next time
    }
    seed_employees(&store);
    seed_bills(&store);

    int role;
    do {
        clear_screen();
        printf("==========================================\n");
        printf("     CLOTHING STORE MANAGEMENT SYSTEM    \n");
        printf("==========================================\n");
        printf("  1. Owner\n");
        printf("  2. Employee\n");
        printf("  0. Exit\n");
        printf("==========================================\n");
        printf("  Select role: ");
        role = safe_read_int();

        switch (role) {
        case 1:
            if (owner_login(&store))
                owner_menu(&store);
            else {
                printf("  Access denied.\n");
                press_enter();
            }
            break;

        case 2: {
            int emp_idx = employee_login(&store);
            if (emp_idx >= 0)
                employee_menu(&store, emp_idx);
            break;
        }

        case 0:
            printf("  Goodbye!\n");
            break;

        default:
            printf("  Invalid option.\n");
            press_enter();
            break;
        }
    } while (role != 0);

    store_free(&store);
    return 0;
}

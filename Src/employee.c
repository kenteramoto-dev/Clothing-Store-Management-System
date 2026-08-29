#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "employee.h"
#include "utils.h"

#define LOW_THRESH 5
#define LINE_LEN 50

int employee_login(Store *store) {
    if (store->emp.count == 0) {
        printf("  No employees registered. Contact the owner.\n");
        press_enter();
        return -1;
    }
    printf("\n  Employee ID      : ");
    int id = safe_read_int();
    printf("  Employee Name    : ");
    char name[50];
    safe_read_string(name, sizeof(name));

    int idx = emp_find_by_id(&store->emp, id);
    if (idx >= 0 && strcasecmp(store->emp.list[idx].name, name) == 0) {
        return idx;
    }

    printf("  Invalid credentials.\n");
    press_enter();
    return -1;
}

void employee_menu(Store *store, int emp_idx) {
    int choice;
    Employee *me = &store->emp.list[emp_idx];

    do {
        clear_screen();
        print_line('=', LINE_LEN);
        printf("  EMPLOYEE MENU  —  Hello, %s!\n", me->name);
        print_line('=', LINE_LEN);

        if (stock_alert(&store->inv, LOW_THRESH)) {
            printf("  *** NOTICE: Some items need restocking! ***\n");
        }

        print_line('-', LINE_LEN);
        printf("  1. Stock View\n");
        printf("  2. Alert / Notifications\n");
        printf("  3. Sell Item\n");
        printf("  4. Restock Item\n");
        printf("  5. My Logs\n");
        printf("  6. My Profile\n");
        printf("  0. Logout\n");
        print_line('=', LINE_LEN);
        printf("  Choice: ");
        choice = safe_read_int();

        switch (choice) {
            case 1: {
                int sc;
                do {
                    clear_screen();
                    print_line('=', LINE_LEN);
                    printf("  STOCK VIEW\n");
                    print_line('=', LINE_LEN);
                    printf("  1. Browse All Items\n");
                    printf("  2. Search Item\n");
                    printf("  0. Back\n");
                    printf("  Choice: ");
                    sc = safe_read_int();
                    if (sc == 1) emp_view_stock(store);
                    else if (sc == 2) emp_search_item(store);
                } while (sc != 0);
                break;
            }
            case 2:
                emp_check_alerts(store);
                break;
            case 3:
                emp_sell_item(store, emp_idx);
                break;
            case 4:
                emp_restock_item(store, emp_idx);
                break;
            case 5: {
                int lc;
                do {
                    clear_screen();
                    print_line('=', LINE_LEN);
                    printf("  MY LOGS\n");
                    print_line('=', LINE_LEN);
                    printf("  1. Sales Record\n");
                    printf("  2. Pay Slip\n");
                    printf("  3. Log Attendance\n");
                    printf("  0. Back\n");
                    printf("  Choice: ");
                    lc = safe_read_int();
                    if (lc == 1) emp_view_sales_record(store, emp_idx);
                    else if (lc == 2) emp_view_payslip(store, emp_idx);
                    else if (lc == 3) emp_log_attendance(store, emp_idx);
                } while (lc != 0);
                break;
            }
            case 6:
                emp_view_profile(store, emp_idx);
                break;
            case 0:
                printf("  Logging out...\n");
                break;
            default:
                printf("  Invalid choice.\n");
                press_enter();
                break;
        }
        me = &store->emp.list[emp_idx];
    } while (choice != 0);
}

void emp_view_stock(Store *store) {
    clear_screen();
    print_line('=', LINE_LEN);
    printf("  %-3s %-20s %-8s %-10s %s\n", "No", "Name", "Size", "Color", "Stock");
    print_line('-', LINE_LEN);
    if (store->inv.count == 0) {
        printf("  Inventory is empty.\n");
    } else {
        for (int i = 0; i < store->inv.count; i++) {
            Item *it = &store->inv.items[i];
            printf("  %-3d %-20s %-8s %-10s %d%s\n",
                   i + 1, it->name, it->size, it->color,
                   it->stock, it->stock <= LOW_THRESH ? " [LOW]" : "");
        }
    }
    print_line('=', LINE_LEN);
    press_enter();
}

void emp_search_item(Store *store) {
    clear_screen();
    char name[50];
    printf("  Item name: ");
    safe_read_string(name, sizeof(name));

    int cap = store->inv.count > 0 ? store->inv.count : 1;
    int indices[cap];
    int found = inv_find_all(&store->inv, name, indices, cap);
    if (found <= 0) {
        printf("  \"%s\" not found.\n", name);
    } else {
        print_line('-', LINE_LEN);
        for (int i = 0; i < found; i++) {
            Item *it = &store->inv.items[indices[i]];
            printf("  Name  : %s\n", it->name);
            printf("  Size  : %s\n", it->size);
            printf("  Color : %s\n", it->color);
            printf("  Stock : %d\n", it->stock);
            if (i < found - 1) print_line('-', LINE_LEN);
        }
        print_line('-', LINE_LEN);
        printf("  %d matching variant(s) found.\n", found);
    }
    press_enter();
}

void emp_check_alerts(Store *store) {
    clear_screen();
    print_line('=', LINE_LEN);
    printf("  LOW STOCK ALERTS (threshold <= %d)\n", LOW_THRESH);
    print_line('-', LINE_LEN);
    bool any = false;
    for (int i = 0; i < store->inv.count; i++) {
        Item *it = &store->inv.items[i];
        if (it->stock <= LOW_THRESH) {
            printf("  %-20s  Size: %-8s  Stock: %d\n", it->name, it->size, it->stock);
            any = true;
        }
    }
    if (!any) {
        printf("  All items are sufficiently stocked.\n");
    }
    print_line('=', LINE_LEN);
    press_enter();
}

void emp_sell_item(Store *store, int emp_idx) {
    clear_screen();
    char name[50];
    printf("  Item to sell: ");
    safe_read_string(name, sizeof(name));
    int idx = inv_find(&store->inv, name);
    if (idx < 0) {
        printf("  Item not found.\n");
        press_enter();
        return;
    }

    Item *it = &store->inv.items[idx];
    printf("  Available stock: %d\n", it->stock);
    printf("  Quantity to sell: ");
    int qty = safe_read_int();

    if (qty <= 0 || qty > it->stock) {
        printf("  Invalid quantity.\n");
        press_enter();
        return;
    }

    it->stock -= qty;
    inv_save(&store->inv, INVENTORY_FILE);

    SaleRecord r;
    strncpy(r.item_name, it->name, sizeof(r.item_name) - 1);
    r.qty = qty;
    r.unit_price = it->price;
    r.total = it->price * qty;
    r.date = today();
    sales_push(&store->sales, r);

    store->emp.list[emp_idx].sales += qty;

    printf("  Sold %d x %s for $%.2f\n", qty, it->name, r.total);
    press_enter();
}

void emp_restock_item(Store *store, int emp_idx) {
    (void)emp_idx;
    clear_screen();
    char name[50];
    printf("  Item to restock: ");
    safe_read_string(name, sizeof(name));
    int idx = inv_find(&store->inv, name);
    if (idx < 0) {
        printf("  Item not found.\n");
        press_enter();
        return;
    }

    printf("  Current stock: %d\n", store->inv.items[idx].stock);
    printf("  Quantity to add: ");
    int qty = safe_read_int();
    if (qty <= 0) {
        printf("  Invalid quantity.\n");
        press_enter();
        return;
    }

    store->inv.items[idx].stock += qty;
    inv_save(&store->inv, INVENTORY_FILE);

    RestockRecord rr;
    strncpy(rr.item_name, name, sizeof(rr.item_name) - 1);
    rr.qty_added = qty;
    rr.date = today();
    restock_push(&store->restock, rr);

    printf("  Restocked %d units of %s. New stock: %d\n", qty, name, store->inv.items[idx].stock);
    press_enter();
}

void emp_view_sales_record(Store *store, int emp_idx) {
    clear_screen();
    Employee *me = &store->emp.list[emp_idx];
    print_line('=', LINE_LEN);
    printf("  SALES RECORD — %s\n", me->name);
    print_line('-', LINE_LEN);

    for (int i = 0; i < store->sales.count; i++) {
        SaleRecord *r = &store->sales.records[i];
        print_date(r->date);
        printf("  %-20s x%d  $%.2f\n", r->item_name, r->qty, r->total);
    }
    print_line('-', LINE_LEN);
    printf("  Your total units sold this period: %d\n", me->sales);
    print_line('=', LINE_LEN);
    press_enter();
}

void emp_view_payslip(Store *store, int emp_idx) {
    clear_screen();
    Employee *e = &store->emp.list[emp_idx];
    double bx = employee_bonus_multiplier(e);
    float net = employee_net_pay(e);

    print_line('=', LINE_LEN);
    printf("  PAY SLIP — %s (ID: %d)\n", e->name, e->id);
    print_line('-', LINE_LEN);
    printf("  Base Salary        : $%.2f\n", e->salary);
    printf("  Commission Rate    : %.0f%%\n", e->commission_rate * 100);
    printf("  Units Sold         : %d\n", e->sales);
    printf("  Commission Earned  : $%.2f\n", e->salary * e->commission_rate * e->sales);
    printf("  Bonus Multiplier   : %.1fx\n", bx);
    printf("  Days Absent        : %d\n", e->absence);
    print_line('-', LINE_LEN);
    printf("  NET PAY            : $%.2f\n", net);
    if (e->absence > 7) {
        printf("  (Pay reduced 10%% due to >7 absences)\n");
    }
    print_line('=', LINE_LEN);
    press_enter();
}

void emp_log_attendance(Store *store, int emp_idx) {
    clear_screen();
    Employee *e = &store->emp.list[emp_idx];
    printf("  Logging attendance for %s\n", e->name);
    printf("  Present today? (1=Yes  0=No): ");
    int p = safe_read_int();

    AttendanceEntry ae;
    ae.employee_id = e->id;
    ae.date = today();
    ae.present = (p == 1);
    attend_push(&store->attend, ae);

    if (!ae.present) {
        e->absence++;
        printf("  Absence recorded. Total absences: %d\n", e->absence);
    } else {
        printf("  Marked as present.\n");
    }
    press_enter();
}

void emp_view_profile(Store *store, int emp_idx) {
    clear_screen();
    Employee *e = &store->emp.list[emp_idx];
    print_line('=', LINE_LEN);
    printf("  MY PROFILE\n");
    print_line('-', LINE_LEN);
    printf("  ID       : %d\n", e->id);
    printf("  Name     : %s\n", e->name);
    printf("  Role     : %s\n", e->role);
    printf("  Salary   : $%.2f\n", e->salary);
    printf("  Target   : %d units\n", e->target);
    printf("  Sales    : %d units\n", e->sales);
    printf("  Absences : %d days\n", e->absence);
    print_line('=', LINE_LEN);
    press_enter();
}
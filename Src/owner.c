#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "owner.h"
#include "utils.h"

#define LOW_THRESH 5
#define LINE_LEN   50

// login
bool owner_login(Store *store) {
    char user[30], pass[30];
    printf("Owner Username: "); safe_read_string(user, sizeof(user));
    printf("Owner Password: "); safe_read_string(pass, sizeof(pass));
    return (strcmp(user, store->owner_creds.username) == 0 && strcmp(pass, store->owner_creds.password) == 0);
}

// menu
void owner_menu(Store *store) {
    int choice;
    do {
        clear_screen();
        print_line('=', LINE_LEN);
        printf("OWNER MENU");
        print_line('=', LINE_LEN);
        
        if (stock_alert(&store->inv, LOW_THRESH)) {
            printf("*** ALERT: Some items are LOW on stock! ***");
            print_line('-', LINE_LEN);
        }
        
        printf("1. Stock Management\n");
        printf("2. Finance\n");
        printf("3. Reports\n");
        printf("4. Employee Management\n");
        printf("0. Logout\n");
        print_line('=', LINE_LEN);
        printf("Choice: ");
        choice = safe_read_int();
        
        switch (choice) {
            case 1:
                owner_stock_menu(store);
                break;
            case 2:
                owner_finance_menu(store);
                break;
            case 3:
                owner_report_menu(store);
                break;
            case 4:
                owner_employee_menu(store);
                break;
            case 0:
                printf("\n  Logging out...\n");
                break;
            default:
                printf("  Invalid choice.\n");
                press_enter(); break;
        }
    } while (choice != 0);
}

// stock
void owner_stock_menu(Store *store) {
    int choice;
    do {
        clear_screen();
        print_line('=', LINE_LEN);
        printf("         STOCK MANAGEMENT\n");
        print_line('=', LINE_LEN);
        printf("  1. View All Stock\n");
        printf("  2. Search Item\n");
        printf("  3. Add New Item\n");
        printf("  4. Remove Item\n");
        printf("  0. Back\n");
        print_line('=', LINE_LEN);
        printf("  Choice: ");
        choice = safe_read_int();
        
        switch (choice) {
            case 1:
                owner_view_all_stock(store);
                break;
            case 2:
                owner_search_item(store);
                break;
            case 3:
                owner_add_item(store);
                break;
            case 4:
                owner_remove_item(store);
                break;
            case 0:
                break;
            default:
                printf("Invalid choice.\n");
                press_enter(); break;
        }
    } while (choice != 0);
}

void owner_view_all_stock(Store *store) {
    clear_screen();
    print_line('=', LINE_LEN);
    printf("%-3s %-20s %-8s %-10s %-6s %s\n",
            "No", "Name", "Size", "Color", "Price", "Stock");
    print_line('-', LINE_LEN);
    
    if (store->inv.count == 0) {
        printf("  No items in inventory.\n");
    } else {
        for (int i = 0; i < store->inv.count; i++) {
            Item *it = &store->inv.items[i];
            printf("  %-3d %-20s %-8s %-10s $%-5.2f %d%s\n",
                    i + 1, it->name, it->size, it->color,
                    it->price, it->stock, it->stock <= LOW_THRESH ? " [LOW]" : "");
        }
    }
    print_line('=', LINE_LEN);
    press_enter();
}

void owner_search_item(Store *store) {
    clear_screen();
    char name[50];
    printf("  Item name to search: ");
    safe_read_string(name, sizeof(name));

    int cap = store->inv.count > 0 ? store->inv.count : 1;
    int indices[cap];
    int found = inv_find_all(&store->inv, name, indices, cap);
    if (found <= 0) {
        printf("  Item \"%s\" not found.\n", name);
    } else {
        print_line('-', LINE_LEN);
        for (int i = 0; i < found; i++) {
            Item *it = &store->inv.items[indices[i]];
            printf("Name  : %s\n", it->name);
            printf("Size  : %s\n", it->size);
            printf("Color : %s\n", it->color);
            printf("Price : $%.2f\n", it->price);
            printf("Stock : %d\n", it->stock);
            if (i < found - 1) print_line('-', LINE_LEN);
        }
        print_line('-', LINE_LEN);
        printf("  %d matching variant(s) found.\n", found);
    }
    press_enter();
}

void owner_add_item(Store *store) {
    clear_screen();
    Item it = {0};
    printf("  Item Name  : "); safe_read_string(it.name,  sizeof(it.name));
    printf("  Size       : "); safe_read_string(it.size,  sizeof(it.size));
    printf("  Color      : "); safe_read_string(it.color, sizeof(it.color));
    printf("  Price ($)  : "); it.price = safe_read_float();
    printf("  Initial Stock: "); it.stock = safe_read_int();

    // Check duplicate
    if (inv_find(&store->inv, it.name) >= 0) {
        printf("  Item \"%s\" already exists.\n", it.name);
    } else {
        inv_push(&store->inv, it);
        inv_save(&store->inv, INVENTORY_FILE);
        printf("  Item \"%s\" added successfully.\n", it.name);
    }
    press_enter();
}

void owner_remove_item(Store *store) {
    clear_screen();
    char name[50];
    printf("  Item name to remove: ");
    safe_read_string(name, sizeof(name));

    int idx = inv_find(&store->inv, name);
    if (idx < 0) {
        printf("  Item \"%s\" not found.\n", name);
    } else {
        // Shift elements left (standard dynamic array removal)
        for (int i = idx; i < store->inv.count - 1; i++)
            store->inv.items[i] = store->inv.items[i + 1];
        store->inv.count--;
        inv_save(&store->inv, INVENTORY_FILE);
        printf("  Item \"%s\" removed.\n", name);
    }
    press_enter();
}

// finance
void owner_finance_menu(Store *store) {
    int choice;
    do {
        clear_screen();
        print_line('=', LINE_LEN);
        printf("              FINANCE\n");
        print_line('=', LINE_LEN);
        printf("  1. View Income\n");
        printf("  2. View Spending\n");
        printf("  3. View Bills\n");
        printf("  4. Edit Bills\n");
        printf("  5. Net Profit\n");
        printf("  0. Back\n");
        print_line('=', LINE_LEN);
        printf("  Choice: ");
        choice = safe_read_int();
        
        switch (choice) {
            case 1: owner_view_income(store);   break;
            case 2: owner_view_spending(store); break;
            case 3: owner_view_bills(store);    break;
            case 4: owner_edit_bills(store);    break;
            case 5: owner_view_net_profit(store); break;
            case 0: break;
            default: printf("  Invalid choice.\n"); press_enter(); break;
        }
    } while (choice != 0);
}

void owner_view_income(Store *store) {
    clear_screen();
    Finance f = calc_finance(store);
    print_line('=', LINE_LEN);
    printf("  Total Sales Records : %d\n", store->sales.count);
    printf("  Gross Income        : $%.2f\n", f.income);
    printf("  Tax (7%%)            : $%.2f\n", f.tax);
    print_line('=', LINE_LEN);
    press_enter();
}

void owner_view_spending(Store *store) {
    clear_screen();
    Finance f = calc_finance(store);
    UtilityBill *u = &store->utility;
    float emp_total = 0;
    for (int i = 0; i < store->emp.count; i++){
        emp_total += store->emp.list[i].salary;
    }
    print_line('=', LINE_LEN);
    printf("  SPENDING BREAKDOWN\n");
    print_line('-', LINE_LEN);
    printf("  Employee Salaries   : $%.2f\n", emp_total);
    printf("  Renting             : $%.2f\n", u->renting);
    printf("  Electricity         : $%.2f\n", u->electricity);
    printf("  Water               : $%.2f\n", u->water);
    printf("  Garbage             : $%.2f\n", u->garbage);
    printf("  Internet            : $%.2f\n", u->internet);
    print_line('-', LINE_LEN);
    printf("  Total Spending      : $%.2f\n", f.spending);
    print_line('=', LINE_LEN);
    press_enter();
}

void owner_view_bills(Store *store) {
    clear_screen();
    UtilityBill *u = &store->utility;
    print_line('=', LINE_LEN);
    printf("  UTILITY BILLS\n");
    print_line('-', LINE_LEN);
    printf("  Renting      : $%.2f\n", u->renting);
    printf("  Electricity  : $%.2f\n", u->electricity);
    printf("  Water        : $%.2f\n", u->water);
    printf("  Garbage      : $%.2f\n", u->garbage);
    printf("  Internet     : $%.2f\n", u->internet);
    print_line('=', LINE_LEN);
    press_enter();
}

void owner_edit_bills(Store *store) {
    clear_screen();
    UtilityBill *u = &store->utility;
    printf("  EDIT BILLS (press ENTER to keep current value)\n");
    print_line('-', LINE_LEN);
    
    char buf[32];
    
    printf("  Renting      ($%.2f): ", u->renting);
    safe_read_string(buf, sizeof(buf));
    if (buf[0] != '\0') u->renting = (float)atof(buf);
    
    printf("  Electricity  ($%.2f): ", u->electricity);
    safe_read_string(buf, sizeof(buf));
    if (buf[0] != '\0') u->electricity = (float)atof(buf);
    
    printf("  Water        ($%.2f): ", u->water);
    safe_read_string(buf, sizeof(buf));
    if (buf[0] != '\0') u->water = (float)atof(buf);
    
    printf("  Garbage      ($%.2f): ", u->garbage);
    safe_read_string(buf, sizeof(buf));
    if (buf[0] != '\0') u->garbage = (float)atof(buf);
    
    printf("  Internet     ($%.2f): ", u->internet);
    safe_read_string(buf, sizeof(buf));
    if (buf[0] != '\0') u->internet = (float)atof(buf);
    
    printf("  Bills updated.\n");
    press_enter();
}

void owner_view_net_profit(Store *store) {
    clear_screen();
    Finance f = calc_finance(store);
    print_line('=', LINE_LEN);
    printf("  Income       : $%.2f\n", f.income);
    printf("  Spending     : $%.2f\n", f.spending);
    printf("  Tax (7%%)     : $%.2f\n", f.tax);
    print_line('-', LINE_LEN);
    printf("  NET PROFIT   : $%.2f\n", f.net_profit);
    print_line('=', LINE_LEN);
    press_enter();
}

// report
void owner_report_menu(Store *store) {
    int choice;
    do {
        clear_screen();
        print_line('=', LINE_LEN);
        printf("              REPORTS\n");
        print_line('=', LINE_LEN);
        printf("  1. Employee Performance\n");
        printf("  2. Income Report (by period)\n");
        printf("  3. Sales Report\n");
        printf("  0. Back\n");
        print_line('=', LINE_LEN);
        printf("  Choice: ");
        choice = safe_read_int();
        
        switch (choice) {
            case 1: owner_employee_performance(store); break;
            case 2: owner_income_report(store);        break;
            case 3: owner_sales_report(store);         break;
            case 0: break;
            default: printf("  Invalid.\n"); press_enter(); break;
        }
    } while (choice != 0);
}

void owner_employee_performance(Store *store) {
    clear_screen();
    print_line('=', LINE_LEN);
    printf("  EMPLOYEE PERFORMANCE REPORT\n");
    print_line('-', LINE_LEN);
    printf("  %-4s %-15s %-7s %-7s %-8s %-6s %s\n", "ID", "Name", "Sales", "Target", "Absence", "Bonus", "Net Pay");
    print_line('-', LINE_LEN);
    
    if (store->emp.count == 0){
        printf("  No employees registered.\n");
    } else {
        for (int i = 0; i < store->emp.count; i++){
            Employee *e = &store->emp.list[i];
            double bx   = employee_bonus_multiplier(e);
            float  net  = employee_net_pay(e);
            const char *status = (e->sales >= e->target) ? "GOAL" : "MISS";
            printf("  %-4d %-15s %-7d %-7d %-8d %.1fx  $%.2f  %s\n",e->id, e->name, e->sales, e->target, e->absence, bx, net, status);
        }
    }
    print_line('=', LINE_LEN);
    press_enter();
}

void owner_income_report(Store *store) {
    clear_screen();
    printf("  Filter by:\n");
    printf("  1. Yearly  2. Monthly  3. Daily  4. Custom Range\n");
    printf("  Choice: ");
    int f = safe_read_int();
    
    Date from = {0}, to = {0};
    
    if (f == 1) {
        printf("  Year: "); int y = safe_read_int();
        from.year = y; from.month = 1;  from.day = 1;
        to.year   = y; to.month   = 12; to.day   = 31;
    } else if (f == 2) {
        printf("  Year : "); from.year = safe_read_int();
        printf("  Month: "); from.month = safe_read_int();
        from.day = 1;
        to.year  = from.year; to.month = from.month; to.day = 31;
    } else if (f == 3) {
        printf("  Year : "); from.year  = safe_read_int();
        printf("  Month: "); from.month = safe_read_int();
        printf("  Day  : "); from.day   = safe_read_int();
        to = from;
    } else {
        printf("  From Year/Month/Day: ");
        from.year  = safe_read_int();
        from.month = safe_read_int();
        from.day   = safe_read_int();
        printf("  To   Year/Month/Day: ");
        to.year  = safe_read_int();
        to.month = safe_read_int();
        to.day   = safe_read_int();
    }
    
    float total = 0;
    int   count = 0;
    print_line('-', LINE_LEN);
    for (int i = 0; i < store->sales.count; i++) {
        SaleRecord *r = &store->sales.records[i];
        if (date_in_range(r->date, from, to)) {
            printf("  ");
            print_date(r->date);
            printf("  %-20s x%d  $%.2f\n", r->item_name, r->qty, r->total);
            total += r->total;
            count++;
        }
    }
    print_line('-', LINE_LEN);
    printf("  Records: %d   Total Income: $%.2f\n", count, total);
    print_line('=', LINE_LEN);
    press_enter();
}

void owner_sales_report(Store *store){
    clear_screen();
    printf("  SALES REPORT\n");
    print_line('-', LINE_LEN);
    printf("  1. Filter by Item Sold\n");
    printf("  2. Filter by Restock\n");
    printf("  3. All Sales\n");
    printf("  Choice: ");
    int f = safe_read_int();
    
    if (f == 1) {
        char name[50];
        printf("  Item name: "); safe_read_string(name, sizeof(name));
        float total = 0; int cnt = 0;
        print_line('-', LINE_LEN);
        for (int i = 0; i < store->sales.count; i++) {
            SaleRecord *r = &store->sales.records[i];
            if (strcasecmp(r->item_name, name) == 0) {
                printf("  "); print_date(r->date);
                printf("  x%d  $%.2f\n", r->qty, r->total);
                total += r->total; cnt++;
            }
        }
        printf("  Count: %d  Revenue: $%.2f\n", cnt, total);
    } else if (f == 2) {
        print_line('-', LINE_LEN);
        for (int i = 0; i < store->restock.count; i++) {
            RestockRecord *r = &store->restock.records[i];
            printf("  "); print_date(r->date);
            printf("  %-20s +%d\n", r->item_name, r->qty_added);
        }
        printf("Total restock events: %d\n", store->restock.count);
    } else {
        print_line('-', LINE_LEN);
        float total = 0;
        for (int i = 0; i < store->sales.count; i++) {
            SaleRecord *r = &store->sales.records[i];
            printf("  "); print_date(r->date);
            printf("  %-20s x%d  $%.2f\n", r->item_name, r->qty, r->total);
            total += r->total;
        }
        printf("Total: $%.2f\n", total);
    }
    print_line('=', LINE_LEN);
    press_enter();
}

// employee mangagement
void owner_employee_menu(Store *store) {
    int choice;
    do {
        clear_screen();
        print_line('=', LINE_LEN);
        printf("         EMPLOYEE MANAGEMENT\n");
        print_line('=', LINE_LEN);
        printf("  1. View All Employees\n");
        printf("  2. Add Employee\n");
        printf("  3. Remove Employee\n");
        printf("  4. Set Salary\n");
        printf("  5. Set Sales Target\n");
        printf("  6. View Attendance Log\n");
        printf("  0. Back\n");
        print_line('=', LINE_LEN);
        printf("  Choice: ");
        choice = safe_read_int();
        
        switch (choice) {
            case 1: owner_view_employees(store);break;
            case 2: owner_add_employee(store);break;
            case 3: owner_remove_employee(store);break;
            case 4: owner_set_salary(store);break;
            case 5: owner_set_sales_target(store);break;
            case 6: owner_view_attendance(store);break;
            case 0: break;
            default: printf("  Invalid.\n"); press_enter(); break;
        }
    } while (choice != 0);
}

void owner_view_employees(Store *store) {
    clear_screen();
    print_line('=', LINE_LEN);
    printf("  %-4s %-15s %-12s %-8s %s\n",
        "ID", "Name", "Role", "Salary", "Target");
    print_line('-', LINE_LEN);
    if (store->emp.count == 0) {
        printf("  No employees.\n");
    } else {
        for (int i = 0; i < store->emp.count; i++) {
            Employee *e = &store->emp.list[i];
            printf("  %-4d %-15s %-12s $%-7.2f %d\n", e->id, e->name, e->role, e->salary, e->target);
        }
    }
    print_line('=', LINE_LEN);
    press_enter();
}

void owner_add_employee(Store *store) {
    clear_screen();
    Employee e = {0};
    
    if (e.id = (store->emp.count > 0)){
        store->emp.list[store->emp.count - 1].id + 1;
    } else {
        1001;
    }
    
    printf("Name: "); safe_read_string(e.name, sizeof(e.name));
    printf("Rol: "); safe_read_string(e.role, sizeof(e.role));
    printf("Salary($): "); e.salary = safe_read_float();
    printf("Commission rate: "); e.commission_rate = safe_read_float();
    printf("Sales target: "); e.target = safe_read_int();
    e.bonus_multiplier = 1.0;
    
    emp_push(&store->emp, e);
    printf("Employee added. ID = %d\n", e.id);
    press_enter();
}

void owner_remove_employee(Store *store) {
    clear_screen();
    printf("  Employee ID to remove: ");
    int id = safe_read_int();
    int idx = emp_find_by_id(&store->emp, id);
    if (idx < 0) {
        printf("  Employee ID %d not found.\n", id);
    } else {
        printf("  Removing %s...\n", store->emp.list[idx].name);
        for (int i = idx; i < store->emp.count - 1; i++){
            store->emp.list[i] = store->emp.list[i + 1];
            store->emp.count--;
        }
        printf("  Employee removed.\n");
    }
    press_enter();
}

void owner_set_salary(Store *store) {
    clear_screen();
    printf("  Employee ID: "); int id = safe_read_int();
    int idx = emp_find_by_id(&store->emp, id);
    if (idx < 0) { printf("  Not found.\n"); }
    else {
        printf("  New salary for %s: $", store->emp.list[idx].name);
        store->emp.list[idx].salary = safe_read_float();
        printf("  Salary updated.\n");
    }
    press_enter();
}

void owner_set_sales_target(Store *store) {
    clear_screen();
    printf("  Employee ID: "); int id = safe_read_int();
    int idx = emp_find_by_id(&store->emp, id);
    if (idx < 0) { printf("  Not found.\n"); }
    else {
        printf("  New target for %s: ", store->emp.list[idx].name);
        store->emp.list[idx].target = safe_read_int();
        printf("  Target updated.\n");
    }
    press_enter();
}

void owner_view_attendance(Store *store) {
    clear_screen();
    print_line('=', LINE_LEN);
    printf("  ATTENDANCE LOG\n");
    print_line('-', LINE_LEN);
    if (store->attend.count == 0) {
        printf("  No attendance records.\n");
    } else {
        printf("  %-6s %-10s %s\n", "EmpID", "Date", "Present");
        for (int i = 0; i < store->attend.count; i++) {
            AttendanceEntry *a = &store->attend.entries[i];
            printf("  %-6d ", a->employee_id);
            print_date(a->date);
            printf("  %s\n", a->present ? "YES" : "NO");
        }
    }
    print_line('=', LINE_LEN);
    press_enter();
}

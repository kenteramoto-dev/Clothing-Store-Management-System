#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "utils.h"

#define LOW_STOCK_LIMIT 5
#define INITIAL_CAPACITY 8

void clear_screen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void press_enter(void) {
    printf("\nPress ENTER to continue...");
    flush_stdin();
    getchar();
}

void print_line(char ch, int len) {
    for (int i = 0; i < len; i++) putchar(ch);
    putchar('\n');
}

Date today(void) {
    time_t raw_time = time(NULL);
    struct tm *tm_info = localtime(&raw_time);
    Date date;
    date.year = tm_info->tm_year + 1900;
    date.month = tm_info->tm_mon + 1;
    date.day = tm_info->tm_mday;
    return date;
}

bool date_equal(Date first, Date second) {
    return first.year == second.year && first.month == second.month && first.day == second.day;
}

bool date_in_range(Date date, Date from, Date to) {
    int date_value = date.year * 10000 + date.month * 100 + date.day;
    int from_value = from.year * 10000 + from.month * 100 + from.day;
    int to_value = to.year * 10000 + to.month * 100 + to.day;
    return date_value >= from_value && date_value <= to_value;
}

void print_date(Date date) {
    printf("%04d-%02d-%02d", date.year, date.month, date.day);
}

void flush_stdin(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void safe_read_string(char *buffer, int max_len) {
    if (fgets(buffer, max_len, stdin)) {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

int safe_read_int(void) {
    char buffer[64];
    safe_read_string(buffer, sizeof(buffer));
    return atoi(buffer);
}

float safe_read_float(void) {
    char buffer[64];
    safe_read_string(buffer, sizeof(buffer));
    return (float)atof(buffer);
}

void inv_init(Inventory *inventory) {
    inventory->capacity = INITIAL_CAPACITY;
    inventory->count = 0;
    inventory->items = (Item *)malloc(inventory->capacity * sizeof(Item));
    if (!inventory->items) { perror("malloc"); exit(1); }
}

void inv_push(Inventory *inventory, Item item) {
    if (inventory->count == inventory->capacity) {
        inventory->capacity *= 2;
        inventory->items = (Item *)realloc(inventory->items, inventory->capacity * sizeof(Item));
        if (!inventory->items) { perror("realloc"); exit(1); }
    }
    inventory->items[inventory->count++] = item;
}

void inv_free(Inventory *inventory) {
    free(inventory->items);
    inventory->items = NULL;
    inventory->count = 0;
    inventory->capacity = 0;
}

int inv_find(Inventory *inventory, const char *name) {
    for (int i = 0; i < inventory->count; i++)
        if (strcasecmp(inventory->items[i].name, name) == 0)
            return i;
    return -1;
}

// Loads inventory items from a CSV file (name,size,color,price,stock per
// line). Returns true if the file existed and was read (even if it turned
// out to be empty). Returns false if the file couldn't be opened, so the
// caller can fall back to default/seed data.
bool inv_load(Inventory *inventory, const char *filepath) {
    FILE *fp = fopen(filepath, "r");
    if (!fp) return false;

    char line[256];
    while (fgets(line, sizeof(line), fp)) {
        // Strip trailing newline / carriage return
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }
        if (len == 0) continue; // skip blank lines

        Item it = {0};
        int parsed = sscanf(line, "%49[^,],%19[^,],%29[^,],%f,%d",
                             it.name, it.size, it.color, &it.price, &it.stock);
        if (parsed == 5) {
            inv_push(inventory, it);
        }
    }
    fclose(fp);
    return true;
}

// Writes the full inventory out to a CSV file, overwriting any previous
// contents. Called after any change (add/remove/sell/restock) so the data
// survives the next time the program is run.
void inv_save(Inventory *inventory, const char *filepath) {
    FILE *fp = fopen(filepath, "w");
    if (!fp) {
        perror("  Warning: could not save inventory");
        return;
    }
    for (int i = 0; i < inventory->count; i++) {
        Item *it = &inventory->items[i];
        fprintf(fp, "%s,%s,%s,%.2f,%d\n", it->name, it->size, it->color, it->price, it->stock);
    }
    fclose(fp);
}

void emp_init(EmployeeList *employee_list) {
    employee_list->capacity = INITIAL_CAPACITY;
    employee_list->count = 0;
    employee_list->list = (Employee *)malloc(employee_list->capacity * sizeof(Employee));
    if (!employee_list->list) { perror("malloc"); exit(1); }
}

void emp_push(EmployeeList *employee_list, Employee employee) {
    if (employee_list->count == employee_list->capacity) {
        employee_list->capacity *= 2;
        employee_list->list = (Employee *)realloc(employee_list->list, employee_list->capacity * sizeof(Employee));
        if (!employee_list->list) { perror("realloc"); exit(1); }
    }
    employee_list->list[employee_list->count++] = employee;
}

void emp_free(EmployeeList *employee_list) {
    free(employee_list->list);
    employee_list->list = NULL;
    employee_list->count = 0;
    employee_list->capacity = 0;
}

int emp_find_by_id(EmployeeList *employee_list, int id) {
    for (int i = 0; i < employee_list->count; i++)
        if (employee_list->list[i].id == id)
            return i;
    return -1;
}

void sales_init(SalesLog *sales_log) {
    sales_log->capacity = INITIAL_CAPACITY;
    sales_log->count = 0;
    sales_log->records = (SaleRecord *)malloc(sales_log->capacity * sizeof(SaleRecord));
    if (!sales_log->records) { perror("malloc"); exit(1); }
}

void sales_push(SalesLog *sales_log, SaleRecord record) {
    if (sales_log->count == sales_log->capacity) {
        sales_log->capacity *= 2;
        sales_log->records = (SaleRecord *)realloc(sales_log->records, sales_log->capacity * sizeof(SaleRecord));
        if (!sales_log->records) { perror("realloc"); exit(1); }
    }
    sales_log->records[sales_log->count++] = record;
}

void sales_free(SalesLog *sales_log) {
    free(sales_log->records);
    sales_log->records = NULL;
    sales_log->count = 0;
    sales_log->capacity = 0;
}

void restock_init(RestockLog *restock_log) {
    restock_log->capacity = INITIAL_CAPACITY;
    restock_log->count = 0;
    restock_log->records = (RestockRecord *)malloc(restock_log->capacity * sizeof(RestockRecord));
    if (!restock_log->records) { perror("malloc"); exit(1); }
}

void restock_push(RestockLog *restock_log, RestockRecord record) {
    if (restock_log->count == restock_log->capacity) {
        restock_log->capacity *= 2;
        restock_log->records = (RestockRecord *)realloc(restock_log->records, restock_log->capacity * sizeof(RestockRecord));
        if (!restock_log->records) { perror("realloc"); exit(1); }
    }
    restock_log->records[restock_log->count++] = record;
}

void restock_free(RestockLog *restock_log) {
    free(restock_log->records);
    restock_log->records = NULL;
    restock_log->count = 0;
    restock_log->capacity = 0;
}

void attend_init(AttendanceLog *attendance_log) {
    attendance_log->capacity = INITIAL_CAPACITY;
    attendance_log->count = 0;
    attendance_log->entries = (AttendanceEntry *)malloc(attendance_log->capacity * sizeof(AttendanceEntry));
    if (!attendance_log->entries) { perror("malloc"); exit(1); }
}

void attend_push(AttendanceLog *attendance_log, AttendanceEntry entry) {
    if (attendance_log->count == attendance_log->capacity) {
        attendance_log->capacity *= 2;
        attendance_log->entries = (AttendanceEntry *)realloc(attendance_log->entries, attendance_log->capacity * sizeof(AttendanceEntry));
        if (!attendance_log->entries) { perror("realloc"); exit(1); }
    }
    attendance_log->entries[attendance_log->count++] = entry;
}

void attend_free(AttendanceLog *attendance_log) {
    free(attendance_log->entries);
    attendance_log->entries = NULL;
    attendance_log->count = 0;
    attendance_log->capacity = 0;
}

Finance calc_finance(Store *store) {
    Finance finance = {0};
    for (int i = 0; i < store->sales.count; i++)
        finance.income += store->sales.records[i].total;
    for (int i = 0; i < store->emp.count; i++)
        finance.spending += store->emp.list[i].salary;
    UtilityBill *bill = &store->utility;
    finance.spending += bill->renting + bill->electricity + bill->water + bill->garbage + bill->internet;
    for (int i = 0; i < store->restock.count; i++) {
        RestockRecord *record = &store->restock.records[i];
        int index = inv_find(&store->inv, record->item_name);
        if (index >= 0)
            finance.spending += store->inv.items[index].price * record->qty_added;
    }
    finance.tax = finance.income * 0.07f;
    finance.net_profit = finance.income - finance.spending - finance.tax;
    return finance;
}

double employee_bonus_multiplier(Employee *employee) {
    if (employee->sales > employee->target && employee->absence < 3)
        return 1.1;
    if (employee->sales >= employee->target && employee->absence <= 7)
        return 1.0;
    return 0.9;
}

float employee_net_pay(Employee *employee) {
    float commission = employee->salary * employee->commission_rate * employee->sales;
    return (employee->salary + commission) * (float)employee_bonus_multiplier(employee);
}

bool stock_alert(Inventory *inventory, int threshold) {
    for (int i = 0; i < inventory->count; i++)
        if (inventory->items[i].stock <= threshold)
            return true;
    return false;
}

// Case-insensitive check for whether `needle` appears anywhere inside
// `haystack`. Written manually (instead of using strcasestr) since that
// function isn't available on all compilers/platforms (e.g. some Windows
// setups).
static bool contains_ci(const char *haystack, const char *needle) {
    size_t hay_len = strlen(haystack);
    size_t needle_len = strlen(needle);
    if (needle_len == 0) return true;
    if (needle_len > hay_len) return false;

    for (size_t i = 0; i <= hay_len - needle_len; i++) {
        size_t j = 0;
        while (j < needle_len &&
               tolower((unsigned char)haystack[i + j]) == tolower((unsigned char)needle[j])) {
            j++;
        }
        if (j == needle_len) return true;
    }
    return false;
}

// Like inv_find, but collects every matching item (e.g. same name, different
// size/color) instead of stopping at the first hit. Matches are now
// case-insensitive *substring* matches, so searching "jean" also finds
// "Jeans".
int inv_find_all(Inventory *inventory, const char *name, int *indices, int max_indices) {
    int count = 0;
    for (int i = 0; i < inventory->count && count < max_indices; i++)
        if (contains_ci(inventory->items[i].name, name))
            indices[count++] = i;
    return count;
}
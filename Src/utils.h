#ifndef UTILS_H
#define UTILS_H

#include "struct.h"

#define INVENTORY_FILE "../Data/inventory.txt"

void clear_screen(void);
void press_enter(void);
void print_line(char ch, int len);

Date today(void);
bool date_equal(Date first, Date second);
bool date_in_range(Date date, Date from, Date to);
void print_date(Date date);

void flush_stdin(void);
void safe_read_string(char *buffer, int max_len);
int safe_read_int(void);
float safe_read_float(void);

void inv_init(Inventory *inventory);
void inv_push(Inventory *inventory, Item item);
void inv_free(Inventory *inventory);
int inv_find(Inventory *inventory, const char *name);

void emp_init(EmployeeList *employee_list);
void emp_push(EmployeeList *employee_list, Employee employee);
void emp_free(EmployeeList *employee_list);
int emp_find_by_id(EmployeeList *employee_list, int id);

void sales_init(SalesLog *sales_log);
void sales_push(SalesLog *sales_log, SaleRecord record);
void sales_free(SalesLog *sales_log);

void restock_init(RestockLog *restock_log);
void restock_push(RestockLog *restock_log, RestockRecord record);
void restock_free(RestockLog *restock_log);

void attend_init(AttendanceLog *attendance_log);
void attend_push(AttendanceLog *attendance_log, AttendanceEntry entry);
void attend_free(AttendanceLog *attendance_log);

Finance calc_finance(Store *store);
double employee_bonus_multiplier(Employee *employee);
float employee_net_pay(Employee *employee);

bool stock_alert(Inventory *inventory, int threshold);

int inv_find_all(Inventory *inventory, const char *name, int *indices, int max_indices);
bool inv_load(Inventory *inventory, const char *filepath);
void inv_save(Inventory *inventory, const char *filepath);

#endif
#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include "struct.h"

// login
int  employee_login(Store *store);
void employee_menu(Store *store, int emp_idx);

// Stock
void emp_view_stock(Store *store);
void emp_search_item(Store *store);

// notif
void emp_check_alerts(Store *store);

void emp_restock_item(Store *store, int emp_idx);
void emp_sell_item(Store *store, int emp_idx);

// log
void emp_view_sales_record(Store *store, int emp_idx);
void emp_view_payslip(Store *store, int emp_idx);
void emp_log_attendance(Store *store, int emp_idx);
void emp_view_profile(Store *store, int emp_idx);

#endif

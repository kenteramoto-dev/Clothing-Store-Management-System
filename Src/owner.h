#ifndef OWNER_H
#define OWNER_H

#include "struct.h"

bool owner_login(Store *store);
void owner_menu(Store *store);

// stock
void owner_stock_menu(Store *store);
void owner_view_all_stock(Store *store);
void owner_search_item(Store *store);
void owner_add_item(Store *store);
void owner_remove_item(Store *store);

// finance
void owner_finance_menu(Store *store);
void owner_view_income(Store *store);
void owner_view_spending(Store *store);
void owner_view_bills(Store *store);
void owner_edit_bills(Store *store);
void owner_view_net_profit(Store *store);

// report
void owner_report_menu(Store *store);
void owner_employee_performance(Store *store);
void owner_income_report(Store *store);
void owner_sales_report(Store *store);

// employee_manage
void owner_employee_menu(Store *store);
void owner_add_employee(Store *store);
void owner_remove_employee(Store *store);
void owner_view_employees(Store *store);
void owner_set_salary(Store *store);
void owner_set_sales_target(Store *store);
void owner_view_attendance(Store *store);

#endif

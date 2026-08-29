#ifndef STRUCT_H
#define STRUCT_H

#include <stdbool.h>

typedef struct {
    int hour;
    int minute;
    int seconds;
} Time;

typedef struct {
    int year;
    int month;
    int day;
} Date;

typedef struct {
    char name[50];
    char size[20];
    char color[30];
    float price;
    int stock;
} Item;

typedef struct {
    Item *items;
    int count;
    int capacity;
} Inventory;

typedef struct {
    float renting;
    float electricity;
    float water;
    float garbage;
    float internet;
} UtilityBill;

typedef struct {
    int id;
    char name[50];
    char role[30];
    float salary;
    float commission_rate;
    int sales;
    int target;
    int absence;
    double bonus_multiplier;
} Employee;

typedef struct {
    Employee *list;
    int count;
    int capacity;
} EmployeeList;

typedef struct {
    char item_name[50];
    int qty;
    float unit_price;
    float total;
    Date date;
} SaleRecord;

typedef struct {
    SaleRecord *records;
    int count;
    int capacity;
} SalesLog;

typedef struct {
    char item_name[50];
    int qty_added;
    Date date;
} RestockRecord;

typedef struct {
    RestockRecord *records;
    int count;
    int capacity;
} RestockLog;

typedef struct {
    int employee_id;
    Date date;
    bool present;
} AttendanceEntry;

typedef struct {
    AttendanceEntry *entries;
    int count;
    int capacity;
} AttendanceLog;

typedef struct {
    float income;
    float spending;
    float tax;
    float net_profit;
} Finance;

typedef struct {
    char username[30];
    char password[30];
} Credentials;

typedef struct {
    Inventory inv;
    EmployeeList emp;
    SalesLog sales;
    RestockLog restock;
    AttendanceLog attend;
    UtilityBill utility;
    Credentials owner_creds;
} Store;

#endif
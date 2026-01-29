// Contains preset strings for prompts and file names.
#ifndef PROMPTS_H
#define PROMPTS_H
#include <iostream>
#include <string>
using namespace std;

/*========================= FILE NAMES =========================*/
const string dbName = "test.db";

/*========================= INITIAL SETUP QUERIES =========================*/
const string createTables[] = { // OK: no changes made
                                "CREATE TABLE User(company_name TEXT, address TEXT, email TEXT UNIQUE NOT NULL, "
                                "phone_number TEXT NOT NULL, password TEXT NOT NULL, PRIMARY KEY (company_name, address));",

                                // OK: removed num_orders attribute
                                "CREATE TABLE Vendor(company_name TEXT, address TEXT, email TEXT UNIQUE NOT NULL, "
                                "phone_number TEXT NOT NULL, PRIMARY KEY(company_name, address));", 
                               
                                // OK: changed from product_id, type, quantity, weight
                                // thinking about changing serial_no to TEXT
                                // UPDATE: did NOT change serial_no to TEXT
                                // Add SKU?
                                "CREATE TABLE Item(serial_no INTEGER, variety TEXT NOT NULL, "
                                "weight INTEGER NOT NULL, crop TEXT NOT NULL, grade TEXT NOT NULL, mill TEXT NOT NULL, year TEXT NOT NULL, " 
                                "purchased INTEGER DEFAULT 0, PRIMARY KEY (serial_no));",
                            
                                // thinking about changing order_id to TEXT
                                // UPDATE: did NOT change order_id to TEXT
                                "CREATE TABLE Milling_Request(order_id INTEGER, date_written TEXT NOT NULL, "
                                "ship_date TEXT NOT NULL, ship_method TEXT NOT NULL, arrival_date TEXT NOT NULL, status INTEGER DEFAULT 0, "
                                "PRIMARY KEY (order_id));",
                                
                                "CREATE TABLE Inventory(serial_no INTEGER, company_name TEXT, address TEXT, "
                                "FOREIGN KEY (serial_no) REFERENCES Item(serial_no), FOREIGN KEY (company_name) REFERENCES User(company_name), "
                                "FOREIGN KEY (address) REFERENCES User(address), PRIMARY KEY (serial_no, company_name, address));", 
                                
                                // company name, address FROM VENDOR, product_id ALL ARE PRIMARY KEYS 
                                // ***RELATION BETWEEN VENDOR AND MILLING REQUEST, NOT ITEMS!
                                "CREATE TABLE Sends(company_name TEXT, address TEXT, order_id INTEGER, "
                                "FOREIGN KEY (company_name) REFERENCES Vendor(company_name), FOREIGN KEY (address) REFERENCES Vendor(address), "
                                "FOREIGN KEY (order_id) REFERENCES Milling_Request(order_id), PRIMARY KEY (company_name, address, order_id));", 
                                
                                // product_id FROM ITEM, order_id FROM MILLING REQUEST
                                "CREATE TABLE Orders(serial_no INTEGER, order_id INTEGER, " 
                                "FOREIGN KEY (serial_no) REFERENCES Item(serial_no), "
                                "FOREIGN KEY (order_id) REFERENCES Milling_Request(order_id) PRIMARY KEY (serial_no, order_id));" };

/*========================= TEXT PROMPTS FOR THE USER =========================*/
const string addUserPrompts[] = { "Enter your company's name: ",
                                  "Enter your company's address: ", 
                                  "Enter your company's email: ", 
                                  "Enter your company's phone number: ", 
                                  "Create a password: " };

const string addVendorPrompts[] = { "Enter company's name: ", 
                                    "Enter company's address: ",
                                    "Enter company's email: ", 
                                    "Enter company's phone number: " };

// Item - {serial_no, variety, weight, crop, grade, mill, year, purchased}
const string addItemPrompts[] = { "Enter the product serial number: ", 
                                  "Enter the product variety: ", 
                                  "Enter the product weight: ",
                                  "Enter the crop: ", 
                                  "Enter the product grade: ", 
                                  "Enter the product's milling location: ", 
                                  "Enter the year the product was produced: " };

const string dashboardPrompts[] = { "HOME\n1) User Settings\n2) Vendors\n3) Items\n4) Milling Requests\n5) Help Menu\n6) EXIT",
                                    "USER SETTINGS\n1) Edit User 2) MAIN MENU", 
                                    "VENDORS\n1) Add 2) Edit 3) Get 4) Delete 5) Generate Milling Request 6) MAIN MENU", 
                                    "ITEMS\n1) Add 2) Edit 3) Get 4) Delete 5) MAIN MENU",
                                    "MILLING REQUESTS\n1) Edit 2) Get 3) Delete 4) MAIN MENU", 
                                    "HELP MENU\n1) MAIN MENU", 
                                    "<) PREV   >) NEXT" };

// item/Milling Request?

/*========================= QUERY SUBSTRINGS =========================*/
const string sqliteKeywords[] = { "INSERT INTO ",
                                  "UPDATE ",
                                  "SELECT ", 
                                  " VALUES ", 
                                  "LIMIT", 
                                  "OFFSET" };

const string tableNames[] = { "User",
                              "Vendor", 
                              "Item",
                              "Milling Request",
                              "Inventory", 
                              "Orders",
                              "Sends" };

const string userAttr[] = { "company_name", 
                            "address",  
                            "email", 
                            "phone_number", 
                            "password" };

const string vendorAttr[] = { "company_name", 
                              "address",  
                              "email", 
                              "phone_number" };

const string itemAttr[] = { "serial_no", 
                            "variety", 
                            "weight",
                            "crop", 
                            "grade", 
                            "mill", 
                            "year", 
                            "purchased" };

const string millReqAttr[] = { "order_id", 
                               "date_written", 
                               "ship_date",
                               "ship_method",
                               "arrival_date", 
                               "status" };

/*========================= SIZE OF DICTIONARIES =========================*/
const int createTablesSize = sizeof(createTables)/sizeof(createTables[0]);

const int addUserSize = sizeof(addUserPrompts)/sizeof(addUserPrompts[0]);
const int addVendorSize = sizeof(addVendorPrompts)/sizeof(addVendorPrompts[0]);
const int addItemSize = sizeof(addItemPrompts)/sizeof(addItemPrompts[0]);

const int tableNamesSize = sizeof(tableNames)/sizeof(tableNames[0]);
const int sqliteKeywordsSize = sizeof(sqliteKeywords)/sizeof(sqliteKeywords[0]);

// user, vendor, item, mill_req
const int userAttrSize = sizeof(userAttr)/sizeof(userAttr[0]);
const int vendorAttrSize = sizeof(vendorAttr)/sizeof(vendorAttr[0]);
const int itemAttrSize = sizeof(itemAttr)/sizeof(itemAttr[0]);
const int millReqAttrSize = sizeof(millReqAttr)/sizeof(millReqAttr[0]);

const int vendorOffset = userAttrSize;
const int itemOffset = userAttrSize + vendorAttrSize;
const int millReqOffset = userAttrSize + vendorAttrSize + itemAttrSize;

const int totalAttrSize = userAttrSize + vendorAttrSize + itemAttrSize + millReqAttrSize;

#endif
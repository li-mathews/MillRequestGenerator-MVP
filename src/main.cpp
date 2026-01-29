/***********************************************************
 * main.cpp - Liam Mathews
 *  
 * Description: An MVP for a dashboard application. Will manage inventory, 
 *              generate milling requests, store vendors 
 * 
 * 
 * Made using the SQLite Amalgamation directly imported VS Code C/C++
 * Embedded Python
 * Compile: make
 * 
 * Compile using bash
 * 
 * Specify proper Python installation (3.11.7):
 * export PATH=/c/msys64/mingw64/bin:$PATH
 * export PYTHONHOME=/c/msys64/mingw64  
 * export PYTHONPATH=/c/msys64/mingw64/lib/python3.11
 **********************************************************/
#include <iostream>
#include "databaseMethods.h"
#include "dashboard.h"
#include "sqlite3.h"
using namespace std;

#define DEBUG_PRINTF 0

int main(){
    SQLite3Wrapper *dbObject = new SQLite3Wrapper();
    Dashboard *dashObject = new Dashboard();

    cout << "Adding an Item...\n\n";

    // manually invoke user setup for testing
    dbObject->addItem(DB_USER);
    dashObject->userControl(dbObject);

    delete dbObject;
    delete dashObject;
}


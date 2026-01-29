/***********************************************
 * databaseMethods.h - Liam Mathews
 *  
 * Description: Contains declaration of wrapper class to 
 * create and control a database using SQLite.
 **********************************************/
#ifndef DATABASE_METHODS_H
#define DATABASE_METHODS_H
#define PY_SSIZE_T_CLEAN

#include <iostream>
#include <cstdlib>
#include <fstream>
#include <string>
#include <Python.h>
#include <chrono>
#include <thread>
#include <ctime>
#include "sqlite3.h"
#include "prompts.h"
using namespace std;

// enum denoting entities in the DB Schema, ALL/NONE operate on 
// either all items or none
enum EntityType{ DB_USER, DB_VENDOR, DB_ITEM, DB_MILL_REQUEST, ALL, NONE, ERROR };

// enum OpType{ ADD, PRINT, EDIT, DELETE, GET }; // **DEPRECATED** types of operations to perform on data

// encapsulates access to SQLite API methods
class SQLite3Wrapper{
    private:
        sqlite3* db; // pointer to the database
        sqlite3_stmt* stmt; // pointer to stmt object
        int errCode; // self-explanatory
        const char* zSql; // C-style string containing the query
        int nBytes; // size of message to be sent in statement execution (if necessary)

        int userSetup; // boolean-esque value that controls user setup sequence
        string currentUser; // similar to a cache, holds name of current user for faster access

        struct Buffer{
            string pkBuffer[totalAttrSize]; // holds primary keys of selected row
            EntityType focus;
        };

        Buffer currentEntity;
        // const char *setupQueries[SETUP_QUERIES]; **DEPRECATED**

        // used in concatenation function to create queries
        enum ConcatType{ STRING_MID, STRING_END, INT_MID, INT_END, ITOS, STOI, SANS };

        // enums denote the indecies of each attribute in PKBuffer
        enum UserAttr { USR_NAME = 0, USR_ADDRESS = 1, USR_EMAIL = 2, USR_PHONE = 3, USR_PSWD = 4 };
        enum VendorAttr { VEN_NAME = 5, VEN_ADDR = 6, VEN_EMAIL = 7, VEN_PHONE = 8 };
        enum ItemAttr { ITM_SER = 9, ITM_VAR = 10, ITM_WGT = 11, ITM_CROP = 12, ITM_GRD = 13, ITM_MILL = 14, ITM_YR = 15 };
        enum MillAttr { MILL_ID = 16, MILL_DT = 17, MILL_SHP = 18, MILL_MTD = 19, MILL_ARRV = 20 };
    public:
        /*===================== SETUP METHODS =====================*/
        SQLite3Wrapper(); // constructor sets up/opens the database
        int checkFile();
        // void setSetupQueries(); // performs initial setup of the table in SQLite **DEPRECATED**

        /*===================== OPERATIONAL METHODS =====================*/
        void processSqlite(const char *); // performs typical SQLite API command routine

        void addItem(EntityType); // insert item into database
        void editItem(EntityType); // change an item in the database
        void getItem(EntityType); // retrieve one or more items from the database
        void getItemList(EntityType, string[], int, int);
        // string getAttr(EntityType); may not need this
        void deleteItem(EntityType); // delete a row from the database

        int getItemCount(EntityType);
        int retrieveOffset(EntityType);

        void generateMillingRequest(); // gathers necessary data to write a Milling Request
        void exportMillingRequest(int, string, string);
        string getCurrentDate();
        // void exportMillingRequest(const char*[]); **DEPRECATED** // formats the data gathered and exports as a .docx file

        // concatenates strings together to form queries 
        void commandGeneration(string &, string &, ConcatType);

        string getCurrentUser();

        /*===================== ROUTINE METHODS =====================*/
        // print errors to the terminal along with their error message
        // success flags are ignored
        void errCheck(int err){ errCode = err;
                                cout << err << " " << sqlite3_errmsg(db) << endl;
                                (errCode != SQLITE_OK && errCode != SQLITE_DONE) ?
                                cout << "Error Code: " << errCode << " Error Message: " << sqlite3_errmsg(db) << endl 
                                : cout << ""; }
        void zSqlReset(){ zSql = "\0"; } // reset string that holds queries
        void setPKBuffer(string, int); // 
        string getPKBuffer(int);
        // void setPKBuffer(string, EntityType); **DEPRECATED**
        void printPKBuffer(); // debugging for PKBuffer to validate contents
        void resetPKBuffer(EntityType); // sets all indecies of PKBuffer to "\0"

        void printCurrentUser(){ cout << currentUser << endl; }

        /*===================== HOUSEKEEPING METHODS =====================*/
        ~SQLite3Wrapper(); // destructor will release the DB access variables
};
#endif



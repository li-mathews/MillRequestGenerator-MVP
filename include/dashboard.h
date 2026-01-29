/***********************************************
 * dashboard.h - Liam Mathews
 *  
 * Description: Contains declaration of dashboard class, which
 * handles printing to the terminal, receiving and processing
 * user requests in cooperation with SQLite3Interface class.
 **********************************************/
#ifndef DASHBOARD_H
#define DASHBOARD_H

// #include <iostream>
#include "databaseMethods.h"
// using namespace std;

// max number of items to be displayed at once
#define RESULT_LIMIT 10

// retrieves data from the database, displays to user, receives
// inputs from user and manages inputs to call database methods
class Dashboard{
    private:
        string QueryResults[RESULT_LIMIT]; // holds information to be displayed in comma separated primary keys 
        int offset; // starting point when retrieving data in query generation, and COUNT of items in target table

        enum AppStatus { IN_USE, EXIT };
        enum DashType { MAIN = 0, USER_DASH = 1, VENDOR_DASH = 2, ITEM_DASH = 3, MILL_REQUEST_DASH = 4, HELP_DASH = 5, PAGE_DASH = 6 };
        enum Pagination { NEXT, PREV };        

        AppStatus appState;
        DashType screenState;
    public:
        Dashboard();

        void userControl(SQLite3Wrapper*); // main loop of functionality, program ends when user exits
        void getDashData(DashType, SQLite3Wrapper*); // fetches QueryResults for current screen
        EntityType getTargetType(DashType); // converts a DashType to an EntityType
        void commandExecute(DashType, int, int, SQLite3Wrapper*); // execute commands on data in DB

        void pagination(Pagination, EntityType, SQLite3Wrapper*); // Validates changes to offset

        void printDashboard();
        void resetQueryResults();

        ~Dashboard();
};


#endif
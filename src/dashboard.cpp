/***********************************************
 * dashboard.cpp - Liam Mathews
 *  
 * Description: Contains definitions of Dashboard 
 * class that loosely couples with SQLite3 Wrapper
 * class to provide user control in terminal. 
 **********************************************/
#include "dashboard.h"

// GOOD, no further review required
Dashboard::Dashboard()
{
    appState = IN_USE;
    screenState = MAIN;

    offset = 0;
}


// issues: we need to align menu options with the actual command
// solution: create an offset, run case-by-case

// HOME 1) User Settings 2) Vendors 3) Items 4) Milling Requests 5) Help Menu 6) EXIT  ## NO OFFSET NEEDED ##
// USER SETTINGS 1) Edit User 2) MAIN MENU ## IF OP IS 2 OFFSET IS 3 ELSE 0 ## 
// VENDORS 1) Add 2) Edit 3) Get 4) Delete 5) Generate Milling Request 6) MAIN MENU ## -1 OFFSET NEEDED ## 
// ITEMS 1) Add 2) Edit 3) Get 4) Delete ## -1 OFFSET NEEDED ##
// MILLING REQUESTS 1) Edit 2) Get 3) Delete  ## NO OFFSET NEEDED ##
// HELP MENU 1) MAIN MENU


// enum DashType { MAIN, USER_DASH, VENDOR_DASH, ITEM_DASH, MILL_REQUEST_DASH, HELP_DASH };
void Dashboard::userControl(SQLite3Wrapper* dbPtr)
{
    // choose operation, and which item you would like to perform it on
    int opSelect, itemIndex, isOpScreen, opOffset;
    // char opSelect
    DashType targetType = MAIN; // 
    // user selects the "EXIT" option from the Main Menu
    while(appState != EXIT){
        system("clear");
        // cout << "\n\n";

        // opSelect = 0; redundant
        // itemIndex = 0; redundant 
        isOpScreen = 1;
        opOffset = 0;
        // getTarget = 1;
        
        switch(screenState){
            case MAIN:
                offset = 0; // when returning to main, offset should be set to zero
                // isOpScreen = 0;

                // "HOME\n1) User Settings\n2) Vendors\n3) Items\n4) Milling Requests\n5) Help Menu\n6) EXIT"
                cout << dashboardPrompts[MAIN] << endl; 
                cout << "Select an option: ";
                cin >> opSelect;
                
                while(opSelect < 0 || opSelect > 6){ 
                    cout << "Invalid input, please try again: ";
                    cin >> opSelect; 
                }

                if(opSelect < 6){
                    screenState = static_cast<DashType>(opSelect);
                }else{
                    appState = EXIT;
                }

                isOpScreen = 0;
            break;

            case USER_DASH:
                // cout << "USER\n";
                //getDashData(USER_DASH, dbPtr);
                targetType = USER_DASH;
                resetQueryResults();
                QueryResults[0] = dbPtr->getCurrentUser();
                cout << dashboardPrompts[USER_DASH] << endl;
                // cout << "OpOffset: " << opOffset << endl;
                // do not set opOffset here, since we do not want the option to add more Users
                // "USER SETTINGS\n1) Edit User 2) MAIN MENU"
            break;

            case VENDOR_DASH:
                targetType = VENDOR_DASH;
                getDashData(VENDOR_DASH, dbPtr);
                cout << dashboardPrompts[VENDOR_DASH] << endl;
                cout << dashboardPrompts[PAGE_DASH] << endl;
                opOffset = -1;
                // "VENDORS\n1) Add 2) Edit 3) Get 4) Delete 5) Generate Milling Request 6) MAIN MENU\n"
            break;

            case ITEM_DASH:
                // cout << "ITEM\n";
                targetType = ITEM_DASH;
                getDashData(ITEM_DASH, dbPtr);
                cout << dashboardPrompts[ITEM_DASH] << endl;
                cout << dashboardPrompts[PAGE_DASH] << endl;
                opOffset = -1;
                // "ITEMS\n1) Add 2) Edit 3) Get 4) Delete 5) MAIN MENU\n"
                // need offset cases for Delete and MAIN MENU 
            break;

            case MILL_REQUEST_DASH:
                // cout << "MILL REQ\n";
                targetType = MILL_REQUEST_DASH;
                getDashData(MILL_REQUEST_DASH, dbPtr);
                cout << dashboardPrompts[MILL_REQUEST_DASH] << endl;
                cout << dashboardPrompts[PAGE_DASH] << endl;
                // cout << "MILLING REQUESTS\n1) Get 2) Edit 3) Delete";
                // "MILLING REQUESTS\n1) Edit 2) Get 3) Delete 4) MAIN MENU"
                // need offset case for MAIN MENU
            break;

            case HELP_DASH:
                isOpScreen = 0;
                // print help menu
                cout << dashboardPrompts[HELP_DASH] << endl;
                cin >> opSelect;
                // cin.ignore() instead?
                screenState = MAIN;
                // cout << "1) MAIN MENU";
            break;
            default:
                cout << "Out of range input, returning to Main Menu." << endl;
                screenState = MAIN; 
        }

        if(isOpScreen){
            // cout << "This is an Operation Screen!" << endl;
            printDashboard();
            cout << "Select an operation: ";
            cin >> opSelect;

            // (targetType == USER_DASH && opSelect == 3) ? opOffset = 2 : opOffset = opOffset; Think I got option numbers/array indecies mixed
            // (targetType == USER_DASH && opSelect == 2) ? opOffset = 3 : opOffset = 0;
            if(targetType == USER_DASH && opSelect == 2){ /*cout << "USER_DASH OFFSET\n";*/ opOffset = 3; }else if(targetType == USER_DASH && opSelect != 2){ /*cout << "USER_DASH NO OFFSET\n";*/ opOffset = 0; }
            if(targetType == ITEM_DASH && opSelect == 5){ /*cout << "ITEM_DASH OFFSET\n";*/ opOffset = 0; }else if(targetType == ITEM_DASH && opSelect != 5){ /*cout << "ITEM_DASH ALT OFFSET\n";*/ opOffset = -1; }
            if(targetType == MILL_REQUEST_DASH && opSelect == 4){ opOffset = 1; }else if(targetType == MILL_REQUEST_DASH && opSelect != 4){ opOffset = 0; }

            // (targetType == ITEM_DASH && opSelect == 5) ? opOffset = 1 : opOffset = -1;
            // (targetType == MILL_REQUEST_DASH && opSelect == 4) ? opOffset = 1 : opOffset = 0;

            // cout << "Outgoing offset: " << opOffset << endl;

            if(!(opSelect+opOffset == 0) && !(opSelect+opOffset == 5)){
                cout << "Select an item: ";
                cin >> itemIndex;
            }
            commandExecute(targetType, opSelect+opOffset, itemIndex, dbPtr);
        }
    }
}

// populates array of strings with primary keys of current entity 
// we want to display based on which submenu is being viewed
// GOOD, no further review necessary
void Dashboard::getDashData(DashType entity, SQLite3Wrapper* dbPtr)
{
    resetQueryResults();
    dbPtr->getItemList(getTargetType(entity), QueryResults, RESULT_LIMIT, offset);
}

// Converts DashTypes to EntityTypes
// GOOD, no further review necessary
EntityType Dashboard::getTargetType(DashType target)
{
    switch(target){
        case USER_DASH:
            return DB_USER;
        break;

        case VENDOR_DASH:
            return DB_VENDOR;
        break;

        case ITEM_DASH:
            return DB_ITEM;
        break;

        case MILL_REQUEST_DASH:
            return DB_MILL_REQUEST;
        break;

        default:
            cout << "Error in Dashboard::getTargetType: invalid input." << endl;
    }
    return ERROR;
}

// select index containing primary key combo, pass into setPkBuffer
// should include a check to make sure that dbPtr is initialized and valid
void Dashboard::commandExecute(DashType entity, int operation, int index, SQLite3Wrapper* dbPtr)
{
    if(dbPtr == NULL){
        cout << "Error: uninitialized SQLite3Wrapper ptr in Dashboard::commandExecute.\n";
    }else if(dbPtr != NULL){
        /**/
    }

    switch(operation){
        case 0: // ADD
            cout << "You chose to add" << endl;
            dbPtr->addItem(getTargetType(entity));
        break;

        case 1: // EDIT
            cout << "You chose to edit" << endl;
            cout << "PK Buffer:\n";
            dbPtr->printPKBuffer();
            dbPtr->setPKBuffer(QueryResults[index], dbPtr->retrieveOffset(getTargetType(entity)));
            dbPtr->editItem(getTargetType(entity));
        break;

        case 2: // GET
            cout << "You chose to get" << endl;

            //dbPtr->setPKBuffer(QueryResults[index], dbPtr->retrieveOffset(getTargetType(entity)));
            //dbPtr->getItem(getTargetType(entity));
        break;

        case 3: // DELETE
            cout << "You chose to delete" << endl;

            // dbPtr->setPKBuffer(QueryResults[index], dbPtr->retrieveOffset(getTargetType(entity)));
            // dbPtr->deleteItem(getTargetType(entity));
        break;

        case 4: // ADD MILLING REQUEST
            cout << "You chose to add Milling Request" << endl;

            dbPtr->setPKBuffer(QueryResults[index], dbPtr->retrieveOffset(getTargetType(entity)));
            // dbPtr->addItem(DB_MILL_REQUEST);
            // directly invoke exportMillingRequest to test docx generation
            dbPtr->exportMillingRequest(1, "100", "Koshi");
        break;

        case 5:
            cout << "You chose to Return to Main" << endl;

            screenState = MAIN;
        break;

        // NEXT/PREV are denoted by their decimal ASCII values
        // also accounting for offset 
        case 59:
            cout << "You chose to scroll to prev" << endl;
            pagination(PREV, getTargetType(entity), dbPtr);
        break;

        case 61:
            cout << "You chose to scroll to next" << endl;
            pagination(NEXT, getTargetType(entity), dbPtr);
        break;

        default:
            cout << "Error in Dashboard::commandExecute: invalid input." << endl;
    }
    dbPtr->resetPKBuffer(getTargetType(entity));
    this_thread::sleep_for(chrono::milliseconds(5000));
    
}



// GOOD, no further review required
void Dashboard::printDashboard()
{
    cout << "Print Dashboard has been called!" << screenState << endl;
    for(int i = 0; i < RESULT_LIMIT; i++){
        if(QueryResults[i] == "\0"){
            cout << "End of non-empty entries in QueryResults." << endl;
            break;
        }
        cout << "QueryResults[" << i << "]" << QueryResults[i] << endl;
    }
}

// GOOD, no further review required 
void Dashboard::pagination(Pagination direct, EntityType target, SQLite3Wrapper* dbPtr)
{
    int tempCount = dbPtr->getItemCount(target);
    if(direct == NEXT && (offset+RESULT_LIMIT < tempCount)){
        // make sure max has not been exceeded
        offset+=RESULT_LIMIT;
    }else if(direct == PREV && offset-RESULT_LIMIT > 0){
        offset-=RESULT_LIMIT;
    }else{
        cout << "Error in Dashboard::pagination: cannot scroll further.\n";
    }
    
    //else if(direct == PREV && offset-RESULT_LEN < 0){
    //}else if(direct == NEXT && !(offset+RESULT_LEN < tempCount)){
    //    cout << "No more items to scroll through.\n";
        // check that offset is greater than zero
    //    cout << "Cannot scroll back anymore.\n";
    //}
}

// GOOD, no further review required
void Dashboard::resetQueryResults()
{
    for(int i = 0; i < RESULT_LIMIT; i++){
        QueryResults[i] = "\0";
    }
}

// GOOD, no further review required
Dashboard::~Dashboard()
{

}
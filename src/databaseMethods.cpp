/***********************************************
 * databaseMethods.cpp - Liam Mathews
 *  
 * Description: Contains definitions of wrapper class to 
 * create and control a database using SQLite.
 * 
 * SQLite Commands:
 * 1) CREATE TABLE books (id INTEGER PRIMARY KEY, name TEXT, rating INTEGER);
 * 2) INSERT INTO books VALUES (2, "Perfect Rigor", 10);
 **********************************************/
#define PY_SSIZE_T_CLEAN
#include <iostream>
#include <Python.h>
#include "databaseMethods.h"
using namespace std;

// constructor for the SQLite3Wrapper class
// GOOD, no further review needed
SQLite3Wrapper::SQLite3Wrapper()
{
    userSetup = 1;

    int fileExists = checkFile();
    // setSetupQueries(); **DEPRECATED**

    (fileExists) ? cout << "File exists\n" : cout << "File does not exist\n";

    errCheck(sqlite3_open(dbName.c_str(), &db));

    if(!fileExists){
        cout << "File check" << endl;
        for(int i = 0; i < createTablesSize; i++){
            cout << createTables[i] << endl;
            processSqlite(createTables[i].c_str());
        }
    }else{
        /**/
    }

    resetPKBuffer(ALL);
}

// checks whether DB file exists
// GOOD, no further review needed 
int SQLite3Wrapper::checkFile()
{
    int fileExists;    
    ifstream fileCheck;
    
    fileCheck.open(dbName);
    (fileCheck) ? fileExists = 1 : fileExists = 0;
    
    fileCheck.close();

    cout << "fileExists status: " << fileExists << endl;
    return fileExists;
}

// queries are preprocessed in other functions, but are 
// passed to this function to be executed
// GOOD, no further review needed
void SQLite3Wrapper::processSqlite(const char* op)
{
    // clear zSql, retrieve op
    zSqlReset();
    zSql = op;

    // debugging statement lets us see the query before it is executed
    cout << "Operation to be executed: " << zSql << endl;

    // execute typical sequence, check for errors
    // merge stmt execution with error check
    errCheck(sqlite3_prepare_v2(db, zSql, -1, &stmt, NULL));
    errCheck(sqlite3_step(stmt)); 
    errCheck(sqlite3_reset(stmt));

    cout << "Operation completed successfully\n";
}

// finite state machine receives target from
// argument, interactive routine concatenates
// strings to form SQL queries to insert into DB 
void SQLite3Wrapper::addItem(EntityType entity)
{
    // const char *sendToProcessing; // is this variable redundant?
    string addCommand = "\0", temp = "\0";
    ConcatType commandGenType = STRING_MID; // enum controls concatenation state of query gen
    switch(entity){
        case DB_USER: // User
            addCommand = "INSERT INTO User VALUES (\""; // optimize to prompts.h?           

            for(int i = 0; i < addUserSize; i++){
                cout << addUserPrompts[i];
                getline(cin, temp);

                if(i == 0 && userSetup){
                    currentUser = temp;
                }else if(i == 1 && userSetup){
                    currentUser += ",";
                    currentUser += temp;
                }

                (i == addUserSize-1) ? commandGenType = STRING_END : commandGenType = STRING_MID;
                commandGeneration(addCommand, temp, commandGenType);
            }

            userSetup = 0;
            processSqlite(addCommand.c_str());
        break;

        // Vendor - {(company_name, address), email, phone_number, num_orders} 
        case DB_VENDOR:
            addCommand = "INSERT INTO Vendor VALUES (\"";
            
            cin.ignore();
            for(int i = 0; i < addVendorSize; i++){
                cout << addVendorPrompts[i];
                // cin.ignore();
                getline(cin, temp);
                // cin.ignore();
                (i == addVendorSize-1) ? commandGenType = STRING_END : commandGenType = STRING_MID;
                commandGeneration(addCommand, temp, commandGenType);                
            }

            processSqlite(addCommand.c_str());
        break;

        // Item - {serial_no, variety, weight, crop, grade, mill, year, purchased}
        // Item - {prod_id, type, quantity, weight}
        // need to account for relation tables involving these entities
        // rework to take in mass amounts of items rather than one at a time
        case DB_ITEM:
            addCommand = "INSERT INTO Item (serial_no, variety, weight, crop, grade, mill, year) VALUES (";

            for(int i = 0; i < addItemSize; i++){
                cout << addItemPrompts[i];
                getline(cin, temp);
                cin.ignore();

                if(i == 0){ setPKBuffer(temp, ITM_SER); }
                //if(i == 0){ currentEntity.pkBuffer[ITM_SER] = temp; }

                // (i == addItemSize-1) ? commandGenType++ : commandGenType = 0;
                if(i == 0 || i == 2){
                    commandGenType = ITOS;
                }else if(i == 1){
                    commandGenType = STOI;
                }else if(i == addItemSize-1){
                    commandGenType = STRING_END;
                }else{
                    commandGenType = STRING_MID;
                }

                commandGeneration(addCommand, temp, commandGenType);
            }
            processSqlite(addCommand.c_str());

            // get current user
            resetPKBuffer(DB_USER);
            setPKBuffer(currentUser, 0);

            // optimize this later
            // assumes that PKBuffer contains current user's data
            addCommand = "INSERT INTO Inventory VALUES (" + getPKBuffer(ITM_SER); // currentEntity.pkBuffer[ITM_SER];
            addCommand += ", \"" + getPKBuffer(USR_NAME) + "\", \"";
            addCommand += getPKBuffer(USR_ADDRESS) + "\")";

            processSqlite(addCommand.c_str());


            // then attribute the item to the currently signed-in user
            // using the information for both the user and item to the table
            
        break;

        // also include clauses for Sends and Orders Tables

        // Milling Request - {order_id, date_written, ship_date, ship_method, eta_date, status, document_path}
        // get order id from where?
        // get today's date
        // get the current vendor selected
        // ask user for shipping date
        // ask user for shipping method
        // generate an eta_date
        // to find all pending orders per vendor, find all existing orders for that vendor with status 0
        // forward information to generate Milling Request functions, retrieve generated document path
        case DB_MILL_REQUEST:
            generateMillingRequest();
            // addCommand = "INSERT INTO Milling_Request VALUES(\"";
        break;
        default:
            cout << "Error: input to addItem() not recognized." << endl;
    }
        // sendToProcessing = addCommand.c_str();
}

// the following three methods require information to target existing 
// entities, which will need to be queried

// need to specify which entity -> primary key (parse) -> attribute

// UPDATE TABLE SET ATTRIBUTE WHERE primary_key = key;
// pass in entity, primary keys
void SQLite3Wrapper::editItem(EntityType entity)
{
    // retrieve table, retrieve id 
    // like add method, generate a string using command generation method
    // then send to processSqlite(EDIT, sendToProcessing);
    
    // const char *sendToProcessing;
    string addCommand = "\0", temp = "\0";
    int attrSelect;

    cout << "Which attribute would you like to edit?" << endl;

    switch(entity){
        case DB_USER:
            cout << "1) Company Name 2) Address 3) Email 4) Phone Number 5) Password\n";
            cin >> attrSelect;
            cout << "Enter new value: ";
            cin.ignore();
            getline(cin, temp);
            // cin >> temp;

            addCommand = "UPDATE User SET " + userAttr[attrSelect-1] + " = \"" + temp + "\" WHERE ";
            addCommand += userAttr[0] + " = \"" + getPKBuffer(USR_NAME) + "\" AND " + userAttr[1];
            addCommand += " = \"" + getPKBuffer(USR_ADDRESS) + "\"";

        break;

        case DB_VENDOR: 
            cout << "1) Company Name 2) Address 3) Email 4) Phone Number\n";
            cin >> attrSelect;
            cout << "Enter a new value: ";
            cin.ignore();
            getline(cin, temp);

            addCommand = "UPDATE Vendor SET " + vendorAttr[attrSelect-1] + " = \"" + temp + "\" WHERE ";
            addCommand += vendorAttr[0] + " = \"" + getPKBuffer(VEN_NAME) + "\" AND \"" + vendorAttr[1] + "\" = ";
            addCommand += getPKBuffer(VEN_ADDR);
        break;

        case DB_ITEM:
            cout << "1) Serial Number 2) Variety 3) Weight 4) Crop 5) Grade 6) Mill 7) Year\n";
            cin >> attrSelect;
            cout << "Enter a value: ";
            cin.ignore();
            getline(cin, temp);

            addCommand = "UPDATE Item SET " + itemAttr[attrSelect-1] + " =\"" + temp + "\" WHERE ";
            addCommand += itemAttr[0] + " = " + getPKBuffer(ITM_SER);
        break;

        case DB_MILL_REQUEST:
        break;
        default:
            cout << "Error in SQLite3Wrapper edit Item" << endl;
    }
    processSqlite(addCommand.c_str());
}

// needs EntityType, limit and offset
// gets all items in a specified row when selected from the dashboard
void SQLite3Wrapper::getItem(EntityType entity)
{
    string addCommand = "\0", temp = "\0";
    int offset, length, tempOffStart, tempOffEnd;

    zSqlReset();

    // like add method, generate a string using command generation method
    // parse string
    switch(entity){
        case DB_USER:
        // check pkBuffer struct, Make sure it is in correct state
            // addCommand = "SELECT * FROM User WHERE company_name = \"pkBuffer[0]\" AND address = \"pkBuffer[1]\""; 
            // get indecies from pKBuffer
            // set an offset for SQlite logic, set length for number of attributes
            addCommand = "SELECT * FROM User WHERE " + userAttr[0] + " = \"" + getPKBuffer(USR_NAME);
            addCommand += "\" AND " + userAttr[1] + " = \"" + getPKBuffer(USR_ADDRESS) + "\"";
            offset = UserAttr::USR_NAME;
            length = userAttrSize;
            break;

        case DB_VENDOR:
            // check pkBuffer struct, make sure it is in correct state
            // addCommand = "SELECT * FROM Vendor WHERE company_name = \"pkBuffer[0]\" AND address = \"pkBuffer[1]\"";
            addCommand = "SELECT * FROM Vendor WHERE " + vendorAttr[0] + " = \"" + getPKBuffer(VEN_NAME);
            addCommand = "\" AND " + vendorAttr[1] + " = \"" + getPKBuffer(VEN_ADDR); 
            offset = VendorAttr::VEN_NAME;
            length = vendorAttrSize;
        break;

        case DB_ITEM:
            // check pkBuffer struct, make sure it is in correct state 
            // addCommand = "SELECT * FROM Item WHERE serial_no = pkBuffer[0]";
            addCommand = "SELECT * FROM Item WHERE " + itemAttr[0] + " = " + getPKBuffer(ITM_SER);
            offset = ItemAttr::ITM_SER;
            length = itemAttrSize;
        break;

        case DB_MILL_REQUEST:
            // check pkBuffer struct, make sure it is in correct state
            // addCommand = "SELECT * FROM Milling_Request WHERE order_id = pkBuffer[0]";
            addCommand = "SELECT * FROM Milling_Request WHERE " + millReqAttr[0] + " = " + getPKBuffer(MILL_ID);
            offset = MillAttr::MILL_ID;
            length = millReqAttrSize;
        break;

        default:
            cout << "Error" << endl;
            return;
    }

    zSql = addCommand.c_str();
    errCheck(sqlite3_prepare_v2(db, zSql, -1, &stmt, NULL));
    errCheck(sqlite3_step(stmt)); 
    
    tempOffStart = offset;
    tempOffEnd = offset;
    while(errCode != SQLITE_DONE && offset < (tempOffStart+length)){
        for(int j = 0; sqlite3_column_text(stmt, j) != NULL; j++){
            cout << sqlite3_column_text(stmt, j) << endl;
            setPKBuffer((const char *)sqlite3_column_text(stmt, j), tempOffEnd);
            // currentEntity.pkBuffer[tempOffEnd] = (const char *)sqlite3_column_text(stmt, j);
            tempOffEnd++;
        }
        errCheck(sqlite3_step(stmt));
        offset++;
    }
    // merge stmt execution with error check
    // have a reset flag? resetPKBuffer();
    // turn temp string into a comma separated list of attributes, then send to setPKBuffer();
    // return "Test";
    cout << "End of GetItem" << endl;
    errCheck(sqlite3_reset(stmt));
}


// grabs primary keys of target table in groups of 10 to display 
// to the user, limit and offset change depending on "pagination"
// GOOD, no further review required
void SQLite3Wrapper::getItemList(EntityType entity, string result[], int limit, int offset)
{
    zSqlReset();
    string addCommand = "\0", temp = "\0";
    int i = 0;
    // optimize into prompts.h later 
    switch(entity){
        case DB_USER:
            addCommand = "SELECT company_name, address FROM User LIMIT ";
        break;

        case DB_VENDOR:
            addCommand = "SELECT company_name, address FROM Vendor LIMIT ";
        break;

        case DB_ITEM:
            addCommand = "SELECT serial_no FROM Item LIMIT ";
        break;

        case DB_MILL_REQUEST:
            addCommand = "SELECT order_id FROM Milling_Request LIMIT ";
        break;

        default:
            cout << "Error in SQLite3Wrapper getItemList, invalid input.";
    }

    temp = to_string(limit);
    commandGeneration(addCommand, temp, SANS);
    addCommand += " OFFSET ";
    temp = to_string(offset);
    commandGeneration(addCommand, temp, SANS); 

    zSql = addCommand.c_str();

    errCheck(sqlite3_prepare_v2(db, zSql, -1, &stmt, NULL));
    errCheck(sqlite3_step(stmt)); // merge stmt execution with error check

    // either go until we reach the limit, filling the array
    // or until the command is complete, no more items SQLITE_DONE
    while(errCode != SQLITE_DONE && i < limit){
        for(int j = 0; (sqlite3_column_text(stmt, j) != NULL); j++){
            result[i] += (const char *)sqlite3_column_text(stmt, j);
            result[i] += ",";
        }
        result[i] = result[i].substr(0, result[i].length()-1);
        i++;
        errCheck(sqlite3_step(stmt));
    }

    errCheck(sqlite3_reset(stmt));
}

void SQLite3Wrapper::deleteItem(EntityType entity)
{
    // like add method, generate a string using command generation method
    // then send to processSqlite(DELETE, sendToProcessing);
    string deleteCommand = "\0";
    // DELETE FROM table_name WHERE expr
    // parse the string
    switch(entity){
        case DB_USER:
            deleteCommand = "DELETE FROM User WHERE " + userAttr[0] + " = \"" + getPKBuffer(USR_NAME);
            deleteCommand += "\" AND " + userAttr[1] + " = \"" + getPKBuffer(USR_ADDRESS) + "\""; 
            // primary key 1 = entityID part 1
            // AND primary key 2 = entityID part 2
        break;

        case DB_VENDOR:
            deleteCommand = "DELETE FROM Vendor WHERE " + vendorAttr[0] + " = \"" + getPKBuffer(VEN_NAME);
            deleteCommand += "\" AND " + vendorAttr[1] + " = \"" + getPKBuffer(VEN_ADDR) + "\"";
        break;
        
        case DB_ITEM:
            deleteCommand = "DELETE FROM Item WHERE " + itemAttr[0] + " = " + getPKBuffer(ITM_SER);
        break;

        // need cases for rollback of items purchased
        // In this case, use the Orders table, set all purchased attributes
        // for items matching the serial number and order number back to unpurchased
        
        case DB_MILL_REQUEST:
            deleteCommand = "DELETE FROM Milling_Request WHERE " + millReqAttr[0] + " = " + getPKBuffer(MILL_ID);
        break;

        default:
            cout << "Error in SQLite3Wrapper::deleteItem" << endl;
    }
    processSqlite(deleteCommand.c_str());
}

// GOOD, no further review required
int SQLite3Wrapper::getItemCount(EntityType entity)
{
    string addCommand, temp;
    int getCount;

    addCommand = "SELECT COUNT(*) FROM ";

    switch(entity){
        case DB_USER:
            temp = "User;";
        break;

        case DB_VENDOR:
            temp = "Vendor;";
        break;

        case DB_ITEM:
            temp = "Item;";
        break;

        case DB_MILL_REQUEST:
            temp = "Milling_Request;";
        break;

        default:
            cout << "Unrecognized input in getItemCount." << endl;
    }
    commandGeneration(addCommand, temp, SANS);

    zSql = addCommand.c_str();

    errCheck(sqlite3_prepare_v2(db, zSql, -1, &stmt, NULL));
    errCheck(sqlite3_step(stmt)); // merge stmt execution with error check

    getCount = sqlite3_column_int(stmt, 0);
    errCheck(sqlite3_reset(stmt));

    return getCount;
}

int SQLite3Wrapper::retrieveOffset(EntityType target)
{
    cout << "RETRIEVE OFFSET HAS BEEN CALLED" << endl;
    switch(target){
        case DB_USER:
            cout << "Identified USER" << endl;
            return 0;
        break;

        case DB_VENDOR:
            cout << "Identified VENDOR" << endl;
            return vendorOffset;
        break;

        case DB_ITEM:
            cout << "Identified ITEM" << endl;
            return itemOffset;
        break;

        case DB_MILL_REQUEST:
            cout << "Identified DB_MILL_REQUEST" << endl;
            return millReqOffset;
        break;

        default:
            cout << "Unrecognized input in retrieveOffset." << endl;
    }
    return -1;
}

// Description: "stitches" query messages together 
// Parameters: command string, new string, case to continue or terminate string
// enum ConcatType{ STRING_MID, STRING_END, INT_MID, INT_END, ITOS, STOI, SANS };
// GOOD, no further review required
void SQLite3Wrapper::commandGeneration(string &command, string &temp, ConcatType section)
{
    // string middle, string end, int middle, int end
    switch(section){
        // middle of the string
        case STRING_MID:
            temp += "\", \"";
            command += temp;
        break;

        // end of the string
        case STRING_END:
            temp += "\");";
            command += temp;
        break;

        // int followed by string
        case ITOS:
            temp += ", \"";
            command += temp;
        break;

        // string followed by int
        case STOI:
            temp += "\", ";
            command += temp;
        break;

        case INT_MID:
            temp = ", ";
            command += temp;
        break;

        case INT_END:
            temp = ");";
            command += temp;
        break;

        // concatenate with no quotes or commas
        case SANS:
            command += temp;
        break;

        default:
            cout << "Error: incorrect input in commandGeneration\n";
    }
    temp = "\0";
}

string SQLite3Wrapper::getCurrentUser()
{
    return currentUser;
}

// what parameters should go in here?
// User ID, Vendor ID, 
// TODO: checking if stock is available should be a separate 
// function
void SQLite3Wrapper::generateMillingRequest()
{
    // retrieve user and target vendor data through PKBuffer
    int order_id, quantity, available;
    string variety, weight, queryCommand;
    string orderDate, shipDate, shipMethod, arrivalDate;
    char getDate[25];

    // enter target variety, weight
    // checking...
    cout << "Enter order variety: ";
    cin >> variety;
    cout << "Enter bag weight (lbs): ";
    cin >> weight;
    cout << "Enter number of bags: ";
    cin >> quantity;

    zSqlReset();
    queryCommand = "SELECT COUNT(*) FROM " + tableNames[2] + " WHERE " + itemAttr[1] + " = \"" + variety + "\" AND " + itemAttr[2] + " = " + weight;
    queryCommand += " AND " + itemAttr[7] + " = 0;";
    errCheck(sqlite3_prepare_v2(db, zSql, -1, &stmt, NULL));
    errCheck(sqlite3_step(stmt));
    available = sqlite3_column_int(stmt, 0);
    errCheck(sqlite3_reset(stmt));

    if(quantity < available){
        cout << "Error generating mill request: insufficient inventory for items specified.\n";
        return;
    }

    resetPKBuffer(DB_USER);
    resetPKBuffer(DB_MILL_REQUEST);
    setPKBuffer(getCurrentUser(), 0);
    
    // begin populating pkBuffer with order details
    orderDate = getCurrentDate();
    currentEntity.pkBuffer[MILL_DT] = orderDate;

    cout << "Enter Order ID: ";
    cin >> order_id;
    currentEntity.pkBuffer[MILL_ID] = order_id;

    // placeholder for shipping/arrival dates
    // will be auto generated in final version
    cout << "Enter shipping date (MM/DD/YYYY):";
    cin >> shipDate;
    currentEntity.pkBuffer[MILL_SHP] = shipDate;

    cout << "Enter expected arrival date (MM/DD/YYYY): ";
    cin >> arrivalDate;
    currentEntity.pkBuffer[MILL_ARRV] = arrivalDate;

    cout << "Enter shipping method: ";
    cin >> shipMethod;
    currentEntity.pkBuffer[MILL_MTD] = shipMethod;

    /* "CREATE TABLE Milling_Request(order_id INTEGER, date_written TEXT NOT NULL, "
       "ship_date TEXT NOT NULL, ship_method TEXT NOT NULL, arrival_date TEXT NOT NULL, status INTEGER DEFAULT 0, "
       "PRIMARY KEY (order_id));",*/
    queryCommand = "INSERT INTO " + tableNames[3] + " (order_id, date_written, ship_date, ship_method, arrival_date) VALUES(";
    queryCommand += currentEntity.pkBuffer[MILL_ID] + " \"" + currentEntity.pkBuffer[MILL_DT] + "\" \"" + currentEntity.pkBuffer[MILL_SHP] + "\" ";
    queryCommand += currentEntity.pkBuffer[MILL_MTD] + "\" \"" + currentEntity.pkBuffer[MILL_ARRV] + "\");";
    processSqlite(queryCommand.c_str());

    queryCommand = "\0";
    // FINAL: INSERT INTO Orders (order_id, serial_no) VALUES (order_id, SELECT serial_no FROM Items WHERE variety = '' AND weight = '' AND purchased = 0) LIMIT quantity;
    // FINAL: UPDATE Items (purchased) VALUES (1) WHERE serial_no = (GET SerialNumber FROM Orders Where OrderID = order_id); 
    queryCommand = "INSERT INTO Orders (order_id, serial_no) VALUES(" + currentEntity.pkBuffer[MILL_ID];
    queryCommand += " (SELECT serial_no FROM Items WHERE " + itemAttr[1] + " = " + variety + " AND " + itemAttr[2] + " = " + weight;
    queryCommand += " AND " + itemAttr[7] + " = 1) LIMIT " + to_string(quantity) + "));";
    processSqlite(queryCommand.c_str());

    queryCommand = "\0";

    queryCommand = "UPDATE Items (purchased) VALUES(1) WHERE serial_no = (SELECT serial_no FROM Orders WHERE order_id = ";
    queryCommand += currentEntity.pkBuffer[MILL_ID] + ");";
    processSqlite(queryCommand.c_str());

    exportMillingRequest(quantity, weight, variety);
}

// variables needed, quantity, variety, weight 
void SQLite3Wrapper::exportMillingRequest(int quantity, string weight, string variety)
{

    // currently PyRun_SimpleString does not accept parameters unless they are C-style string
    string sendDate = "document.add_paragraph(\'" + currentEntity.pkBuffer[MILL_DT] + "\')\n";
    string sendUserName = "document.add_paragraph(\'" + currentEntity.pkBuffer[USR_NAME] + "\')\n";
    string sendUserAddr = "document.add_paragraph(\'" + currentEntity.pkBuffer[USR_ADDRESS] + "\')\n";
    
    // "document.add_paragraph(\'Intense quote\', style=\'Intense Quote\')\n"
    string sendVendorName = "document.add_paragraph(\'ORDER FOR: " + currentEntity.pkBuffer[VEN_NAME] + "\')\n";
    
    // "document.add_paragraph(\'ORDER FOR: " + currentEntity.pkBuffer[VEN_NAME] + "\')\n"

    string sendVendorAddr = "document.add_paragraph(\'" + currentEntity.pkBuffer[VEN_ADDR] + "\')\n";
    string sendVendorShippingAddr = "document.add_paragraph(\'VENDOR SHIPPING ADDRESS\')\n";
    string sendOrderNum = "document.add_paragraph(\'" + currentEntity.pkBuffer[MILL_ID] + "\')\n";
    string sendShipMethod = "document.add_paragraph(\'" + currentEntity.pkBuffer[MILL_MTD] + "\')\n";
    string sendArrivalDate = "document.add_paragraph(\'" + currentEntity.pkBuffer[MILL_ARRV] + "\')\n";
    string sendBagQuantity = "document.add_paragraph(\'" + to_string(quantity) + "\')\n";
    string sendVariety = "document.add_paragraph(\'" + variety + "\')\n";
    string sendWeight = "document.add_paragraph(\'" + weight + "\')\n";
    string sendPallets = "document.add_paragraph(\'NUMBER OF PALLETS: \')\n";
    string sendTotalWeight = "document.add_paragraph(\'TOTAL: \')\n";
    string sendFinalTotal = "document.add_paragraph(\'FINAL TOTAL\')\n";
    // string sendDocName = "document.save(\'" + currentEntity.pkBuffer[MILL_DT] + "\')\n";
    string sendDocName = "document.save(\'demo.docx\')";

    PyStatus status;
    PyConfig config;
    PyConfig_InitPythonConfig(&config);

    status = PyConfig_SetBytesString(&config, &config.home, "C:/msys64/mingw64");
    if(PyStatus_Exception(status)){ goto exception; }
    status = PyConfig_SetBytesString(&config, &config.program_name, "C:/msys64/mingw64/bin/python.exe");
    if(PyStatus_Exception(status)){ goto exception; }
    status = Py_InitializeFromConfig(&config);
    if(PyStatus_Exception(status)){ goto exception; } 
    PyConfig_Clear(&config);   
    // heading
    // Date
    // User Name
    // User Address

    // ORDER FOR: Vendor Name
    // Vendor Address
    // Vendor Shipping Address
    // Order Number
    // Shipping Method
    // Shipping Date
    // Arrival Date
    // Number of bags 
    // Variety 
    // Weight
    // Pallets
    // Total Weight
    // Final Total


    PyConfig_Clear(&config);
    PyRun_SimpleString("import sys\n" 
                       "import os\n"
                       "os.add_dll_directory(\"C:/msys64/mingw64/bin\")\n"
                       "os.add_dll_directory(\"C:/msys64/mingw64/lib/python3.11/lib-dynload\")\n"
                       "from docx import Document\n"
                       "document = Document()\n"
                       "document.add_heading('TO: SVR MILLING REQUEST', 0)\n");

    // some items are currently commented out for debugging/testing
    /* PyRun_SimpleString(sendDate.c_str()); // Date
    // PyRun_SimpleString(sendUserName.c_str()); // User Name
    // PyRun_SimpleString(sendUserAddr.c_str()); // User Address */
    
    PyRun_SimpleString(sendVendorName.c_str());    
    
    /*  PyRun_SimpleString(sendVendorAddr.c_str()); // Vendor Address
        PyRun_SimpleString(sendVendorShippingAddr.c_str()); // Vendor Shipping address
        PyRun_SimpleString(sendOrderNum.c_str()); // Order Number
        PyRun_SimpleString(sendShipMethod.c_str()); // Shipping Method
        PyRun_SimpleString(sendArrivalDate.c_str()); // Arrival Date
        PyRun_SimpleString(sendBagQuantity.c_str()); // Number of bags
        PyRun_SimpleString(sendVariety.c_str()); // Variety
        PyRun_SimpleString(sendWeight.c_str()); // Weight
        PyRun_SimpleString(sendPallets.c_str()); // Pallets
        PyRun_SimpleString(sendTotalWeight.c_str()); // Total Weight
        PyRun_SimpleString(sendFinalTotal.c_str()); // Final Total */

    PyRun_SimpleString(sendDocName.c_str());


    if(Py_FinalizeEx() < 0){
        exit(120);
    }

    return;

    exception:
        cout << "Exception thrown" << endl;
        PyConfig_Clear(&config);
        Py_ExitStatusException(status);
}

// GOOD, no further review required
string SQLite3Wrapper::getCurrentDate()
{
    char orderMonth[10], orderDay[2], dayFormatted[2], orderYear[4];
    int dayFormat;
    string sendDate = "\0";

    time_t timeConfig;
    tm* dateConfig;

    time(&timeConfig);
    dateConfig = localtime(&timeConfig);

    strftime(orderMonth, 10, "%B", dateConfig);
    strftime(orderDay, 2, "%d", dateConfig);
    strftime(orderYear, 4, "%Y", dateConfig);
    
    dayFormat = atoi(orderDay);

    itoa(dayFormat, dayFormatted, 10);
    
    sendDate = orderMonth;
    sendDate += " ";
    sendDate += dayFormatted;
    sendDate += ", ";
    sendDate += orderYear;

    return sendDate;
}

// Primary keys are comma separated in the QueryResults array
// defined in dashboard.h, setPKBuffer parses 
// Test to ensure parsing is consistent and does not require an
// offset
void SQLite3Wrapper::setPKBuffer(string entityID, int bufferOffset)
{
    cout << "Entering setPKBuffer..." << entityID << "\n";
    cout << "bufferOffset: " << bufferOffset << "\n";
    cout << "\n\n";

    // Entering setPKBuffer...Apple,1234 Road Rd
    // bufferOffset: 0
    int startPos = 0, buffIndex = bufferOffset;

    // resetPKBuffer();
    // if(getPKBuffer(buffIndex) != "\0"){
    if(currentEntity.pkBuffer[buffIndex] != "\0"){
        cout << "Error: collision of PKBuffer at index " << buffIndex << ".\n";
        return;        
    }else{
        for(int i = 0; i <= (int)entityID.length(); i++){
            if(entityID[i] == ',' || entityID[i] == '\0'){
                currentEntity.pkBuffer[buffIndex] = entityID.substr(startPos, i-startPos);
                startPos = i+1; // increment past the comma
                buffIndex++; // nothing keeps buffIndex in check
            }
        }
    }
}


/*Error: empty pKBuffer found by getPKBuffer at index 0
Error: collision of PKBuffer at index 0.*/

// retrieve the string in the specified index
// indecies are established in databaseMethods.h
string SQLite3Wrapper::getPKBuffer(int bufferIndex)
{
    if(currentEntity.pkBuffer[bufferIndex] == "\0"){
        cout << "Error: empty pKBuffer found by getPKBuffer at index " << bufferIndex << endl;
        return "Error: item not found. (SQLite3Wrapper::getPKBuffer)"; 
    }else{
        return currentEntity.pkBuffer[bufferIndex];
    }
}

// GOOD, no further review needed
void SQLite3Wrapper::printPKBuffer()
{
    for(int i = 0; i < totalAttrSize; i++){ 
        cout << i << ": " << currentEntity.pkBuffer[i] << endl;
    }
}

// GOOD, no further review needed
void SQLite3Wrapper::resetPKBuffer(EntityType targetEntity)
{
    int startReset, haltReset;
    switch(targetEntity){
        case DB_USER:
            startReset = 0;
            haltReset = userAttrSize;
        break;

        case DB_VENDOR:
            startReset = vendorOffset;
            haltReset = vendorAttrSize;
        break;

        case DB_ITEM:
            startReset = itemOffset;
            haltReset = itemAttrSize;
        break;

        case DB_MILL_REQUEST:
            startReset = millReqOffset;
            haltReset = millReqAttrSize;
        break;

        case ALL:
            startReset = 0;
            haltReset = totalAttrSize;
        break;
        
        default:
            cout << "Error in SQLite3Wrapper::resetPKBuffer: invalid input.\n";
            return;
    }

    for(int i = startReset; i < haltReset; i++){
        currentEntity.pkBuffer[i] = "\0";
    }
}

// class destructor will destroy sqlite3 and stmt ptrs 
// GOOD, no further review needed
SQLite3Wrapper::~SQLite3Wrapper()
{
    cout << "SQLite3Wrapper Destructor called.\n";
    errCheck(sqlite3_finalize(stmt));
    sqlite3_close(db);
}

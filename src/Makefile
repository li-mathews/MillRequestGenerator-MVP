#    Compile:
#    1) gcc -c sqlite3.c  
#    2) g++ sqlite3.o main.cpp -o main.exe
#    3) g++ sqlite3.o main.cpp $(python3-config --cflags --embed) $(python3-config --ldflags --embed) -o main.exe 
 

#// Compile: g++ pythonCPP.cpp $(python3-config --cflags --embed) $(python3-config --ldflags --embed) -o pythonCPP.exe
#// export PATH=/c/msys64/mingw64/bin:$PATH
#// export PYTHONHOME=/c/msys64/mingw64  
#// export PYTHONPATH=/c/msys64/mingw64/lib/python3.11

# INCLUDES = -I ..\include  -I C:\Users\Liam\AppData\Local\Programs\Python\Python312\include $(python3-config --cflags --embed) $(python3-config --ldflags --embed)  
# /c/msys64/mingw64/include/python3.11
# INCLUDES = -I ..\include  -I C:\msys64\mingw64\include\python3.11 $(python3-config --cflags --embed) $(python3-config --ldflags --embed)  
# INCLUDES = -I ..\include  -I C:\msys64\mingw64\include\python3.11  
# PYCONFIG = `python3-config --cflags --embed` `python3-config --ldflags --embed`

INCLUDES = -I../include -IC:/msys64/mingw64/include/python3.11  
PYCONFIG = `python3-config --cflags --embed`

#CC = gcc
#CXX = g++
CC = /mingw64/bin/gcc
CXX = /mingw64/bin/g++
CFLAGS = -g -Wall
CXXFLAGS = -g -Wall $(INCLUDES) $(PYCONFIG)
LDFLAGS = `python3-config --ldflags --embed`
EXEC = test_db
DB_FILE = test.db # keep for testing purposes, comment out later
DOC_FILE = demo.docx

$(EXEC): sqlite3.o main.cpp databaseMethods.cpp # sqlite3.c
	$(CXX) $(CXXFLAGS) sqlite3.o main.cpp databaseMethods.cpp dashboard.cpp -o $@ $(LDFLAGS)

sqlite3.o: sqlite3.c
	$(CC) -c sqlite3.c

clean:
	rm -f *.o $(EXEC) $(DB_FILE) $(DOC_FILE)
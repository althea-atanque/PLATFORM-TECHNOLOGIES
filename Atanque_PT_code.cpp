#include <iostream>
#include <direct.h>   // For chdir(), mkdir(), _getcwd()
#include <io.h>       // For _findfirst(), _findnext()
#include <cstdlib>    // For system()

using namespace std;

/**
 * Function: My_files
 * Purpose: List all files in the current directory.
 */
void My_files() {
    struct _finddata_t fileData;
    intptr_t searchHandle;

    searchHandle = _findfirst("*.*", &fileData);
    if (searchHandle == -1) {
        cout << "No files found.\n";
        return;
    }

    int count = 0;
    cout << "\nList of All (*.*) Files\n";
    do {
        cout << fileData.name << endl;
        count++;
    } while (_findnext(searchHandle, &fileData) == 0);

    _findclose(searchHandle);
    cout << "\nTotal Files: " << count << endl;
}

/**
 * Function: byExtension
 * Purpose: List files with a given extension (e.g., txt, cpp).
 */
void byExtension(string ext) {
    struct _finddata_t fileData;
    intptr_t searchHandle;

    string pattern = "*." + ext;
    searchHandle = _findfirst(pattern.c_str(), &fileData);
    if (searchHandle == -1) {
        cout << "No ." << ext << " files found.\n";
        return;
    }

    int count = 0;
    cout << "\nList of ." << ext << " Files\n";
    do {
        cout << fileData.name << endl;
        count++;
    } while (_findnext(searchHandle, &fileData) == 0);

    _findclose(searchHandle);
    cout << "\nTotal Files: " << count << endl;
}

/**
 * Function: byPattern
 * Purpose: List files matching a specific pattern (e.g., test*.*).
 */
void byPattern(string pattern) {
    struct _finddata_t fileData;
    intptr_t searchHandle;

    searchHandle = _findfirst(pattern.c_str(), &fileData);
    if (searchHandle == -1) {
        cout << "No files matching " << pattern << " found.\n";
        return;
    }

    int count = 0;
    cout << "\nList of Files Matching " << pattern << "\n";
    do {
        cout << fileData.name << endl;
        count++;
    } while (_findnext(searchHandle, &fileData) == 0);

    _findclose(searchHandle);
    cout << "\nTotal Files: " << count << endl;
}

/**
 * Function: create_directory
 * Purpose: Create a new directory inside the current working directory.
 */
void create_directory() {
    string dirName;
    cout << "\nEnter directory name: ";
    cin >> dirName;

    // Show current working directory
    char currentPath[FILENAME_MAX];
    if (_getcwd(currentPath, sizeof(currentPath)) != NULL) {
        cout << "Current directory: " << currentPath << endl;
    }

    // Try to create the new directory
    if (mkdir(dirName.c_str()) == 0) {
        cout << dirName << " Directory Successfully Created\n";
    } else {
        cout << "Error: Could not create directory.\n";
    }
}

/**
 * Function: change_directory
 * Purpose: Navigate between directories (parent, root, or specific).
 */
void change_directory() {
    int choice;
    cout << "\nChange Directory Options:\n";
    cout << "1. Step by Step Backward\n";
    cout << "2. Goto Root Directory\n";
    cout << "3. Forward Directory\n";
    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 1) {
        chdir(".."); // Move to parent directory
    } else if (choice == 2) {
        chdir("\\"); // Move to root directory
    } else if (choice == 3) {
        string dirName;
        cout << "Please enter the Directory Name or Full Path: ";
        cin >> dirName;
        if (chdir(dirName.c_str()) != 0) {
            cout << "Error: Could not change directory.\n";
            return;
        }
    } else {
        cout << "Invalid choice.\n";
        return;
    }

    // Show the new current directory
    char currentPath[FILENAME_MAX];
    if (_getcwd(currentPath, sizeof(currentPath)) != NULL) {
        cout << "Current Directory: " << currentPath << endl;
    }
}

/**
 * Function: main
 * Purpose: Menu-driven interface for directory management.
 */
int main() {
    int choice;
    do {
        system("cls"); // Clear screen for Windows
        cout << "          MAIN MENU          \n";
    	cout << "-----------------------------\n";
    	cout << "1. List Files\n";
    	cout << "2. Create Directory\n";
    	cout << "3. Change Directory\n";
    	cout << "4. Exit\n";
    	cout << "-----------------------------\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int subChoice;
            cout << "\nList Files Options:\n\n";
            cout << "1. List all files\n";
            cout << "2. List by extension\n";
            cout << "3. List by pattern\n";
            cout << "Enter choice: ";
            cin >> subChoice;

            if (subChoice == 1) {
                My_files();
            } else if (subChoice == 2) {
                string ext;
                cout << "Enter extension (e.g., txt): ";
                cin >> ext;
                byExtension(ext);
            } else if (subChoice == 3) {
                string pattern;
                cout << "Enter pattern (e.g., moha*.*): ";
                cin >> pattern;
                byPattern(pattern);
            } else {
                cout << "Invalid choice.\n";
            }
        } else if (choice == 2) {
            create_directory();
        } else if (choice == 3) {
            change_directory();
        } else if (choice == 4) {
            cout << "Exiting program...\n";
        } else {
            cout << "Invalid choice!\n";
        }

        system("pause"); // Wait for user input before continuing
    } while (choice != 4);

    return 0;
}


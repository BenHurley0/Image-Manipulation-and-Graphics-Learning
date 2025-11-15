#include <fstream>
#include <iostream>
using namespace std;

// Different OSs use different CLI commands to run Python
#ifdef _WIN32
const string python = "py";
#else
//UPDATED TO RUN USING PYTHON3
const string python = "python3";
#endif

/*
 * Prompts the user for a filename.
 * Allows the user to enter nothing to use the default pic (autumn.jpg).
 * If the file has extension jpg, jpeg, jpe, or png
 * and it exists in the project folder, return it.
 * Otherwise, return the default pic filename.
 */
string get_filename() {
    string filename;
    cout << "Enter the file name of the picture you want to manipulate (jpg, jpeg, jpe, or png): ";
    getline(cin, filename);

    //Default photo
    if (filename.empty()) {
        return "autumn.jpg";
    }

    //inputted photo
    string extension = filename.substr(filename.find_last_of(".") + 1);
    if (extension != "jpg" && extension != "jpeg" && extension != "jpe" && extension != "png") {
        cout << "wrong file extension, defaulted to autumn.jpg" << endl;
        return "autumn.jpg";
    }

    //making sure the file can be opened
    //I had issues with the program thinking the file was nested, so had to check both nested and non-nested files
    ifstream check1(filename);
    if (!check1.good()) {
        ifstream check2("../" + filename);
        if (!check2.good()) {
            cout << "File not found, defaulted to autumn.jpg" << endl;
            return "autumn.jpg";
        }
    }

    //if all tests work out:
    return filename;
}
/*
 * Prints the main menu of options:
 * (a) flip, (b) mirror, (c) invert, or (d) exit
 */
void print_menu() {
    cout << "\nHow would you like to manipulate your image?:" << endl;
    cout << "  (a) Flip image" << endl;
    cout << "  (b) Mirror image" << endl;
    cout << "  (c) Invert colors" << endl;
    cout << "  (d) Exit program" << endl;
}

/*
 * Prompts the user for one of the options from the menu.
 * Validates input: makes sure the user enters exactly one character
 * and that it is one of the four valid options.
 * If it isn't valid, keep prompting for input until a valid option
 * is entered.
 */
char get_manip_choice() {
    char choice;
    string input;

    while (true) {
        cout << "Enter the manipulation option: ";
        getline(cin, input);
        //input validation for strings larger than 1 character
        if (input.size() != 1) {
            cout << "Invalid input, try again." << endl;
            continue;
        }
        //assign the input to choice
        choice = tolower(input[0]);

        //input validation to make sure the user entered one of the options
        if (choice == 'a' || choice == 'b' || choice == 'c' || choice == 'd') {
            //if they want to exit the program
            if (choice == 'd') {
                cout << "Bye!" << endl;
                exit(0);
            }
            return choice;
        }
    }
}

    int main() {
        cout << "Welcome to the image manipulator!" << endl;
        string filename = get_filename();
        cout << "Using file " << filename << "." << endl;
        print_menu();
        char choice = get_manip_choice();
        cout << "Processing. Go to Python program when it opens. May take a few seconds." << endl;
        string command;
        switch (choice) {
            // Use command-line arguments to pass the filename and manip to the Python file
            case 'a': command = python + " ../render.py ../" + filename + " flip";
            break;
            case 'b': command = python + " ../render.py ../" + filename + " mirror";
            break;
            case 'c': command = python + " ../render.py ../" + filename + " invert";
            break;
        }
        system(command.c_str());
        return 0;
    }
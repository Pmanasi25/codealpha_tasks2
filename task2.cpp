#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
#include <limits>

using namespace std;
namespace fs = std::filesystem;

// Check if username already exists
bool usernameExists(const string &username) {
    string filename = "users/" + username + ".txt";
    return fs::exists(filename);
}

// Register a new user
void registerUser() {

    string username, password;

    cout << "\n========== USER REGISTRATION ==========\n";

    cout << "Enter Username: ";
    cin >> username;

    if (username.length() < 4) {
        cout << "Username must contain at least 4 characters.\n";
        return;
    }

    if (usernameExists(username)) {
        cout << "Username already exists!\n";
        return;
    }

    cout << "Enter Password: ";
    cin >> password;

    if (password.length() < 6) {
        cout << "Password must contain at least 6 characters.\n";
        return;
    }

    string filename = "users/" + username + ".txt";

    ofstream file(filename);

    if (!file) {
        cout << "Unable to create account.\n";
        return;
    }

    file << username << endl;
    file << password << endl;

    file.close();

    cout << "\nRegistration Successful!\n";
}

// Login existing user
void loginUser() {

    string username, password;

    cout << "\n========== LOGIN ==========\n";

    cout << "Username: ";
    cin >> username;

    cout << "Password: ";
    cin >> password;

    string filename = "users/" + username + ".txt";

    ifstream file(filename);

    if (!file) {
        cout << "User does not exist.\n";
        return;
    }

    string storedUsername;
    string storedPassword;

    getline(file, storedUsername);
    getline(file, storedPassword);

    file.close();

    if (username == storedUsername &&
        password == storedPassword) {

        cout << "\nLogin Successful!\n";
        cout << "Welcome " << username << "!\n";
    }
    else {
        cout << "\nIncorrect Password!\n";
    }
}

int main() {

    fs::create_directory("users");

    int choice;

    do {

        cout << "\n====================================\n";
        cout << " LOGIN & REGISTRATION SYSTEM\n";
        cout << "====================================\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Enter Choice: ";

        cin >> choice;

        while (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter again: ";
            cin >> choice;
        }

        switch (choice) {

            case 1:
                registerUser();
                break;

            case 2:
                loginUser();
                break;

            case 3:
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while (choice != 3);

    return 0;
}


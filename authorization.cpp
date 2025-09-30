// authorization.cpp
#include <iostream>
#include <string>
using namespace std;

// Step 1: User struct with role
struct User {
    string username;
    string password;
    string role;
    User* next;
    
    User(const string& u, const string& p, const string& r = "viewer") {
        username = u;
        password = p;
        role = r;
        next = nullptr;
    }
};

// Helper function to find user
User* findUser(User* head, const string& username) {
    User* current = head;
    while (current != nullptr) {
        if (current->username == username) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

// Step 2: Updated insertUser function
bool insertUser(User*& head, const string& username, const string& password, const string& role = "viewer") {
    if (findUser(head, username) != nullptr) {
        return false; // User already exists
    }
    
    User* newUser = new User(username, password, role);
    newUser->next = head;
    head = newUser;
    return true;
}

// Step 3: Authorization function
bool authorize(User* head, const string& username, const string& action) {
    User* user = findUser(head, username);
    if (user == nullptr) return false;
    
    if (user->role == "admin") return true;
    else if (user->role == "editor") {
        return (action == "view" || action == "edit" || action == "create");
    }
    else if (user->role == "viewer") {
        return (action == "view");
    }
    
    return false; // Unknown role
}

// Test function to demonstrate functionality
void testAuthorization() {
    User* head = nullptr;
    
    // Add test users
    insertUser(head, "alice", "pass1", "admin");
    insertUser(head, "bob", "pass2", "editor");
    insertUser(head, "charlie", "pass3", "viewer");
    
    // Test authorization
    cout << "Alice (admin) can delete: " << authorize(head, "alice", "delete") << endl;
    cout << "Bob (editor) can edit: " << authorize(head, "bob", "edit") << endl;
    cout << "Charlie (viewer) can edit: " << authorize(head, "charlie", "edit") << endl;
}

int main() {
    testAuthorization();
    return 0;
}
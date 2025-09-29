#include <iostream>
#include <string>
using namespace std;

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

bool insertUser(User*& head, const string& username, const string& password, const string& role="viewer"){
	User* current = head;
	while(current != nullptr) {
		if(current-> username == username){
			return false;
		}
		current = current->next;
	}
	User* newUser= new User(username,password,role);
	newUser->next= head;
	head = newUser;
`	return true;
}

bool authorize(User* head, const string& username, const string& action){
	User* current = head;
	while(current != nullptr){
		if(current-> username == username){
			if (current->role ="admin"){
				return true;
			}
			else if(current->role ="editor"){
				return(action =="view"|| action == "edit" || action == "create");
			}
			else if (current->role == "viewer") {
                return (action == "view");
            }
        }
        current = current->next;
    }
    return false; 
}

void testAuthorization() {
    User* head = nullptr;
    
    insertUser(head, "alice", "pass1", "admin");
    insertUser(head, "bob", "pass2", "editor");
    insertUser(head, "charlie", "pass3", "viewer");
    
    cout << "Alice (admin) can delete: " << authorize(head, "alice", "delete") << endl;
    cout << "Bob (editor) can edit: " << authorize(head, "bob", "edit") << endl;
    cout << "Charlie (viewer) can edit: " << authorize(head, "charlie", "edit") << endl;
}

int main() {
    testAuthorization();
    return 0;
}

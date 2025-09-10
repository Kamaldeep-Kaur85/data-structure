#include <iostream>
#include <string>
#include <limits>
//#include<window.h>
using namespace std;

class user {
protected:
    string name;
    static int id_gen;
    int uid;  // unique ID for each user
public:
    user* next;
    user() {
        uid = ++id_gen;
        next = nullptr;
    }
    virtual void displayrole() = 0;
    virtual string getrole() = 0;
    void setname() {
        cout << "Enter name of user: ";
        cin >> name;
    }
    int getid() const {
        return uid;
    }
    string getname() const {
        return name;
    }
};

int user::id_gen = 0;

class participant : public user {
    int team;
public:
    void enterteam() {
        cout << "Enter team number: ";
        cin >> team;
    }

    void display() const {
        cout << "ID: " << getid() << "   Participant: " << getname() << ", Team: " << team << endl;
    }

    int getteam() const {
        return team;
    }

    void displayrole() override {
        cout << "Participant: " << getname() << endl;
    }

    string getrole() override {
        return "Participant";
    }
};

class admin : public user {
public:
    void displayrole() override {
        cout << "Admin: " << getname() << endl;
    }

    string getrole() override {
        return "Admin";
    }
};

class Question {
    string text;
    string answer;
public:
    void input() {
        cout << "Enter the question: ";
        cin.ignore();
        getline(cin, text);
        cout << "Enter the correct answer: ";
        getline(cin, answer);
    }

    void display() const {
        cout << "Q: " << text << endl;
    }

    string getanswer() const {
        return answer;
    }

    string gettext() const {
        return text;
    }
};

// --- Queue Handling ---
const int SIZE = 5;
participant queue[SIZE];
int front = -1, rear = -1;

bool alreadyPressed(const participant& p) {
    if (front == -1) return false;
    int i = front;
    while (true) {
        if (queue[i].getid() == p.getid())
            return true;
        if (i == rear) break;
        i = (i + 1) % SIZE;
    }
    return false;
}

void enqueue(participant p) {
    if ((rear + 1) % SIZE == front) {
        cout << "Queue is full. Cannot press buzzer.\n";
        return;
    }

    if (alreadyPressed(p)) {
        cout << p.getname() << " has already pressed the buzzer.\n";
        return;
    }

    if (front == -1)
        front = rear = 0;
    else
        rear = (rear + 1) % SIZE;

    queue[rear] = p;
    cout << p.getid() << " " << p.getname() << " (Team " << p.getteam() << ") pressed the buzzer!\n";
}

void displayq() {
    if (front == -1) {
        cout << "Queue is empty.\n";
        return;
    }

    cout << "--- Buzzer Press Order ---\n";
    int i = front;
    while (true) {
        queue[i].display();
        if (i == rear) break;
        i = (i + 1) % SIZE;
    }
    cout << "--------------------------\n";
}

class Buzzer_system {
    user* head;
    Question questions[100];
    int qcount = 0;
public:
    Buzzer_system() : head(nullptr) {}

    void adduser(user* newuser) {
        newuser->setname();
        newuser->next = head;
        head = newuser;
        cout << newuser->getname() << " registered as " << newuser->getrole() << "  id:"<<newuser->getid()<<".\n";
    }

    void displayusers() {
        if (!head) {
            cout << "No users added yet!\n";
            return;
        }

        cout << "--- Registered Users ---\n";
        user* t = head;
        while (t) {
            cout << "ID: " << t->getid() << " - ";
            t->displayrole();
            t = t->next;
        }
        cout << "------------------------\n";
    }

    user* finduser(const string& uname, int uid) {
        user* t = head;
        while (t) {
            if (t->getname() == uname && t->getid() == uid)
                return t;
            t = t->next;
        }
        return nullptr;
    }

    void click() {
        string uname;
        int teamno;
        cout << "Enter your name to press the buzzer: ";
        cin >> uname;
        cout << "Enter your team number: ";
        cin >> teamno;

        user* u = head;
        while (u) {
            if (u->getrole() == "Participant" && u->getname() == uname) {
                participant* p = dynamic_cast<participant*>(u);
                if (p && p->getteam() == teamno) {
                    enqueue(*p);
                    return;
                }
            }
            u = u->next;
        }
       // Beep(2000,400);
        cout <<"Participant with name \""<<uname<<"\" and team number "<< teamno<<"not found.\n";
    }

    void addquestion() {
        string uname;
        int id;
        cout << "Enter admin name: ";
        cin >> uname;
        cout << "Enter user ID: ";
        cin >> id;

        user* u = finduser(uname, id);
        if (!u || u->getrole() != "Admin") {
            cout << "Only registered admins can add questions.\n";
            return;
        }

        Question q;
        q.input();
        questions[qcount++] = q;
        cout << "Question added successfully.\n";
    }

    void showquestions() {
        if (qcount == 0) {
            cout << "No questions added yet.\n";
            return;
        }

        cout << "--- Stored Questions ---\n";
        for (int i = 0; i < qcount; ++i) {
            cout << i + 1 << ". ";
            questions[i].display();
        }
        cout << "------------------------\n";
    }

    void startquiz() {
        if (qcount == 0) {
            cout << "No questions added yet. Ask admin to add questions first.\n";
            return;
        }

        for (int i = 0; i < qcount; ++i) {
            front = rear = -1; // reset queue

            cout << "\n========== Question " << (i + 1) << " ==========\n";
            questions[i].display();
            cout << "Participants, press the buzzer now!\n";

            int attempts = SIZE;
            while (attempts--) {
                click();
                if (front != -1) {
                    participant first = queue[front];
                    string ans;
                    cout << first.getname() << ", your answer: ";
                    cin.ignore();
                    getline(cin, ans);

                    if (ans == questions[i].getanswer()) {
                        cout << " Correct answer!\n";
                    } else {
                    cout<<"Incorrect. Correct answer was:"<<questions[i].getanswer()<<"\n";
                    }
                    break;
                } else {
                    cout << "No one pressed the buzzer. Moving to next question.\n";
                    break;
                }
            }
        }

        cout << "\nQuiz complete!\n";
    }
};

int main() {
    Buzzer_system b;
    cout << "=== Welcome to the Buzzer System ===\n";

    int choice;
    while (true) {
        cout << "\n--- Menu ---\n"
             << "1. Register new Admin\n"
             << "2. Register new Participant\n"
             << "3. Display registered users\n"
             << "4. Press Buzzer\n"
             << "5. Display Buzzer Queue\n"
             << "6. Add Question (Admin only)\n"
             << "7. Show Questions\n"
             << "8. Start Quiz (Q&A + Buzzer)\n"
             << "0. Exit\n"
             << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                admin* a = new admin;
                b.adduser(a);
                break;
            }
            case 2: {
                participant* p = new participant;
                b.adduser(p);
                p->enterteam();
                break;
            }
            case 3:
                b.displayusers();
                break;
            case 4:
                b.click();
                break;
            case 5:
                displayq();
                break;
            case 6:
                b.addquestion();
                break;
            case 7:
                b.showquestions();
                break;
            case 8:
                b.startquiz();
                break;
            case 0:
                cout << "Exiting... Goodbye!\n";
                return 0;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    }
}
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>
#include <ctime>
#include <iomanip>
#include <cctype>

using namespace std;

// ===== ATTENDANCE STATUS =====
enum AttendanceStatus { Absent = 0, Present = 1, Late = 2 };

// ===== STUDENT =====
struct Student {
    string id;
    string name;
    string className;
    AttendanceStatus status;
    string timestamp;
    int absentSessions;
};

// ===== LINKED LIST NODE =====
struct StudentNode {
    Student data;
    StudentNode* next;
};

// ===== GLOBAL =====
StudentNode* head = nullptr;
int totalSessions = 0;

// ===== GET CURRENT TIME =====
string getCurrentTime() {
    time_t now = time(nullptr);
    tm* t = localtime(&now);

    stringstream ss;
    ss << (t->tm_year + 1900) << "-"
       << setw(2) << setfill('0') << (t->tm_mon + 1) << "-"
       << setw(2) << setfill('0') << t->tm_mday << " "
       << setw(2) << setfill('0') << t->tm_hour << ":"
       << setw(2) << setfill('0') << t->tm_min << ":"
       << setw(2) << setfill('0') << t->tm_sec;

    return ss.str();
}

// ===== STATUS TO STRING =====
string statusToString(AttendanceStatus st) {
    if (st == Present) return "Co mat";
    if (st == Late) return "Di muon";
    return "Vang mat";
}

// ===== FREE MEMORY =====
void freeList() {
    while (head) {
        StudentNode* temp = head;
        head = head->next;
        delete temp;
    }
}

// ===== CHECK DUPLICATE ID =====
bool isDuplicateID(const string& id) {
    for (StudentNode* cur = head; cur; cur = cur->next)
        if (cur->data.id == id) return true;
    return false;
}

// ===== ADD STUDENT =====
void addStudent(const Student& s) {
    StudentNode* node = new StudentNode{s, nullptr};

    if (!head) head = node;
    else {
        StudentNode* t = head;
        while (t->next) t = t->next;
        t->next = node;
    }
}

// ===== LOAD FROM FILE =====
void loadStudentsFromFile() {
    freeList();

    ifstream file("students.txt");
    if (!file) {
        cout << "Khong mo duoc file students.txt!\n";
        return;
    }

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        Student s;

        getline(ss, s.id, ',');
        getline(ss, s.name, ',');
        getline(ss, s.className, ',');

        s.status = Absent;
        s.timestamp = "";
        s.absentSessions = 0;

        addStudent(s);
    }

    cout << "Da load danh sach sinh vien!\n";
}

// ===== PRINT LIST =====
void printStudents() {
    if (!head) {
        cout << "Danh sach rong!\n";
        return;
    }

    cout << "\n===== DANH SACH SINH VIEN =====\n";
    for (StudentNode* cur = head; cur; cur = cur->next) {
        cout << cur->data.id << " | "
             << cur->data.name << " | "
             << cur->data.className << " | "
             << "Vang: " << cur->data.absentSessions << endl;
    }
}

// ===== SEARCH BY ID =====
StudentNode* searchStudentByID(const string& id) {
    for (StudentNode* cur = head; cur; cur = cur->next)
        if (cur->data.id == id) return cur;
    return nullptr;
}

// ===== SHOW STUDENT =====
void showStudent(StudentNode* node) {
    if (!node) {
        cout << "Khong tim thay sinh vien!\n";
        return;
    }

    double percent = (totalSessions > 0)
        ? (double)node->data.absentSessions / totalSessions * 100
        : 0;

    cout << "\n===== THONG TIN SINH VIEN =====\n";
    cout << "MSSV       : " << node->data.id << endl;
    cout << "Ho ten     : " << node->data.name << endl;
    cout << "Lop        : " << node->data.className << endl;
    cout << "So buoi vang: " << node->data.absentSessions
         << "/" << totalSessions << endl;
    cout << "% vang     : " << fixed << setprecision(2) << percent << "%\n";
    cout << "Trang thai : " << statusToString(node->data.status) << endl;
    cout << "Thoi gian  : " << node->data.timestamp << endl;
}

// ===== ADD NEW STUDENT =====
void addNewStudent() {
    Student s;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Nhap MSSV: ";
    getline(cin, s.id);
    if (isDuplicateID(s.id)) {
        cout << "MSSV bi trung!\n";
        return;
    }

    cout << "Nhap ten: ";
    getline(cin, s.name);

    cout << "Nhap lop: ";
    getline(cin, s.className);

    s.status = Absent;
    s.timestamp = "";
    s.absentSessions = 0;

    addStudent(s);
    cout << "Them sinh vien thanh cong!\n";
}

// ===== FIND STUDENT =====
void findStudent() {
    if (!head) {
        cout << "Danh sach rong!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string id;
    cout << "Nhap MSSV can tim: ";
    getline(cin, id);

    showStudent(searchStudentByID(id));
}

// ===== ROLL CALL =====
void rollCallAttendance() {
    if (!head) {
        cout << "Danh sach rong!\n";
        return;
    }

    for (StudentNode* cur = head; cur; cur = cur->next) {
        cout << "\n" << cur->data.id << " - " << cur->data.name << endl;
        cout << "[P] Co mat  [A] Vang  [L] Di muon  [S] Bo qua  [Q] Thoat\n";
        cout << "Chon: ";

        char c;
        cin >> c;
        c = toupper(c);

        if (c == 'Q') break;
        if (c == 'S') continue;

        if (c == 'P') cur->data.status = Present;
        else if (c == 'L') cur->data.status = Late;
        else if (c == 'A') {
            cur->data.status = Absent;
            cur->data.absentSessions++;
        } else {
            cout << "Lua chon khong hop le!\n";
            continue;
        }

        cur->data.timestamp = getCurrentTime();
    }
}

// ===== EVALUATE =====
void evaluateAttendance() {
    if (!head || totalSessions <= 0) {
        cout << "Chua nhap tong so buoi hoc!\n";
        return;
    }

    cout << "\n===== KET QUA DIEM DANH =====\n";
    for (StudentNode* cur = head; cur; cur = cur->next) {
        double percent =
            (double)cur->data.absentSessions / totalSessions * 100;

        cout << cur->data.id << " - " << cur->data.name << endl;
        cout << "% vang: " << fixed << setprecision(2) << percent << "%\n";

        if (percent > 20)
            cout << "Ket luan: TRUOT MON\n\n";
        else if (percent > 13.33)
            cout << "Ket luan: CANH BAO\n\n";
        else
            cout << "Ket luan: DAT\n\n";
    }
}

// ===== DELETE ONE =====
void deleteOneStudent() {
    if (!head) {
        cout << "Danh sach rong!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string id;
    cout << "Nhap MSSV can xoa: ";
    getline(cin, id);

    StudentNode* cur = head;
    StudentNode* prev = nullptr;

    while (cur && cur->data.id != id) {
        prev = cur;
        cur = cur->next;
    }

    if (!cur) {
        cout << "Khong tim thay sinh vien!\n";
        return;
    }

    if (!prev) head = cur->next;
    else prev->next = cur->next;

    delete cur;
    cout << "Da xoa sinh vien!\n";
}


// DELETE ALL STUDENTS
void deleteAllStudents() {
    if (head == NULL) {
        cout << "Danh sach rong!\n";
        return;
    }

    char c;
    cout << "Ban co chac muon xoa TOAN BO danh sach? (y/n): ";
    cin >> c;

    if (c != 'y' && c != 'Y') {
        cout << "Huy thao tac.\n";
        return;
    }

    while (head != NULL) {
        StudentNode* temp = head;
        head = head->next;
        delete temp;
    }

    cout << "Da xoa toan bo sinh vien!\n";
}

// ===== MENU =====
void menu() {
    int choice;
    do {
        cout << "\n===== MENU =====\n";
        cout << "1. Load sinh vien tu file\n";
        cout << "2. Nhap tong so buoi hoc\n";
        cout << "3. Hien thi danh sach\n";
        cout << "4. Them sinh vien\n";
        cout << "5. Tim sinh vien\n";
        cout << "6. Diem danh\n";
        cout << "7. Danh gia diem danh\n";
        cout << "8. Xoa 1 sinh vien\n";
        cout << "9. Xoa toan bo sinh vien\n";
        cout << "0. Thoat\n";
        cout << "Chon: ";
        cin >> choice;

        switch (choice) {
        case 1:loadStudentsFromFile();
            break;
        case 2: cout << "Nhap tong so buoi hoc: ";
            cin >> totalSessions;
            break;
        case 3: printStudents(); break;
        case 4: addNewStudent(); break;
        case 5: findStudent(); break;
        case 6: rollCallAttendance(); break;
        case 7: evaluateAttendance(); break;
        case 8: deleteOneStudent(); break;
         case 9:
                deleteAllStudents();
                break;
        case 0:
            freeList();
            cout << "Thoat chuong trinh!\n";
            break;
        default:
            cout << "Lua chon khong hop le!\n";
        }
    } while (choice != 0);
}

// ===== MAIN =====
int main() {
    menu();
    return 0;
}



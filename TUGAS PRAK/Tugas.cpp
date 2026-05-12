#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Base Class
class User {
public:
    static int globalId; // Member variable static
    int id;
    string nama;
    string email;

    User(string pNama, string pEmail) : nama(pNama), email(pEmail) {
        id = generateId();
    }

    // Member function untuk generate ID secara otomatis
    int generateId() {
        return ++globalId;
    }
};

// Inisialisasi static member variable
int User::globalId = 0;

// Derived Class: Member
class Member : public User {
public:
    string status;

    Member(string pNama, string pEmail, string pStatus) 
        : User(pNama, pEmail), status(pStatus) {}

    void showProfile() {
        cout << "--- Profile Member ---" << endl;
        cout << "ID     : " << id << endl;
        cout << "Nama   : " << nama << endl;
        cout << "Email  : " << email << endl;
        cout << "Status : " << status << endl;
        cout << "----------------------" << endl;
    }
};

// Derived Class: Admin
class Admin : public User {
public:
    Admin(string pNama, string pEmail) : User(pNama, pEmail) {}

    void showAllMember(const vector<Member>& daftarMember) {
        cout << "\n[Admin] Menampilkan Semua Member:" << endl;
        for (const auto& m : daftarMember) {
            cout << "- ID: " << m.id << ", Nama: " << m.nama << " [" << m.status << "]" << endl;
        }
    }

    void toggleActivationMember(Member& m) {
        if (m.status == "Aktif") {
            m.status = "Non-Aktif";
        } else {
            m.status = "Aktif";
        }
        cout << "\n[Admin] Status member " << m.nama << " berhasil diubah menjadi: " << m.status << endl;
    }
};

int main() {
    // Membuat objek Admin
    Admin adminUtama("King Admin", "admin@informatika.com");

    // Membuat beberapa objek Member
    vector<Member> listMember;
    listMember.push_back(Member("Andi", "andi@mail.com", "Aktif"));
    listMember.push_back(Member("Budi", "budi@mail.com", "Non-Aktif"));

    // Menampilkan profil member pertama
    listMember[0].showProfile();

    // Admin melihat semua member
    adminUtama.showAllMember(listMember);

    // Admin mengubah status member kedua
    adminUtama.toggleActivationMember(listMember[1]);

    // Lihat semua member lagi untuk memastikan perubahan
    adminUtama.showAllMember(listMember);

    return 0;
}
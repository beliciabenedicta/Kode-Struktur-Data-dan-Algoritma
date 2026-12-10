
#include <iostream>
#include <string>
using namespace std;

// ==========================================
// STRUCT NODE
// ==========================================

struct Node {
    string url;
    Node* next;
};

// ==========================================
// CLASS BROWSER HISTORY STACK
// ==========================================

class BrowserHistoryStack {
private:
    Node* top;

public:

    // Konstruktor
    BrowserHistoryStack() {
        top = NULL;
    }

    // ======================================
    // FUNGSI isEmpty()
    // ======================================

    bool isEmpty() {
        return (top == NULL);
    }

    // ======================================
    // OPERASI PUSH()
    // ======================================

    void push(string alamatWeb) {
        Node* newNode = new Node();

        newNode->url = alamatWeb;
        newNode->next = top;
        top = newNode;

        cout << "\n[PUSH SUCCESS] Website berhasil dibuka: "
             << alamatWeb << endl;
    }

    // ======================================
    // OPERASI POP()
    // ======================================

    void pop() {
        if (isEmpty()) {
            cout << "\n[WARNING] Stack Underflow!"
                 << "\nTidak ada riwayat untuk kembali.\n";
            return;
        }

        Node* temp = top;

        cout << "\n[POP SUCCESS] Website ditutup: "
             << temp->url << endl;

        cout << "Pengujian LIFO: Website terakhir dikunjungi "
             << "keluar terlebih dahulu.\n";

        top = top->next;

        if (!isEmpty()) {
            cout << "Kembali aktif ke halaman sebelumnya: "
                 << top->url << endl;
        } else {
            cout << "Status Stack: Kosong.\n";
        }

        delete temp;
    }

    // ======================================
    // FUNGSI TRAVERSE()
    // ======================================

    void traverse() {
        if (isEmpty()) {
            cout << "\n[STATUS] Belum ada riwayat browser.\n";
            return;
        }

        Node* curr = top;
        int no = 1;

        cout << "\n===== BROWSER HISTORY =====\n";

        while (curr != NULL) {
            cout << no << ". [ " << curr->url << " ]";

            if (no == 1) {
                cout << " <-- TOP (Halaman Aktif)";
            }

            cout << endl;

            curr = curr->next;
            no++;
        }
    }

    // Destruktor untuk membersihkan memori
    ~BrowserHistoryStack() {
        while (!isEmpty()) {
            Node* temp = top;
            top = top->next;
            delete temp;
        }
    }
};

// ==========================================
// FUNGSI MAIN()
// ==========================================

int main() {
    BrowserHistoryStack browser;

    int pilihan;
    string urlInput;

    do {
        cout << "\n================================\n";
        cout << "       BROWSER HISTORY\n";
        cout << "================================\n";
        cout << "1. Buka Website (PUSH)\n";
        cout << "2. Kembali (POP)\n";
        cout << "3. Lihat Riwayat (TRAVERSE)\n";
        cout << "4. Cek Riwayat Kosong (isEmpty)\n";
        cout << "5. Keluar\n";
        cout << "================================\n";

        cout << "Masukkan pilihan: ";
        cin >> pilihan;

        switch (pilihan) {

            case 1:
                cout << "Masukkan URL website: ";
                cin >> urlInput;

                browser.push(urlInput);
                break;

            case 2:
                browser.pop();
                break;

            case 3:
                browser.traverse();
                break;

            case 4:
                if (browser.isEmpty()) {
                    cout << "\nStatus: TRUE (Stack Kosong)\n";
                } else {
                    cout << "\nStatus: FALSE (Stack Berisi)\n";
                }
                break;

            case 5:
                cout << "\nTerima kasih telah menggunakan program.\n";
                break;

            default:
                cout << "\nPilihan tidak valid!\n";
        }

    } while (pilihan != 5);

    return 0;
}


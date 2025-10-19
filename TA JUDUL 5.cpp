#include <iostream>
#include <string>
using namespace std;

struct Node {
    int kodeBarang;
    string namaBarang;
    int stok, harga;
    Node *left, *right;
    
    Node(int k, string n, int s, int h): 
        kodeBarang(k), namaBarang(n), stok(s), harga(h), left(NULL), right(NULL) {}
};

Node* insertNode(Node* root, int kode, string nama, int stok, int harga) {
    if (!root) return new Node(kode, nama, stok, harga);
    if (kode < root->kodeBarang) root->left = insertNode(root->left, kode, nama, stok, harga);
    else if (kode > root->kodeBarang) root->right = insertNode(root->right, kode, nama, stok, harga);
    else cout << "Kode barang sudah ada!\n";
    return root;
}

bool searchNode(Node* root, int kode) {
    if (!root) return false;
    if (root->kodeBarang == kode) {
        cout << "\n=== BARANG DITEMUKAN ===\n";
        cout << "Kode: " << root->kodeBarang << " | " << root->namaBarang 
             << " | Stok: " << root->stok << " | Rp " << root->harga << "\n";
        return true;
    }
    return (kode < root->kodeBarang) ? searchNode(root->left, kode) : searchNode(root->right, kode);
}

void printNode(Node* root) {
    cout << "Kode: " << root->kodeBarang << " | " << root->namaBarang 
         << " | Stok: " << root->stok << " | Rp " << root->harga << "\n";
}

void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    printNode(root);
    inorder(root->right);
}

void preorder(Node* root) {
    if (!root) return;
    printNode(root);
    preorder(root->left);
    preorder(root->right);
}

void postorder(Node* root) {
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    printNode(root);
}

void findMinMax(Node* root, bool isMin) {
    if (!root) { cout << "Toko masih kosong!\n"; return; }
    while (isMin ? root->left : root->right) 
        root = isMin ? root->left : root->right;
    cout << "\n=== BARANG KODE " << (isMin ? "TERKECIL" : "TERBESAR") << " ===\n";
    printNode(root);
}

int countNodes(Node* root) {
    return (!root) ? 0 : 1 + countNodes(root->left) + countNodes(root->right);
}

long long sumNodes(Node* root) {
    return (!root) ? 0 : root->stok + sumNodes(root->left) + sumNodes(root->right);
}

void showMenu() {
    cout << "\n======= MENU UTAMA =======\n"
         << "1. Tambah Barang Baru\n2. Cari Barang\n3. Tampilkan Terurut (Inorder)\n"
         << "4. Urutan Input (Preorder)\n5. Urutan Cleanup (Postorder)\n"
         << "6. Barang Kode Terkecil\n7. Barang Kode Terbesar\n"
         << "8. Jumlah Jenis Barang\n9. Total Stok Semua Barang\n10. Keluar\n"
         << "==========================\nPilihan: ";
}

int main() {
    Node* root = NULL;
    int pilih, kode, stok, harga;
    string nama;

    cout << "====================================\n"
         << " SISTEM MANAJEMEN STOK TOKO TIYZIES \n"
         << "====================================\n";

    do {
        showMenu();
        cin >> pilih;

        if (pilih == 1) {
            cout << "\n--- TAMBAH BARANG BARU ---\n";
            cout << "Kode Barang: "; cin >> kode;
            cin.ignore();
            cout << "Nama Barang: "; getline(cin, nama);
            cout << "Stok Awal: "; cin >> stok;
            cout << "Harga: Rp "; cin >> harga;
            root = insertNode(root, kode, nama, stok, harga);
            cout << "\nBarang berhasil ditambahkan!\n";
        } else if (pilih == 2) {
            cout << "\n--- CARI BARANG ---\n";
            cout << "Kode Barang: "; cin >> kode;
            if (!searchNode(root, kode)) cout << "\nBarang tidak ditemukan!\n";
        } else if (pilih == 3) {
            cout << "\n--- DAFTAR BARANG (Terurut Kode) ---\n";
            if (!root) cout << "Toko masih kosong!\n";
            else inorder(root);
        } else if (pilih == 4) {
            cout << "\n--- URUTAN INPUT (Preorder) ---\n";
            if (!root) cout << "Toko masih kosong!\n";
            else preorder(root);
        } else if (pilih == 5) {
            cout << "\n--- URUTAN CLEANUP (Postorder) ---\n";
            if (!root) cout << "Toko masih kosong!\n";
            else postorder(root);
        } else if (pilih == 6) {
            findMinMax(root, true);
        } else if (pilih == 7) {
            findMinMax(root, false);
        } else if (pilih == 8) {
            cout << "\nTotal Jenis Barang: " << countNodes(root) << " jenis\n";
        } else if (pilih == 9) {
            cout << "\nTotal Stok: " << sumNodes(root) << " unit\n";
        } else if (pilih == 10) {
            cout << "\n Terima kasih! Sampai jumpa!\n";
        } else {
            cout << "\nPilihan tidak valid!\n";
        }
    } while (pilih != 10);

    return 0;
}
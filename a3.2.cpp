#include <iostream>
#include <string>
#include <vector>
#include <memory>
using namespace std;

// 1. Lop LoiKho
class LoiKho {
public:
    string thongBao;

    LoiKho(string tb) {
        thongBao = tb;
    }
};

// 2. Lop LoHang
class LoHang {
public:
    int soLuong;
    string ngayNhap;
    string hanDung;

    LoHang(int sl, string nn, string hd) {
        soLuong = sl;
        ngayNhap = nn;
        hanDung = hd;
    }
};

// 3. Lop MatHang
class MatHang {
public:
    string ten;
    vector<LoHang> dsLo;

    MatHang(string t) {
        ten = t;
    }

    int tinhTon() {
        int tong = 0;

        for (int i = 0; i < dsLo.size(); i++) {
            tong += dsLo[i].soLuong;
        }

        return tong;
    }
};

// Khai bao truoc lop Kho
class Kho;

// 4. Lop PhieuNhap
class PhieuNhap {
public:
    string tenHang;
    int soLuong;
    string ngayNhap;
    string hanDung;

    PhieuNhap(string ten, int sl, string nn, string hd) {
        tenHang = ten;
        soLuong = sl;
        ngayNhap = nn;
        hanDung = hd;
    }

    void xuLy(Kho& kho);
};

// 5. Lop Kho
class Kho {
public:
    vector<MatHang> dsMatHang;
    vector<unique_ptr<PhieuNhap>> dsPhieu;

    // Them mat hang
    void themMatHang(string ten) {
        dsMatHang.push_back(MatHang(ten));
    }

    // Tim mat hang
    MatHang* timHang(string ten) {
        for (int i = 0; i < dsMatHang.size(); i++) {
            if (dsMatHang[i].ten == ten) {
                return &dsMatHang[i];
            }
        }

        return nullptr;
    }

    // Nhap hang vao kho
    void nhapHang(string ten, int sl, string nn, string hd) {
        if (sl <= 0)
            throw LoiKho("So luong phai lon hon 0!");

        MatHang* mh = timHang(ten);

        if (mh == nullptr)
            throw LoiKho("Khong tim thay mat hang!");

        if (hd < nn)
            throw LoiKho("Han dung khong hop le!");

        // Tao lo hang moi
        mh->dsLo.push_back(LoHang(sl, nn, hd));

        // Tao phieu nhap va luu vao danh sach
        // Tao phieu nhap va luu vao danh sach
        dsPhieu.push_back(
            unique_ptr<PhieuNhap>(new PhieuNhap(ten, sl, nn, hd))
        );

        cout << "Nhap hang thanh cong!\n";
    }

    // Hien thi kho
    void hienThiKho() {
        cout << "\nDANH SACH TON KHO\n";

        for (int i = 0; i < dsMatHang.size(); i++) {
            cout << dsMatHang[i].ten
                 << " : "
                 << dsMatHang[i].tinhTon()
                 << endl;
        }
    }
};

// Xu ly phieu nhap
void PhieuNhap::xuLy(Kho& kho) {
    kho.nhapHang(tenHang, soLuong, ngayNhap, hanDung);
}

// 6. Ham main
int main() {
    Kho kho;

    // Them mat hang
    kho.themMatHang("Sua tuoi");
    kho.themMatHang("Banh keo");
    kho.themMatHang("Thit lanh");

    int chon;

    do {
        cout << "\n===== QUAN LY KHO =====\n";
        cout << "1. Nhap hang\n";
        cout << "2. Xem ton kho\n";
        cout << "0. Thoat\n";
        cout << "Chon: ";
        cin >> chon;

        try {
            if (chon == 1) {
                string ten, nn, hd;
                int sl;

                cout << "Ten hang: ";
                cin.ignore();
                getline(cin, ten);

                cout << "So luong: ";
                cin >> sl;

                cout << "Ngay nhap (YYYY-MM-DD): ";
                cin >> nn;

                cout << "Han dung (YYYY-MM-DD): ";
                cin >> hd;

                PhieuNhap p(ten, sl, nn, hd);
                p.xuLy(kho);
            }

            else if (chon == 2) {
                kho.hienThiKho();
            }
        }

        catch (LoiKho e) {
            cout << "Loi: " << e.thongBao << endl;
        }

    } while (chon != 0);

    return 0;
}


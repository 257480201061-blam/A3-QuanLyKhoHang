#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <ctime>
#include <sstream>
#include <utility>

using namespace std;

class LoiKho {
private:
    string thongBao;
public:
    LoiKho(string tb) {
        thongBao = tb;
    }

    string getThongBao() const {
        return thongBao;
    }
};

bool Chuyengay(string s, tm &ngay) {
    if (s.length() != 10 || s[4] != '-' || s[7] != '-') {
        return false;
    }

    for (int i = 0; i < 10; i++) {
        if (i != 4 && i != 7 && (s[i] < '0' || s[i] > '9')) {
            return false;
        }
    }

    int nam = 0, thang = 0, ngayTrongThang = 0;
    for (int i = 0; i < 4; i++) nam = nam * 10 + s[i] - '0';
    for (int i = 5; i < 7; i++) thang = thang * 10 + s[i] - '0';
    for (int i = 8; i < 10; i++) ngayTrongThang = ngayTrongThang * 10 + s[i] - '0';

    tm t = {};
    t.tm_year = nam - 1900;
    t.tm_mon = thang - 1;
    t.tm_mday = ngayTrongThang;
    t.tm_hour = 12;

    time_t kq = mktime(&t);
    if (kq == (time_t)-1) return false;

    tm *kiemTra = localtime(&kq);
    if (kiemTra == NULL) return false;

    if (kiemTra->tm_year != nam - 1900 ||
        kiemTra->tm_mon != thang - 1 ||
        kiemTra->tm_mday != ngayTrongThang) {
        return false;
    }

    ngay = t;
    return true;
}

int Songayconlai(string hanDung) {
    tm han;
    if (!Chuyengay(hanDung, han)) return -10000;

    time_t bayGio = time(NULL);
    tm *p = localtime(&bayGio);
    if (p == NULL) return -10000;

    tm homNay = *p;
    homNay.tm_hour = 12;
    homNay.tm_min = 0;
    homNay.tm_sec = 0;

    time_t mocHomNay = mktime(&homNay);
    time_t mocHan = mktime(&han);

    return (int)(difftime(mocHan, mocHomNay) / 86400);
}

class LoHang {
private:
    int soLuong;
    string ngayNhap;
    string hanDung;
public:
    LoHang(int sl, string ngay, string han) {
        soLuong = sl;
        ngayNhap = ngay;
        hanDung = han;
    }

    int getSoLuong() const {
        return soLuong;
    }

    string getNgayNhap() const {
        return ngayNhap;
    }

    string getHanDung() const {
        return hanDung;
    }

    void Giamsoluong(int sl) {
        soLuong = soLuong - sl;
    }

    void Xuat() const {
        cout << "So luong: " << soLuong
             << " | Ngay nhap: " << ngayNhap
             << " | Han dung: ";
        if (hanDung == "") cout << "Khong co";
        else cout << hanDung;
        cout << endl;
    }
};

class MatHang {
private:
    string maHang;
    string tenHang;
    int mucTonToiThieu;
    vector<LoHang> dsLo;
public:
    MatHang(string ma, string ten, int muc) {
        maHang = ma;
        tenHang = ten;
        mucTonToiThieu = muc;
    }

    virtual ~MatHang() {}

    string getMa() const {
        return maHang;
    }

    string getTen() const {
        return tenHang;
    }

    int getMucTon() const {
        return mucTonToiThieu;
    }

    virtual string Loaihang() const = 0;

    virtual bool Canhandung() const {
        return false;
    }

    virtual bool Kiemtrahandung(int) const {
        return false;
    }

    int Tinhtonkho() const {
        int tong = 0;
        for (int i = 0; i < (int)dsLo.size(); i++) {
            tong = tong + dsLo[i].getSoLuong();
        }
        return tong;
    }

    void Themlohang(int sl, string ngay, string han) {
        dsLo.push_back(LoHang(sl, ngay, han));
    }

    bool Duhang(int sl) const {
        return Tinhtonkho() >= sl;
    }

    bool Colosaphethan(int n) const {
        for (int i = 0; i < (int)dsLo.size(); i++) {
            if (dsLo[i].getSoLuong() > 0 && dsLo[i].getHanDung() != "") {
                int conLai = Songayconlai(dsLo[i].getHanDung());
                if (conLai >= 0 && conLai <= n) return true;
            }
        }
        return false;
    }

    void Hienthilosaphethan(int n) const {
        for (int i = 0; i < (int)dsLo.size(); i++) {
            if (dsLo[i].getSoLuong() > 0 && dsLo[i].getHanDung() != "") {
                int conLai = Songayconlai(dsLo[i].getHanDung());
                if (conLai >= 0 && conLai <= n) {
                    cout << "Mat hang: " << tenHang << " | Ma: " << maHang << endl;
                    dsLo[i].Xuat();
                    cout << "Con " << conLai << " ngay den han." << endl;
                }
            }
        }
    }

    void Xuathang(int sl) {
        if (!Duhang(sl)) {
            throw LoiKho("So luong ton kho khong du!");
        }

        int conCanXuat = sl;
        for (int i = 0; i < (int)dsLo.size() && conCanXuat > 0; i++) {
            int lay = dsLo[i].getSoLuong();
            if (lay > conCanXuat) lay = conCanXuat;
            if (lay > 0) {
                dsLo[i].Giamsoluong(lay);
                conCanXuat = conCanXuat - lay;
            }
        }
    }

    void Xuatthongtin() const {
        cout << "Ma hang: " << maHang << endl;
        cout << "Ten hang: " << tenHang << endl;
        cout << "Loai hang: " << Loaihang() << endl;
        cout << "Ton kho: " << Tinhtonkho() << endl;
        cout << "Muc ton toi thieu: " << mucTonToiThieu << endl;
        cout << "Danh sach lo hang:" << endl;

        if (dsLo.empty()) cout << "Chua co lo hang nao." << endl;
        for (int i = 0; i < (int)dsLo.size(); i++) {
            if (dsLo[i].getSoLuong() > 0) dsLo[i].Xuat();
        }
    }
};

class MatHangThuong : public MatHang {
public:
    MatHangThuong(string ma, string ten, int muc)
        : MatHang(ma, ten, muc) {}

    string Loaihang() const {
        return "Hang thuong";
    }
};

class MatHangDeHong : public MatHangThuong {
public:
    MatHangDeHong(string ma, string ten, int muc)
        : MatHangThuong(ma, ten, muc) {}

    string Loaihang() const {
        return "Hang de hong";
    }

    bool Canhandung() const {
        return true;
    }

    bool Kiemtrahandung(int n) const {
        return Colosaphethan(n);
    }
};

class ThucPhamLanh : public MatHangDeHong {
public:
    ThucPhamLanh(string ma, string ten, int muc)
        : MatHangDeHong(ma, ten, muc) {}

    string Loaihang() const {
        return "Thuc pham lanh";
    }
};

class Kho;

class Phieu {
protected:
    string maPhieu;
    string maHang;
    int soLuong;
    string ngay;
    string hanDung;
    string lyDo;
    string khachHang;
    string loaiPhieu;
public:
    Phieu(string loai, string maP, string maMH, int sl,
          string ng, string hsd = "", string ld = "", string khach = "") {
        loaiPhieu = loai;
        maPhieu = maP;
        maHang = maMH;
        soLuong = sl;
        ngay = ng;
        hanDung = hsd;
        lyDo = ld;
        khachHang = khach;
    }

    virtual ~Phieu() {}

    string getThongTin() const {
        string s = loaiPhieu + " | Ma phieu: " + maPhieu +
                   " | Ma hang: " + maHang +
                   " | So luong: " + to_string(soLuong) +
                   " | Ngay: " + ngay;
        if (hanDung != "") s = s + " | Han dung: " + hanDung;
        if (lyDo != "") s = s + " | Ly do: " + lyDo;
        if (khachHang != "") s = s + " | Khach hang: " + khachHang;
        return s;
    }

    void Xuly(Kho &kho);

    virtual void Kiemtrahople(Kho &kho) = 0;
    virtual void Capnhatton(Kho &kho) = 0;
    virtual void Ghinhatky() = 0;
};

class PhieuNhap : public Phieu {
public:
    PhieuNhap(string maP, string maMH, int sl, string ng, string hsd)
        : Phieu("PHIEU NHAP", maP, maMH, sl, ng, hsd) {}

    void Kiemtrahople(Kho &kho);
    void Capnhatton(Kho &kho);
    void Ghinhatky();
};

class PhieuXuat : public Phieu {
public:
    PhieuXuat(string maP, string maMH, int sl, string ng, string khach = "")
        : Phieu("PHIEU XUAT", maP, maMH, sl, ng, "", "", khach) {}

    void Kiemtrahople(Kho &kho);
    void Capnhatton(Kho &kho);
    void Ghinhatky();
};

class PhieuXuatHuy : public PhieuXuat {
public:
    PhieuXuatHuy(string maP, string maMH, int sl, string ng, string ld)
        : PhieuXuat(maP, maMH, sl, ng) {
        loaiPhieu = "PHIEU XUAT HUY";
        lyDo = ld;
    }

    void Kiemtrahople(Kho &kho);
    void Capnhatton(Kho &kho);
    void Ghinhatky();
};

class Kho {
private:
    vector<unique_ptr<MatHang> > dsMatHang;
    vector<unique_ptr<Phieu> > dsPhieu;
public:
    void Themmathang(unique_ptr<MatHang> mh) {
        for (int i = 0; i < (int)dsMatHang.size(); i++) {
            if (dsMatHang[i]->getMa() == mh->getMa()) {
                throw LoiKho("Ma mat hang da ton tai!");
            }
        }
        dsMatHang.push_back(move(mh));
    }

    MatHang* Timmathang(string ma) {
        for (int i = 0; i < (int)dsMatHang.size(); i++) {
            if (dsMatHang[i]->getMa() == ma) return dsMatHang[i].get();
        }
        return NULL;
    }

    int Laytonkho(string ma) {
        MatHang *mh = Timmathang(ma);
        if (mh == NULL) throw LoiKho("Khong tim thay mat hang!");
        return mh->Tinhtonkho();
    }

    void Themlohang(string ma, int sl, string ngay, string han) {
        MatHang *mh = Timmathang(ma);
        if (mh == NULL) throw LoiKho("Khong tim thay mat hang!");
        mh->Themlohang(sl, ngay, han);
    }

    void Trutonkho(string ma, int sl) {
        MatHang *mh = Timmathang(ma);
        if (mh == NULL) throw LoiKho("Khong tim thay mat hang!");
        mh->Xuathang(sl);
    }

    void Themphieu(unique_ptr<Phieu> p) {
        dsPhieu.push_back(move(p));
    }

    void Xemtonkho() {
        cout << endl << "DANH SACH TON KHO" << endl;
        if (dsMatHang.empty()) {
            cout << "Kho chua co mat hang!" << endl;
            return;
        }
        for (int i = 0; i < (int)dsMatHang.size(); i++) {
            cout << endl << "Mat hang thu " << i + 1 << endl;
            dsMatHang[i]->Xuatthongtin();
        }
    }

    void Canhbaotonthap() {
        cout << endl << "CANH BAO TON KHO THAP" << endl;
        bool co = false;
        for (int i = 0; i < (int)dsMatHang.size(); i++) {
            int ton = dsMatHang[i]->Tinhtonkho();
            int muc = dsMatHang[i]->getMucTon();
            if (ton < muc) {
                cout << dsMatHang[i]->getTen()
                     << " | Ma: " << dsMatHang[i]->getMa()
                     << " | Ton: " << ton
                     << " | Muc toi thieu: " << muc << endl;
                co = true;
            }
        }
        if (!co) cout << "Khong co mat hang ton thap!" << endl;
    }

    void Canhbaosaphethan(int n) {
        cout << endl << "CANH BAO SAP HET HAN" << endl;
        bool co = false;
        for (int i = 0; i < (int)dsMatHang.size(); i++) {
            if (dsMatHang[i]->Kiemtrahandung(n)) {
                dsMatHang[i]->Hienthilosaphethan(n);
                co = true;
            }
        }
        if (!co) cout << "Khong co hang sap het han trong " << n << " ngay toi." << endl;
    }

    void Xemnhatky() {
        cout << endl << "NHAT KY KHO" << endl;
        if (dsPhieu.empty()) {
            cout << "Chua co giao dich nao." << endl;
            return;
        }
        for (int i = 0; i < (int)dsPhieu.size(); i++) {
            cout << i + 1 << ". " << dsPhieu[i]->getThongTin() << endl;
        }
    }
};

void Phieu::Xuly(Kho &kho) {
    Kiemtrahople(kho);
    Capnhatton(kho);
    Ghinhatky();
}

void PhieuNhap::Kiemtrahople(Kho &kho) {
    if (soLuong <= 0) throw LoiKho("So luong nhap phai lon hon 0!");

    tm t;
    if (!Chuyengay(ngay, t)) throw LoiKho("Ngay nhap khong hop le!");

    MatHang *mh = kho.Timmathang(maHang);
    if (mh == NULL) throw LoiKho("Khong tim thay mat hang!");

    if (mh->Canhandung()) {
        if (hanDung == "") throw LoiKho("Mat hang de hong phai co han dung!");
    }

    if (hanDung != "") {
        tm h;
        if (!Chuyengay(hanDung, h)) throw LoiKho("Han dung khong hop le!");
        if (difftime(mktime(&h), mktime(&t)) < 0) {
            throw LoiKho("Han dung khong duoc truoc ngay nhap!");
        }
    }
}

void PhieuNhap::Capnhatton(Kho &kho) {
    kho.Themlohang(maHang, soLuong, ngay, hanDung);
}

void PhieuNhap::Ghinhatky() {
    cout << "Da lap phieu nhap: " << getThongTin() << endl;
}

void PhieuXuat::Kiemtrahople(Kho &kho) {
    if (soLuong <= 0) throw LoiKho("So luong xuat phai lon hon 0!");

    tm t;
    if (!Chuyengay(ngay, t)) throw LoiKho("Ngay lap phieu khong hop le!");

    int ton = kho.Laytonkho(maHang);
    if (ton < soLuong) throw LoiKho("So luong trong kho khong du!");
}

void PhieuXuat::Capnhatton(Kho &kho) {
    kho.Trutonkho(maHang, soLuong);
}

void PhieuXuat::Ghinhatky() {
    cout << "Da lap phieu xuat: " << getThongTin() << endl;
}

void PhieuXuatHuy::Kiemtrahople(Kho &kho) {
    if (lyDo == "") throw LoiKho("Ly do xuat huy khong duoc de trong!");
    PhieuXuat::Kiemtrahople(kho);
}

void PhieuXuatHuy::Capnhatton(Kho &kho) {
    kho.Trutonkho(maHang, soLuong);
}

void PhieuXuatHuy::Ghinhatky() {
    cout << "Da lap phieu xuat huy: " << getThongTin() << endl;
}

class PhieuFactory {
public:
    static unique_ptr<Phieu> Taophieu(int loai, string maP, string maMH,
                                     int sl, string ngay, string han,
                                     string lyDo, string khach) {
        if (loai == 1) {
            return unique_ptr<Phieu>(new PhieuNhap(maP, maMH, sl, ngay, han));
        }
        if (loai == 2) {
            return unique_ptr<Phieu>(new PhieuXuat(maP, maMH, sl, ngay, khach));
        }
        if (loai == 3) {
            return unique_ptr<Phieu>(new PhieuXuatHuy(maP, maMH, sl, ngay, lyDo));
        }
        throw LoiKho("Loai phieu khong hop le!");
    }
};

string Nhapdong(string thongBao, bool choTrong = false) {
    string s;
    do {
        cout << thongBao;
        getline(cin, s);
        if (choTrong || s != "") return s;
        cout << "Khong duoc de trong! Nhap lai." << endl;
    } while (true);
}

int Nhapsonguyen(string thongBao, int nhoNhat = 0) {
    string s;
    int x;
    char kyTu;
    do {
        cout << thongBao;
        getline(cin, s);
        stringstream ss(s);
        if ((ss >> x) && !(ss >> kyTu) && x >= nhoNhat) return x;
        cout << "Du lieu khong hop le! Nhap lai." << endl;
    } while (true);
}

void Themmathang(Kho &kho) {
    cout << endl << "THEM MAT HANG" << endl;
    string ma = Nhapdong("Nhap ma hang: ");
    string ten = Nhapdong("Nhap ten hang: ");
    int muc = Nhapsonguyen("Nhap muc ton toi thieu: ", 0);

    cout << "1. Hang thuong" << endl;
    cout << "2. Hang de hong" << endl;
    cout << "3. Thuc pham lanh" << endl;
    int loai = Nhapsonguyen("Chon loai hang: ", 1);

    if (loai == 1) {
        kho.Themmathang(unique_ptr<MatHang>(new MatHangThuong(ma, ten, muc)));
    } else if (loai == 2) {
        kho.Themmathang(unique_ptr<MatHang>(new MatHangDeHong(ma, ten, muc)));
    } else if (loai == 3) {
        kho.Themmathang(unique_ptr<MatHang>(new ThucPhamLanh(ma, ten, muc)));
    } else {
        throw LoiKho("Loai mat hang khong hop le!");
    }

    cout << "Them mat hang thanh cong!" << endl;
}

void Lapphieu(Kho &kho, int loai) {
    string maP = Nhapdong("Nhap ma phieu: ");
    string maMH = Nhapdong("Nhap ma mat hang: ");
    int sl = Nhapsonguyen("Nhap so luong: ", 1);
    string ngay = Nhapdong("Nhap ngay lap (yyyy-mm-dd): ");
    string han = "", lyDo = "", khach = "";

    if (loai == 1) {
        MatHang *mh = kho.Timmathang(maMH);
        if (mh != NULL && mh->Canhandung()) {
            han = Nhapdong("Nhap han dung (yyyy-mm-dd): ");
        } else {
            han = Nhapdong("Nhap han dung (bo trong neu khong co): ", true);
        }
    }

    if (loai == 2) khach = Nhapdong("Nhap ten khach hang: ");
    if (loai == 3) lyDo = Nhapdong("Nhap ly do xuat huy: ");

    unique_ptr<Phieu> p = PhieuFactory::Taophieu(loai, maP, maMH, sl, ngay, han, lyDo, khach);
    p->Xuly(kho);
    kho.Themphieu(move(p));
    cout << "Lap phieu thanh cong!" << endl;
}

void Hienthimenu() {
    cout << endl << "QUAN LY KHO HANG" << endl;
    cout << "1. Them mat hang" << endl;
    cout << "2. Lap phieu nhap" << endl;
    cout << "3. Lap phieu xuat ban" << endl;
    cout << "4. Lap phieu xuat huy" << endl;
    cout << "5. Xem ton kho" << endl;
    cout << "6. Canh bao ton kho thap" << endl;
    cout << "7. Canh bao hang sap het han" << endl;
    cout << "8. Xem nhat ky kho" << endl;
    cout << "0. Thoat" << endl;
}

void Chaymenu(Kho &kho) {
    int chon;
    do {
        Hienthimenu();
        chon = Nhapsonguyen("Nhap lua chon: ", 0);
        try {
            switch (chon) {
                case 1:
                    Themmathang(kho);
                    break;
                case 2:
                    Lapphieu(kho, 1);
                    break;
                case 3:
                    Lapphieu(kho, 2);
                    break;
                case 4:
                    Lapphieu(kho, 3);
                    break;
                case 5:
                    kho.Xemtonkho();
                    break;
                case 6:
                    kho.Canhbaotonthap();
                    break;
                case 7: {
                    int n = Nhapsonguyen("Canh bao truoc bao nhieu ngay: ", 0);
                    kho.Canhbaosaphethan(n);
                    break;
                }
                case 8:
                    kho.Xemnhatky();
                    break;
                case 0:
                    cout << "Da thoat chuong trinh!" << endl;
                    break;
                default:
                    cout << "Lua chon khong hop le!" << endl;
            }
        } catch (LoiKho e) {
            cout << "Loi: " << e.getThongBao() << endl;
        }
    } while (chon != 0);
}

int main() {
    Kho kho;
    Chaymenu(kho);
    return 0;
}

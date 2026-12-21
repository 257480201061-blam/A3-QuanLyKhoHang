#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <stdexcept>
#include <ctime>
#include <limits>
#include <utility>
#include <sstream>

using namespace std;

class LoiKho : public runtime_error {
public:
    explicit LoiKho(const string& thongBao) : runtime_error(thongBao) {}
};

int DocSo(const string& chuoi) {
    if (chuoi.empty()) {
        throw LoiKho("Du lieu ngay khong hop le!");
    }

    int giaTri = 0;
    for (size_t i = 0; i < chuoi.length(); i++) {
        if (chuoi[i] < '0' || chuoi[i] > '9') {
            throw LoiKho("Du lieu ngay khong hop le!");
        }
        giaTri = giaTri * 10 + (chuoi[i] - '0');
    }
    return giaTri;
}

time_t Doingay(const string& ngay) {
    if (ngay.length() != 10 || ngay[4] != '-' || ngay[7] != '-') {
        throw LoiKho("Ngay phai co dang yyyy-mm-dd!");
    }

    int nam = DocSo(ngay.substr(0, 4));
    int thang = DocSo(ngay.substr(5, 2));
    int ngayTrongThang = DocSo(ngay.substr(8, 2));

    if (nam < 1900 || thang < 1 || thang > 12 ||
        ngayTrongThang < 1 || ngayTrongThang > 31) {
        throw LoiKho("Ngay khong hop le!");
    }

    tm t = {};
    t.tm_year = nam - 1900;
    t.tm_mon = thang - 1;
    t.tm_mday = ngayTrongThang;
    t.tm_hour = 12;

    time_t ketQua = mktime(&t);
    if (ketQua == static_cast<time_t>(-1)) {
        throw LoiKho("Khong the xu ly ngay nay!");
    }

    tm* kiemTra = localtime(&ketQua);
    if (kiemTra == nullptr || kiemTra->tm_year != nam - 1900 ||
        kiemTra->tm_mon != thang - 1 || kiemTra->tm_mday != ngayTrongThang) {
        throw LoiKho("Ngay khong ton tai!");
    }

    return ketQua;
}

int Songayconlai(const string& hanDung) {
    time_t han = Doingay(hanDung);
    time_t bayGio = time(nullptr);
    tm* thongTin = localtime(&bayGio);
    if (thongTin == nullptr) {
        throw LoiKho("Khong lay duoc ngay hien tai!");
    }

    tm homNay = *thongTin;
    homNay.tm_hour = 12;
    homNay.tm_min = 0;
    homNay.tm_sec = 0;
    time_t mocHomNay = mktime(&homNay);

    return static_cast<int>(difftime(han, mocHomNay) / 86400.0);
}

class LoHang {
private:
    int soLuong;
    string ngayNhap;
    string hanDung;

public:
    LoHang(int sl, const string& ngay, const string& han)
        : soLuong(sl), ngayNhap(ngay), hanDung(han) {}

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
        if (sl <= 0 || sl > soLuong) {
            throw LoiKho("So luong giam khong hop le!");
        }
        soLuong -= sl;
    }

    void Xuat() const {
        cout << "So luong: " << soLuong
             << " | Ngay nhap: " << ngayNhap
             << " | Han dung: "
             << (hanDung.empty() ? "Khong co" : hanDung) << endl;
    }
};

class MatHang {
private:
    string maHang;
    string tenHang;
    int mucTonToiThieu;
    vector<LoHang> loHang;

public:
    MatHang(const string& ma, const string& ten, int muc)
        : maHang(ma), tenHang(ten), mucTonToiThieu(muc) {
        if (maHang.empty() || tenHang.empty()) {
            throw LoiKho("Ma hang va ten hang khong duoc de trong!");
        }
        if (mucTonToiThieu < 0) {
            throw LoiKho("Muc ton toi thieu khong duoc am!");
        }
    }

    virtual ~MatHang() = default;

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

    virtual bool Kiemtrahandung(int n) const {
        (void)n;
        return false;
    }

    int Tinhtonkho() const {
        int tong = 0;
        for (size_t i = 0; i < loHang.size(); i++) {
            tong += loHang[i].getSoLuong();
        }
        return tong;
    }

    void Themlohang(int sl, const string& ngay, const string& han) {
        if (sl <= 0) {
            throw LoiKho("So luong nhap phai lon hon 0!");
        }
        loHang.push_back(LoHang(sl, ngay, han));
    }

    bool Duhang(int sl) const {
        return sl > 0 && Tinhtonkho() >= sl;
    }

    bool Colosaphethan(int n) const {
        for (size_t i = 0; i < loHang.size(); i++) {
            if (loHang[i].getSoLuong() > 0 && !loHang[i].getHanDung().empty()) {
                int conLai = Songayconlai(loHang[i].getHanDung());
                if (conLai >= 0 && conLai <= n) {
                    return true;
                }
            }
        }
        return false;
    }

    void Hienthilosaphethan(int n) const {
        for (size_t i = 0; i < loHang.size(); i++) {
            if (loHang[i].getSoLuong() > 0 && !loHang[i].getHanDung().empty()) {
                int conLai = Songayconlai(loHang[i].getHanDung());
                if (conLai >= 0 && conLai <= n) {
                    cout << "Mat hang: " << tenHang
                         << " | Ma: " << maHang << " | ";
                    loHang[i].Xuat();
                    cout << "Con " << conLai << " ngay den han.\n";
                }
            }
        }
    }

    void Xuathang(int sl) {
        if (!Duhang(sl)) {
            throw LoiKho("So luong ton kho khong du de xuat!");
        }

        int conCanXuat = sl;
        for (size_t i = 0; i < loHang.size() && conCanXuat > 0; i++) {
            int lay = loHang[i].getSoLuong();
            if (lay > conCanXuat) {
                lay = conCanXuat;
            }
            if (lay > 0) {
                loHang[i].Giamsoluong(lay);
                conCanXuat -= lay;
            }
        }
    }

    void Xuatthongtin() const {
        cout << "Ma hang: " << maHang << endl;
        cout << "Ten hang: " << tenHang << endl;
        cout << "Loai hang: " << Loaihang() << endl;
        cout << "Ton kho: " << Tinhtonkho() << endl;
        cout << "Muc ton toi thieu: " << mucTonToiThieu << endl;
        cout << "Cac lo hang:\n";

        bool coLo = false;
        for (size_t i = 0; i < loHang.size(); i++) {
            if (loHang[i].getSoLuong() > 0) {
                loHang[i].Xuat();
                coLo = true;
            }
        }
        if (!coLo) {
            cout << "Chua co lo hang con ton.\n";
        }
    }
};

class MatHangThuong : public MatHang {
public:
    MatHangThuong(const string& ma, const string& ten, int muc)
        : MatHang(ma, ten, muc) {}

    string Loaihang() const override {
        return "Hang thuong";
    }
};

class MatHangDeHong : public MatHangThuong {
public:
    MatHangDeHong(const string& ma, const string& ten, int muc)
        : MatHangThuong(ma, ten, muc) {}

    string Loaihang() const override {
        return "Hang de hong";
    }

    bool Canhandung() const override {
        return true;
    }

    bool Kiemtrahandung(int n) const override {
        return Colosaphethan(n);
    }
};

class ThucPhamLanh : public MatHangDeHong {
public:
    ThucPhamLanh(const string& ma, const string& ten, int muc)
        : MatHangDeHong(ma, ten, muc) {}

    string Loaihang() const override {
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
    Phieu(const string& loai, const string& maP, const string& maMH,
          int sl, const string& ng, const string& hsd = "",
          const string& ld = "", const string& khach = "")
        : maPhieu(maP), maHang(maMH), soLuong(sl), ngay(ng),
          hanDung(hsd), lyDo(ld), khachHang(khach), loaiPhieu(loai) {}

    virtual ~Phieu() = default;

    string getThongTin() const {
        string info = "[" + loaiPhieu + "] Ma phieu: " + maPhieu
                    + " | Ma hang: " + maHang
                    + " | SL: " + to_string(soLuong)
                    + " | Ngay: " + ngay;
        if (!hanDung.empty()) info += " | HSD: " + hanDung;
        if (!lyDo.empty()) info += " | Ly do: " + lyDo;
        if (!khachHang.empty()) info += " | Khach hang: " + khachHang;
        return info;
    }

    virtual unique_ptr<Phieu> Clone() const = 0;

    void Xuly(Kho& kho);

protected:
    virtual void Kiemtrahople(Kho& kho) = 0;
    virtual void Capnhatton(Kho& kho) = 0;
    virtual void Ghinhatky(Kho& kho);
};

class PhieuNhap : public Phieu {
public:
    PhieuNhap(const string& maP, const string& maMH, int sl,
              const string& ng, const string& hsd)
        : Phieu("NHAP", maP, maMH, sl, ng, hsd) {}

    unique_ptr<Phieu> Clone() const override;

protected:
    void Kiemtrahople(Kho& kho) override;
    void Capnhatton(Kho& kho) override;
};

class PhieuXuat : public Phieu {
public:
    PhieuXuat(const string& maP, const string& maMH, int sl,
              const string& ng, const string& loai = "XUAT BAN",
              const string& ld = "", const string& khach = "")
        : Phieu(loai, maP, maMH, sl, ng, "", ld, khach) {}

    unique_ptr<Phieu> Clone() const override;

protected:
    void Kiemtrahople(Kho& kho) override;
    void Capnhatton(Kho& kho) override;
};

class PhieuXuatHuy : public PhieuXuat {
public:
    PhieuXuatHuy(const string& maP, const string& maMH, int sl,
                 const string& ng, const string& ld)
        : PhieuXuat(maP, maMH, sl, ng, "XUAT HUY", ld) {}

    unique_ptr<Phieu> Clone() const override;

protected:
    void Kiemtrahople(Kho& kho) override;
};

class Kho {
private:
    vector<unique_ptr<MatHang>> dsMatHang;
    vector<unique_ptr<Phieu>> nhatKy;

public:
    void Themmathang(unique_ptr<MatHang> mh) {
        if (!mh) {
            throw LoiKho("Mat hang khong hop le!");
        }
        if (Timmathang(mh->getMa()) != nullptr) {
            throw LoiKho("Ma mat hang da ton tai!");
        }
        dsMatHang.push_back(move(mh));
    }

    MatHang* Timmathang(const string& ma) {
        for (size_t i = 0; i < dsMatHang.size(); i++) {
            if (dsMatHang[i]->getMa() == ma) {
                return dsMatHang[i].get();
            }
        }
        return nullptr;
    }

    const MatHang* Timmathang(const string& ma) const {
        for (size_t i = 0; i < dsMatHang.size(); i++) {
            if (dsMatHang[i]->getMa() == ma) {
                return dsMatHang[i].get();
            }
        }
        return nullptr;
    }

    int Laytonkho(const string& ma) const {
        const MatHang* mh = Timmathang(ma);
        if (mh == nullptr) {
            throw LoiKho("Khong tim thay ma mat hang!");
        }
        return mh->Tinhtonkho();
    }

    void Themlohang(const string& ma, int sl,
                    const string& ngayNhap, const string& han) {
        MatHang* mh = Timmathang(ma);
        if (mh == nullptr) {
            throw LoiKho("Khong tim thay ma mat hang!");
        }
        mh->Themlohang(sl, ngayNhap, han);
    }

    void Trutonkho(const string& ma, int sl) {
        MatHang* mh = Timmathang(ma);
        if (mh == nullptr) {
            throw LoiKho("Khong tim thay ma mat hang!");
        }
        if (!mh->Duhang(sl)) {
            throw LoiKho("So luong ton kho khong du de xuat!");
        }
        mh->Xuathang(sl);
    }

    void Ghinhatky(unique_ptr<Phieu> phieu) {
        if (phieu) {
            cout << "-> Da ghi nhat ky: " << phieu->getThongTin() << endl;
            nhatKy.push_back(move(phieu));
        }
    }

    void Xemtonkho() const {
        cout << "\nDANH SACH TON KHO \n";
        if (dsMatHang.empty()) {
            cout << "Kho chua co mat hang!\n";
            return;
        }
        for (size_t i = 0; i < dsMatHang.size(); i++) {
            cout << "\nMat hang thu " << i + 1 << ":\n";
            dsMatHang[i]->Xuatthongtin();
        }
    }

    void Canhbaotonthap() const {
        cout << "\nCANH BAO TON KHO THAP \n";
        bool coCanhBao = false;
        for (size_t i = 0; i < dsMatHang.size(); i++) {
            int ton = dsMatHang[i]->Tinhtonkho();
            int muc = dsMatHang[i]->getMucTon();
            if (ton < muc) {
                cout << "Mat hang: " << dsMatHang[i]->getTen()
                     << " | Ma: " << dsMatHang[i]->getMa()
                     << " | Ton kho: " << ton
                     << " | Muc toi thieu: " << muc << endl;
                coCanhBao = true;
            }
        }
        if (!coCanhBao) {
            cout << "Khong co mat hang ton kho thap!\n";
        }
    }

    void Canhbaosaphethan(int n) const {
        if (n < 0) {
            throw LoiKho("So ngay canh bao khong duoc am!");
        }
        cout << "\nCANH BAO SAP HET HAN \n";
        bool coCanhBao = false;
        for (size_t i = 0; i < dsMatHang.size(); i++) {
            if (dsMatHang[i]->Kiemtrahandung(n)) {
                dsMatHang[i]->Hienthilosaphethan(n);
                coCanhBao = true;
            }
        }
        if (!coCanhBao) {
            cout << "Khong co hang sap het han trong " << n << " ngay toi!\n";
        }
    }

    void Xemnhatky() const {
        cout << "\nNHAT KY KHO \n";
        if (nhatKy.empty()) {
            cout << "Chua co giao dich nao trong nhat ky.\n";
            return;
        }
        for (size_t i = 0; i < nhatKy.size(); i++) {
            cout << i + 1 << ". " << nhatKy[i]->getThongTin() << endl;
        }
    }
};

void Phieu::Xuly(Kho& kho) {
    Kiemtrahople(kho);
    Capnhatton(kho);
    Ghinhatky(kho);
}

void Phieu::Ghinhatky(Kho& kho) {
    kho.Ghinhatky(Clone());
}

unique_ptr<Phieu> PhieuNhap::Clone() const {
    return unique_ptr<Phieu>(new PhieuNhap(*this));
}

unique_ptr<Phieu> PhieuXuat::Clone() const {
    return unique_ptr<Phieu>(new PhieuXuat(*this));
}

unique_ptr<Phieu> PhieuXuatHuy::Clone() const {
    return unique_ptr<Phieu>(new PhieuXuatHuy(*this));
}

void PhieuNhap::Kiemtrahople(Kho& kho) {
    if (soLuong <= 0) {
        throw LoiKho("So luong nhap phai lon hon 0!");
    }

    MatHang* mh = kho.Timmathang(maHang);
    if (mh == nullptr) {
        throw LoiKho("Khong tim thay ma mat hang!");
    }

    time_t ngayNhap = Doingay(ngay);

    if (mh->Canhandung() && hanDung.empty()) {
        throw LoiKho("Mat hang de hong phai co han dung!");
    }

    if (!hanDung.empty()) {
        time_t han = Doingay(hanDung);
        if (difftime(han, ngayNhap) < 0) {
            throw LoiKho("Han dung khong duoc truoc ngay nhap!");
        }
    }
}

void PhieuNhap::Capnhatton(Kho& kho) {
    kho.Themlohang(maHang, soLuong, ngay, hanDung);
}

void PhieuXuat::Kiemtrahople(Kho& kho) {
    if (soLuong <= 0) {
        throw LoiKho("So luong xuat ban phai lon hon 0!");
    }
    Doingay(ngay);

    MatHang* mh = kho.Timmathang(maHang);
    if (mh == nullptr) {
        throw LoiKho("Khong tim thay ma mat hang!");
    }

    int tonHienTai = kho.Laytonkho(maHang);
    if (tonHienTai < soLuong) {
        throw LoiKho("So luong ton kho khong du de xuat! Hien con: "
                     + to_string(tonHienTai));
    }
}

void PhieuXuat::Capnhatton(Kho& kho) {
    kho.Trutonkho(maHang, soLuong);
}

void PhieuXuatHuy::Kiemtrahople(Kho& kho) {
    if (lyDo.empty()) {
        throw LoiKho("Ly do xuat huy khong duoc de trong!");
    }
    PhieuXuat::Kiemtrahople(kho);
}

class PhieuFactory {
public:
    static unique_ptr<Phieu> Taophieu(int loai, const string& maP,
                                      const string& maMH, int sl,
                                      const string& ngay,
                                      const string& han = "",
                                      const string& lyDo = "",
                                      const string& khach = "") {
        if (loai == 1) {
            return unique_ptr<Phieu>(new PhieuNhap(maP, maMH, sl, ngay, han));
        }
        if (loai == 2) {
            return unique_ptr<Phieu>(new PhieuXuat(maP, maMH, sl, ngay,
                                                  "XUAT BAN", "", khach));
        }
        if (loai == 3) {
            return unique_ptr<Phieu>(new PhieuXuatHuy(maP, maMH, sl, ngay, lyDo));
        }
        throw LoiKho("Loai phieu khong hop le!");
    }
};

string Nhapdong(const string& thongBao, bool choPhepTrong = false) {
    string s;
    while (true) {
        cout << thongBao;
        getline(cin, s);
        if (choPhepTrong || !s.empty()) {
            return s;
        }
        cout << "Du lieu khong duoc de trong! Vui long nhap lai.\n";
    }
}

int Nhapsonguyen(const string& thongBao, int nhoNhat = 0) {
    string s;
    while (true) {
        cout << thongBao;
        getline(cin, s);

        stringstream ss(s);
        int x;
        char kyTu;

        if ((ss >> x) && !(ss >> kyTu) && x >= nhoNhat) {
            return x;
        }

        cout << "Du lieu khong hop le! Vui long nhap lai.\n";
    }
}

void Themmathang(Kho& kho) {
    cout << "\nTHEM MAT HANG \n";
    string ma = Nhapdong("Nhap ma mat hang: ");
    string ten = Nhapdong("Nhap ten mat hang: ");
    int muc = Nhapsonguyen("Nhap muc ton toi thieu: ", 0);

    cout << "Chon loai mat hang:\n";
    cout << "1. Hang thuong\n";
    cout << "2. Hang de hong\n";
    cout << "3. Thuc pham lanh\n";
    int loai = Nhapsonguyen("Lua chon: ", 1);

    if (loai == 1) {
        kho.Themmathang(unique_ptr<MatHang>(new MatHangThuong(ma, ten, muc)));
    } else if (loai == 2) {
        kho.Themmathang(unique_ptr<MatHang>(new MatHangDeHong(ma, ten, muc)));
    } else if (loai == 3) {
        kho.Themmathang(unique_ptr<MatHang>(new ThucPhamLanh(ma, ten, muc)));
    } else {
        throw LoiKho("Loai mat hang khong hop le!");
    }

    cout << "Them mat hang thanh cong!\n";
}

void Lapphieu(Kho& kho, int loai) {
    cout << "\nLAP PHIEU ";
    if (loai == 1) cout << "NHAP";
    else if (loai == 2) cout << "XUAT BAN";
    else cout << "XUAT HUY";
    cout << " \n";

    string maP = Nhapdong("Nhap ma phieu: ");
    string maMH = Nhapdong("Nhap ma mat hang: ");
    int sl = Nhapsonguyen("Nhap so luong: ", 1);
    string ngay = Nhapdong("Nhap ngay lap (yyyy-mm-dd): ");
    string han, lyDo, khach;

    if (loai == 1) {
        MatHang* mh = kho.Timmathang(maMH);
        if (mh != nullptr && mh->Canhandung()) {
            han = Nhapdong("Nhap han dung (yyyy-mm-dd): ");
        } else {
            han = Nhapdong("Nhap han dung (bo trong neu khong co): ", true);
        }
    }

    if (loai == 2) {
        khach = Nhapdong("Nhap ten khach hang: ");
    }

    if (loai == 3) {
        lyDo = Nhapdong("Nhap ly do xuat huy: ");
    }

    unique_ptr<Phieu> p = PhieuFactory::Taophieu(loai, maP, maMH, sl,
                                                 ngay, han, lyDo, khach);
    p->Xuly(kho);
    cout << "Lap phieu thanh cong!\n";
}

void Hienthimenu() {
    cout << "\nQUAN LY KHO HANG \n";
    cout << "1. Them mat hang\n";
    cout << "2. Lap phieu nhap\n";
    cout << "3. Lap phieu xuat ban\n";
    cout << "4. Lap phieu xuat huy\n";
    cout << "5. Xem ton kho\n";
    cout << "6. Canh bao ton kho thap\n";
    cout << "7. Canh bao hang sap het han\n";
    cout << "8. Xem nhat ky kho\n";
    cout << "0. Thoat\n";
}

void Chaymenu(Kho& kho) {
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
                    int n = Nhapsonguyen("Canh bao truoc bao nhieu ngay? ", 0);
                    kho.Canhbaosaphethan(n);
                    break;
                }
                case 8:
                    kho.Xemnhatky();
                    break;
                case 0:
                    cout << "Da thoat chuong trinh!\n";
                    break;
                default:
                    cout << "Lua chon khong hop le!\n";
            }
        } catch (const exception& e) {
            cout << "Loi: " << e.what() << endl;
        }
    } while (chon != 0);
}

int main() {
    Kho kho;
    Chaymenu(kho);
    return 0;
}

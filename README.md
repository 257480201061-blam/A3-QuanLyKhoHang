#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <stdexcept> 

using namespace std;

class Kho {}; 

class Phieu {
protected:
    string maHang;
    int soLuong;
    string ngay;
    string hanDung;
    string lyDo;
    string loaiPhieu;

public:
    
    Phieu(string loai, string ma, int sl, string ng, string hsd = "", string ld = "")
        : maHang(ma), soLuong(sl), ngay(ng), hanDung(hsd), lyDo(ld), loaiPhieu(loai) {}

    virtual ~Phieu() = default;

    string getThongTin() const {
        string info = "[" + loaiPhieu + "] Ma: " + maHang
                    + " | SL: " + to_string(soLuong)
                    + " | Ngay: " + ngay;
        if (!hanDung.empty()) info += " | HSD: " + hanDung;
        if (!lyDo.empty())    info += " | Ly do: " + lyDo;
        return info;
    }

    
    void xuLy(Kho& kho) {
        kiemTraHopLe(kho);
        capNhatTon(kho);
        ghiNhatKy(kho);
    }

protected:
    virtual void kiemTraHopLe(Kho& kho) = 0;
    virtual void capNhatTon(Kho& kho) = 0;
    virtual void ghiNhatKy(Kho& kho) {
        cout << "-> Da ghi nhat ky: " << getThongTin() << "\n";
    }
};


class PhieuNhap : public Phieu {
public:
    PhieuNhap(string ma, int sl, string ng, string hsd)
        : Phieu("NHAP", ma, sl, ng, hsd) {}
protected:
    void kiemTraHopLe(Kho& kho) override {}
    void capNhatTon(Kho& kho) override {}
};


class PhieuXuat : public Phieu {
public:
    PhieuXuat(string ma, int sl, string ng, string loai = "XUAT BAN", string ld = "")
        : Phieu(loai, ma, sl, ng, "", ld) {}
protected:
    void kiemTraHopLe(Kho& kho) override {}
    void capNhatTon(Kho& kho) override {}
};

class PhieuXuatHuy : public PhieuXuat {
public:
    PhieuXuatHuy(string ma, int sl, string ng, string ld)
        : PhieuXuat(ma, sl, ng, "XUAT HUY", ld) {}
protected:
    void capNhatTon(Kho& kho) override {}
};


class PhieuFactory {
public:
    static unique_ptr<Phieu> taoPhieu(int loai, string ma, int sl, string ng, string hsd = "", string ld = "") {
        if (loai == 1) return unique_ptr<Phieu>(new PhieuNhap(ma, sl, ng, hsd));
        if (loai == 2) return unique_ptr<Phieu>(new PhieuXuat(ma, sl, ng));
        if (loai == 3) return unique_ptr<Phieu>(new PhieuXuatHuy(ma, sl, ng, ld));
        throw runtime_error("Loai phieu khong hop le!");
    }
};

void ghiVaoNhatKy(vector<unique_ptr<Phieu>>& nhatKy, unique_ptr<Phieu> phieu) {
    nhatKy.push_back(move(phieu));
}

void xemNhatKy(const vector<unique_ptr<Phieu>>& nhatKy) {
    cout << "\n--- NHAT KY KHO ---\n";
    if (nhatKy.empty()) {
        cout << "Chua co giao dich nao trong nhat ky.\n";
        return;
    }
    for (size_t i = 0; i < nhatKy.size(); ++i) {
        cout << i + 1 << ". " << nhatKy[i]->getThongTin() << "\n";
    }
}

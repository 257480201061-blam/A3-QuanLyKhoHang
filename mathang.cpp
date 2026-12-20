
#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <stdexcept>
using namespace std;

time_t doiNgay(string ngay) {
    int nam, thang, ngayTrongThang;

    if (ngay.length() != 10 || ngay[4] != '-' || ngay[7] != '-')
        throw invalid_argument("Ngay phai co dang yyyy-mm-dd");

    try {
        nam = stoi(ngay.substr(0, 4));
        thang = stoi(ngay.substr(5, 2));
        ngayTrongThang = stoi(ngay.substr(8, 2));
    } catch (...) {
        throw invalid_argument("Ngay khong hop le");
    }

    tm t = {};
    t.tm_year = nam - 1900;
    t.tm_mon = thang - 1;
    t.tm_mday = ngayTrongThang;
    t.tm_hour = 12;

    time_t kq = mktime(&t);
    tm *kiemTra = localtime(&kq);

    if (kiemTra == nullptr || kiemTra->tm_year != nam - 1900 ||
        kiemTra->tm_mon != thang - 1 || kiemTra->tm_mday != ngayTrongThang)
        throw invalid_argument("Ngay khong ton tai");

    return kq;
}

int soNgayConLai(string hanDung) {
    time_t han = doiNgay(hanDung);
    time_t homNay = time(nullptr);

    tm *t = localtime(&homNay);
    tm ngayHienTai = *t;

    ngayHienTai.tm_hour = 12;
    ngayHienTai.tm_min = 0;
    ngayHienTai.tm_sec = 0;

    homNay = mktime(&ngayHienTai);

    return (int)(difftime(han, homNay) / (60 * 60 * 24));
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

    int getSoLuong() {
        return soLuong;
    }

    string getHanDung() {
        return hanDung;
    }

    void giamSoLuong(int sl) {
        soLuong -= sl;
    }

    void xuat() {
        cout << "So luong: " << soLuong
             << ", ngay nhap: " << ngayNhap
             << ", han dung: "
             << (hanDung.empty() ? "Khong co" : hanDung)
             << endl;
    }
};

class MatHang {
private:
    string maHang;
    string tenHang;
    int mucTonToiThieu;
    vector<LoHang> loHang;

public:
    MatHang(string ma, string ten, int muc) {
        maHang = ma;
        tenHang = ten;
        mucTonToiThieu = muc;
    }

    virtual ~MatHang() {}

    string getMa() {
        return maHang;
    }

    string getTen() {
        return tenHang;
    }

    int getMucTon() {
        return mucTonToiThieu;
    }

    virtual string loaiHang() = 0;

    virtual bool kiemTraHanDung(int n) {
        return false;
    }

    int tinhTonKho() {
        int tong = 0;

        for (int i = 0; i < (int)loHang.size(); i++)
            tong += loHang[i].getSoLuong();

        return tong;
    }

    void themLoHang(int sl, string ngay, string han) {
        loHang.push_back(LoHang(sl, ngay, han));
    }

    bool duHang(int sl) {
        return tinhTonKho() >= sl;
    }

    bool coLoSapHetHan(int n) {
        for (int i = 0; i < (int)loHang.size(); i++) {
            if (loHang[i].getSoLuong() > 0 &&
                !loHang[i].getHanDung().empty()) {

                int conLai = soNgayConLai(loHang[i].getHanDung());

                if (conLai >= 0 && conLai <= n)
                    return true;
            }
        }

        return false;
    }

    void xuatHang(int sl) {
        for (int i = 0; i < (int)loHang.size() && sl > 0; i++) {
            int lay = loHang[i].getSoLuong();

            if (lay > sl)
                lay = sl;

            loHang[i].giamSoLuong(lay);
            sl -= lay;
        }
    }

    void xuatThongTin() {
        cout << "Ma hang: " << maHang << endl;
        cout << "Ten hang: " << tenHang << endl;
        cout << "Loai hang: " << loaiHang() << endl;
        cout << "Ton kho: " << tinhTonKho() << endl;
        cout << "Muc ton toi thieu: " << mucTonToiThieu << endl;

        cout << "Cac lo hang:\n";

        if (loHang.empty())
            cout << "Chua co lo hang nao\n";

        for (int i = 0; i < (int)loHang.size(); i++)
            if (loHang[i].getSoLuong() > 0)
                loHang[i].xuat();
    }
};

class MatHangThuong : public MatHang {
public:
    MatHangThuong(string ma, string ten, int muc)
        : MatHang(ma, ten, muc) {}

    string loaiHang() {
        return "Hang thuong";
    }
};

class MatHangDeHong : public MatHangThuong {
public:
    MatHangDeHong(string ma, string ten, int muc)
        : MatHangThuong(ma, ten, muc) {}

    string loaiHang() {
        return "Hang de hong";
    }

    bool kiemTraHanDung(int n) {
        return coLoSapHetHan(n);
    }
};

class ThucPhamLanh : public MatHangDeHong {
public:
    ThucPhamLanh(string ma, string ten, int muc)
        : MatHangDeHong(ma, ten, muc) {}

    string loaiHang() {
        return "Thuc pham lanh";
    }
};

